// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include <xmmintrin.h>
#include "uGUI.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtProfiler.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtStlAllocator.h"
#include "../MT/MtStlCustom.h"
#include "../MT/MtString.h"
#include "cDraw.h"
#include "cGUIInstMessage.h"
#include "cGUIInstance.h"
#include "cGUIObject.h"
#include "cGUIVariable.h"
#include "cResource.h"
#include "cUnit.h"
#include "nDrawConstantTable.h"
#include "nGUI.h"
#include "nGUIDraw.h"
#include "rGUI.h"
#include "rGUIMessage.h"
#include "sCamera.h"
#include "sGUI.h"
#include "sMain.h"
#include "sResource.h"
#include "uCoord.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* uGUI::MyDTI::newInstance() const {
    return new (16u) uGUI;
}

void uGUI::usage() {
}

uGUI::uGUI() : mpResource(nullptr), mpInstanceRoot(nullptr), mpInstanceList(nullptr), mProcessWorkNum(0), mpProcessWork(nullptr), mpProcessParamWork(nullptr), mpInstExeParam(nullptr), mPlayTime(0.0f), mPlayTimeOld(0.0f), mFlowFrame(0.0f), mFlowFrameOld(-1.0f), mpPlayingFlow(nullptr), mStackCount(0), mAttr(0), mPriority(0), mScreenLayer(0), mStencilRef(0), mInstanceId(1), mFlowId(1), mVariableId(1), mProcessVariable(0) {
    mDrawMode = 1;
    mVariableArray.setAutoDelete(false);
    memset(mpStack, 0, sizeof(mpStack));
    mFramerate = nGUI::getFramerate(nGUI::FRAMERATE_60FPS);
    for (u32 i = 0; i < 10; i++) {
        mAlignmentPosition[i] = MtVector2::Zero;
    }
    u32 i;
    for (i = 0; i < 11; i++) {
        mResolutionAdjustScale[i] = MtVector2::One;
    }
    mpBatchMemAlloc = nullptr;
    mpInstanceNullList = nullptr;
    mpInstanceScissorMaskList = nullptr;
    mpInstanceAnimationList = nullptr;
    mpInstanceAnimVariableList = nullptr;
    mpInstanceAnimControlList = nullptr;
    mUnknownInstanceArray.setAutoDelete(true);
    mInstanceNullUseCount = 0;
    mInstanceScissorMaskUseCount = 0;
    mInstanceAnimationUseCount = 0;
    mInstanceAnimVariableUseCount = 0;
    mInstanceAnimControlUseCount = 0;
    mpObjTextList = nullptr;
    mpObjMessageList = nullptr;
    mpObjChildAnimationRootList = nullptr;
    mpObjNullList = nullptr;
    mpObjTextureSetList = nullptr;
    mpObjTextureList = nullptr;
    mpObjPolygonList = nullptr;
    mpObjScissorMaskList = nullptr;
    mpObjColorAdjustList = nullptr;
    mpObjRootList = nullptr;
    mUnknownObjectArray.setAutoDelete(true);
    mGUIObjTextUseCount = 0;
    mGUIObjMessageUseCount = 0;
    mGUIObjChildAnimationRootUseCount = 0;
    mGUIObjNullUseCount = 0;
    mGUIObjTextureSetUseCount = 0;
    mGUIObjTextureUseCount = 0;
    mGUIObjPolygonUseCount = 0;
    mGUIObjScissorMaskUseCount = 0;
    mGUIObjColorAdjustUseCount = 0;
    mGUIObjRootUseCount = 0;
    mpVarIntList = nullptr;
    mpVarFloatList = nullptr;
    mUnknownVariableArray.setAutoDelete(true);
    mVarIntUseCount = 0;
    mVarFloatUseCount = 0;
    mDuplicatingBufferIndex = -1;
    mIsPlacementNewMode = false;
}

uGUI::~uGUI() {
    clear();
}

void uGUI::setup() {
}

void uGUI::move() {
}

void uGUI::moveAfter() {
    play((mDeltaTime * mFramerate) / (sMain::mpInstance)->mFps);
}

void uGUI::play(f32 delta) {
    if (!(mAttr & ATTR_PLAY)) {
        return;
    }
    if (mpResource == nullptr || getPlayingFlow() != mpResource->getStartFlow()) {
        mPlayTimeOld = mPlayTime;
        mPlayTime += delta;
        if (mPlayTime >= 2592000.0f) {
            mPlayTimeOld = mPlayTime - 2592000.0f;
            mPlayTime = mPlayTimeOld + delta;
        }
    }
    mFlowFrameOld = mFlowFrame;
    mFlowFrame += delta;
    bool next = true;
    u32 flowSwitchId = -1;
    while (true) {
        if (mAttr & ATTR_CHANGEFLOW) {
            mFlowFrame = 0.0f;
            mFlowFrameOld = -1.0f;
            mAttr &= ~ATTR_CHANGEFLOW;
        }
        nGUI::FLOW* pFlow = getPlayingFlow();
        if (pFlow == nullptr) {
            break;
        }
        switch (pFlow->type) {
        case nGUI::FLOW_TYPE_START:
            next = moveFlowStart(pFlow);
            break;
        case nGUI::FLOW_TYPE_END:
            next = moveFlowEnd(pFlow);
            break;
        case nGUI::FLOW_TYPE_PROCESS:
            next = moveFlowProcess(pFlow);
            break;
        case nGUI::FLOW_TYPE_INPUT:
            next = moveFlowInput(pFlow);
            break;
        case nGUI::FLOW_TYPE_SWITCH:
            next = moveFlowSwitch(pFlow);
            break;
        case nGUI::FLOW_TYPE_FUNCTION:
            next = moveFlowFunction(pFlow);
            break;
        default:
            setPlay(false);
            break;
        }
        if (!next) {
            break;
        }
        if (pFlow->type != nGUI::FLOW_TYPE_START) {
            nGUI::FLOW* pNextFlow = getPlayingFlow();
            if (pNextFlow == nullptr || (pNextFlow->type != nGUI::FLOW_TYPE_FUNCTION && (pNextFlow->type != nGUI::FLOW_TYPE_SWITCH || pNextFlow->id == flowSwitchId))) {
                break;
            }
            if (pFlow->type == nGUI::FLOW_TYPE_SWITCH) {
                flowSwitchId = pFlow->id;
            }
        }
    }
    if (mpInstanceRoot != nullptr) {
        f32 d = mPlayTime - mPlayTimeOld;
        mpInstanceRoot->msgPlay(d);
        for (u32 i = 0; i < mVariableArray.length(); i++) {
            if (mVariableArray[i] != nullptr) {
                static_cast<cGUIVariable*>(mVariableArray[i])->setUpdateFlag(false);
            }
        }
    }
}

__attribute__((weak)) void uGUI::draw(cDraw* pDraw) {
    DDON_STUB("uGUI::draw")
    /* stub */
}

void uGUI::calcMatrix(const MtRect& viewport) {
    if (mpInstanceRoot == nullptr) {
        return;
    }
    if ((mAttr & 0x400) != 0) {
        if ((mAttr & 0x800) != 0) {
            updateLocalMatrix();
            updateWorldMatrix();
        }
        mpInstanceRoot->msgCalcMatrix(MtMatrix::Identity);
    } else {
        MtRect rect;
        if (mpResource != nullptr && (mAttr & 4) != 0) {
            rect = MtRect(MtPoint(0, 0), MtSize(mpResource->mViewSize));
        } else {
            rect = viewport;
            rect = MtRect(MtPoint::Zero, rect.size());
        }
        if (rect != mViewSize) {
            updateAlignmentPosition(rect);
            MtSize defaultSize = mpResource != nullptr ? mpResource->mViewSize : rect.size();
            updateResolutionAdjustScale(defaultSize, rect.size());
            updateInstanceMatrix(mpInstanceRoot);
            mViewSize = MtRect(rect);
        }
        mpInstanceRoot->msgCalcMatrix(MtMatrix::Identity);
    }
}

bool uGUI::isDrawStencil() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 832)) & 16) >> 4);
}

u8 uGUI::getStencilRef() const {
    return static_cast<u8>(mStencilRef);
}

void uGUI::draw3D(nGUI::Draw& drawObj) {
    if (!(mAttr & ATTR_PLAY) || mpInstanceRoot == nullptr) {
        return;
    }
    if (mAttr & ATTR_MANUAL_3D_PRIORITY) {
        drawObj.getDraw()->setDrawPriority(mPriority);
    } else {
        drawObj.getDraw()->setDrawPriority(drawObj.getDraw()->getTransparentPriority(drawObj.getDraw()->getViewDistance(MtVector3(mWmat.m[3]))));
    }
    drawObj.setWorldMatrix(mWmat, 0);
    mpInstanceRoot->msgDraw(drawObj);
}

bool uGUI::isPlay() const {
    return static_cast<bool>(mAttr & 1u);
}

bool uGUI::isManual3DPriority() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 834)) & 16) >> 4);
}

void uGUI::draw2D(nGUI::Draw& drawObj) {
    cDraw* pDraw = drawObj.getDraw();
    u32 baseZType;
    MtVector2 scale = MtVector2::One;
    MtVector2 offset;
    MtRect view = pDraw->getViewport();
    MtRect virtualViewPort(MtPoint::Zero, view.size());
    offset.x = mPos.x;
    offset.y = mPos.y;
    scale.x *= mScale.x;
    scale.y *= mScale.y;
    if (mpResource != nullptr) {
        baseZType = mpResource->getBaseZ();
        virtualViewPort = MtRect(mpResource->getViewSize());
    } else {
        baseZType = 2;
    }
    if (mAttr & ATTR_VIRTUAL_SCREEN) {
        scale.x *= static_cast<f32>(view.w()) / static_cast<f32>(virtualViewPort.w());
        scale.y *= static_cast<f32>(view.h()) / static_cast<f32>(virtualViewPort.h());
    }
    nDraw::ConstantTable* pct = pDraw->beginConstantBuffer(0x2d0u, false);
    if (pct != nullptr) {
        f32 ivs[4];
        ivs[0] = 2.0f / static_cast<f32>(view.w());
        ivs[1] = -2.0f / static_cast<f32>(view.h());
        ivs[2] = offset.x * ivs[0] - 1.0f;
        ivs[3] = offset.y * ivs[1] + 1.0f;
        ivs[0] *= scale.x;
        ivs[1] *= scale.y;
        pct->setVectorF(0xc00u, ivs);
        pDraw->endConstantBuffer(0x2d0u);
    }
    drawObj.setOffset(offset);
    drawObj.setScale(scale);
    f32 baseZ = 0.0f;
    if (baseZType == 1) {
        baseZ = pDraw->getCameraTargetDist();
    } else if (baseZType == 2) {
        baseZ = pDraw->getCameraNearClip();
        if (pDraw->getDrawView() > 7 || sCamera::getInstance()->getCamera(static_cast<sCamera::VIEWPORT_NO>(pDraw->getDrawView())) != nullptr) {
            baseZ += 0.25f;
        }
    }
    drawObj.setBaseZ(baseZ);
    if ((mAttr & ATTR_PLAY) && mpInstanceRoot != nullptr) {
        pDraw->setDrawPriority((mScreenLayer << 20) + mPriority);
        mpInstanceRoot->msgDraw(drawObj);
    }
}

bool uGUI::isVirtualScreen() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 832)) & 4) >> 2);
}

MtUI* uGUI::createUI(MtProperty& prop) {
    return this->uCoord::createUI(prop);
}

void uGUI::createProperty(MtPropertyList& s) {
    this->uCoord::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mpResource", "resource", reinterpret_cast<MT_MFUNC>(&::uGUI::getResource), reinterpret_cast<MT_MFUNC>(&::uGUI::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "VirtualScreen", reinterpret_cast<MT_MFUNC>(&::uGUI::isVirtualScreen), reinterpret_cast<MT_MFUNC>(&::uGUI::setVirtualScreen), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "UseViewInstance", reinterpret_cast<MT_MFUNC>(&::uGUI::isUseViewInstance), reinterpret_cast<MT_MFUNC>(&::uGUI::setUseViewInstance), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Manual3DPriority", reinterpret_cast<MT_MFUNC>(&::uGUI::isManual3DPriority), reinterpret_cast<MT_MFUNC>(&::uGUI::setManual3DPriority), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Play", reinterpret_cast<MT_MFUNC>(&::uGUI::isPlay), reinterpret_cast<MT_MFUNC>(&::uGUI::setPlay), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Wait", reinterpret_cast<MT_MFUNC>(&::uGUI::isWait), reinterpret_cast<MT_MFUNC>(&::uGUI::setWait), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "Variable", static_cast<MtObject*>(&mVariableArray), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Priority", reinterpret_cast<MT_MFUNC>(&::uGUI::getPriority), reinterpret_cast<MT_MFUNC>(&::uGUI::setPriority), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "ScreenLayer", reinterpret_cast<MT_MFUNC>(&::uGUI::getScreenLayer), reinterpret_cast<MT_MFUNC>(&::uGUI::setScreenLayer), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "DrawStencil", reinterpret_cast<MT_MFUNC>(&::uGUI::isDrawStencil), reinterpret_cast<MT_MFUNC>(&::uGUI::setDrawStencil), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U8, "StencilRef", reinterpret_cast<MT_MFUNC>(&::uGUI::getStencilRef), reinterpret_cast<MT_MFUNC>(&::uGUI::setStencilRef), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b61a30 __attribute__((used)) = &uGUI::getResource;

static auto ddon_emit_0x01b61a40 __attribute__((used)) = &uGUI::setVirtualScreen;

bool uGUI::isUseViewInstance() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 832)) & 8) >> 3);
}

static auto ddon_emit_0x01b61a70 __attribute__((used)) = &uGUI::setUseViewInstance;

static auto ddon_emit_0x01b61a90 __attribute__((used)) = &uGUI::setManual3DPriority;

bool uGUI::isWait() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 832)) & 2) >> 1);
}

static auto ddon_emit_0x01b61ac0 __attribute__((used)) = &uGUI::setWait;

static auto ddon_emit_0x01b61ae0 __attribute__((used)) = &uGUI::getPriority;

static auto ddon_emit_0x01b61af0 __attribute__((used)) = &uGUI::setPriority;

static auto ddon_emit_0x01b61b10 __attribute__((used)) = &uGUI::getScreenLayer;

static auto ddon_emit_0x01b61b20 __attribute__((used)) = &uGUI::setScreenLayer;

static auto ddon_emit_0x01b61b40 __attribute__((used)) = &uGUI::setDrawStencil;

static auto ddon_emit_0x01b61b60 __attribute__((used)) = &uGUI::setStencilRef;

MT_CTSTR uGUI::getName() {
    if (mpResource != nullptr) {
        MT_CTSTR path = mpResource->getPath();
        s32 i;
        s32 p = 0;
        for (i = 0; path[i] != '\0'; i++) {
            if (path[i] == '\\') {
                p = i + 1;
            }
        }
        return &path[p];
    }
    return cUnit::getName();
}

__attribute__((weak)) void uGUI::setResource(rGUI* pResource) {
    DDON_STUB("uGUI::setResource")
    /* stub */
}

cGUIInstance* uGUI::getInstance(const u32 id, bool isAssert) const {
    if (mpInstanceRoot != nullptr) {
        return mpInstanceRoot->getInstanceFromId(id);
    } else {
        return nullptr;
    }
}

bool uGUI::setResourceWithCheck(rGUI* pResource, t64 t, bool isForceSet) {
    if (t != pResource->getUpdateTime2()) {
        if (!isForceSet && !errorResourceCheck(pResource)) {
            setResource(static_cast<rGUI*>(nullptr));
            return false;
        }
    }
    setResource(pResource);
    return true;
}

bool uGUI::errorResourceCheck(rGUI* pResource) {
    return false;
}

void uGUI::setPlay(bool v) {
    if (mpInstanceRoot == nullptr) {
        mAttr &= ~ATTR_PLAY;
        return;
    }
    if (v) {
        if (!isPlay()) {
            mPlayTime = 0.0f;
            mPlayTimeOld = 0.0f;
            mFlowFrame = 0.0f;
            mFlowFrameOld = -1.0f;
            mStackCount = 0;
            if (mpResource != nullptr) {
                mpPlayingFlow = mpResource->getStartFlow();
                if (!(mAttr & ATTR_INITIALIZED)) {
                    initInstance(mpInstanceRoot);
                }
            }
        }
        mAttr |= ATTR_PLAY;
    } else {
        setInitialized(false);
        mpPlayingFlow = nullptr;
        mAttr &= ~ATTR_PLAY;
    }
}

cGUIVariable* uGUI::getVariable(u32 id) const {
    if (mVariableArray.mLength != 0) {
        u32 i = 0;
        do {
            cGUIVariable* pVariable = static_cast<cGUIVariable*>(mVariableArray.mpArray[i]);
            if (pVariable->mId == id) {
                return pVariable;
            }
            i += 1u;
        } while (i < mVariableArray.mLength);
    }
    return nullptr;
}

cGUIVariable* uGUI::getVariableFromName(MT_CTSTR pName) const {
    u32 v0_8 = mVariableArray.mLength;
    MtObject* f0;
    if (v0_8 == 0) {
        f0 = nullptr;
    } else {
        MtObject* * v0_9 = mVariableArray.mpArray;
        for (u32 i = 0;;) {
            cGUIVariable* pVariable = static_cast<cGUIVariable*>(v0_9[i]);
            if (strcmp(pVariable->mpName, pName) != 0) {
                if ((i + 1u) < v0_8) {
                    i = i + 1u;
                } else {
                    break;
                }
            } else {
                f0 = static_cast<MtObject*>(pVariable);
                return static_cast<cGUIVariable*>(f0);
            }
        }
        f0 = nullptr;
    }
    return static_cast<cGUIVariable*>(f0);
}

bool uGUI::isHitInstance(cGUIInstance* pInstance, const MtVector3& pt, f32 ratio) const {
    if (pInstance == nullptr) {
        return true;
    }
    if ((pInstance->mAttr & cGUIInstance::ATTR_3D) != 0) {
        return true;
    }
    if ((pInstance->mAttr & cGUIInstance::ATTR_EXECUTE) == 0) {
        return false;
    }
    MtVector3 pos(pt.x - mPos.x, pt.y - mPos.y, 0.0f);
    pos.x /= mScale.x;
    pos.y /= mScale.y;
    const MtVector4 t1 = pos.transform(MtMatrix::Identity);
    pos = MtVector3(t1.x, t1.y, t1.z);
    return pInstance->checkHit(pos, ratio, nullptr, nullptr);
}

__attribute__((weak)) void uGUI::clear() {
    DDON_STUB("uGUI::clear")
    /* stub */
}

void uGUI::updateResolutionAdjustScale(const MtSize& defaultSize, const MtSize& viewSize) {
    f32 scaleW = static_cast<f32>(viewSize.w) / static_cast<f32>(defaultSize.w);
    f32 scaleH = static_cast<f32>(viewSize.h) / static_cast<f32>(defaultSize.h);
    f32 smallScale = scaleW > scaleH ? scaleH : scaleW;
    f32 bigScale = scaleW < scaleH ? scaleH : scaleW;
    MtVector2* pScale = mResolutionAdjustScale;
    for (u32 i = 0; i < nGUI::RESOLUTION_ADJUST_NUM; i++, pScale++) {
        switch (i) {
            case nGUI::RESOLUTION_ADJUST_FOLLOW:
            case nGUI::RESOLUTION_ADJUST_NONE:
            default:
                pScale->x = MtVector2::One.x;
                pScale->y = MtVector2::One.y;
                break;
            case nGUI::RESOLUTION_ADJUST_VARIABLE:
                pScale->x = scaleW;
                pScale->y = scaleH;
                break;
            case nGUI::RESOLUTION_ADJUST_VARIABLE_STRETCH:
                pScale->x = scaleW < 1.0f ? 1.0f : scaleW;
                pScale->y = scaleH < 1.0f ? 1.0f : scaleH;
                break;
            case nGUI::RESOLUTION_ADJUST_VARIABLE_SHRINK:
                pScale->x = scaleW > 1.0f ? 1.0f : scaleW;
                pScale->y = scaleH > 1.0f ? 1.0f : scaleH;
                break;
            case nGUI::RESOLUTION_ADJUST_SMALLPROP:
                pScale->x = pScale->y = smallScale;
                break;
            case nGUI::RESOLUTION_ADJUST_SMALLPROP_STRETCH:
                pScale->x = pScale->y = smallScale < 1.0f ? 1.0f : smallScale;
                break;
            case nGUI::RESOLUTION_ADJUST_SMALLPROP_SHRINK:
                pScale->x = pScale->y = smallScale > 1.0f ? 1.0f : smallScale;
                break;
            case nGUI::RESOLUTION_ADJUST_BIGPROP:
                pScale->x = pScale->y = bigScale;
                break;
            case nGUI::RESOLUTION_ADJUST_BIGPROP_STRETCH:
                pScale->x = pScale->y = bigScale < 1.0f ? 1.0f : bigScale;
                break;
            case nGUI::RESOLUTION_ADJUST_BIGPROP_SHRINK:
                pScale->x = pScale->y = bigScale > 1.0f ? 1.0f : bigScale;
                break;
        }
    }
}

void uGUI::updateInstanceMatrix(cGUIInstance* pInstance) {
    pInstance->mAttr = pInstance->mAttr | 0x10000u;
    for (cGUIInstance* pChild = pInstance->mpChild;;) {
        if (pChild == nullptr) {
            break;
        } else {
            updateInstanceMatrix(pChild);
            pChild = pChild->mpNext;
        }
    }
}

nGUI::FLOW* uGUI::getFlow(const u32 id) const {
    if (mpResource == nullptr) {
        return nullptr;
    }
    nGUI::FLOW* pFlow = mpResource->getFlowAdrs();
    for (u32 i = 0; i < mpResource->getFlowNum(); i++) {
        if (pFlow->id == id) {
            return pFlow;
        }
        pFlow++;
    }
    return nullptr;
}

cGUIVariable* uGUI::createVariable(const MtDTI& dti) {
    MT_CTSTR v0_0 = cGUIVariable::DTI.mName;
    if (v0_0 != dti.mName) {
        for (const MtDTI* v0_1 = &dti;;) {
            if (v0_1->mpParent == nullptr) {
                return nullptr;
            } else {
                if (v0_0 != v0_1->mpParent->mName) {
                    v0_1 = v0_1->mpParent;
                } else {
                    break;
                }
            }
        }
    }
    if ((dti.mAttr & 1u) == 0) {
        MtObject* t0 = dti.newInstance();
        if (t0 != nullptr) {
            cGUIVariable* pVariable = static_cast<cGUIVariable*>(t0);
            pVariable->mAttr = pVariable->mAttr | 1u;
            u32 t1 = mVariableId;
            mVariableId = t1 + 1u;
            pVariable->mId = t1;
            u32 t2 = mVariableArray.mLength;
            u32 t3 = mVariableArray.mBufsiz;
            if (t2 < t3) {
                mVariableArray.mLength = t2 + 1u;
                mVariableArray.mpArray[t2] = t0;
            } else {
                void* t4 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t3 + 32u) * 8, 16u);
                memset(t4, 0, static_cast<size_t>(t3 + 32u) * 8);
                memcpy(t4, static_cast<const void*>(mVariableArray.mpArray), static_cast<size_t>(mVariableArray.mLength) * 8);
                MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mVariableArray.mpArray));
                mVariableArray.mpArray = static_cast<MtObject* *>(t4);
                mVariableArray.mBufsiz = t3 + 32u;
                u32 t5 = mVariableArray.mLength;
                mVariableArray.mLength = t5 + 1u;
                mVariableArray.mpArray[t5] = t0;
            }
            return static_cast<cGUIVariable*>(t0);
        }
    }
    return nullptr;
}

cGUIInstance* uGUI::getInstanceFromName(MT_CTSTR name) const {
    if (mpResource == nullptr) {
        return nullptr;
    }
    nGUI::INSTANCE* pInstance = mpResource->getInstanceAdrs();
    for (u32 i = 0; i < mpResource->getInstanceNum(); i++, pInstance++) {
        if (strcmp(pInstance->pName, name) == 0) {
            return getInstance(pInstance->id, true);
        }
    }
    return nullptr;
}

void uGUI::deleteInstance(cGUIInstance* pInstance) {
    cGUIInstance* pParent = pInstance->mpParent;
    if (pParent == nullptr) {
        if (deleteDuplicateInstance(pInstance)) {
            return;
        }
    } else {
        cGUIInstance* pChild = pParent->mpChild;
        if (pInstance != pChild) {
            pChild->mAttr = pChild->mAttr | 0x40000u;
            for (cGUIInstance* v0_1 = pChild;;) {
                if (v0_1 == nullptr) {
                    break;
                } else {
                    if (pInstance != v0_1->mpNext) {
                        v0_1 = v0_1->mpNext;
                    } else {
                        v0_1->mpNext = pInstance->mpNext;
                        break;
                    }
                }
            }
        } else {
            cGUIInstance* pNext = pInstance->mpNext;
            if (pNext != nullptr) {
                pNext->mAttr = pNext->mAttr | 0x40000u;
            }
            pParent->mpChild = pNext;
        }
        if (!deleteDuplicateInstance(pInstance)) {
            if (pInstance == nullptr) {
                return;
            }
        } else {
            return;
        }
    }
    delete pInstance;
}

__attribute__((weak)) bool uGUI::deleteDuplicateInstance(cGUIInstance* pInstance) {
    DDON_STUB("uGUI::deleteDuplicateInstance")
    return {};
}

__attribute__((weak)) cGUIInstance* uGUI::duplicateInstance(cGUIInstance* pInstance) {
    DDON_STUB("uGUI::duplicateInstance")
    return nullptr;
}

cGUIInstance* uGUI::getParentInstance(cGUIInstance* pInstance) const {
    return pInstance->mpParent;
}

__attribute__((weak)) cGUIObject* uGUI::allocGUIObject(const MtDTI* pdti) {
    DDON_STUB("uGUI::allocGUIObject")
    return nullptr;
}

void* uGUI::allocBufferForDuplicateInstance(u32 AllocSize) {
    if (!mIsPlacementNewMode) {
        return nullptr;
    }
    if (mpResource == nullptr) {
        return nullptr;
    }
    if (mDuplicatingBufferIndex != 0xFFFFFFFFu) {
        if (mDuplicateBufferArray.size() == 0) {
            return nullptr;
        }
        DuplicateBuffer& NowBuf = mDuplicateBufferArray.at(mDuplicatingBufferIndex);
        if (NowBuf.pDuplicateMemAllocBuffer == nullptr) {
            return nullptr;
        }
        if (NowBuf.pNeedNumInfo == nullptr) {
            return nullptr;
        }
        const rGUI::InstanceNeedObjectInfo& NeedInfo = *static_cast<const rGUI::InstanceNeedObjectInfo*>(NowBuf.pNeedNumInfo);
        if (NowBuf.duplicateMemAllocBufferUsePosition + AllocSize > NeedInfo.createAnimationBufferSize + NeedInfo.objRootNeedSetObjectBufferSize) {
            return nullptr;
        }
        void* pReturn = NowBuf.pDuplicateMemAllocBuffer + NowBuf.duplicateMemAllocBufferUsePosition;
        NowBuf.duplicateMemAllocBufferUsePosition += AllocSize;
        return pReturn;
    } else {
        if (mpDuplicateMemAllocBuffer == nullptr) {
            return nullptr;
        }
        if (mDuplicateMemAllocBufferUsePosition + AllocSize > mpResource->getCreateAnimationBufferSize() + mpResource->getObjRootNeedSetObjectBufferSize()) {
            return nullptr;
        }
        void* pReturn = mpDuplicateMemAllocBuffer + mDuplicateMemAllocBufferUsePosition;
        mDuplicateMemAllocBufferUsePosition += AllocSize;
        return pReturn;
    }
}

bool uGUI::isEndFlowAnimation(bool checkAnimationInstance) const {
    bool ret = true;
    if (mAttr & ATTR_PLAY) {
        nGUI::FLOW* pFlow = getPlayingFlow();
        if (pFlow != nullptr && pFlow->type == nGUI::FLOW_TYPE_PROCESS) {
            nGUI::PROCESS_WORK* pProcessWork = &mpProcessWork[pFlow->processIndex];
            nGUI::FLOW_PROCESS* pProcess = pProcessWork->pFlow;
            if (pProcess->totalFrame > mFlowFrame) {
                ret = false;
            }
            if (ret && checkAnimationInstance && mpInstanceRoot != nullptr) {
                for (cGUIInstance* pChild = mpInstanceRoot->getChild(); pChild != nullptr; pChild = pChild->getNext()) {
                    if (!isEndAnimation(pChild)) {
                        ret = false;
                        break;
                    }
                }
            }
            return ret;
        }
    }
    return true;
}

bool uGUI::isEndAnimation(cGUIInstance* pInstance) const {
    if (!pInstance->isExecute()) {
        return true;
    }
    if (pInstance->isKindOf(cGUIInstAnimation::DTI) && !pInstance->isAnimationEnd()) {
        return false;
    }
    for (cGUIInstance* pChild = pInstance->getChild(); pChild != nullptr; pChild = pChild->getNext()) {
        if (!isEndAnimation(pChild)) {
            return false;
        }
    }
    return true;
}

void uGUI::evChangeFlow(const nGUI::FLOW* pNewFlow, const nGUI::FLOW* pNowFlow) {
}

void uGUI::evEnd() {
}

bool uGUI::setPlayingFlow(const nGUI::FLOW* pFlow, bool callEvent) {
    if ((mAttr & ATTR_WAIT) && mpPlayingFlow != nullptr && mpPlayingFlow->type != nGUI::FLOW_TYPE_START) {
        return false;
    }
    if (callEvent) {
        evChangeFlow(pFlow, getPlayingFlow());
    }
    mpPlayingFlow = const_cast<nGUI::FLOW*>(pFlow);
    mFlowFrame = 0.0f;
    mFlowFrameOld = 0.0f;
    mAttr |= ATTR_CHANGEFLOW;
    mAttr &= ~ATTR_FLOWINIT;
    return true;
}

bool uGUI::moveFlowStart(const nGUI::FLOW* pFlow) {
    return setPlayingFlow(reinterpret_cast<const nGUI::FLOW*>(*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pFlow) + 24)), true);
}

bool uGUI::moveFlowEnd(const nGUI::FLOW* pFlow) {
    if (mStackCount != 0) {
        nGUI::FLOW_FUNCTION* pFunction = reinterpret_cast<nGUI::FLOW_FUNCTION*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpStack[mStackCount - 1u]) + 24));
        if (setPlayingFlow(pFunction->nextAdrs, true)) {
            mStackCount = mStackCount - 1u;
            return true;
        } else {
            return false;
        }
    } else {
        setPlay(false);
        evEnd();
        return true;
    }
}

void uGUI::initInstance(cGUIInstance* pInstance) {
    if (pInstance != mpInstanceRoot) {
        if ((pInstance->mAttr & 0x400000u) == 0) {
            pInstance->setExecute(false);
        }
        pInstance->init();
    }
    for (cGUIInstance* pChild = pInstance->mpChild;;) {
        if (pChild == nullptr) {
            break;
        } else {
            initInstance(pChild);
            pChild = pChild->mpNext;
        }
    }
    mAttr = mAttr | 4096u;
}

bool uGUI::moveFlowProcess(const nGUI::FLOW* pFlow) {
    nGUI::PROCESS_WORK* pProcessWork = mpProcessWork + pFlow->processIndex;
    nGUI::FLOW_PROCESS* pProcess = pProcessWork->pFlow;
    setProcessFirstFrame(false);
    if (!isInitFlow()) {
        setProcessFirstFrame(true);
        nGUI::ACTION* pAction = pProcess->actionAdrs;
        for (u32 i = 0; i < pProcess->actionNum; i++) {
            doAction(pAction++);
        }
        nGUI::PARAM_WORK* pParamWork = mpInstExeParam;
        for (u32 i = 0; i < mpResource->getInstExeParamNum(); i++, pParamWork++) {
            nGUI::playProperty(pFlow->id, -1.0f, pParamWork, true);
        }
        if (pProcess->endConditionType == nGUI::EC_CHANGE_VARIABLE) {
            cGUIVariable* pVariable = getVariable(pProcess->endConditionParam);
            if (pVariable != nullptr) {
                mProcessVariable = pVariable->getS32();
            }
        }
        doAnimation(pProcessWork, true);
        setInitFlow(true);
    } else {
        doAnimation(pProcessWork, false);
    }
    if (doEndCondition(pProcessWork)) {
        return setPlayingFlow(pProcess->nextAdrs, true);
    }
    return false;
}

void uGUI::doAction(const nGUI::ACTION* pAction) {
    MtPropertyList s;
    switch (pAction->type) {
        case 0: {
            cGUIInstance* pInstance = mpInstanceRoot != nullptr ? mpInstanceRoot->getInstanceFromId(pAction->objectIndex) : nullptr;
            if (pInstance == nullptr) {
                break;
            }
            pInstance->createEditProperty(s);
            MtProperty* pProperty = s.find(pAction->propName);
            if (pProperty == nullptr) {
                break;
            }
            cGUIVariable* pVariable = static_cast<cGUIVariable*>(mVariableArray[pAction->substitutionIndex]);
            if (pVariable == nullptr) {
                break;
            }
            if (pVariable->getDTI() == cGUIVarInt::DTI) {
                cGUIVarInt* pVariableInt = static_cast<cGUIVarInt*>(pVariable);
                pProperty->setInteger(pVariableInt->mValue);
            } else if (pVariable->getDTI() == cGUIVarFloat::DTI) {
                cGUIVarFloat* pVariableFloat = static_cast<cGUIVarFloat*>(pVariable);
                pProperty->setF32(pVariableFloat->mValue);
            }
            break;
        }
        case 1: {
            cGUIInstance* pInstance = mpInstanceRoot != nullptr ? mpInstanceRoot->getInstanceFromId(pAction->objectIndex) : nullptr;
            if (pInstance == nullptr) {
                break;
            }
            pInstance->createEventProperty(s);
            MtProperty* pProperty = s.find(pAction->propName);
            if (pProperty == nullptr) {
                break;
            }
            pProperty->callEvent();
            break;
        }
        case 2: {
            cGUIVariable* pVariable = getVariable(pAction->objectIndex);
            if (pVariable == nullptr) {
                break;
            }
            pVariable->createEventProperty(s);
            MtProperty* pProperty = s.find(pAction->propName);
            if (pProperty == nullptr) {
                break;
            }
            pProperty->callEvent();
            break;
        }
        case 3: {
            cGUIVariable* pVariable = getVariable(pAction->objectIndex);
            if (pVariable == nullptr) {
                break;
            }
            if (pVariable->getDTI() == cGUIVarInt::DTI) {
                cGUIVarInt* pVarInt = static_cast<cGUIVarInt*>(pVariable);
                pVarInt->set(pAction->value, false);
            }
            if (pVariable->getDTI() == cGUIVarFloat::DTI) {
                cGUIVarFloat* pVarFloat = static_cast<cGUIVarFloat*>(pVariable);
                pVarFloat->set(static_cast<f32>(pAction->value), false);
            }
            break;
        }
        default:
            break;
    }
}

void uGUI::doAnimation(const nGUI::PROCESS_WORK* pProcess, bool forcePlay) {
    if (pProcess->paramWorkNum != 0) {
        u32 i = 0;
        nGUI::PARAM_WORK* p8 = pProcess->pParamWork;
        do {
            nGUI::playProperty(mFlowFrame, mFlowFrameOld, p8, forcePlay);
            i += 1u;
            p8 += static_cast<int>(1);
        } while (i < pProcess->paramWorkNum);
    }
}

bool uGUI::doEndCondition(const nGUI::PROCESS_WORK* pProcess) {
    switch (pProcess->pFlow->endConditionType) {
        case 0:
        {
            if (mFlowFrame >= static_cast<float>(pProcess->pFlow->totalFrame)) {
                return true;
            }
            break;
        }
        case 1:
        {
            if (static_cast<unsigned int>(static_cast<long>(mFlowFrame)) >= pProcess->pFlow->endConditionParam) {
                return true;
            }
            break;
        }
        case 2:
        {
            return false;
        }
        case 3:
        {
            u32 v0_0 = mVariableArray.mLength;
            if (v0_0 != 0) {
                u32 v0_1 = pProcess->pFlow->endConditionParam;
                MtObject* * v0_2 = mVariableArray.mpArray;
                for (unsigned int i0_3 = 0;;) {
                    cGUIVariable* pVariable = static_cast<cGUIVariable*>(v0_2[i0_3]);
                    if (pVariable->mId == v0_1) {
                        if (pVariable != nullptr) {
                            if (((mAttr & 8192u) == 0) && ((pVariable->mUpdate & 1u) != 0)) {
                                return true;
                            }
                            s32 t1 = pVariable->getS32();
                            return mProcessVariable != t1;
                        } else {
                            break;
                        }
                    } else {
                        if ((i0_3 + 1u) < v0_0) {
                            i0_3 = i0_3 + 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
            break;
        }
        case 4:
        {
            if (pProcess->pFlow->endConditionParam != 0xFFFFFFFFu) {
                if (mpInstanceRoot != nullptr) {
                    cGUIInstance* t0 = mpInstanceRoot->getInstanceFromId(pProcess->pFlow->endConditionParam);
                    if (t0 != nullptr) {
                        return t0->isAnimationEnd();
                    }
                }
            } else {
                return isAnimationEnd(static_cast<const cGUIInstance*>(mpInstanceRoot));
            }
            break;
        }
        default:
        {
            break;
        }
    }
    return false;
}

bool uGUI::isAnimationEnd(const cGUIInstance* pInstance) {
    if (pInstance == nullptr || !pInstance->isExecutePlay()) {
        return true;
    }
    if (!pInstance->isAnimationEnd()) {
        return false;
    }
    for (const cGUIInstance* pChild = pInstance->getChild(); pChild != nullptr; pChild = pChild->getNext()) {
        if (!isAnimationEnd(pChild)) {
            return false;
        }
    }
    return true;
}

bool uGUI::moveFlowInput(const nGUI::FLOW* pFlow) {
    return false;
}

bool uGUI::moveFlowSwitch(const nGUI::FLOW* pFlow) {
    nGUI::FLOW_SWITCH* pSwitch = reinterpret_cast<nGUI::FLOW_SWITCH*>(*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pFlow) + 24));
    unsigned long v3_8;
    if (pSwitch->conditionNum == 0) {
        v3_8 = 0;
    } else {
        unsigned int v0_0 = pSwitch->conditionNum;
        unsigned long v0_3 = reinterpret_cast<unsigned long>(&pSwitch->conditionAdrs->nextAdrs);
        unsigned int i0_8 = 0;
        u32 v1_0;
        for (;;) {
            if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_3) + 0)) == 0) {
                v1_0 = v0_0;
            } else {
                if (!checkSwitchCondition(reinterpret_cast<const nGUI::SWITCH_CONDITION* const>(v0_3 - 8ul))) {
                    v1_0 = pSwitch->conditionNum;
                } else {
                    v3_8 = static_cast<unsigned long>(i0_8 & 0xFFFFFF00u) | static_cast<unsigned long>(setPlayingFlow(reinterpret_cast<const nGUI::FLOW*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_3) + 0)), true));
                    return static_cast<bool>(static_cast<unsigned char>(v3_8));
                }
            }
            if ((i0_8 + 1u) < v1_0) {
                v0_0 = v1_0;
                v0_3 += 24ul;
                i0_8 += 1u;
            } else {
                break;
            }
        }
        v3_8 = 0;
    }
    return static_cast<bool>(static_cast<unsigned char>(v3_8));
}

bool uGUI::moveFlowFunction(const nGUI::FLOW* pFlow) {
        nGUI::FLOW_FUNCTION* pFunction = pFlow->functionAdrs;
        if (this->mStackCount >= 8) {
            return this->setPlayingFlow(pFunction->nextAdrs, true);
        }
        if (this->setPlayingFlow(pFunction->startAdrs, true)) {
            this->mpStack[this->mStackCount++] = const_cast<nGUI::FLOW*>(pFlow);
            return true;
        }
        return false;
}

u32 uGUI::getProcessEndCondition(u32 id) const {
    nGUI::FLOW* pFlow = (id == 0xFFFFFFFF) ? getPlayingFlow() : getFlow(id);
    if (pFlow == nullptr || pFlow->type != nGUI::FLOW_TYPE_PROCESS) {
        return 0xFFFFFFFF;
    }
    nGUI::PROCESS_WORK* pProcessWork = mpProcessWork + pFlow->processIndex;
    nGUI::FLOW_PROCESS* pProcess = pProcessWork->pFlow;
    return pProcess->endConditionType;
}

bool uGUI::checkSwitchCondition(const nGUI::SWITCH_CONDITION* const pCondition) {
    const nGUI::SWITCH_OPERATOR* pOperator = pCondition->operatorAdrs;
    for (u32 i = 0; i < pCondition->operatorNum; i++, pOperator++) {
        bool flag = true;
        switch (pCondition->type) {
        case 1: {
            cGUIVariable* pVariable = getVariable(pOperator->objectIndex);
            if (pVariable) {
                cGUIVarInt* pVariableInt = static_cast<cGUIVarInt*>(pVariable);
                switch (pOperator->operatorType) {
                case 0: flag = pVariableInt->get() == pOperator->value; break;
                case 1: flag = pVariableInt->get() != pOperator->value; break;
                case 2: flag = pVariableInt->get() <= pOperator->value; break;
                case 3: flag = pVariableInt->get() < pOperator->value; break;
                case 4: flag = pVariableInt->get() >= pOperator->value; break;
                case 5: flag = pVariableInt->get() > pOperator->value; break;
                }
            }
            break;
        }
        case 2:
            switch (pOperator->operatorType) {
            case 0: flag = sGUI::getInstance()->getLanguageId(mpResource->getLanguageSettingNo()) == pOperator->value; break;
            case 1: flag = sGUI::getInstance()->getLanguageId(mpResource->getLanguageSettingNo()) != pOperator->value; break;
            }
            break;
        case 3: {
            if (mpInstanceRoot) {
                cGUIInstance* pInstance = mpInstanceRoot->getInstanceFromId(pOperator->objectIndex);
                if (pInstance) {
                    cGUIInstText* pInstText = static_cast<cGUIInstText*>(pInstance);
                    switch (pOperator->operatorType) {
                    case 0: flag = pInstText->mCondition == pOperator->value; break;
                    case 1: flag = pInstText->mCondition != pOperator->value; break;
                    }
                }
            }
            break;
        }
        case 0:
            if (!pCondition->nextAdrs) {
                return false;
            }
            break;
        }
        if (!flag) {
            return false;
        }
    }
    return true;
}

MtObject* uGUIScheduler::MyDTI::newInstance() const {
    return new (16u) uGUIScheduler;
}

uGUIScheduler::~uGUIScheduler() {
    uGUI::clear();
}

MtUI* uGUIScheduler::createUI(MtProperty& prop) {
    return this->uCoord::createUI(prop);
}

void uGUIScheduler::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "FlowId", reinterpret_cast<MT_MFUNC>(&::uGUIScheduler::getFlowId), reinterpret_cast<MT_MFUNC>(&::uGUIScheduler::setFlowId), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

u32 uGUIScheduler::getFlowId() const {
    nGUI::FLOW* pFlow = getPlayingFlow();
    if (pFlow != nullptr) {
        return pFlow->id;
    } else {
        return 0xFFFFFFFF;
    }
}

void uGUIScheduler::setFlowId(u32 id) {
    if ((mAttr & ATTR_PLAY) == 0) {
        return;
    }
    nGUI::FLOW* pFlow = getFlow(id);
    if (pFlow != nullptr) {
        mAttr &= ~ATTR_WAIT;
        setPlayingFlow(pFlow, true);
        mAttr |= ATTR_WAIT;
    }
}

void uGUIScheduler::setResource(rGUI* pResource) {
    this->uGUI::setResource(pResource);
    if (mpResource == nullptr) {
        return;
    }
    setPlay(true);
    play(0.0f);
}

void uGUIScheduler::clear() {
    this->uGUI::clear();
}

MtObject* uGUISubtitles::Subtitles::MyDTI::newInstance() const {
    return new (16u) uGUISubtitles::Subtitles;
}

uGUISubtitles::Subtitles::~Subtitles() {
}

MtUI* uGUISubtitles::Subtitles::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void uGUISubtitles::Subtitles::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "Language", &mLanguageFlag, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_STRING, "IndexName", reinterpret_cast<MT_MFUNC>(&::uGUISubtitles::Subtitles::getIndexName), reinterpret_cast<MT_MFUNC>(&::uGUISubtitles::Subtitles::setIndexName), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Visible", reinterpret_cast<MT_MFUNC>(&::uGUISubtitles::Subtitles::getVisible), reinterpret_cast<MT_MFUNC>(&::uGUISubtitles::Subtitles::setVisible), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b61df0 __attribute__((used)) = &uGUISubtitles::Subtitles::getIndexName;

void uGUISubtitles::Subtitles::setIndexName(const MtString& name) {
    snprintf(&mIndexName[0], 64ul, "%s", name.ptr());
    if (mpUnit == nullptr) {
        return;
    }
    if (mpUnit->mpResource == nullptr) {
        return;
    }
    if (((mLanguageFlag >> ((sGUI::mpInstance)->mLanguageId[mpUnit->mpResource->mLanguageSettingNo] & 31)) & 1u) == 0) {
        return;
    }
    mpUnit->setMessageIndex(name.ptr());
}

static auto ddon_emit_0x01b61e00 __attribute__((used)) = &uGUISubtitles::Subtitles::getVisible;

void uGUISubtitles::Subtitles::setVisible(bool v) {
    mVisible = v;
    if (mpUnit != nullptr) {
        if (mpUnit->mpResource != nullptr) {
            if (((mLanguageFlag >> ((sGUI::mpInstance)->mLanguageId[mpUnit->mpResource->mLanguageSettingNo] & 31)) & 1u) != 0) {
                if (mpUnit->mpInstanceRoot != nullptr) {
                    cGUIInstance* v0_9 = mpUnit->mpInstanceRoot->getInstanceFromId(mpUnit->mMsgInstanceId);
                    if (v0_9 != nullptr) {
                        const MtDTI& t0 = v0_9->getDTI();
                        MT_CTSTR v0_1 = cGUIInstMessage::DTI.mName;
                        for (const MtDTI* v0_0 = &t0;;) {
                            if (v0_1 == v0_0->mName) {
                                v0_9->setVisible(v);
                                return;
                            } else {
                                if (v0_0->mpParent != nullptr) {
                                    v0_0 = v0_0->mpParent;
                                } else {
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void uGUISubtitles::setMessageIndex(MT_CTSTR name) {
    if (mpMsgResource != nullptr) {
        if (mpInstanceRoot != nullptr) {
            cGUIInstance* pInstance = mpInstanceRoot->getInstanceFromId(mMsgInstanceId);
            if (pInstance != nullptr) {
                const MtDTI& t0 = pInstance->getDTI();
                MT_CTSTR v0_1 = cGUIInstMessage::DTI.mName;
                for (const MtDTI* v0_0 = &t0;;) {
                    if (v0_1 == v0_0->mName) {
                        u32 t1 = mpMsgResource->getIndexFromName(name);
                        if (t1 != 0xFFFFFFFFu) {
                            MT_CTSTR t2 = mpMsgResource->getMessage(t1);
                            static_cast<cGUIInstMessage*>(pInstance)->setMessage(t2, static_cast<unsigned int>(strlen(t2)));
                        }
                        return;
                    } else {
                        if (v0_0->mpParent != nullptr) {
                            v0_0 = v0_0->mpParent;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
}

MtObject* uGUISubtitles::MyDTI::newInstance() const {
    return new (16u) uGUISubtitles;
}

uGUISubtitles::~uGUISubtitles() {
    mMsgResourcePath[0] = 0;
    if (mpMsgResource != nullptr) {
        mpMsgResource->release();
        mpMsgResource = nullptr;
    }
    uGUI::clear();
}

MtUI* uGUISubtitles::createUI(MtProperty& prop) {
    return this->uCoord::createUI(prop);
}

void uGUISubtitles::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_STRING, "MessageResourcePath", reinterpret_cast<MT_MFUNC>(&::uGUISubtitles::getMsgResourcePath), reinterpret_cast<MT_MFUNC>(&::uGUISubtitles::setMsgResourcePath), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "MessageInstanceId", reinterpret_cast<MT_MFUNC>(&::uGUISubtitles::getMsgInstanceId), reinterpret_cast<MT_MFUNC>(&::uGUISubtitles::setMsgInstanceId), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "Subtitles", static_cast<MtObject*>(&mSubtitlesArray[0]), 32u, 22u);
}

static auto ddon_emit_0x01b61e20 __attribute__((used)) = &uGUISubtitles::getMsgResourcePath;

void uGUISubtitles::setMsgResourcePath(const MtString& path) {
    MT_CHAR languagePath[64];
    if (mpResource == nullptr) {
        return;
    }
    sGUI::getInstance()->getLanguageFilePath(languagePath, path.ptr(), mpResource->getLanguageSettingNo());
    if (mpMsgResource != nullptr && strcmp(mpMsgResource->getPath(), languagePath) == 0) {
        return;
    }
    mMsgResourcePath[0] = 0;
    if (mpMsgResource != nullptr) {
        mpMsgResource->release();
        mpMsgResource = nullptr;
    }
    mpMsgResource = static_cast<rGUIMessage*>(sResource::getInstance()->create(rGUIMessage::DTI, languagePath, 0x80));
    if (mpMsgResource == nullptr) {
        mpMsgResource = static_cast<rGUIMessage*>(sResource::getInstance()->create(rGUIMessage::DTI, path.ptr(), 1));
    }
    if (mpMsgResource != nullptr) {
        snprintf(mMsgResourcePath, sizeof(mMsgResourcePath), "%s", mpMsgResource->getPath());
    }
}

static auto ddon_emit_0x01b61e30 __attribute__((used)) = &uGUISubtitles::getMsgInstanceId;

void uGUISubtitles::setMsgInstanceId(u32 id) {
    mMsgInstanceId = id;
}

void uGUISubtitles::clear() {
    mMsgResourcePath[0] = 0;
    if (mpMsgResource != nullptr) {
        mpMsgResource->release();
        mpMsgResource = nullptr;
    }
    this->uGUI::clear();
}

const MtDTI& uGUI::getDTI() const {
    return uGUI::DTI;
}

void* uGUI::memAlloc(u32 size) {
    return uGUI::getAllocator()->memAlloc(size, 16u);
}

void uGUI::memFree(void* p_addr) {
    uGUI::getAllocator()->memFree(p_addr);
}

bool uGUI::isForceSamplerLinear(cGUIObject* pObj) const {
    return false;
}

nGUI::FLOW* uGUI::getPlayingFlow() const {
    return mpPlayingFlow;
}

const MtDTI& uGUIScheduler::getDTI() const {
    return uGUIScheduler::DTI;
}

const MtDTI& uGUISubtitles::Subtitles::getDTI() const {
    return uGUISubtitles::Subtitles::DTI;
}

const MtDTI& uGUISubtitles::getDTI() const {
    return uGUISubtitles::DTI;
}

inline uGUI::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUI::MyDTI uGUI::DTI("uGUI", &::uCoord::DTI, 1088ul, 0u, 0u);

inline uGUIScheduler::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIScheduler::MyDTI uGUIScheduler::DTI("uGUIScheduler", &::uGUI::DTI, 1088ul, 0u, 0u);

inline uGUISubtitles::Subtitles::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUISubtitles::Subtitles::MyDTI uGUISubtitles::Subtitles::DTI("uGUISubtitles::Subtitles", &::MtObject::DTI, 96ul, 0u, 0u);

inline uGUISubtitles::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUISubtitles::MyDTI uGUISubtitles::DTI("uGUISubtitles", &::uGUI::DTI, 3280ul, 0u, 0u);

inline void uGUI::updateAlignmentPosition(const MtRect& viewPort) {
    // unproven
    MtVector2* pPos = mAlignmentPosition;
    f32 left = static_cast<f32>(viewPort.l);
    f32 width = static_cast<f32>(viewPort.w());
    f32 right = left + width;
    f32 top = static_cast<f32>(viewPort.t);
    f32 height = static_cast<f32>(viewPort.h());
    f32 bottom = top + height;
    f32 centerX = left + width * 0.5f;
    f32 centerY = top + height * 0.5f;
    for (u32 i = 0; i < nGUI::ALIGNMENT_NUM; i++, pPos++) {
        switch (i) {
            case nGUI::ALIGNMENT_LT:
                pPos->x = left;
                pPos->y = top;
                break;
            case nGUI::ALIGNMENT_CT:
                pPos->x = centerX;
                pPos->y = top;
                break;
            case nGUI::ALIGNMENT_RT:
                pPos->x = right;
                pPos->y = top;
                break;
            case nGUI::ALIGNMENT_LC:
                pPos->x = left;
                pPos->y = centerY;
                break;
            case nGUI::ALIGNMENT_CC:
                pPos->x = centerX;
                pPos->y = centerY;
                break;
            case nGUI::ALIGNMENT_RC:
                pPos->x = right;
                pPos->y = centerY;
                break;
            case nGUI::ALIGNMENT_LB:
                pPos->x = left;
                pPos->y = bottom;
                break;
            case nGUI::ALIGNMENT_CB:
                pPos->x = centerX;
                pPos->y = bottom;
                break;
            case nGUI::ALIGNMENT_RB:
                pPos->x = right;
                pPos->y = bottom;
                break;
            default:
                pPos->x = 0.0f;
                pPos->y = 0.0f;
                break;
        }
    }
}

inline void* uGUIScheduler::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uGUIScheduler::DTI.::MtDTI::getID());
}

inline uGUIScheduler::uGUIScheduler() {
    // unproven
}

inline void* uGUISubtitles::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::uGUISubtitles::DTI.::MtDTI::getID());
}

inline uGUISubtitles::uGUISubtitles() : mpMsgResource(nullptr), mMsgInstanceId(0xffffffff) {
    mMsgResourcePath[0] = '\0';
    for (u32 i = 0; i < 22; i++) {
        mSubtitlesArray[i].mpUnit = this;
    }
}

template MtTypedArray<cGUIVariable>::~MtTypedArray();

template MtTypedArray<cGUIObject>::~MtTypedArray();

template MtTypedArray<cGUIInstance>::~MtTypedArray();

#ifdef _CPPLIB_VER
template void std::vector<uGUI::DuplicateBuffer, MtStlAllocator<uGUI::DuplicateBuffer> >::push_back(const uGUI::DuplicateBuffer&);
#endif

#ifdef _CPPLIB_VER
template void std::vector<uGUI::DuplicateBuffer, MtStlAllocator<uGUI::DuplicateBuffer> >::_Reallocate(long unsigned int);
#endif

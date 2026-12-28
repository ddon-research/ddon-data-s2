// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include "cGUIObject.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtString.h"
#include "cDraw.h"
#include "cGUIFontFilter.h"
#include "cGUIInstance.h"
#include "cGUIMessageAnalyzer.h"
#include "nDrawResource.h"
#include "nDrawTexture.h"
#include "nGUI.h"
#include "nGUIDraw.h"
#include "rGUI.h"
#include "rGUIFont.h"
#include "rGUIMessage.h"
#include "sGUI.h"
#include "uGUI.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cGUIObject::MyDTI::newInstance() const {
    return nullptr;
}

cGUIObject::~cGUIObject() {
    if (mDeleteChild) {
        cGUIObject* pChild = mpChild;
        while (pChild != nullptr) {
            cGUIObject* pTemp = pChild->mpNext;
            delete pChild;
            pChild = pTemp;
        }
    }
}

MtUI* cGUIObject::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGUIObject::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mId", &mId, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Visible", reinterpret_cast<MT_MFUNC>(&::cGUIObject::isVisible), reinterpret_cast<MT_MFUNC>(&::cGUIObject::setVisible), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Priority", reinterpret_cast<MT_MFUNC>(&::cGUIObject::getPriority), reinterpret_cast<MT_MFUNC>(&::cGUIObject::setPriority), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Loop", reinterpret_cast<MT_MFUNC>(&::cGUIObject::isLoop), reinterpret_cast<MT_MFUNC>(&::cGUIObject::setLoop), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "LoopStartFrame", reinterpret_cast<MT_MFUNC>(&::cGUIObject::getLoopStartFrame), reinterpret_cast<MT_MFUNC>(&::cGUIObject::setLoopStartFrame), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "FixFrame", reinterpret_cast<MT_MFUNC>(&::cGUIObject::isFixFrame), reinterpret_cast<MT_MFUNC>(&::cGUIObject::setFixFrame), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

__attribute__((weak)) void cGUIObject::setVisible(bool v) {
    DDON_STUB("cGUIObject::setVisible")
    /* stub */
}

static auto ddon_emit_0x01b725c0 __attribute__((used)) = &cGUIObject::getPriority;

void cGUIObject::setPriority(u32 prio) {
    if (mPriority != prio) {
        mPriority = prio > 0xffff ? 0xffff : prio;
        if (mpParent != nullptr) {
            mpParent->mAttr |= 0x80000;
        }
    }
}

bool cGUIObject::isLoop() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 84)) & 4) >> 2);
}

static auto ddon_emit_0x01b725e0 __attribute__((used)) = &cGUIObject::setLoop;

static auto ddon_emit_0x01b72600 __attribute__((used)) = &cGUIObject::getLoopStartFrame;

static auto ddon_emit_0x01b72610 __attribute__((used)) = &cGUIObject::setLoopStartFrame;

static auto ddon_emit_0x01b72630 __attribute__((used)) = &cGUIObject::setFixFrame;

u32 cGUIObject::msgCheckHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay) {
    if (getDTI().getID() == cGUIObjScissorMask::DTI.getID()) {
        if (!checkHit(pt, ratio, pRay)) {
            return static_cast<u32>(-1);
        }
    }
    cGUIObject* pChild = mpChild;
    cGUIObject* pEnd = nullptr;
    while (pChild != pEnd) {
        if (pChild->mpNext == pEnd) {
            if (pChild->isVisible()) {
                u32 id = pChild->msgCheckHit(pt, ratio, pRay);
                if (id != static_cast<u32>(-1)) {
                    return id;
                }
            }
            pEnd = pChild;
            pChild = mpChild;
        } else {
            pChild = pChild->mpNext;
        }
    }
    if (checkHit(pt, ratio, pRay)) {
        return mId;
    }
    return static_cast<u32>(-1);
}

void cGUIObject::msgInvisible() {
}

void cGUIObject::setCurrentFrame(f32 frame, bool changeFixFrame) {
    if (!(mAttr & ATTR_FIX_FRAME) || changeFixFrame) {
        f32 f = frame;
        if (mAttr & ATTR_LOOP) {
            if (f > static_cast<f32>(mFrameCount + 1u)) {
                f = mLoopStartFrame + fmodf(f, static_cast<f32>(mFrameCount + 1u));
            }
        }
        if (mCurrentFrame != f) {
            f32 oldFrame = mCurrentFrame;
            mCurrentFrame = f;
            nGUI::PARAM_WORK* pParamWork = mpParamWork;
            for (u32 i = 0; i < mAnimateParamNum; i++, pParamWork++) {
                nGUI::PARAM* pParam = pParamWork->pParam;
                if (pParam->paramType == nGUI::PARAM_TYPE_EVENT || pParam->paramType == nGUI::PARAM_TYPE_ANIMEVENT) {
                    if (mCurrentFrame != oldFrame) {
                        nGUI::KEY* pKey = pParam->keyFrame;
                        for (u32 j = 0; j < pParam->keyNum; j++, pKey++) {
                            if (pKey->frame == static_cast<u32>(mCurrentFrame)) {
                                nGUI::playProperty(mCurrentFrame, -1.0f, pParamWork, true);
                            }
                        }
                    }
                } else {
                    nGUI::playProperty(mCurrentFrame, -1.0f, pParamWork, true);
                }
            }
            mAttr |= ATTR_MOVE_FRAME;
        }
    }
}

cGUIObject* cGUIObject::getObjectFromId(u32 id) const {
    if (mId == id) {
        return const_cast<cGUIObject*>(this);
    }
    for (cGUIObject* pChild = mpChild; pChild != nullptr; pChild = pChild->mpNext) {
        cGUIObject* pObject = pChild->getObjectFromId(id);
        if (pObject != nullptr) {
            return pObject;
        }
    }
    return nullptr;
}

MtRect cGUIObject::getBoundingBox2D() const {
    MtAABB box(getBoundingBox3D());
    return MtRect(static_cast<int>(box.minpos.x), static_cast<int>(box.minpos.y), static_cast<int>(box.maxpos.x), static_cast<int>(box.maxpos.y));
}

MtAABB cGUIObject::getBoundingBox3D() const {
    MtAABB box = calcBoundingBox();
    for (cGUIObject* pChild = mpChild; pChild != nullptr; pChild = pChild->mpNext) {
        if (pChild->isVisible()) {
            MtAABB b = pChild->getBoundingBox3D();
            if (b.minpos != MtVector3::Zero || b.maxpos != MtVector3::Zero) {
                box.inflate(b);
            }
        }
    }
    return box;
}

MtAABB cGUIObject::calcBoundingBox() const {
    return MtAABB(mMat.m[3], mMat.m[3]);
}

void cGUIObject::init() {
    mCurrentFrame = -1.0f;
    mAttr = mAttr | 0x20000u;
}

void cGUIObject::initProperty() {
    if (mpObjectInfo->initParamNum == 0) {
        if (mpParent != nullptr) {
            mpParent->mAttr = mpParent->mAttr | 0x80000u;
        }
        return;
    }
    u32 i = 0;
    nGUI::INIT_PARAM* p8 = mpObjectInfo->pInitParam;
    do {
        nGUI::initProperty(static_cast<MtObject*>(this), p8);
        i += 1u;
        p8 += static_cast<int>(1);
    } while (i < mpObjectInfo->initParamNum);
    if (mpParent != nullptr) {
        mpParent->mAttr = mpParent->mAttr | 0x80000u;
    }
}

void cGUIObject::calcMatrix(const MtMatrix& wmat) {
    mMat.m[0].x = wmat.m[0].x;
    mMat.m[0].y = wmat.m[0].y;
    mMat.m[0].z = wmat.m[0].z;
    mMat.m[0].w = wmat.m[0].w;
    mMat.m[1] = wmat.m[1];
    mMat.m[2] = wmat.m[2];
    mMat.m[3] = wmat.m[3];
}

void cGUIObject::setDrawable(bool v) {
    if (isDrawable() != v) {
        if (v) {
            mAttr |= ATTR_DRAWABLE;
        } else {
            mAttr &= ~ATTR_DRAWABLE;
        }
        cGUIObjRoot* pRoot = getRoot();
        if (pRoot != nullptr) {
            pRoot->requestCreateDrawList();
        }
    }
}

void cGUIObject::setNext(cGUIObject* pObject) {
    mpNext = pObject;
    if (pObject == nullptr) {
        return;
    }
    pObject->mpParent = mpParent;
}

void cGUIObject::setChild(cGUIObject* pObject) {
    mpChild = pObject;
    if (pObject == nullptr) {
        return;
    }
    pObject->mpParent = this;
}

void cGUIObject::setParentResolutionAdjust(u32 type) {
    mParentResolutionAdjust = type;
    for (cGUIObject* pChild = mpChild;;) {
        if (pChild == nullptr) {
            break;
        } else {
            pChild->setParentResolutionAdjust(type);
            pChild = pChild->mpNext;
        }
    }
}

void cGUIObject::setObjectInfo(nGUI::OBJECT* pObjectInfo, nGUI::PARAM_WORK* pParamWork) {
    mpObjectInfo = pObjectInfo;
    mpParamWork = pParamWork;
    nGUI::PARAM_WORK* pWork = pParamWork;
    for (u32 i = 0; i < mAnimateParamNum; i++) {
        pWork->pOwner = this;
        pWork++;
    }
}

MtObject* cGUIObjRoot::MyDTI::newInstance() const {
    return new (16u) cGUIObjRoot;
}

void* cGUIObjRoot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cGUIObjRoot::cGUIObjRoot() : mpDrawList(nullptr), mInstanceId(static_cast<u32>(-1)), mAnimationId(static_cast<u32>(-1)), mRootAttr(ATTR_CREATE_DRAW_LIST), mSequenceNum(0), mpPlayingSequence(nullptr), mpSequence(nullptr), mpAnimation(nullptr), mpObject(nullptr), mpParamWorkTop(nullptr) {
    mIsDeleteParamWorkTop = true;
}

cGUIObjRoot::~cGUIObjRoot() {
    if (mIsDeleteParamWorkTop) {
        if (mpParamWorkTop != nullptr) {
            cGUIObject::memFree(mpParamWorkTop);
            mpParamWorkTop = nullptr;
        }
    }
}

MtUI* cGUIObjRoot::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGUIObjRoot::createProperty(MtPropertyList& s) {
    cGUIObject::createProperty(s);
    for (u32 i = 0; i < s.length(); i++) {
        MtProperty* pProperty = s[i];
        if (pProperty != nullptr) {
            pProperty->mAttr |= MtProperty::ATTR_READONLY;
        }
    }
    s << MtProperty(static_cast<MtObject*>(this), "Event00", reinterpret_cast<MT_MFUNC32>(&cGUIObjRoot::triggerEvent), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Event01", reinterpret_cast<MT_MFUNC32>(&cGUIObjRoot::triggerEvent), 0u, 1u);
    s << MtProperty(static_cast<MtObject*>(this), "Event02", reinterpret_cast<MT_MFUNC32>(&cGUIObjRoot::triggerEvent), 0u, 2u);
    s << MtProperty(static_cast<MtObject*>(this), "Event03", reinterpret_cast<MT_MFUNC32>(&cGUIObjRoot::triggerEvent), 0u, 3u);
    s << MtProperty(static_cast<MtObject*>(this), "Event04", reinterpret_cast<MT_MFUNC32>(&cGUIObjRoot::triggerEvent), 0u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "Event05", reinterpret_cast<MT_MFUNC32>(&cGUIObjRoot::triggerEvent), 0u, 5u);
    s << MtProperty(static_cast<MtObject*>(this), "Event06", reinterpret_cast<MT_MFUNC32>(&cGUIObjRoot::triggerEvent), 0u, 6u);
    s << MtProperty(static_cast<MtObject*>(this), "Event07", reinterpret_cast<MT_MFUNC32>(&cGUIObjRoot::triggerEvent), 0u, 7u);
    s << MtProperty(static_cast<MtObject*>(this), "Event08", reinterpret_cast<MT_MFUNC32>(&cGUIObjRoot::triggerEvent), 0u, 8u);
    s << MtProperty(static_cast<MtObject*>(this), "Event09", reinterpret_cast<MT_MFUNC32>(&cGUIObjRoot::triggerEvent), 0u, 9u);
    s << MtProperty(static_cast<MtObject*>(this), "Event10", reinterpret_cast<MT_MFUNC32>(&cGUIObjRoot::triggerEvent), 0u, 10u);
    s << MtProperty(static_cast<MtObject*>(this), "Event11", reinterpret_cast<MT_MFUNC32>(&cGUIObjRoot::triggerEvent), 0u, 11u);
    s << MtProperty(static_cast<MtObject*>(this), "Event12", reinterpret_cast<MT_MFUNC32>(&cGUIObjRoot::triggerEvent), 0u, 12u);
    s << MtProperty(static_cast<MtObject*>(this), "Event13", reinterpret_cast<MT_MFUNC32>(&cGUIObjRoot::triggerEvent), 0u, 13u);
    s << MtProperty(static_cast<MtObject*>(this), "Event14", reinterpret_cast<MT_MFUNC32>(&cGUIObjRoot::triggerEvent), 0u, 14u);
    s << MtProperty(static_cast<MtObject*>(this), "Event15", reinterpret_cast<MT_MFUNC32>(&cGUIObjRoot::triggerEvent), 0u, 15u);
}

void cGUIObjRoot::triggerEvent(u32 eventNo) {
    if (mpUnit == nullptr) {
        return;
    }
    mpUnit->callbackAnimationEvent(mInstanceId, mAnimationId, eventNo);
}

void cGUIObjRoot::msgInit() {
    u32 i = 0;
    if (mpAnimation->objectNum != 0) {
        do {
            mpObject[i]->init();
            i += 1u;
        } while (i < mpAnimation->objectNum);
    }
}

__attribute__((weak)) void cGUIObjRoot::msgPlay(f32 delta, bool force) {
    DDON_STUB("cGUIObjRoot::msgPlay")
    /* stub */
}

void cGUIObjRoot::msgDraw(nGUI::Draw& drawObj) {
    if (mpDrawList == nullptr) {
        return;
    }
    if (isRequestCreateDrawList()) {
        createDrawList();
        setRequestCreateDrawList(false);
    }
    for (nGUI::DRAW_LIST* pList = mpDrawList; pList->type != nGUI::DRAW_LIST::TYPE_END; ++pList) {
        switch (pList->type) {
        case nGUI::DRAW_LIST::TYPE_DRAW_BEGIN:
            pList->pObject->beginDraw(drawObj);
            pList->pObject->draw(drawObj);
            break;
        case nGUI::DRAW_LIST::TYPE_DRAW_END:
            pList->pObject->endDraw(drawObj);
            pList->pObject->setUpdateMatrixOld(false);
            break;
        }
    }
}

void cGUIObjRoot::msgCalcMatrix(const MtMatrix& wmat, bool update) {
    cGUIObject* pCurrent = this;
    cGUIObject* pParent = mpParent;
    bool backParent = false;
    if (update) {
        setUpdateMatrix(true);
        setUpdateParentMatrix(true);
    }
    do {
        if (!backParent) {
            if (pCurrent->isUpdateMatrix()) {
                if (pParent != nullptr) {
                    pCurrent->calcMatrix(pParent->mMat);
                } else {
                    pCurrent->calcMatrix(wmat);
                }
                pCurrent->setExecuteMsg(true);
            }
            if (pCurrent->mpChild != nullptr) {
                if (pCurrent->isUpdateMatrix() || pCurrent->isUpdateParentMatrix()) {
                    for (cGUIObject* pChild = pCurrent->mpChild; pChild != nullptr; pChild = pChild->mpNext) {
                        pChild->setUpdateMatrix(true);
                        pChild->setUpdateParentMatrix(true);
                    }
                }
                pParent = pCurrent;
                pCurrent = pCurrent->mpChild;
                continue;
            }
        }
        if (pCurrent->mpNext != nullptr) {
            if (pCurrent->isExecuteMsg()) {
                pCurrent->setUpdateMatrixOld(pCurrent->isUpdateMatrix());
                pCurrent->setUpdateMatrix(false);
                pCurrent->setUpdateParentMatrix(false);
                pCurrent->setExecuteMsg(false);
            }
            pCurrent = pCurrent->mpNext;
            backParent = false;
        } else {
            if (pCurrent->isExecuteMsg()) {
                pCurrent->setUpdateMatrixOld(pCurrent->isUpdateMatrix());
                pCurrent->setUpdateMatrix(false);
                pCurrent->setUpdateParentMatrix(false);
                pCurrent->setExecuteMsg(false);
            }
            pCurrent = pCurrent->mpParent;
            if (pCurrent == nullptr) {
                break;
            }
            pParent = pCurrent->mpParent;
            backParent = true;
        }
    } while (pCurrent != this);
    setUpdateMatrix(false);
    setUpdateParentMatrix(false);
    setExecuteMsg(false);
    setUpdateRootMatrix(false);
}

void cGUIObjRoot::setSequenceId(u32 id) {
    if (mpPlayingSequence && mpPlayingSequence->id == id) {
        return;
    }
    nGUI::SEQUENCE* pSequence = nullptr;
    u32 sequenceIndex = 0;
    for (; sequenceIndex < mSequenceNum; sequenceIndex++) {
        if (mpSequence[sequenceIndex].id == id) {
            pSequence = &mpSequence[sequenceIndex];
            break;
        }
    }
    if (pSequence) {
        for (u32 i = 0; i < mpAnimation->objectNum; i++) {
            cGUIObject* pObject = mpObject[i];
            pObject->init();
            pObject->initProperty();
            nGUI::OBJ_SEQUENCE* pObjSequence = &pObject->mpObjectInfo->pObjSequence[sequenceIndex];
            pObject->mAttr = !pObjSequence->paramNum ? pObject->mAttr & ~cGUIObject::ATTR_ANIMATE : pObject->mAttr | cGUIObject::ATTR_ANIMATE;
            pObject->setLoop((pObjSequence->attr & nGUI::OBJ_SEQUENCE::ATTR_LOOP) != 0);
            pObject->setFixFrame((pObjSequence->attr & nGUI::OBJ_SEQUENCE::ATTR_FIX_FRAME) != 0);
            pObject->mFrameCount = pObjSequence->frameCount;
            pObject->mLoopStartFrame = pObjSequence->loopStart;
            nGUI::INIT_PARAM* pInitParam = pObjSequence->pInitParam;
            for (u32 j = 0; j < pObjSequence->initParamNum; j++, pInitParam++) {
                nGUI::initProperty(pObject, pInitParam);
            }
            pObject->mAnimateParamNum = pObjSequence->paramNum;
            nGUI::PARAM* pParam = pObjSequence->pParam;
            nGUI::PARAM_WORK* pParamWork = pObject->mpParamWork;
            for (u32 j = 0; j < pObjSequence->paramNum; j++, pParam++, pParamWork++) {
                pParamWork->pParam = pParam;
                pParamWork->currentKey = 0;
                pParamWork->pOwner = pObject;
                nGUI::playProperty(0.0f, 0.0f, pParamWork, false);
            }
        }
        msgPlay(0.0f, false);
    }
    mpPlayingSequence = pSequence;
}

cGUIObject* cGUIObjRoot::getObjectFromName(MT_CTSTR name) const {
    for (u32 i = 1; i < mpAnimation->objectNum; i++) {
        cGUIObject* pObject = mpObject[i];
        if (strcmp(pObject->getObjectInfo()->pName, name) == 0) {
            return pObject;
        }
    }
    return nullptr;
}

void cGUIObjRoot::setParentResolutionAdjust(u32 type) {
    if (mParentResolutionAdjust != type) {
        mParentResolutionAdjust = type;
        for (cGUIObject* pChild = mpChild; pChild != nullptr; pChild = pChild->mpNext) {
            pChild->setParentResolutionAdjust(type);
        }
        mAttr |= ATTR_UPDATE_MATRIX;
    }
}

void cGUIObjRoot::init() {
    mCurrentFrame = -1.0f;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86)) | 2;
    if (mpDrawList == nullptr) {
        return;
    }
    mpDrawList->type = 2;
    mRootAttr = mRootAttr | 1u;
}

void cGUIObjRoot::setObject(nGUI::ANIMATION* pAnimation, cGUIObject* * pObject) {
    u32 allocSize = 0;
    mpAnimation = pAnimation;
    mpObject = pObject;
    if (pAnimation->animateParamNum != 0) {
        allocSize = pAnimation->animateParamNum * sizeof(nGUI::PARAM_WORK);
    }
    if (pAnimation->drawableObjectNum != 0) {
        allocSize += pAnimation->drawableObjectNum * 32 + 16;
    }
    if (allocSize != 0) {
        void* pt;
        if (mpUnit != nullptr && (pt = mpUnit->allocBufferForDuplicateInstance(allocSize)) != nullptr) {
            mIsDeleteParamWorkTop = false;
        } else {
            pt = memAlloc(allocSize);
            mIsDeleteParamWorkTop = true;
        }
        mpParamWorkTop = static_cast<nGUI::PARAM_WORK*>(pt);
        if (mpAnimation->drawableObjectNum != 0) {
            mpDrawList = reinterpret_cast<nGUI::DRAW_LIST*>(mpParamWorkTop + mpAnimation->animateParamNum);
        }
    }
}

void cGUIObjRoot::setSequence(u32 sequenceNum, nGUI::SEQUENCE* pSequence) {
    mSequenceNum = sequenceNum;
    mpSequence = pSequence;
}

void cGUIObjRoot::setInstanceId(u32 id) {
    mInstanceId = id;
    for (u32 i = 0; i < mpAnimation->objectNum; ++i) {
        if (mpObject[i]->isKindOf(cGUIObjChildAnimationRoot::DTI)) {
            static_cast<cGUIObjChildAnimationRoot*>(mpObject[i])->setInstanceId(id);
        }
    }
}

MtObject* cGUIObjColorAdjust::MyDTI::newInstance() const {
    return new (16u) cGUIObjColorAdjust;
}

void* cGUIObjColorAdjust::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cGUIObjColorAdjust::cGUIObjColorAdjust() : mColorControl(0), mAmbientColor(0u), mColorScale(1.0f, 1.0f, 1.0f, 1.0f) {
    setDrawable(true);
}

cGUIObjColorAdjust::~cGUIObjColorAdjust() {
}

MtUI* cGUIObjColorAdjust::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGUIObjColorAdjust::createProperty(MtPropertyList& s) {
    this->cGUIObject::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "ColorControl", reinterpret_cast<MT_MFUNC>(&::cGUIObjColorAdjust::getColorControl), reinterpret_cast<MT_MFUNC>(&::cGUIObjColorAdjust::setColorControl), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR4, "ColorScale", reinterpret_cast<MT_MFUNC>(&::cGUIObjColorAdjust::getColorScale), reinterpret_cast<MT_MFUNC>(&::cGUIObjColorAdjust::setColorScale), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_COLOR, "AmbientColor", reinterpret_cast<MT_MFUNC>(&::cGUIObjColorAdjust::getAmbientColor), reinterpret_cast<MT_MFUNC>(&::cGUIObjColorAdjust::setAmbientColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "Saturation", reinterpret_cast<MT_MFUNC>(&::cGUIObjColorAdjust::getSaturation), reinterpret_cast<MT_MFUNC>(&::cGUIObjColorAdjust::setSaturation), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b72670 __attribute__((used)) = &cGUIObjColorAdjust::getColorControl;

void cGUIObjColorAdjust::setColorControl(u32 type) {
    if (mColorControl == type) {
        return;
    }
    mColorControl = type;
}

static auto ddon_emit_0x01b72680 __attribute__((used)) = &cGUIObjColorAdjust::getColorScale;

void cGUIObjColorAdjust::setColorScale(const MtVector4& color) {
    mColorScale = color;
}

MtColor cGUIObjColorAdjust::getAmbientColor() const {
    MtColor result;
    result.rgba = mAmbientColor.rgba;
    return result;
}

static auto ddon_emit_0x01b726b0 __attribute__((used)) = &cGUIObjColorAdjust::getSaturation;

static auto ddon_emit_0x01b726c0 __attribute__((used)) = &cGUIObjColorAdjust::setSaturation;

void cGUIObjColorAdjust::beginDraw(nGUI::Draw& drawObj) {
    switch (mColorControl) {
    case 0: {
        MtVector4 ambientColor(static_cast<f32>(static_cast<u32>(mAmbientColor.r)) * (1.0f / 255.0f), static_cast<f32>(static_cast<u32>(mAmbientColor.g)) * (1.0f / 255.0f), static_cast<f32>(static_cast<u32>(mAmbientColor.b)) * (1.0f / 255.0f), static_cast<f32>(static_cast<u32>(mAmbientColor.a)) * (1.0f / 255.0f));
        drawObj.pushColorConstantBuffer(mColorScale, ambientColor);
        break;
    }
    case 1:
        drawObj.setColorAttribute(true, mColorScale.w);
        break;
    default:
        break;
    }
}

void cGUIObjColorAdjust::endDraw(nGUI::Draw& drawObj) {
    if ((mColorControl & 15u) == 1) {
        drawObj.setColorAttribute(false, 0.0f);
    } else {
        if ((mColorControl & 15u) == 0) {
            drawObj.popColorConstantBuffer();
        }
    }
}

MtObject* cGUIObj2D::MyDTI::newInstance() const {
    return nullptr;
}

cGUIObj2D::cGUIObj2D() : mPosition(0.0f, 0.0f, 0.0f, 1.0f), mRotation(0.0f, 0.0f, 0.0f, 0.0f), mControlPoint(CTRLPNT_LT), mReferencePosition(1), mReferenceRotation(1), mReferenceScaleX(3), mReferenceScaleY(3), mReferenceScaleZ(3) {
}

MtUI* cGUIObj2D::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGUIObj2D::createProperty(MtPropertyList& s) {
    this->cGUIObject::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "ControlPoint", reinterpret_cast<MT_MFUNC>(&::cGUIObj2D::getControlPoint), reinterpret_cast<MT_MFUNC>(&::cGUIObj2D::setControlPoint), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "ReferencePosition", reinterpret_cast<MT_MFUNC>(&::cGUIObj2D::isReferencePosition), reinterpret_cast<MT_MFUNC>(&::cGUIObj2D::setReferencePosition), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "ReferenceRotation", reinterpret_cast<MT_MFUNC>(&::cGUIObj2D::isReferenceRotation), reinterpret_cast<MT_MFUNC>(&::cGUIObj2D::setReferenceRotation), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "ReferenceScaleX", reinterpret_cast<MT_MFUNC>(&::cGUIObj2D::getReferenceScaleX), reinterpret_cast<MT_MFUNC>(&::cGUIObj2D::setReferenceScaleX), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "ReferenceScaleY", reinterpret_cast<MT_MFUNC>(&::cGUIObj2D::getReferenceScaleY), reinterpret_cast<MT_MFUNC>(&::cGUIObj2D::setReferenceScaleY), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "ReferenceScaleZ", reinterpret_cast<MT_MFUNC>(&::cGUIObj2D::getReferenceScaleZ), reinterpret_cast<MT_MFUNC>(&::cGUIObj2D::setReferenceScaleZ), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "PosX", reinterpret_cast<MT_MFUNC>(&::cGUIObj2D::getPositionX), reinterpret_cast<MT_MFUNC>(&::cGUIObj2D::setPositionX), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "PosY", reinterpret_cast<MT_MFUNC>(&::cGUIObj2D::getPositionY), reinterpret_cast<MT_MFUNC>(&::cGUIObj2D::setPositionY), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "PosZ", reinterpret_cast<MT_MFUNC>(&::cGUIObj2D::getPositionZ), reinterpret_cast<MT_MFUNC>(&::cGUIObj2D::setPositionZ), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "RotationX", reinterpret_cast<MT_MFUNC>(&::cGUIObj2D::getRotationX), reinterpret_cast<MT_MFUNC>(&::cGUIObj2D::setRotationX), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "RotationY", reinterpret_cast<MT_MFUNC>(&::cGUIObj2D::getRotationY), reinterpret_cast<MT_MFUNC>(&::cGUIObj2D::setRotationY), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "RotationZ", reinterpret_cast<MT_MFUNC>(&::cGUIObj2D::getRotationZ), reinterpret_cast<MT_MFUNC>(&::cGUIObj2D::setRotationZ), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "Rotation", reinterpret_cast<MT_MFUNC>(&::cGUIObj2D::getRotationZ), reinterpret_cast<MT_MFUNC>(&::cGUIObj2D::setRotationZ), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b726e0 __attribute__((used)) = &cGUIObj2D::getControlPoint;

void cGUIObj2D::setControlPoint(u32 cp) {
    if (mControlPoint != cp) {
        mControlPoint = cp;
        setUpdateDraw();
    }
}

static auto ddon_emit_0x01b726f0 __attribute__((used)) = &cGUIObj2D::isReferencePosition;

void cGUIObj2D::setReferencePosition(bool v) {
    if (static_cast<u8>(mReferencePosition) ^ static_cast<u8>(v)) {
        mReferencePosition = v;
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(this) + 0x54) |= 0x20000u;
    }
}

static auto ddon_emit_0x01b72700 __attribute__((used)) = &cGUIObj2D::isReferenceRotation;

void cGUIObj2D::setReferenceRotation(bool v) {
    if (isReferenceRotation() != v) {
        mReferenceRotation = v;
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86) |= 2;
    }
}

static auto ddon_emit_0x01b72710 __attribute__((used)) = &cGUIObj2D::getReferenceScaleX;

void cGUIObj2D::setReferenceScaleX(u32 type) {
    if (mReferenceScaleX == type) {
        return;
    }
    mReferenceScaleX = type;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86)) | 2;
}

static auto ddon_emit_0x01b72720 __attribute__((used)) = &cGUIObj2D::getReferenceScaleY;

void cGUIObj2D::setReferenceScaleY(u32 type) {
    if (mReferenceScaleY == type) {
        return;
    }
    mReferenceScaleY = type;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86)) | 2;
}

static auto ddon_emit_0x01b72730 __attribute__((used)) = &cGUIObj2D::getReferenceScaleZ;

void cGUIObj2D::setReferenceScaleZ(u32 type) {
    if (mReferenceScaleZ == type) {
        return;
    }
    mReferenceScaleZ = type;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86)) | 2;
}

static auto ddon_emit_0x01b72740 __attribute__((used)) = &cGUIObj2D::getPositionX;

void cGUIObj2D::setPositionX(f32 v) {
    if (mPosition.x == v) {
        return;
    }
    mPosition.x = v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86)) | 2;
}

static auto ddon_emit_0x01b72750 __attribute__((used)) = &cGUIObj2D::getPositionY;

void cGUIObj2D::setPositionY(f32 v) {
    if (mPosition.y == v) {
        return;
    }
    mPosition.y = v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86)) | 2;
}

static auto ddon_emit_0x01b72760 __attribute__((used)) = &cGUIObj2D::getPositionZ;

void cGUIObj2D::setPositionZ(f32 v) {
    if (mPosition.z == v) {
        return;
    }
    mPosition.z = v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86)) | 2;
}

static auto ddon_emit_0x01b72770 __attribute__((used)) = &cGUIObj2D::getRotationX;

void cGUIObj2D::setRotationX(f32 v) {
    if (mRotation.x == (0.017453294f * v)) {
        return;
    }
    mRotation.x = 0.017453294f * v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86)) | 2;
}

static auto ddon_emit_0x01b72790 __attribute__((used)) = &cGUIObj2D::getRotationY;

void cGUIObj2D::setRotationY(f32 v) {
    if (mRotation.y == (0.017453294f * v)) {
        return;
    }
    mRotation.y = 0.017453294f * v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86)) | 2;
}

static auto ddon_emit_0x01b727b0 __attribute__((used)) = &cGUIObj2D::getRotationZ;

void cGUIObj2D::setRotationZ(f32 v) {
    if (mRotation.z == (0.017453294f * v)) {
        return;
    }
    mRotation.z = 0.017453294f * v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86)) | 2;
}

void cGUIObj2D::setPosition(const MtVector4& pos) {
    if ((mPosition.x != pos.x) || ((mPosition.y != pos.y) || ((mPosition.z != pos.z) || (mPosition.w != pos.w)))) {
        mPosition = pos;
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86)) | 2;
    }
}

void cGUIObj2D::getRectFromSize(MtRectF& rect, const MtFloat2& size) const {
    switch (mControlPoint & CTRLPNT_H_MASK) {
    case CTRLPNT_LEFT:
        rect.l = 0.0f;
        rect.r = size.x;
        break;
    case CTRLPNT_CENTERH:
        rect.l = size.x * -0.5f;
        rect.r = -rect.l;
        break;
    case CTRLPNT_RIGHT:
        rect.l = -size.x;
        rect.r = 0.0f;
        break;
    }
    f32 axis = is3D() ? -1.0f : 1.0f;
    switch (mControlPoint & CTRLPNT_V_MASK) {
    case CTRLPNT_TOP:
        rect.t = 0.0f;
        rect.b = size.y * axis;
        break;
    case CTRLPNT_CENTERV:
        rect.t = size.y * axis * -0.5f;
        rect.b = -rect.t;
        break;
    case CTRLPNT_BOTTOM:
        rect.t = -(size.y * axis);
        rect.b = 0.0f;
        break;
    }
}

void cGUIObj2D::calcMatrix(const MtMatrix& wmat) {
    MtMatrix pmat = MtMatrix::Identity;
    MtMatrix lmat;
    lmat.setRotTransXYZ(mRotation, mPosition);
    if (isReferencePosition()) {
        pmat.setTranslate(wmat.m[3]);
    }
    MtVector4 parentScale(wmat.m[0].length(), wmat.m[1].length(), wmat.m[2].length(), 1.0f);
    if (isReferenceRotation()) {
        if (__builtin_fabsf(parentScale.x) < 1.1920929e-07f) {
            pmat.m[0] = wmat.m[0];
        } else {
            pmat.m[0] = wmat.m[0] * (1.0f / parentScale.x);
        }
        if (__builtin_fabsf(parentScale.y) < 1.1920929e-07f) {
            pmat.m[1] = wmat.m[1];
        } else {
            pmat.m[1] = wmat.m[1] * (1.0f / parentScale.y);
        }
        if (__builtin_fabsf(parentScale.z) < 1.1920929e-07f) {
            pmat.m[2] = wmat.m[2];
        } else {
            pmat.m[2] = wmat.m[2] * (1.0f / parentScale.z);
        }
    }
    if (!is3D()) {
        const MtVector2& parentResolutionScale = getUnit()->getResolutionAdjustScale(static_cast<nGUI::RESOLUTION_ADJUST>(getParentResolutionAdjust()));
        parentScale.x /= parentResolutionScale.x;
        parentScale.y /= parentResolutionScale.y;
    }
    MtVector4 offsetScale;
    MtVector4 objectScale;
    nGUI::calcScale(offsetScale.x, objectScale.x, MtVector4::One.x, parentScale.x, static_cast<nGUI::SCALING_TYPE>(getReferenceScaleX()));
    nGUI::calcScale(offsetScale.y, objectScale.y, MtVector4::One.y, parentScale.y, static_cast<nGUI::SCALING_TYPE>(getReferenceScaleY()));
    nGUI::calcScale(offsetScale.z, objectScale.z, MtVector4::One.z, parentScale.z, static_cast<nGUI::SCALING_TYPE>(getReferenceScaleZ()));
    offsetScale.w = 1.0f;
    lmat.m[0] *= objectScale.x;
    lmat.m[1] *= objectScale.y;
    lmat.m[2] *= objectScale.z;
    if (!is3D()) {
        const MtVector2& resolutionScale = getUnit()->getResolutionAdjustScale(static_cast<nGUI::RESOLUTION_ADJUST>(getValidResolutionAdjust()));
        offsetScale.x *= resolutionScale.x;
        offsetScale.y *= resolutionScale.y;
    }
    lmat.m[3] *= offsetScale;
    mMat = lmat * pmat;
    if (!is3D()) {
        const MtVector2& resolutionScale = getUnit()->getResolutionAdjustScale(static_cast<nGUI::RESOLUTION_ADJUST>(getValidResolutionAdjust()));
        mMat.m[0] *= resolutionScale.x;
        mMat.m[1] *= resolutionScale.y;
    }
}

void cGUIObj2D::calcBoundingPosition(MtVector3* pPosition, const MtFloat2& size, f32 ratio) const {
    MtRectF rect;
    getRectFromSize(rect, size);
    if (ratio != 1.0f) {
        f32 x = (rect.w() * ratio - rect.w()) * 0.5f;
        f32 y = (rect.h() * ratio - rect.h()) * 0.5f;
        rect.inflate(x, y);
    }
    pPosition[0].x = rect.l;
    pPosition[0].y = rect.t;
    pPosition[0].z = 0.0f;
    pPosition[0] = pPosition[0].transform(mMat);
    pPosition[1].x = rect.l;
    pPosition[1].y = rect.b;
    pPosition[1].z = 0.0f;
    pPosition[1] = pPosition[1].transform(mMat);
    pPosition[2].x = rect.r;
    pPosition[2].y = rect.b;
    pPosition[2].z = 0.0f;
    pPosition[2] = pPosition[2].transform(mMat);
    pPosition[3].x = rect.r;
    pPosition[3].y = rect.t;
    pPosition[3].z = 0.0f;
    pPosition[3] = pPosition[3].transform(mMat);
}

MtObject* cGUIObjScissorMask::MyDTI::newInstance() const {
    return new (16u) cGUIObjScissorMask;
}

void* cGUIObjScissorMask::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cGUIObjScissorMask::cGUIObjScissorMask() : mEnableScissor(1), mSize(128, 128), mScissorRect(0, 0, 0, 0), mParentScissorRect(0, 0, 0, 0) {
    mUpdateSize = true;
    setDrawable(true);
}

MtUI* cGUIObjScissorMask::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGUIObjScissorMask::createProperty(MtPropertyList& s) {
    this->cGUIObj2D::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Enable", reinterpret_cast<MT_MFUNC>(&::cGUIObjScissorMask::isEnableScissor), reinterpret_cast<MT_MFUNC>(&::cGUIObjScissorMask::setEnableScissor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_SIZE, "Size", reinterpret_cast<MT_MFUNC>(&::cGUIObjScissorMask::getSize), reinterpret_cast<MT_MFUNC>(&::cGUIObjScissorMask::setSize), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

bool cGUIObjScissorMask::isEnableScissor() const {
    return static_cast<bool>((*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 196)) & 1u);
}

void cGUIObjScissorMask::setEnableScissor(bool v) {
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 196) = static_cast<unsigned int>(static_cast<unsigned long>((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 196)) & 0xFFFFFFFEu) | static_cast<unsigned long>(v));
}

static auto ddon_emit_0x01b72810 __attribute__((used)) = &cGUIObjScissorMask::getSize;

void cGUIObjScissorMask::setSize(const MtSize& size) {
    if (size.wh == mSize.wh) {
        return;
    }
    mSize.w = static_cast<s32>(static_cast<unsigned int>(size.wh));
    mSize.h = size.h;
    mUpdateSize = 1;
}

void cGUIObjScissorMask::calcMatrix(const MtMatrix& wmat) {
    this->cGUIObj2D::calcMatrix(wmat);
    mUpdateSize = 1;
}

void cGUIObjScissorMask::beginDraw(nGUI::Draw& drawObj) {
    if (isUpdateSize()) {
        calcScissorMask(mScissorRect);
        setUpdateSize(false);
    }
    mEnabledScissor = drawObj.isEnableScissor();
    drawObj.setEnableScissor(true);
    drawObj.getScissorRect(mParentScissorRect);
    MtRect rect = mScissorRect;
    if (!mParentScissorRect.isEmpty()) {
        rect &= mParentScissorRect;
    }
    drawObj.setScissorRect(rect);
}

void cGUIObjScissorMask::endDraw(nGUI::Draw& drawObj) {
    if (mEnableScissor) {
        drawObj.setEnableScissor(mEnabledScissor);
        drawObj.setScissorRect(mParentScissorRect);
    }
}

bool cGUIObjScissorMask::checkHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay) const {
    if (mAttr & ATTR_3D) {
        return false;
    }
    MtRect rect;
    calcScissorMask(rect);
    if (ratio != 1.0f) {
        const f32 x = (static_cast<f32>(rect.w()) * ratio - static_cast<f32>(rect.w())) * 0.5f;
        const f32 y = (static_cast<f32>(rect.h()) * ratio - static_cast<f32>(rect.h())) * 0.5f;
        rect.inflate(static_cast<s32>(x), static_cast<s32>(y));
    }
    const MtPoint pos(static_cast<s32>(pt.x), static_cast<s32>(pt.y));
    return rect.intersect(pos);
}

MtObject* cGUIObjNull::MyDTI::newInstance() const {
    return new (16u) cGUIObjNull;
}

void* cGUIObjNull::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cGUIObjNull::cGUIObjNull() : mScale(1.0f, 1.0f, 1.0f, 0.0f) {
}

MtUI* cGUIObjNull::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGUIObjNull::createProperty(MtPropertyList& s) {
    this->cGUIObj2D::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "SclX", reinterpret_cast<MT_MFUNC>(&::cGUIObjNull::getScaleX), reinterpret_cast<MT_MFUNC>(&::cGUIObjNull::setScaleX), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "SclY", reinterpret_cast<MT_MFUNC>(&::cGUIObjNull::getScaleY), reinterpret_cast<MT_MFUNC>(&::cGUIObjNull::setScaleY), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "SclZ", reinterpret_cast<MT_MFUNC>(&::cGUIObjNull::getScaleZ), reinterpret_cast<MT_MFUNC>(&::cGUIObjNull::setScaleZ), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b72830 __attribute__((used)) = &cGUIObjNull::getScaleX;

void cGUIObjNull::setScaleX(f32 v) {
    if (mScale.x == v) {
        return;
    }
    mScale.x = v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86)) | 2;
}

static auto ddon_emit_0x01b72840 __attribute__((used)) = &cGUIObjNull::getScaleY;

void cGUIObjNull::setScaleY(f32 v) {
    if (mScale.y == v) {
        return;
    }
    mScale.y = v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86)) | 2;
}

static auto ddon_emit_0x01b72850 __attribute__((used)) = &cGUIObjNull::getScaleZ;

void cGUIObjNull::setScaleZ(f32 v) {
    if (mScale.z == v) {
        return;
    }
    mScale.z = v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86)) | 2;
}

void cGUIObjNull::calcMatrix(const MtMatrix& wmat) {
    MtMatrix pmat = MtMatrix::Identity;
    MtMatrix lmat;
    lmat.setRotTransXYZ(mRotation, mPosition);
    if (isReferencePosition()) {
        pmat.setTranslate(wmat.m[3]);
    }
    MtVector4 parentScale(wmat.m[0].length(), wmat.m[1].length(), wmat.m[2].length(), 1.0f);
    if (isReferenceRotation()) {
        if (__builtin_fabsf(parentScale.x) < 1.1920929e-07f) {
            pmat.m[0] = wmat.m[0];
        } else {
            pmat.m[0] = wmat.m[0] * (1.0f / parentScale.x);
        }
        if (__builtin_fabsf(parentScale.y) < 1.1920929e-07f) {
            pmat.m[1] = wmat.m[1];
        } else {
            pmat.m[1] = wmat.m[1] * (1.0f / parentScale.y);
        }
        if (__builtin_fabsf(parentScale.z) < 1.1920929e-07f) {
            pmat.m[2] = wmat.m[2];
        } else {
            pmat.m[2] = wmat.m[2] * (1.0f / parentScale.z);
        }
    }
    if (!is3D()) {
        const MtVector2& parentResolutionScale = getUnit()->getResolutionAdjustScale(static_cast<nGUI::RESOLUTION_ADJUST>(getParentResolutionAdjust()));
        parentScale.x /= parentResolutionScale.x;
        parentScale.y /= parentResolutionScale.y;
    }
    MtVector4 offsetScale;
    MtVector4 objectScale;
    nGUI::calcScale(offsetScale.x, objectScale.x, mScale.x, parentScale.x, static_cast<nGUI::SCALING_TYPE>(getReferenceScaleX()));
    nGUI::calcScale(offsetScale.y, objectScale.y, mScale.y, parentScale.y, static_cast<nGUI::SCALING_TYPE>(getReferenceScaleY()));
    nGUI::calcScale(offsetScale.z, objectScale.z, mScale.z, parentScale.z, static_cast<nGUI::SCALING_TYPE>(getReferenceScaleZ()));
    offsetScale.w = 1.0f;
    lmat.m[0] *= objectScale.x;
    lmat.m[1] *= objectScale.y;
    lmat.m[2] *= objectScale.z;
    if (!is3D()) {
        const MtVector2& resolutionScale = getUnit()->getResolutionAdjustScale(static_cast<nGUI::RESOLUTION_ADJUST>(getValidResolutionAdjust()));
        offsetScale.x *= resolutionScale.x;
        offsetScale.y *= resolutionScale.y;
    }
    lmat.m[3] *= offsetScale;
    mMat = lmat * pmat;
    if (!is3D()) {
        const MtVector2& resolutionScale = getUnit()->getResolutionAdjustScale(static_cast<nGUI::RESOLUTION_ADJUST>(getValidResolutionAdjust()));
        mMat.m[0] *= resolutionScale.x;
        mMat.m[1] *= resolutionScale.y;
    }
}

MtObject* cGUIObjChildAnimationRoot::MyDTI::newInstance() const {
    return new (16u) cGUIObjChildAnimationRoot;
}

void* cGUIObjChildAnimationRoot::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cGUIObjChildAnimationRoot::cGUIObjChildAnimationRoot() : mChildAnimPlay(1), mSequenceId(1), mpObject(nullptr), mpChildRoot(nullptr), mChildAnimCurrentFrame(0.0f) {
    setPlayable(true);
    setDrawable(true);
    mDelete_pObjectBuffer = true;
}

cGUIObjChildAnimationRoot::~cGUIObjChildAnimationRoot() {
    if (mpChildRoot != nullptr) {
        if (mDeleteChild) {
            delete mpChildRoot;
            mpChildRoot = nullptr;
        }
    }
    if (mDelete_pObjectBuffer) {
        if (mpObject != nullptr) {
            memFree(mpObject);
            mpObject = nullptr;
        }
    }
}

MtUI* cGUIObjChildAnimationRoot::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGUIObjChildAnimationRoot::createProperty(MtPropertyList& s) {
    this->cGUIObjNull::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "ChildAnimPlay", reinterpret_cast<MT_MFUNC>(&::cGUIObjChildAnimationRoot::isChildAnimationPlay), reinterpret_cast<MT_MFUNC>(&::cGUIObjChildAnimationRoot::setChildAnimationPlay), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "ChildAnimFrame", reinterpret_cast<MT_MFUNC32>(&::cGUIObjChildAnimationRoot::setChildAnimationCurrentFrameForProperty), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "ChildSequenceId", reinterpret_cast<MT_MFUNC>(&::cGUIObjChildAnimationRoot::getChildSequenceId), reinterpret_cast<MT_MFUNC>(&::cGUIObjChildAnimationRoot::setChildSequenceId), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b72870 __attribute__((used)) = &cGUIObjChildAnimationRoot::isChildAnimationPlay;

static auto ddon_emit_0x01b72880 __attribute__((used)) = &cGUIObjChildAnimationRoot::setChildAnimationPlay;

void cGUIObjChildAnimationRoot::setChildAnimationCurrentFrameForProperty(s32 frame) {
    if (mpChildRoot == nullptr) {
        return;
    }
    mChildAnimCurrentFrame = static_cast<float>(frame);
    setChildAnimationCurrentFrame2(static_cast<cGUIObject*>(mpChildRoot), static_cast<float>(frame));
}

u32 cGUIObjChildAnimationRoot::getChildSequenceId() const {
    if (mpChildRoot != nullptr) {
        if (mpChildRoot->mpPlayingSequence != nullptr) {
            return mpChildRoot->mpPlayingSequence->id;
        } else {
            return 0xFFFFFFFF;
        }
    } else {
        return mSequenceId;
    }
}

void cGUIObjChildAnimationRoot::setChildSequenceId(u32 id) {
    mSequenceId = id;
    if (mpChildRoot == nullptr) {
        return;
    }
    if (mpChildRoot->mpPlayingSequence != nullptr) {
        if (mpChildRoot->mpPlayingSequence->id != id) {
            mChildAnimCurrentFrame = 0.0f;
            mpChildRoot->setSequenceId(id);
        }
    } else {
        if (id != 0xFFFFFFFFu) {
            mChildAnimCurrentFrame = 0.0f;
            mpChildRoot->setSequenceId(id);
        }
    }
}

void cGUIObjChildAnimationRoot::setChildAnimationCurrentFrame(f32 frame) {
    if (mpChildRoot == nullptr) {
        return;
    }
    mChildAnimCurrentFrame = frame;
    setChildAnimationCurrentFrame2(static_cast<cGUIObject*>(mpChildRoot), frame);
}

void cGUIObjChildAnimationRoot::setChildAnimationCurrentFrame2(cGUIObject* pObject, f32 frame) {
    pObject->setCurrentFrame(frame, true);
    for (cGUIObject* pChild = pObject->mpChild;;) {
        if (pChild == nullptr) {
            break;
        } else {
            setChildAnimationCurrentFrame2(pChild, frame);
            pChild = pChild->mpNext;
        }
    }
}

void cGUIObjChildAnimationRoot::setParentResolutionAdjust(u32 type) {
    if (mParentResolutionAdjust != type) {
        mParentResolutionAdjust = type;
        for (cGUIObject* pChild = mpChild; pChild != nullptr; pChild = pChild->mpNext) {
            pChild->setParentResolutionAdjust(type);
        }
        if (mpChildRoot != nullptr) {
            mpChildRoot->setParentResolutionAdjust(type);
        }
    }
}

bool cGUIObjChildAnimationRoot::isChildAnimationEnd() const {
    if (mpChildRoot != nullptr) {
        if (mpChildRoot->mpPlayingSequence != nullptr) {
            return mChildAnimCurrentFrame >= static_cast<float>(mpChildRoot->mpPlayingSequence->frameCount);
        } else {
            return mChildAnimCurrentFrame >= 0.0f;
        }
    } else {
        return true;
    }
}

void cGUIObjChildAnimationRoot::play(f32 delta) {
    cGUIObjRoot* j0;
    cGUIObjRoot* t0 = mpChildRoot;
    if (t0 == nullptr) {
        return;
    }
    if ((mChildAnimPlay & 1u) != 0) {
        mChildAnimCurrentFrame = mChildAnimCurrentFrame + delta;
        t0->msgPlay(delta, false);
        j0 = mpChildRoot;
    } else {
        j0 = t0;
    }
    mAttr = (((j0->mRootAttr & 2u) | (mAttr & 0x20000u)) == 0) ? (mAttr & 0xFFFDFFFFu) : (mAttr | 0x20000u);
}

void cGUIObjChildAnimationRoot::setExtendData(void* pData) {
    if (getResource() == nullptr) {
        return;
    }
    u32 animationId = *static_cast<const u32*>(pData);
    if (isDeleteChild()) {
        if (mpChildRoot != nullptr) {
            delete mpChildRoot;
            mpChildRoot = nullptr;
        }
    }
    if (isDeleteObjectBuffer()) {
        if (mpObject != nullptr) {
            memFree(mpObject);
            mpObject = nullptr;
        }
    }
    bool IsAllocByPlacementNew = false;
    mpChildRoot = cGUIInstAnimation::createAnimation(getUnit(), getResource(), animationId, mpObject, IsAllocByPlacementNew);
    setDeleteObjectBuffer(!IsAllocByPlacementNew);
}

MtObject* cGUIObjPolygon::MyDTI::newInstance() const {
    return new (16u) cGUIObjPolygon;
}

void* cGUIObjPolygon::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cGUIObjPolygon::cGUIObjPolygon() : mSize(32.0f, 32.0f), mMaskType(0), mBlendState(1), mPolygonAttr(0) {
    for (u32 i = 0; i < VERTEX_NUM; ++i) {
        mColor[i] = MtColor::White;
    }
    setDrawable(true);
}

cGUIObjPolygon::~cGUIObjPolygon() {
    sGUI::getInstance()->freeVertexBuffer(mVertexObject);
}

MtUI* cGUIObjPolygon::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGUIObjPolygon::createProperty(MtPropertyList& s) {
    this->cGUIObj2D::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "BlendState", reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::getBlendState), reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::setBlendState), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_FLOAT2, "Size", reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::getSize), reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::setSize), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Reverse", reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::isReverseClockwise), reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::setReverseClockwise), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Mask", reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::getMaskType), reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::setMaskType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_COLOR, "VertexColorLT", reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::getVertexColorLT), reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::setVertexColorLT), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_COLOR, "VertexColorRT", reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::getVertexColorRT), reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::setVertexColorRT), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_COLOR, "VertexColorLB", reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::getVertexColorLB), reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::setVertexColorLB), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_COLOR, "VertexColorRB", reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::getVertexColorRB), reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::setVertexColorRB), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_COLOR, "VertexColorUp", reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::getVertexColorUp), reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::setVertexColorUp), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_COLOR, "VertexColorDown", reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::getVertexColorDown), reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::setVertexColorDown), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_COLOR, "VertexColorLeft", reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::getVertexColorLeft), reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::setVertexColorLeft), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_COLOR, "VertexColorRight", reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::getVertexColorRight), reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::setVertexColorRight), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_COLOR, "VertexColor", reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::getVertexColor), reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::setVertexColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U8, "VertexAlpha", reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::getVertexAlpha), reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::setVertexAlpha), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_COLOR, "VertexRGB", reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::getVertexRGB), reinterpret_cast<MT_MFUNC>(&::cGUIObjPolygon::setVertexRGB), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b728d0 __attribute__((used)) = &cGUIObjPolygon::getBlendState;

static auto ddon_emit_0x01b728e0 __attribute__((used)) = &cGUIObjPolygon::setBlendState;

static auto ddon_emit_0x01b72900 __attribute__((used)) = &cGUIObjPolygon::getSize;

bool cGUIObjPolygon::isReverseClockwise() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 249)) & 16) >> 4);
}

void cGUIObjPolygon::setReverseClockwise(bool v) {
    if (((mPolygonAttr & ATTR_RCW) != 0) != v) {
        if (v) {
            mPolygonAttr |= ATTR_RCW;
        } else {
            mPolygonAttr &= ~ATTR_RCW;
        }
        setUpdateDraw();
    }
}

static auto ddon_emit_0x01b72960 __attribute__((used)) = &cGUIObjPolygon::getMaskType;

static auto ddon_emit_0x01b72970 __attribute__((used)) = &cGUIObjPolygon::setMaskType;

MtColor cGUIObjPolygon::getVertexColorLT() const {
    MtColor result;
    result.rgba = mColor[0].rgba;
    return result;
}

void cGUIObjPolygon::setVertexColorLT(const MtColor& color) {
    if (color.rgba != mColor[0].rgba) {
        mColor[0].rgba = color.rgba;
        updateColorState();
        setUpdateDraw();
    }
}

MtColor cGUIObjPolygon::getVertexColorRT() const {
    MtColor result;
    result.rgba = mColor[1].rgba;
    return result;
}

void cGUIObjPolygon::setVertexColorRT(const MtColor& color) {
    if (color.rgba != mColor[1].rgba) {
        mColor[1].rgba = color.rgba;
        updateColorState();
        setUpdateDraw();
    }
}

MtColor cGUIObjPolygon::getVertexColorLB() const {
    MtColor result;
    result.rgba = mColor[2].rgba;
    return result;
}

void cGUIObjPolygon::setVertexColorLB(const MtColor& color) {
    if (color.rgba != mColor[2].rgba) {
        mColor[2].rgba = color.rgba;
        updateColorState();
        setUpdateDraw();
    }
}

MtColor cGUIObjPolygon::getVertexColorRB() const {
    MtColor result;
    result.rgba = mColor[3].rgba;
    return result;
}

void cGUIObjPolygon::setVertexColorRB(const MtColor& color) {
    if (color.rgba != mColor[3].rgba) {
        mColor[3].rgba = color.rgba;
        updateColorState();
        setUpdateDraw();
    }
}

MtColor cGUIObjPolygon::getVertexColorUp() const {
    MtColor result;
    result.rgba = mColor[0].rgba;
    return result;
}

void cGUIObjPolygon::setVertexColorUp(const MtColor& color) {
    const u32 t0 = color.rgba;
    if (t0 != mColor[0].rgba) {
        mColor[1].rgba = t0;
        mColor[0].rgba = t0;
        updateColorState();
        setUpdateDraw();
    }
}

MtColor cGUIObjPolygon::getVertexColorDown() const {
    MtColor result;
    result.rgba = mColor[2].rgba;
    return result;
}

void cGUIObjPolygon::setVertexColorDown(const MtColor& color) {
    const u32 t0 = color.rgba;
    if (t0 != mColor[2].rgba) {
        mColor[3].rgba = t0;
        mColor[2].rgba = t0;
        updateColorState();
        setUpdateDraw();
    }
}

MtColor cGUIObjPolygon::getVertexColorLeft() const {
    MtColor result;
    result.rgba = mColor[0].rgba;
    return result;
}

void cGUIObjPolygon::setVertexColorLeft(const MtColor& color) {
    const u32 t0 = color.rgba;
    if (t0 != mColor[0].rgba) {
        mColor[2].rgba = t0;
        mColor[0].rgba = t0;
        updateColorState();
        setUpdateDraw();
    }
}

MtColor cGUIObjPolygon::getVertexColorRight() const {
    MtColor result;
    result.rgba = mColor[1].rgba;
    return result;
}

void cGUIObjPolygon::setVertexColorRight(const MtColor& color) {
    const u32 t0 = color.rgba;
    if (t0 != mColor[1].rgba) {
        mColor[3].rgba = t0;
        mColor[1].rgba = t0;
        updateColorState();
        setUpdateDraw();
    }
}

MtColor cGUIObjPolygon::getVertexColor() const {
    MtColor result;
    result.rgba = mColor[0].rgba;
    return result;
}

u8 cGUIObjPolygon::getVertexAlpha() const {
    return static_cast<u8>(mColor[0].a);
}

MtColor cGUIObjPolygon::getVertexRGB() const {
    MtColor result;
    result.rgba = mColor[0].rgba;
    return result;
}

void cGUIObjPolygon::updateColorState() {
    if (mColor[VERTEX_LT].a == 0 && mColor[VERTEX_RT].a == 0 && mColor[VERTEX_LB].a == 0 && mColor[VERTEX_RB].a == 0) {
        setDrawable(false);
    } else {
        setDrawable(true);
    }
}

void cGUIObjPolygon::setVertexColor(const MtColor& color) {
    if (color.rgba != mColor[0].rgba) {
        mColor[0] = mColor[1] = mColor[2] = mColor[3] = color;
        updateColorState();
        setUpdateDraw();
    }
}

void cGUIObjPolygon::setColor(const MtColor& color, u32 index) {
    if (index <= 3u) {
        if (color.rgba != mColor[index].rgba) {
            mColor[index].rgba = color.rgba;
            updateColorState();
            setUpdateDraw();
        }
    }
}

MtColor cGUIObjPolygon::getColor(u32 index) const {
    return index < 4 ? mColor[index] : MtColor::Black;
}

void cGUIObjPolygon::setVertexAlpha(u8 alpha) {
    if (mColor[VERTEX_LT].a == alpha) {
        return;
    }
    mColor[VERTEX_LT].a = mColor[VERTEX_RT].a = mColor[VERTEX_LB].a = mColor[VERTEX_RB].a = alpha;
    updateColorState();
    setUpdateDraw();
}

void cGUIObjPolygon::setAlpha(u8 alpha, u32 index) {
    if (index <= 3u) {
        if ((mColor[index].rgba >> 24) != alpha) {
            mColor[index].rgba = static_cast<int>(static_cast<unsigned int>(alpha) * 0x1000000) | (mColor[index].rgba & 0xFFFFFFu);
            updateColorState();
            setUpdateDraw();
        }
    }
}

void cGUIObjPolygon::setVertexRGB(const MtColor& rgb) {
    if (mColor[VERTEX_LT].r == rgb.r && mColor[VERTEX_LT].g == rgb.g && mColor[VERTEX_LT].b == rgb.b) {
        return;
    }
    mColor[VERTEX_LT].r = mColor[VERTEX_RT].r = mColor[VERTEX_LB].r = mColor[VERTEX_RB].r = rgb.r;
    mColor[VERTEX_LT].g = mColor[VERTEX_RT].g = mColor[VERTEX_LB].g = mColor[VERTEX_RB].g = rgb.g;
    mColor[VERTEX_LT].b = mColor[VERTEX_RT].b = mColor[VERTEX_LB].b = mColor[VERTEX_RB].b = rgb.b;
    updateColorState();
    setUpdateDraw();
}

void cGUIObjPolygon::setSize(const MtFloat2& size) {
    if ((mSize.x != size.x) || (mSize.y != size.y)) {
        mSize = size;
        setUpdateDraw();
    }
}

MtAABB cGUIObjPolygon::calcBoundingBox() const {
    MtVector3 pos[VERTEX_NUM];
    calcBoundingPosition(pos, mSize, 1.0f);
    return MtAABB(pos, VERTEX_NUM);
}

void cGUIObjPolygon::beginDraw(nGUI::Draw& drawObj) {
    if (mMaskType <= 6u) {
        if (((54ul >> static_cast<unsigned long>(mMaskType)) & 1ul) != 0) {
            if ((drawObj.mAttr & 4u) == 0) {
                drawObj.beginStencilMask(mMaskType);
            }
        } else {
            if (((72ul >> static_cast<unsigned long>(mMaskType)) & 1ul) != 0) {
                drawObj.beginAlphaMask(mMaskType);
            }
        }
    }
}

__attribute__((weak)) void cGUIObjPolygon::draw(nGUI::Draw& drawObj) {
    DDON_STUB("cGUIObjPolygon::draw")
    /* stub */
}

void cGUIObjPolygon::endDraw(nGUI::Draw& drawObj) {
    if (mMaskType <= 6u) {
        if (((54ul >> static_cast<unsigned long>(mMaskType)) & 1ul) != 0) {
            if ((drawObj.mAttr & 4u) == 0) {
                drawObj.endStencilMask();
            }
        } else {
            if (((72ul >> static_cast<unsigned long>(mMaskType)) & 1ul) != 0) {
                drawObj.endAlphaMask();
            }
        }
    }
}

bool cGUIObjPolygon::checkHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay) const {
    if (is3D()) {
        if (pRay == nullptr) {
            return false;
        }
        MtMatrix mat = mMat.inverse();
        MtVector3 normal = pRay->dir.transformNormal(mat);
        MtRay ray(MtVector4(pRay->from, 1.0f).transform(mat), normal.normalizeFast());
        const f32 a = ray.dir.innerProduct(MtVector3::AxisZ);
        if (a > -1.1920929e-07f && a < 1.1920929e-07f) {
            return false;
        }
        f32 t = -ray.from.innerProduct(MtVector3::AxisZ) / a;
        MtPointF p(ray.from.x + ray.dir.x * t, ray.from.y + ray.dir.y * t);
        MtRectF rect;
        getRectFromSize(rect, mSize);
        rect.normalize();
        f32 x = (rect.w() * ratio - rect.w()) * 0.5f;
        f32 y = (rect.h() * ratio - rect.h()) * 0.5f;
        rect.inflate(x, y);
        return rect.intersect(p);
    }
    MtVector3 pos[4];
    calcBoundingPosition(pos, mSize, ratio);
    return checkHitLine(pos, 4, pt);
}

MtObject* cGUIObjTexture::MyDTI::newInstance() const {
    // workaround
    return new (MtMemoryAllocator::getAllocator(cGUIObjTexture::DTI)->memAlloc(sizeof(cGUIObjTexture), 16u, cGUIObjTexture::DTI.getID())) cGUIObjTexture;
}

void* cGUIObjTexture::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cGUIObjTexture::cGUIObjTexture() : mTextureId(-1), mpTexture(nullptr), mSamplerState(0), mTiling(TILING_NONE), mTextureRect(0.0f, 0.0f, 32.0f, 32.0f), mOldSamplerState(0), mSamplerChangeFlag(0) {
    setUpdateDraw();
}

cGUIObjTexture::~cGUIObjTexture() {
    sGUI::getInstance()->freeIndexBuffer(mIndexObject);
}

MtUI* cGUIObjTexture::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGUIObjTexture::createProperty(MtPropertyList& s) {
    this->cGUIObjPolygon::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "SamplerState", reinterpret_cast<MT_MFUNC>(&::cGUIObjTexture::getSamplerState), reinterpret_cast<MT_MFUNC>(&::cGUIObjTexture::setSamplerState), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Tiling", reinterpret_cast<MT_MFUNC>(&::cGUIObjTexture::getTiling), reinterpret_cast<MT_MFUNC>(&::cGUIObjTexture::setTiling), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Texture", reinterpret_cast<MT_MFUNC>(&::cGUIObjTexture::getTextureId), reinterpret_cast<MT_MFUNC>(&::cGUIObjTexture::setTextureId), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_FLOAT4, "mTextureRect", reinterpret_cast<MT_MFUNC>(&::cGUIObjTexture::getTextureRect), reinterpret_cast<MT_MFUNC>(&::cGUIObjTexture::setTextureRect), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b72a50 __attribute__((used)) = &cGUIObjTexture::getSamplerState;

void cGUIObjTexture::setSamplerState(u32 state) {
    if (mSamplerState != state) {
        mSamplerState = state;
        setUpdateDraw();
    }
}

static auto ddon_emit_0x01b72a60 __attribute__((used)) = &cGUIObjTexture::getTiling;

void cGUIObjTexture::setTiling(u32 mode) {
    if (mode <= 2u) {
        if (mTiling != mode) {
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 264) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 264)) & 0xFFFFFFCFu) | ((mode * 16u) & 48u);
            if (((mode * 16u) & 48u) != 0) {
                (sGUI::mpInstance)->sGUI::freeVertexBuffer(mVertexObject);
                (sGUI::mpInstance)->sGUI::freeIndexBuffer(mIndexObject);
            }
            setUpdateDraw();
        }
    }
}

static auto ddon_emit_0x01b72a70 __attribute__((used)) = &cGUIObjTexture::getTextureId;

void cGUIObjTexture::setTextureId(u32 id) {
    if (mpResource != nullptr) {
        if (mTextureId != id) {
            mTextureId = id;
            nGUI::TEXTURE* t0 = mpResource->getTextureFromId(id);
            if ((mpTexture = t0) != nullptr) {
                if (t0->pTexture == nullptr) {
                    mpTexture = nullptr;
                }
            }
        }
    } else {
        mTextureId = 0xFFFFFFFF;
        mpTexture = nullptr;
    }
}

static auto ddon_emit_0x01b72a80 __attribute__((used)) = &cGUIObjTexture::getTextureRect;

void cGUIObjTexture::setTextureRect(const MtFloat4& rect) {
    if ((mTextureRect.x != rect.x) || ((mTextureRect.y != rect.y) || ((mTextureRect.z != rect.z) || (mTextureRect.w != rect.w)))) {
        mTextureRect = rect;
        if ((mTiling & 3u) != 0) {
            (sGUI::mpInstance)->sGUI::freeVertexBuffer(mVertexObject);
            (sGUI::mpInstance)->sGUI::freeIndexBuffer(mIndexObject);
        }
        setUpdateDraw();
    }
}

void cGUIObjTexture::setSize(const MtFloat2& size) {
    if ((mSize.x != size.x) || (mSize.y != size.y)) {
        mSize = size;
        if ((mTiling & 3u) != 0) {
            (sGUI::mpInstance)->sGUI::freeVertexBuffer(mVertexObject);
            (sGUI::mpInstance)->sGUI::freeIndexBuffer(mIndexObject);
        }
        setUpdateDraw();
    }
}

void cGUIObjTexture::setUpdateDraw() {
    mVertexObject.update = (sGUI::mpInstance)->mBufferBit;
    mIndexObject.update = (sGUI::mpInstance)->mBufferBit;
}

__attribute__((weak)) void cGUIObjTexture::draw(nGUI::Draw& drawObj) {
    DDON_STUB("cGUIObjTexture::draw")
    /* stub */
}

__attribute__((weak)) bool cGUIObjTexture::drawWithoutTiling(nGUI::Draw& drawObj, nGUI::SamplerState::SAMPLER_MODE& sampler) {
    DDON_STUB("cGUIObjTexture::drawWithoutTiling")
    return {};
}

__attribute__((weak)) bool cGUIObjTexture::drawWithTiling(nGUI::Draw& drawObj, nGUI::SamplerState::SAMPLER_MODE& sampler) {
    DDON_STUB("cGUIObjTexture::drawWithTiling")
    return {};
}

MtObject* cGUIObjTextureSet::MyDTI::newInstance() const {
    return new (16u) cGUIObjTextureSet;
}

void* cGUIObjTextureSet::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cGUIObjTextureSet::cGUIObjTextureSet() : mDataNum(0), mpData(nullptr), mVertexBufferOffset(0), mpVertexBuffer(nullptr) {
    sGUI::getInstance()->freeVertexBuffer(mVertexObject);
}

cGUIObjTextureSet::~cGUIObjTextureSet() {
}

MtUI* cGUIObjTextureSet::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGUIObjTextureSet::createProperty(MtPropertyList& s) {
    this->cGUIObjTexture::createProperty(s);
    MtProperty* t0 = s.find("ControlPoint");
    if (t0 != nullptr) {
        t0->mAttr = t0->mAttr | 1u;
        MtProperty* t1 = s.find("Size");
        if (t1 != nullptr) {
            t1->mAttr = t1->mAttr | 1u;
            MtProperty* t2 = s.find("Reverse");
            if (t2 != nullptr) {
                t2->mAttr = t2->mAttr | 1u;
                MtProperty* t3 = s.find("mTextureRect");
                if (t3 != nullptr) {
                    t3->mAttr = t3->mAttr | 1u;
                    MtProperty* t4 = s.find("Tiling");
                    if (t4 != nullptr) {
                        t4->mAttr = t4->mAttr | 1u;
                    }
                } else {
                    MtProperty* t4 = s.find("Tiling");
                    if (t4 != nullptr) {
                        t4->mAttr = t4->mAttr | 1u;
                    }
                }
            } else {
                MtProperty* t3 = s.find("mTextureRect");
                if (t3 != nullptr) {
                    t3->mAttr = t3->mAttr | 1u;
                    MtProperty* t4 = s.find("Tiling");
                    if (t4 != nullptr) {
                        t4->mAttr = t4->mAttr | 1u;
                    }
                } else {
                    MtProperty* t4 = s.find("Tiling");
                    if (t4 != nullptr) {
                        t4->mAttr = t4->mAttr | 1u;
                    }
                }
            }
        } else {
            MtProperty* t2 = s.find("Reverse");
            if (t2 != nullptr) {
                t2->mAttr = t2->mAttr | 1u;
                MtProperty* t3 = s.find("mTextureRect");
                if (t3 != nullptr) {
                    t3->mAttr = t3->mAttr | 1u;
                    MtProperty* t4 = s.find("Tiling");
                    if (t4 != nullptr) {
                        t4->mAttr = t4->mAttr | 1u;
                    }
                } else {
                    MtProperty* t4 = s.find("Tiling");
                    if (t4 != nullptr) {
                        t4->mAttr = t4->mAttr | 1u;
                    }
                }
            } else {
                MtProperty* t3 = s.find("mTextureRect");
                if (t3 != nullptr) {
                    t3->mAttr = t3->mAttr | 1u;
                    MtProperty* t4 = s.find("Tiling");
                    if (t4 != nullptr) {
                        t4->mAttr = t4->mAttr | 1u;
                    }
                } else {
                    MtProperty* t4 = s.find("Tiling");
                    if (t4 != nullptr) {
                        t4->mAttr = t4->mAttr | 1u;
                    }
                }
            }
        }
    } else {
        MtProperty* t1 = s.find("Size");
        if (t1 != nullptr) {
            t1->mAttr = t1->mAttr | 1u;
            MtProperty* t2 = s.find("Reverse");
            if (t2 != nullptr) {
                t2->mAttr = t2->mAttr | 1u;
                MtProperty* t3 = s.find("mTextureRect");
                if (t3 != nullptr) {
                    t3->mAttr = t3->mAttr | 1u;
                    MtProperty* t4 = s.find("Tiling");
                    if (t4 != nullptr) {
                        t4->mAttr = t4->mAttr | 1u;
                    }
                } else {
                    MtProperty* t4 = s.find("Tiling");
                    if (t4 != nullptr) {
                        t4->mAttr = t4->mAttr | 1u;
                    }
                }
            } else {
                MtProperty* t3 = s.find("mTextureRect");
                if (t3 != nullptr) {
                    t3->mAttr = t3->mAttr | 1u;
                    MtProperty* t4 = s.find("Tiling");
                    if (t4 != nullptr) {
                        t4->mAttr = t4->mAttr | 1u;
                    }
                } else {
                    MtProperty* t4 = s.find("Tiling");
                    if (t4 != nullptr) {
                        t4->mAttr = t4->mAttr | 1u;
                    }
                }
            }
        } else {
            MtProperty* t2 = s.find("Reverse");
            if (t2 != nullptr) {
                t2->mAttr = t2->mAttr | 1u;
                MtProperty* t3 = s.find("mTextureRect");
                if (t3 != nullptr) {
                    t3->mAttr = t3->mAttr | 1u;
                    MtProperty* t4 = s.find("Tiling");
                    if (t4 != nullptr) {
                        t4->mAttr = t4->mAttr | 1u;
                    }
                } else {
                    MtProperty* t4 = s.find("Tiling");
                    if (t4 != nullptr) {
                        t4->mAttr = t4->mAttr | 1u;
                    }
                }
            } else {
                MtProperty* t3 = s.find("mTextureRect");
                if (t3 != nullptr) {
                    t3->mAttr = t3->mAttr | 1u;
                    MtProperty* t4 = s.find("Tiling");
                    if (t4 != nullptr) {
                        t4->mAttr = t4->mAttr | 1u;
                    }
                } else {
                    MtProperty* t4 = s.find("Tiling");
                    if (t4 != nullptr) {
                        t4->mAttr = t4->mAttr | 1u;
                    }
                }
            }
        }
    }
}

__attribute__((weak)) MtAABB cGUIObjTextureSet::calcBoundingBox() const {
    DDON_STUB("cGUIObjTextureSet::calcBoundingBox")
    __builtin_unreachable();
}

void cGUIObjTextureSet::draw(nGUI::Draw& drawObj) {
    if (mpTexture == nullptr || mpVertexBuffer == nullptr) {
        applyMask(drawObj);
        return;
    }
    if (is3D()) {
        drawObj.setMatrix3D(mMat);
    } else {
        drawObj.setMatrix2D(mMat);
    }
    updateSamplerState();
    drawObj.setTechnique(nGUI::Draw::TECHNIQUE_PASS_TEXTURE);
    drawObj.setTexture(mpTexture);
    drawObj.setBlendState(static_cast<nGUI::BlendState::BLEND_MODE>(getBlendState()));
    drawObj.setSamplerState(static_cast<nGUI::SamplerState::SAMPLER_MODE>(getSamplerState()), true);
    drawObj.setStaticColor(mColor[0]);
    drawObj.setVertexBuffer(mpVertexBuffer, 0);
    cDraw* pDraw = drawObj.getDraw();
    pDraw->setFunction(0x933u, 0x8aa8f934u);
    pDraw->beginDraw();
    pDraw->draw(mDataNum * 6 - 2, mVertexBufferOffset);
    pDraw->endDraw();
    drawObj.setVertexBuffer(nullptr, 0);
    pDraw->setFunction(0x933u, 0x933u);
    applyMask(drawObj);
}

__attribute__((weak)) bool cGUIObjTextureSet::checkHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay) const {
    DDON_STUB("cGUIObjTextureSet::checkHit")
    return {};
}

void cGUIObjTextureSet::setExtendData(void* pData) {
    if (getResource() == nullptr) {
        return;
    }
    const u32* pHeader = static_cast<const u32*>(pData);
    mDataNum = pHeader[0];
    mVertexBufferOffset = pHeader[1];
    if (mDataNum != 0) {
        mpData = reinterpret_cast<DATA*>(static_cast<u32*>(pData) + 2);
        mpVertexBuffer = getResource()->getVertexBuffer();
    } else {
        mpData = nullptr;
        mpVertexBuffer = nullptr;
    }
}

MtObject* cGUIObjMessage::MyDTI::newInstance() const {
    return new (16u) cGUIObjMessage;
}

void* cGUIObjMessage::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cGUIObjMessage::cGUIObjMessage() : mpMTag(nullptr), mpDrawMTag(nullptr), mMsgWidth(0.0f), mMsgHeight(0.0f), mColor(MtColor::White), mFontSize(16, 16), mSize(0.0f, 0.0f), mMsgAttr(ATTR_ANALYZE_TAG), mFontSlot(0u), mLayout(0u), mLetterHAlign(0u), mLetterVAlign(3u), mSamplerState(0u), mIconColorType(2u), mAutoWrap(0u), mResolutionAdjust(0u), mLineSpace(0), mLetterSpace(0), mMessageId(0xFFFFFFFFu), mpMessageIndexName(nullptr), mOldSamplerState(0u), mSamplerChangeFlag(0u) {
    mAttr |= ATTR_PLAYABLE;
    for (u32 i = 0; i < 2; i++) {
        mFontFilterId[i] = 0xFFFFFFFFu;
        mpFFDrawMTag[i] = nullptr;
    }
}

cGUIObjMessage::~cGUIObjMessage() {
    cGUIObjMessage::clearMessage();
}

MtUI* cGUIObjMessage::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGUIObjMessage::createProperty(MtPropertyList& s) {
    cGUIObj2D::createProperty(s);
    
    MtProperty* pProperty = s.find("ControlPoint");
    
    s.insert(MtProperty(this, MtProperty::TYPE_U32, "ResolutionAdjust", reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::getResolutionAdjust), reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::setResolutionAdjust), MtProperty::ATTR_DYNAMIC, nullptr, nullptr), pProperty);
    
    s << MtProperty(this, MtProperty::TYPE_COLOR, "Color", reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::getColor), reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::setColor), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U8, "Alpha", reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::getAlpha), reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::setAlpha), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_COLOR, "RGB", reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::getRGB), reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::setRGB), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "Font", reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::getFontSlot), reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::setFontSlot), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "FontFilter0", reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::getFontFilter0), reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::setFontFilter0), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "FontFilter1", reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::getFontFilter1), reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::setFontFilter1), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "SamplerState", reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::getSamplerState), reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::setSamplerState), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "AutoWrap", reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::getAutoWrap), reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::setAutoWrap), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "AutoScale", reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::isAutoScale), reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::setAutoScale), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "Monospace", reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::isMonospace), reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::setMonospace), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_BOOL, "UseRuby", reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::isUseRuby), reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::setUseRuby), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_S32, "LineSpace", reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::getLineSpace), reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::setLineSpace), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_S32, "LetterSpace", reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::getLetterSpace), reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::setLetterSpace), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "Layout", reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::getLayout), reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::setLayout), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "LetterHAlign", reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::getLetterHAlign), reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::setLetterHAlign), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "LetterVAlign", reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::getLetterVAlign), reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::setLetterVAlign), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_U32, "IconColorType", reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::getIconColorType), reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::setIconColorType), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_SIZE, "FontSize", reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::getFontSize), reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::setFontSize), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_FLOAT2, "Size", reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::getSize), reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::setSize), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    
    s << MtProperty(this, MtProperty::TYPE_U32, "MessageId", reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::getMessageId), reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::setMessageId), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
    s << MtProperty(this, MtProperty::TYPE_CSTRING, "MessageIndex", reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::getMessageIndexName), reinterpret_cast<MT_MFUNC>(&cGUIObjMessage::setMessageIndexName), MtProperty::ATTR_DYNAMIC, nullptr, nullptr);
}

static auto ddon_emit_0x01b72e40 __attribute__((used)) = &cGUIObjMessage::getResolutionAdjust;

void cGUIObjMessage::setResolutionAdjust(u32 type) {
    if (mResolutionAdjust == type) {
        return;
    }
    mResolutionAdjust = type;
    mAttr |= ATTR_UPDATE_MATRIX;
}

void cGUIObjMessage::setColor(const MtColor& color) {
    if (color.rgba != mColor.rgba) {
        mColor.rgba = color.rgba;
        setUpdateDraw();
    }
}

u8 cGUIObjMessage::getAlpha() const {
    return static_cast<u8>(mColor.a);
}

void cGUIObjMessage::setAlpha(u8 alpha) {
    if (mColor.a != alpha) {
        mColor.a = alpha;
        setUpdateDraw();
    }
}

MtColor cGUIObjMessage::getRGB() const {
    MtColor result;
    result.rgba = mColor.rgba;
    return result;
}

void cGUIObjMessage::setRGB(const MtColor& rgb) {
    u32 t0 = mColor.rgba;
    const u32 t1 = rgb.rgba;
    if (((t0 ^ t1) & 0xFFFFFFu) == 0) {
        return;
    }
    mColor.rgba = (t0 & 0xFFFFFF00u) | static_cast<unsigned char>(t1);
    const u32 t2 = rgb.rgba;
    mColor.rgba = (t2 & 0xFF00u) | (((t0 & 0xFFFFFF00u) | static_cast<unsigned char>(t1)) & 0xFFFF00FFu);
    mColor.rgba = (rgb.rgba & 0xFF0000u) | (((t2 & 0xFF00u) | (((t0 & 0xFFFFFF00u) | static_cast<unsigned char>(t1)) & 0xFFFF00FFu)) & 0xFF00FFFFu);
    setUpdateDraw();
}

static auto ddon_emit_0x01b72e80 __attribute__((used)) = &cGUIObjMessage::getFontSlot;

void cGUIObjMessage::setFontSlot(u32 slot) {
    mFontSlot = slot;
}

static auto ddon_emit_0x01b72e90 __attribute__((used)) = &cGUIObjMessage::getFontFilter0;

static auto ddon_emit_0x01b72ea0 __attribute__((used)) = &cGUIObjMessage::setFontFilter0;

static auto ddon_emit_0x01b72ec0 __attribute__((used)) = &cGUIObjMessage::getFontFilter1;

static auto ddon_emit_0x01b72ed0 __attribute__((used)) = &cGUIObjMessage::setFontFilter1;

static auto ddon_emit_0x01b72ef0 __attribute__((used)) = &cGUIObjMessage::getSamplerState;

void cGUIObjMessage::setSamplerState(u32 state) {
    if (mSamplerState != state) {
        mSamplerState = state;
        setUpdateDraw();
    }
}

static auto ddon_emit_0x01b72f00 __attribute__((used)) = &cGUIObjMessage::getAutoWrap;

void cGUIObjMessage::setAutoWrap(u32 wrapMode) {
    mAutoWrap = wrapMode;
}

void cGUIObjMessage::setAutoScale(bool e) {
    mMsgAttr = !e ? (mMsgAttr & 0xFFFFFFFEu) : (mMsgAttr | 1u);
}

bool cGUIObjMessage::isMonospace() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 296)) & 2) >> 1);
}

void cGUIObjMessage::setMonospace(bool e) {
    mMsgAttr = !e ? (mMsgAttr & 0xFFFFFFFDu) : (mMsgAttr | 2u);
}

bool cGUIObjMessage::isUseRuby() const {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 296)) & 4) >> 2);
}

void cGUIObjMessage::setUseRuby(bool e) {
    mMsgAttr = !e ? (mMsgAttr & 0xFFFFFFFBu) : (mMsgAttr | 4u);
}

static auto ddon_emit_0x01b72f40 __attribute__((used)) = &cGUIObjMessage::getLineSpace;

void cGUIObjMessage::setLineSpace(s32 space) {
    mLineSpace = space;
}

void cGUIObjMessage::setLetterSpace(s32 space) {
    mLetterSpace = space;
}

static auto ddon_emit_0x01b72f60 __attribute__((used)) = &cGUIObjMessage::getLayout;

void cGUIObjMessage::setLayout(u32 layout) {
    mLayout = layout;
}

static auto ddon_emit_0x01b72f70 __attribute__((used)) = &cGUIObjMessage::getLetterHAlign;

void cGUIObjMessage::setLetterHAlign(u32 letterHAlign) {
    mLetterHAlign = letterHAlign;
}

static auto ddon_emit_0x01b72f80 __attribute__((used)) = &cGUIObjMessage::getLetterVAlign;

void cGUIObjMessage::setLetterVAlign(u32 letterVAlign) {
    mLetterVAlign = letterVAlign;
}

u32 cGUIObjMessage::getIconColorType() const {
    return mIconColorType;
}

void cGUIObjMessage::setIconColorType(u32 type) {
    mIconColorType = type;
}

static auto ddon_emit_0x01b72fd0 __attribute__((used)) = &cGUIObjMessage::getFontSize;

void cGUIObjMessage::setFontSize(const MtSize& size) {
    if (size.wh == mFontSize.wh) {
        return;
    }
    mFontSize.w = static_cast<s32>(static_cast<unsigned int>(size.wh));
    mFontSize.h = size.h;
    mMsgAttr = mMsgAttr | 0x10000u;
}

static auto ddon_emit_0x01b72fe0 __attribute__((used)) = &cGUIObjMessage::getSize;

void cGUIObjMessage::setSize(const MtFloat2& size) {
    mSize = size;
}

static auto ddon_emit_0x01b72ff0 __attribute__((used)) = &cGUIObjMessage::getMessageId;

void cGUIObjMessage::setMessageId(u32 id) {
    if (mMessageId != id) {
        mMessageId = id;
        MT_CTSTR t1 = nullptr;
        // workaround
        setMessageIndexName(*static_cast<const MtString*>(static_cast<const void*>(&t1)));
    }
}

static auto ddon_emit_0x01b73000 __attribute__((used)) = &cGUIObjMessage::getMessageIndexName;

void cGUIObjMessage::setMessageIndexName(const MtString& name) {
    rGUIMessage* pResource = getMessageResource();
    if (pResource == nullptr) {
        return;
    }
    const rGUIMessage::INDEX* pIndex = pResource->getIndex(name);
    if (pIndex == nullptr) {
        return;
    }
    if (mpMessageIndexName != nullptr && strcmp(mpMessageIndexName, name) == 0) {
        return;
    }
    mpMessageIndexName = pIndex->pName;
    setMessage(pResource->getMessage(pIndex->index));
}

void cGUIObjMessage::checkFontFilter() {
    mMsgAttr = mMsgAttr & 0xFFFBFFFFu;
    unsigned int v0_1 = mFontFilterId[0];
    cGUIFontFilter* pFontFilter;
    if ((mFontFilterId[0] & 0x1000000u) != 0) {
        pFontFilter = (sGUI::mpInstance)->sGUI::getFontFilter(v0_1 & 0xFEFFFFFFu);
    } else {
        rGUI* v0_2 = mpResource;
        if (v0_2 != nullptr) {
            pFontFilter = v0_2->getFontFilterFromId(v0_1);
        } else {
            goto region_108b6b3;
        }
    }
    if (pFontFilter != nullptr) {
        if (!pFontFilter->isDrawFont()) {
            mMsgAttr = mMsgAttr | 0x40000u;
        }
    }
    region_108b6b3:;
    unsigned int v3_3 = mFontFilterId[1];
    cGUIFontFilter* v4_0;
    if ((mFontFilterId[1] & 0x1000000u) != 0) {
        v4_0 = (sGUI::mpInstance)->sGUI::getFontFilter(v3_3 & 0xFEFFFFFFu);
    } else {
        rGUI* v3_4 = mpResource;
        if (v3_4 != nullptr) {
            v4_0 = v3_4->getFontFilterFromId(v3_3);
        } else {
            return;
        }
    }
    if (v4_0 != nullptr) {
        if (!v4_0->isDrawFont()) {
            mMsgAttr = mMsgAttr | 0x40000u;
        }
    }
}

void cGUIObjMessage::setMessage(MT_CTSTR msg, u32 length) {
    analyzeMessage(msg, length, -1);
}

void cGUIObjMessage::setGenderMessage(MT_CTSTR msg, nGUI::GENDER speakerGender, nGUI::GENDER listenerGender, u32 length) {
    analyzeGenderMessage(msg, speakerGender, listenerGender, length);
}

void cGUIObjMessage::setDrawChar(bool v, u32 start, u32 end) {
    if (start >= end) {
        end = 0xFFFFFFFF;
    }
    setUpdateDraw();
    nGUI::MTAG* pMTagTop = getDrawStartMTag();
    nGUI::MTAG* pMTag = cGUIMessageAnalyzer::getCharMTAG(pMTagTop, start, true);
    u32 count = start;
    while (pMTag != nullptr) {
        switch (pMTag->type) {
            case nGUI::MTAG::TYPE_CHAR:
            case nGUI::MTAG::TYPE_ICON:
                if (count >= end) {
                    return;
                }
                if (v) {
                    pMTag->attr |= nGUI::MTAG::ATTR_DRAW;
                } else {
                    pMTag->attr &= ~nGUI::MTAG::ATTR_DRAW;
                }
                count++;
                break;
            case nGUI::MTAG::TYPE_PAGE:
                if (pMTag != pMTagTop) {
                    return;
                }
                break;
        }
        pMTag = pMTag->pNext;
    }
}

rGUIFont* cGUIObjMessage::getFont(u32 index) const {
    rGUI* pResource = mpResource;
    if (pResource != nullptr) {
        if (((sGUI::mpInstance)->mAttr & 2u) != 0) {
            return (sGUI::mpInstance)->sGUI::getFont(index);
        } else {
            nGUI::FONT* pFONT = pResource->getFontFromId(index);
            if (pFONT != nullptr) {
                return pFONT->pFont;
            } else {
                return nullptr;
            }
        }
    } else {
        return (sGUI::mpInstance)->sGUI::getFont(index);
    }
}

u32 cGUIObjMessage::getLineNum(u32 pageIndex) const {
    u32 count = 0;
    nGUI::MTAG* pMTag = cGUIMessageAnalyzer::getPage(mpMTag, pageIndex);
    if (pMTag != nullptr) {
        while (true) {
            pMTag = pMTag->pNext;
            if (pMTag == nullptr || pMTag->type == nGUI::MTAG::TYPE_PAGE) {
                break;
            }
            if (pMTag->type == nGUI::MTAG::TYPE_LINE) {
                count++;
            }
        }
    }
    return count;
}

f32 cGUIObjMessage::getLineHeight(u32 lineIndex, u32 pageIndex) const {
    nGUI::MTAG* pMTag = cGUIMessageAnalyzer::getPage(mpMTag, pageIndex);
    f32 v1_9;
    if (pMTag == nullptr) {
        v1_9 = 0.0f;
    } else {
        float v0_9 = -1.0f;
        nGUI::MTAG* v0_0 = pMTag;
        for (unsigned int i0_1 = 0;;) {
            if (v0_0->pNext == nullptr) {
                v1_9 = v0_9;
                break;
            } else {
                if (v0_0->pNext->type == 11) {
                    v1_9 = v0_9;
                    break;
                } else {
                    if (v0_0->pNext->type != 21) {
                        v0_0 = v0_0->pNext;
                    } else {
                        if (lineIndex != i0_1) {
                            v0_0 = v0_0->pNext;
                            i0_1 += 1u;
                        } else {
                            v1_9 = v0_0->pNext->height;
                            break;
                        }
                    }
                }
            }
        }
    }
    return v1_9;
}

u32 cGUIObjMessage::getLineCharCount(u32 lineIndex, u32 pageIndex, bool countIcon) const {
    return cGUIMessageAnalyzer::getLineCharCount(mpMTag, lineIndex, pageIndex, countIcon);
}

MtFloat2 cGUIObjMessage::getCharPos(u32 charIndex, u32 lineIndex, u32 pageIndex, bool countIcon) const {
    return cGUIMessageAnalyzer::getCharPos(mpMTag, charIndex, lineIndex, pageIndex, countIcon);
}

MtSizeF cGUIObjMessage::getCharSize(u32 charIndex, u32 lineIndex, u32 pageIndex, bool countIcon) const {
    return cGUIMessageAnalyzer::getCharSize(mpMTag, charIndex, lineIndex, pageIndex, countIcon);
}

MtAABB cGUIObjMessage::calcBoundingBox() const {
    MtVector3 pos[4];
    calcBoundingPosition(pos, mSize, 1.0f);
    return MtAABB(pos, 4);
}

void cGUIObjMessage::play(f32 delta) {
    if ((mMsgAttr & 0x10000u) == 0) {
        return;
    }
    recalcFontSize();
    mMsgAttr = mMsgAttr & 0xFFFEFFFFu;
}

__attribute__((weak)) void cGUIObjMessage::draw(nGUI::Draw& drawObj) {
    DDON_STUB("cGUIObjMessage::draw")
    /* stub */
}

void cGUIObjMessage::createDrawMTagList(nGUI::MessageDrawState& state) {
    nGUI::MTAG* pMTag = state.pDrawStartMTag;
    nGUI::MTAG* pDrawMTag = nullptr;
    nGUI::MTAG* pDrawSearchTopMTag = nullptr;
    bool pageEnd = state.pageEnd;
    rGUIFont* pFont = nullptr;
    bool end = false;
    while (pMTag != nullptr && !end) {
        switch (pMTag->type) {
        case nGUI::MTAG::TYPE_FONT:
            pFont = pMTag->font.pFont;
            break;
        case nGUI::MTAG::TYPE_ICON:
            if (!sGUI::getInstance()->isUseIconFontFilter() && state.pFontFilter != nullptr && state.pFontFilter->isDrawFont()) {
                break;
            }
        case nGUI::MTAG::TYPE_CHAR:
            if (pFont != nullptr && (pMTag->attr & nGUI::MTAG::ATTR_DRAW)) {
                rGUIFont::CHAR* pChar = static_cast<rGUIFont::CHAR*>(pMTag->ch.pt);
                if (pChar != nullptr) {
                    nDraw::Texture* pTexture = pFont->getTexture(pChar->textureIndex);
                    nGUI::MTAG* pTempMTag = state.searchDrawMTag(pDrawSearchTopMTag, pTexture);
                    if (pTempMTag == nullptr) {
                        pTempMTag = sGUI::getInstance()->allocTempMTag(nGUI::MTAG::TYPE_DRAW);
                        if (pTempMTag == nullptr) {
                            break;
                        }
                        if (pDrawMTag != nullptr) {
                            pDrawMTag->pNext = pTempMTag;
                        }
                        pTempMTag->draw.pTexture = pTexture;
                        pDrawMTag = pTempMTag;
                    }
                    pTempMTag->draw.totalCharNum++;
                }
            }
            break;
        case nGUI::MTAG::TYPE_EXTEND:
            if (pMTag->attr & nGUI::MTAG::ATTR_DRAW) {
                nGUI::MTAG* pTempMTag = sGUI::getInstance()->allocTempMTag(nGUI::MTAG::TYPE_EXTEND);
                if (pTempMTag != nullptr) {
                    if (pDrawMTag != nullptr) {
                        pDrawMTag->pNext = pTempMTag;
                    }
                    pTempMTag->draw.pExtend = pMTag;
                    pDrawMTag = pTempMTag;
                }
            }
            break;
        case nGUI::MTAG::TYPE_PAGE:
            if (pageEnd && pMTag != getDrawStartMTag()) {
                end = true;
            }
            break;
        case nGUI::MTAG::TYPE_LINE:
            if (state.pFontFilter != nullptr && state.pFontFilter->isChangeLine()) {
                nGUI::MTAG* pTempMTag = sGUI::getInstance()->allocTempMTag(nGUI::MTAG::TYPE_FFLINE);
                if (pTempMTag != nullptr) {
                    if (pDrawMTag != nullptr) {
                        pDrawMTag->pNext = pTempMTag;
                    }
                    pTempMTag->ffLine.pLine = pMTag;
                    pDrawMTag = pTempMTag;
                    pDrawSearchTopMTag = pTempMTag;
                }
            }
            break;
        }
        if (*state.ppDrawMTagTop == nullptr && pDrawMTag != nullptr) {
            *state.ppDrawMTagTop = pDrawMTag;
            pDrawSearchTopMTag = pDrawMTag;
        }
        pMTag = pMTag->pNext;
    }
}

void cGUIObjMessage::allocBuffer(nGUI::MessageDrawState& state) {
    u32 vertexCount = 0;
    u32 indexCount = 0;
    for (nGUI::MTAG* pMTag = *state.ppDrawMTagTop; pMTag != nullptr; pMTag = pMTag->pNext) {
        if (pMTag->type == nGUI::MTAG::TYPE_DRAW) {
            if (state.pFontFilter != nullptr) {
                state.pFontFilter->calcBufferSize(pMTag->draw);
            } else {
                pMTag->draw.totalVertexNum = pMTag->draw.totalCharNum * 4;
                pMTag->draw.totalIndexNum = pMTag->draw.totalCharNum * 6 - 2;
            }
            vertexCount += pMTag->draw.totalVertexNum;
            indexCount += pMTag->draw.totalIndexNum;
        }
    }
    u32 vertexSize = vertexCount * static_cast<u32>(sizeof(nGUI::VERTEX));
    if (vertexSize == 0) {
        return;
    }
    if (!sGUI::getInstance()->allocVertexBuffer(*state.pVertexObject, vertexSize)) {
        return;
    }
    u32 indexSize = indexCount * static_cast<u32>(sizeof(u16));
    if (indexSize == 0) {
        return;
    }
    if (!sGUI::getInstance()->allocIndexBuffer(*state.pIndexObject, indexSize)) {
        sGUI::getInstance()->freeVertexBuffer(*state.pVertexObject);
        return;
    }
    u32 vertexPos = 0;
    u32 indexPos = 0;
    for (nGUI::MTAG* pMTag = *state.ppDrawMTagTop; pMTag != nullptr; pMTag = pMTag->pNext) {
        if (pMTag->type == nGUI::MTAG::TYPE_DRAW) {
            pMTag->draw.vertexPos = vertexPos;
            vertexPos += pMTag->draw.totalVertexNum;
            pMTag->draw.indexPos = indexPos;
            indexPos += pMTag->draw.totalIndexNum;
        }
    }
}

void cGUIObjMessage::updateDraw(nGUI::MessageDrawState& state) {
    nGUI::MTAG* pMTag;
    for (pMTag = *state.ppDrawMTagTop; pMTag != nullptr; pMTag = pMTag->pNext) {
        switch (pMTag->type) {
        case nGUI::MTAG::TYPE_DRAW:
            pMTag->draw.charNum = 0;
            pMTag->draw.vertexNum = 0;
            pMTag->draw.indexNum = 0;
            break;
        case nGUI::MTAG::TYPE_EXTEND:
            pMTag->attr &= ~nGUI::MTAG::ATTR_DRAW;
            break;
        }
    }
    pMTag = state.pDrawStartMTag;
    state.pDrawSearchTopMTag = *state.ppDrawMTagTop;
    nGUI::MTAG* pEndMTag = state.pDrawEndMTag;
    bool pageEnd = state.pageEnd;
    bool end = false;
    while (pMTag != pEndMTag && !end) {
        switch (pMTag->type) {
        case nGUI::MTAG::TYPE_FONT:
            state.pFont = pMTag->font.pFont;
            break;
        case nGUI::MTAG::TYPE_COLOR:
            if (pMTag->attr & nGUI::MTAG::ATTR_POP_END) {
                state.setColor(mColor, mIconColorType);
            } else {
                state.setColor(pMTag->color.color, mIconColorType);
            }
            break;
        case nGUI::MTAG::TYPE_RGB:
            if (pMTag->attr & nGUI::MTAG::ATTR_POP_END) {
                state.setColor(mColor, mIconColorType);
            } else {
                state.setColor((state.color & 0xff000000) | (pMTag->rgb.color & 0xffffff), mIconColorType);
            }
            break;
        case nGUI::MTAG::TYPE_SIZE:
            state.fontWidth = pMTag->size.fw;
            state.fontHeight = pMTag->size.fh;
            break;
        case nGUI::MTAG::TYPE_CHAR:
        case nGUI::MTAG::TYPE_ICON:
            if (pMTag->attr & nGUI::MTAG::ATTR_DRAW) {
                if (state.pFontFilter == nullptr) {
                    updateDrawMTagChar(state, pMTag);
                } else {
                    if (pMTag->type == nGUI::MTAG::TYPE_ICON && !(sGUI::getInstance()->mAttr & sGUI::ATTR_USE_ICONFONTFILTER) && state.pFontFilter->isDrawFont()) {
                        break;
                    }
                    state.pFontFilter->updateDrawMTagChar(state, pMTag);
                }
            }
            break;
        case nGUI::MTAG::TYPE_EXTEND: {
            nGUI::MTAG* pExntedMTag = state.searchDrawExtendMTag(state.pDrawSearchTopMTag, pMTag);
            if (pExntedMTag != nullptr) {
                pExntedMTag->attr |= nGUI::MTAG::ATTR_DRAW;
            }
            updateDrawMTagExtend(state, pMTag);
            break;
        }
        case nGUI::MTAG::TYPE_PAGE:
            if (pageEnd && pMTag != getDrawStartMTag()) {
                end = true;
            }
            break;
        case nGUI::MTAG::TYPE_LINE:
            if (state.pFontFilter != nullptr && state.pFontFilter->isChangeLine()) {
                nGUI::MTAG* pLineMTag = state.searchDrawLineMTag(state.pDrawSearchTopMTag, pMTag);
                if (pLineMTag != nullptr) {
                    state.pDrawSearchTopMTag = pLineMTag;
                }
            }
            break;
        }
        pMTag = pMTag->pNext;
    }
    for (pMTag = *state.ppDrawMTagTop; pMTag != nullptr; pMTag = pMTag->pNext) {
        switch (pMTag->type) {
        case nGUI::MTAG::TYPE_DRAW:
            if (state.pFontFilter == nullptr) {
                nGUI::MTAG::DRAW& dw = pMTag->draw;
                u16* pIndex = state.pIndex + dw.indexPos;
                u32 vertexPos = dw.vertexPos;
                for (u32 i = 0; i < dw.charNum; i++) {
                    *pIndex++ = vertexPos;
                    if (i != 0) {
                        *pIndex++ = vertexPos;
                    }
                    *pIndex++ = vertexPos + 1;
                    *pIndex++ = vertexPos + 2;
                    *pIndex++ = vertexPos + 3;
                    if (i + 1 < dw.charNum) {
                        *pIndex++ = vertexPos + 3;
                    }
                    vertexPos += 4;
                }
                dw.indexNum = dw.charNum * 6 - 2;
            } else {
                state.pFontFilter->updateDrawMTagDraw(state, pMTag);
            }
            break;
        case nGUI::MTAG::TYPE_FFLINE:
            state.pFontFilter->updateDrawMTagLine(state, pMTag);
            break;
        }
    }
}

void cGUIObjMessage::executeDraw(nGUI::MessageDrawState& state, nGUI::Draw& drawObj) {
    drawObj.setVertexBuffer(sGUI::getInstance()->getVertexBuffer(), state.pVertexObject->pos);
    drawObj.setIndexBuffer(sGUI::getInstance()->getIndexBuffer(), 0);
    nGUI::MTAG* pMTag = *state.ppDrawMTagTop;
    cDraw* pDraw = drawObj.getDraw();
    while (pMTag != nullptr) {
        switch (pMTag->type) {
            case nGUI::MTAG::TYPE_DRAW:
                if (pMTag->draw.vertexNum != 0) {
                    drawObj.setFontTexture(pMTag->draw.pTexture);
                    pDraw->beginDraw();
                    pDraw->drawIndexed(pMTag->draw.indexNum, pMTag->draw.indexPos + state.pIndexObject->pos / 2, 0);
                    pDraw->endDraw();
                }
                break;
            case nGUI::MTAG::TYPE_EXTEND:
                if (pMTag->attr & nGUI::MTAG::ATTR_DRAW) {
                    drawMTagExtend(drawObj, pMTag->draw.pExtend);
                }
                break;
            case nGUI::MTAG::TYPE_FFLINE:
                state.pFontFilter->executeDrawLine(drawObj, pMTag);
                break;
        }
        pMTag = pMTag->pNext;
    }
}

bool cGUIObjMessage::checkHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay) const {
    if (mSize == MtFloat2::Zero) {
        return false;
    }
    if (is3D()) {
        if (pRay == nullptr) {
            return false;
        }
        MtMatrix mat = mMat.inverse();
        MtVector3 normal = pRay->dir.transformNormal(mat);
                MtRay ray(MtVector4(pRay->from, 1.0f).transform(mat), normal.normalizeFast());
        const f32 a = ray.dir.innerProduct(MtVector3::AxisZ);
        if (a > -1.1920929e-07f && a < 1.1920929e-07f) {
            return false;
        }
                f32 t = -ray.from.innerProduct(MtVector3::AxisZ) / a;
        MtPointF p(ray.from.x + ray.dir.x * t, ray.from.y + ray.dir.y * t);
        MtRectF rect;
        getRectFromSize(rect, mSize);
        rect.normalize();
        f32 x = (rect.w() * ratio - rect.w()) * 0.5f;
        f32 y = (rect.h() * ratio - rect.h()) * 0.5f;
        rect.inflate(x, y);
        return rect.intersect(p);
    }
    MtVector3 pos[4];
    calcBoundingPosition(pos, mSize, ratio);
    return checkHitLine(pos, 4, pt);
}

void cGUIObjMessage::invisible() {
    if ((mAttr & 32u) == 0) {
        return;
    }
    clearMessage();
}

void cGUIObjMessage::analyzeMessage(MT_CTSTR msg, u32 length, s32 pageIndex) {
    clearMessage();
    if (msg == nullptr) {
        return;
    }
    cGUIMessageAnalyzer analyzer(this, pageIndex);
    mpMTag = analyzer.analyze(msg, length);
    mMsgWidth = analyzer.getMessageWidth();
    mMsgHeight = analyzer.getMessageHeight();
    setDrawable(true);
}

void cGUIObjMessage::analyzeGenderMessage(MT_CTSTR msg, nGUI::GENDER speakerGender, nGUI::GENDER listenerGender, u32 length) {
    clearMessage();
    if (msg == nullptr) {
        return;
    }
    cGUIMessageAnalyzer analyzer(this, -1);
    analyzer.setSpeakerGender(speakerGender);
    analyzer.setListenerGender(listenerGender);
    mpMTag = analyzer.analyze(msg, length);
    mMsgWidth = analyzer.getMessageWidth();
    mMsgHeight = analyzer.getMessageHeight();
    setDrawable(true);
}

void cGUIObjMessage::clearMessage() {
    sGUI::getInstance()->freeMTAGList(mpMTag);
    clearDrawMTag();
    mpMTag = nullptr;
    mMsgWidth = 0.0f;
    mMsgHeight = 0.0f;
    if (mAttr & ATTR_DRAWABLE) {
        mAttr &= ~ATTR_DRAWABLE;
        cGUIObjRoot* pRoot = getRoot();
        if (pRoot != nullptr) {
            pRoot->mRootAttr |= 1;
        }
    }
}

void cGUIObjMessage::clearDrawMTag() {
    (sGUI::mpInstance)->sGUI::freeVertexBuffer(mVertexObject);
    (sGUI::mpInstance)->sGUI::freeIndexBuffer(mIndexObject);
    (sGUI::mpInstance)->sGUI::freeMTAGList(mpDrawMTag);
    (sGUI::mpInstance)->sGUI::freeVertexBuffer(mFFVertexObject[0]);
    (sGUI::mpInstance)->sGUI::freeIndexBuffer(mFFIndexObject[0]);
    (sGUI::mpInstance)->sGUI::freeMTAGList(mpFFDrawMTag[0]);
    (sGUI::mpInstance)->sGUI::freeVertexBuffer(mFFVertexObject[1]);
    (sGUI::mpInstance)->sGUI::freeIndexBuffer(mFFIndexObject[1]);
    (sGUI::mpInstance)->sGUI::freeMTAGList(mpFFDrawMTag[1]);
    mMsgAttr = mMsgAttr & 0xFFFDFFFFu;
}

void cGUIObjMessage::recalcFontSize() {
    if (mpMTag == nullptr) {
        return;
    }
    cGUIMessageAnalyzer analyzer(this, -1);
    analyzer.recalcFontSize(mpMTag);
    setUpdateDraw();
}

void cGUIObjMessage::updateDrawMTagChar(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag) {
    nGUI::MTAG::CHAR& ch = pMTag->ch;
    if (ch.pt == nullptr) {
        return;
    }
    rGUIFont::CHAR* pChar = static_cast<rGUIFont::CHAR*>(ch.pt);
    nDraw::Texture* pTexture = state.pFont->getTexture(pChar->textureIndex);
    nGUI::MTAG* pDrawMTag = state.searchDrawMTag(state.pDrawSearchTopMTag, pTexture);
    if (pDrawMTag == nullptr) {
        return;
    }
    nGUI::MTAG::DRAW& dw = pDrawMTag->draw;
    u32 col = (pMTag->type == nGUI::MTAG::TYPE_ICON) ? state.iconColor : state.color;
    nGUI::VERTEX* pVertex = state.pVertex + dw.vertexPos + dw.vertexNum;
    if ((mAttr & ATTR_3D) != 0) {
        pVertex[0].x = ch.x;
        pVertex[0].y = -ch.y;
        pVertex[0].z = 0.0f;
        pVertex[0].u = pChar->u + 0.5f;
        pVertex[0].v = pChar->v + 0.5f;
        pVertex[0].color = col;
        pVertex[1].x = ch.x + ch.width;
        pVertex[1].y = -ch.y;
        pVertex[1].z = 0.0f;
        pVertex[1].u = pChar->u + pChar->tw - 0.5f;
        pVertex[1].v = pChar->v + 0.5f;
        pVertex[1].color = col;
        pVertex[2].x = ch.x;
        pVertex[2].y = -(ch.y + pMTag->height);
        pVertex[2].z = 0.0f;
        pVertex[2].u = pChar->u + 0.5f;
        pVertex[2].v = pChar->v + pChar->th - 0.5f;
        pVertex[2].color = col;
        pVertex[3].x = ch.x + ch.width;
        pVertex[3].y = -(ch.y + pMTag->height);
        pVertex[3].z = 0.0f;
        pVertex[3].u = pChar->u + pChar->tw - 0.5f;
        pVertex[3].v = pChar->v + pChar->th - 0.5f;
        pVertex[3].color = col;
    } else {
        pVertex[0].x = ch.x;
        pVertex[0].y = ch.y;
        pVertex[0].z = 0.0f;
        pVertex[0].u = pChar->u + 0.5f;
        pVertex[0].v = pChar->v + 0.5f;
        pVertex[0].color = col;
        pVertex[1].x = ch.x + ch.width;
        pVertex[1].y = ch.y;
        pVertex[1].z = 0.0f;
        pVertex[1].u = pChar->u + pChar->tw - 0.5f;
        pVertex[1].v = pChar->v + 0.5f;
        pVertex[1].color = col;
        pVertex[2].x = ch.x;
        pVertex[2].y = ch.y + pMTag->height;
        pVertex[2].z = 0.0f;
        pVertex[2].u = pChar->u + 0.5f;
        pVertex[2].v = pChar->v + pChar->th - 0.5f;
        pVertex[2].color = col;
        pVertex[3].x = ch.x + ch.width;
        pVertex[3].y = ch.y + pMTag->height;
        pVertex[3].z = 0.0f;
        pVertex[3].u = pChar->u + pChar->tw - 0.5f;
        pVertex[3].v = pChar->v + pChar->th - 0.5f;
        pVertex[3].color = col;
    }
    dw.charNum++;
    dw.vertexNum = dw.charNum * 4;
}

void cGUIObjMessage::updateDrawMTagExtend(nGUI::MessageDrawState& state, nGUI::MTAG* pMTag) {
}

void cGUIObjMessage::drawMTagExtend(nGUI::Draw& drawObj, nGUI::MTAG* pMTag) {
}

MtObject* cGUIObjText::MyDTI::newInstance() const {
    return new (16u) cGUIObjText;
}

void* cGUIObjText::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cGUIObjText::cGUIObjText() : mTextAttr(0u), mTypingSpeed(10.0f), mCondition(CONDITION_STOP), mTextCurrentFrame(0.0f), mDrawCharNum(0u), mpStartMTag(nullptr), mpNowMTag(nullptr) {
}

cGUIObjText::~cGUIObjText() {
}

MtUI* cGUIObjText::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGUIObjText::createProperty(MtPropertyList& s) {
    this->cGUIObjMessage::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "TypingSpeed", reinterpret_cast<MT_MFUNC>(&::cGUIObjText::getTypingSpeed), reinterpret_cast<MT_MFUNC>(&::cGUIObjText::setTypingSpeed), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "TypingEvent", reinterpret_cast<MT_MFUNC>(&::cGUIObjText::isTypingEvent), reinterpret_cast<MT_MFUNC>(&::cGUIObjText::setTypingEvent), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b73020 __attribute__((used)) = &cGUIObjText::getTypingSpeed;

bool cGUIObjText::isTypingEvent() const {
    return static_cast<bool>(mTextAttr & 1u);
}

static auto ddon_emit_0x01b73040 __attribute__((used)) = &cGUIObjText::setTypingEvent;

void cGUIObjText::setTypingSpeed(f32 speed) {
    mTypingSpeed = speed;
    mNowTypingSpeed = speed;
}

__attribute__((weak)) void cGUIObjText::play(f32 delta) {
    DDON_STUB("cGUIObjText::play")
    /* stub */
}

void cGUIObjText::executeMTag() {
    bool rubyRT = false;
    bool isSkip = false;
    if (mTextAttr & ATTR_REQ_PLAY_SKIP2) {
        isSkip = true;
        mTextAttr &= ~ATTR_REQ_PLAY_SKIP2;
    }
    while (mpNowMTag != nullptr) {
        switch (mpNowMTag->type) {
        case nGUI::MTAG::TYPE_SPEED:
            mNowTypingSpeed = mpNowMTag->speed.speed;
            break;
        case nGUI::MTAG::TYPE_CHAR:
        case nGUI::MTAG::TYPE_ICON:
        case nGUI::MTAG::TYPE_SPACE:
            if (!rubyRT) {
                if (mTextCurrentFrame >= mNowTypingSpeed || isSkip) {
                    mDrawCharNum++;
                    mTextCurrentFrame -= mNowTypingSpeed;
                    if (mpNowMTag->type == nGUI::MTAG::TYPE_CHAR && mpNowMTag->ch.pt != nullptr && isTypingCodeEvent()) {
                        rGUIFont::CHAR* pChar = static_cast<rGUIFont::CHAR*>(mpNowMTag->ch.pt);
                        getUnit()->callbackTextTypingCode(this, pChar->code);
                    }
                } else {
                    return;
                }
            }
            break;
        case nGUI::MTAG::TYPE_TIME:
            mTextCurrentFrame = 0.0f;
            setCondition(CONDITION_TIME);
            return;
        case nGUI::MTAG::TYPE_STAY:
            setCondition(CONDITION_STAY);
            return;
        case nGUI::MTAG::TYPE_PAGE:
            if (mpNowMTag != mpStartMTag) {
                setCondition(CONDITION_PAGE);
                return;
            }
            break;
        case nGUI::MTAG::TYPE_DISP:
            mTextCurrentFrame = 0.0f;
            setCondition(CONDITION_DISP);
            return;
        case nGUI::MTAG::TYPE_RUBY_RT:
            rubyRT = !(mpNowMTag->attr & nGUI::MTAG::ATTR_POP_END);
            break;
        case nGUI::MTAG::TYPE_EVENT:
            getUnit()->callbackTextEvent(mpNowMTag->event.type, mpNowMTag->event.param0, mpNowMTag->event.param1);
            break;
        case nGUI::MTAG::TYPE_EXTEND:
            if (mpNowMTag->attr & nGUI::MTAG::ATTR_DRAW) {
                if (mTextCurrentFrame >= mNowTypingSpeed || isSkip) {
                    mDrawCharNum++;
                    mTextCurrentFrame -= mNowTypingSpeed;
                } else {
                    return;
                }
            }
            executeMTagExtend(mpNowMTag->extend.pData);
            break;
        }
        if (mCondition != CONDITION_NORMAL) {
            return;
        }
        mpNowMTag = mpNowMTag->pNext;
    }
    setCondition(CONDITION_STOP);
}

void cGUIObjText::analyzeMessage(MT_CTSTR msg, u32 length, s32 pageIndex) {
    clearMessage();
    if (msg == nullptr) {
        return;
    }
    cGUIMessageAnalyzer analyzer(this, pageIndex);
    mpMTag = analyzer.analyze(msg, length);
    mMsgWidth = analyzer.getMessageWidth();
    mMsgHeight = analyzer.getMessageHeight();
    setDrawable(true);
    mpNowMTag = mpStartMTag = mpMTag;
    if (mCondition != CONDITION_NORMAL) {
        u32 oldCondition = mCondition;
        mCondition = CONDITION_NORMAL;
        if (getUnit() != nullptr) {
            getUnit()->callbackTextCondition(this, CONDITION_NORMAL, oldCondition);
        }
    }
    resetRequest();
    mTextCurrentFrame = 0.0f;
    mDrawCharNum = 0;
}

void cGUIObjText::analyzeGenderMessage(MT_CTSTR msg, nGUI::GENDER speakerGender, nGUI::GENDER listenerGender, u32 length) {
    clearMessage();
    if (msg == nullptr) {
        return;
    }
    cGUIMessageAnalyzer analyzer(this, -1);
    analyzer.setSpeakerGender(speakerGender);
    analyzer.setListenerGender(listenerGender);
    mpMTag = analyzer.analyze(msg, length);
    mMsgWidth = analyzer.getMessageWidth();
    mMsgHeight = analyzer.getMessageHeight();
    setDrawable(true);
    mpNowMTag = mpStartMTag = mpMTag;
    if (mCondition != CONDITION_NORMAL) {
        u32 oldCondition = mCondition;
        mCondition = CONDITION_NORMAL;
        if (getUnit() != nullptr) {
            getUnit()->callbackTextCondition(this, CONDITION_NORMAL, oldCondition);
        }
    }
    resetRequest();
    mTextCurrentFrame = 0.0f;
    mDrawCharNum = 0;
}

void cGUIObjText::clearMessage() {
    cGUIObjMessage::clearMessage();
    mpNowMTag = nullptr;
    mpStartMTag = nullptr;
    u32 old = mCondition;
    if (old != 0) {
        mCondition = 0;
        if (mpUnit != nullptr) {
            mpUnit->callbackTextCondition(this, 0, old);
        }
    }
    mTextAttr &= ~0xF00u;
    mTextCurrentFrame = 0.0f;
    mDrawCharNum = 0;
}

void cGUIObjText::executeMTagExtend(void* pData) {
}

const MtDTI& cGUIObject::getDTI() const {
    return cGUIObject::DTI;
}

bool cGUIObject::isDrawableStatic() const {
    return false;
}

u32 cGUIObject::getValidResolutionAdjust() const {
    return mParentResolutionAdjust;
}

bool cGUIObject::checkHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay) const {
    return false;
}

void* cGUIObject::memAlloc(u32 size) {
    return cGUIObject::getAllocator()->memAlloc(size, 16u);
}

void cGUIObject::memFree(void* p_addr) {
    cGUIObject::getAllocator()->memFree(p_addr);
}

const MtDTI& cGUIObj2D::getDTI() const {
    return cGUIObj2D::DTI;
}

const MtDTI& cGUIObjRoot::getDTI() const {
    return cGUIObjRoot::DTI;
}

const MtDTI& cGUIObjChildAnimationRoot::getDTI() const {
    return cGUIObjChildAnimationRoot::DTI;
}

bool cGUIObjChildAnimationRoot::isDrawableStatic() const {
    return true;
}

MtAABB cGUIObjChildAnimationRoot::calcBoundingBox() const {
    if (mpChildRoot != nullptr) {
        return mpChildRoot->getBoundingBox3D();
    } else {
        return MtAABB::Zero;
    }
}

void cGUIObjChildAnimationRoot::init() {
    if (mpChildRoot != nullptr) {
        mChildAnimCurrentFrame = 0.0f;
        mpChildRoot->msgInit();
    }
    mCurrentFrame = -1.0f;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 86)) | 2;
}

void cGUIObjChildAnimationRoot::initProperty() {
    if (mpChildRoot != nullptr) {
        mpChildRoot->initProperty();
    }
    if (mpObjectInfo->initParamNum == 0) {
        if (mpParent != nullptr) {
            mpParent->mAttr = mpParent->mAttr | 0x80000u;
        }
        return;
    }
    unsigned int i3 = 0;
    nGUI::INIT_PARAM* p8 = mpObjectInfo->pInitParam;
    do {
        nGUI::initProperty(static_cast<MtObject*>(this), p8);
        i3 += 1u;
        p8 += static_cast<int>(1);
    } while (i3 < mpObjectInfo->initParamNum);
    if (mpParent != nullptr) {
        mpParent->mAttr = mpParent->mAttr | 0x80000u;
    }
}

void cGUIObjChildAnimationRoot::draw(nGUI::Draw& drawObj) {
    if (mpChildRoot == nullptr) {
        return;
    }
    mpChildRoot->msgDraw(drawObj);
}

void cGUIObjChildAnimationRoot::calcMatrix(const MtMatrix& wmat) {
    this->cGUIObjNull::calcMatrix(wmat);
    if (mpChildRoot == nullptr) {
        return;
    }
    mpChildRoot->msgCalcMatrix(mMat, static_cast<bool>((mAttr & 0x20000u) >> 17));
}

bool cGUIObjChildAnimationRoot::checkHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay) const {
    if (mpChildRoot != nullptr) {
        return mpChildRoot->msgCheckHit(pt, ratio, pRay) != 0xFFFFFFFFu;
    } else {
        return false;
    }
}

const MtDTI& cGUIObjNull::getDTI() const {
    return cGUIObjNull::DTI;
}

const MtDTI& cGUIObjMessage::getDTI() const {
    return cGUIObjMessage::DTI;
}

bool cGUIObjMessage::isDrawableStatic() const {
    return true;
}

u32 cGUIObjMessage::getValidResolutionAdjust() const {
    if (mResolutionAdjust == 0) {
        return mParentResolutionAdjust;
    } else {
        return mResolutionAdjust;
    }
}

void cGUIObjMessage::setUpdateDraw() {
    mVertexObject.update = (sGUI::mpInstance)->mBufferBit;
    mFFVertexObject[0].update = (sGUI::mpInstance)->mBufferBit;
    mFFVertexObject[1].update = (sGUI::mpInstance)->mBufferBit;
}

nGUI::MTAG* cGUIObjMessage::getDrawStartMTag() const {
    return mpMTag;
}

nGUI::MTAG* cGUIObjMessage::getDrawEndMTag() const {
    return nullptr;
}

bool cGUIObjMessage::isPageEnd() const {
    return false;
}

const MtDTI& cGUIObjColorAdjust::getDTI() const {
    return cGUIObjColorAdjust::DTI;
}

bool cGUIObjColorAdjust::isDrawableStatic() const {
    return true;
}

const MtDTI& cGUIObjScissorMask::getDTI() const {
    return cGUIObjScissorMask::DTI;
}

bool cGUIObjScissorMask::isDrawableStatic() const {
    return true;
}

const MtDTI& cGUIObjPolygon::getDTI() const {
    return cGUIObjPolygon::DTI;
}

bool cGUIObjPolygon::isDrawableStatic() const {
    return true;
}

void cGUIObjPolygon::setUpdateDraw() {
    mVertexObject.update = (sGUI::mpInstance)->mBufferBit;
}

const MtDTI& cGUIObjTexture::getDTI() const {
    return cGUIObjTexture::DTI;
}

const MtDTI& cGUIObjTextureSet::getDTI() const {
    return cGUIObjTextureSet::DTI;
}

void cGUIObjTextureSet::setVertexColor(const MtColor& color) {
    mColor[0].rgba = color.rgba;
}

const MtDTI& cGUIObjText::getDTI() const {
    return cGUIObjText::DTI;
}

nGUI::MTAG* cGUIObjText::getDrawStartMTag() const {
    return mpStartMTag;
}

nGUI::MTAG* cGUIObjText::getDrawEndMTag() const {
    return mpNowMTag;
}

bool cGUIObjText::isPageEnd() const {
    return true;
}

inline cGUIObject::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIObject::MyDTI cGUIObject::DTI("cGUIObject", &::MtObject::DTI, 160ul, 0u, 1u);

inline cGUIObjRoot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIObjRoot::MyDTI cGUIObjRoot::DTI("cGUIObjRoot", &::cGUIObject::DTI, 240ul, 0u, 2u);

inline cGUIObjColorAdjust::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIObjColorAdjust::MyDTI cGUIObjColorAdjust::DTI("cGUIObjColorAdjust", &::cGUIObject::DTI, 192ul, 0u, 0u);

inline cGUIObj2D::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIObj2D::MyDTI cGUIObj2D::DTI("cGUIObj2D", &::cGUIObject::DTI, 208ul, 0u, 1u);

inline cGUIObjScissorMask::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIObjScissorMask::MyDTI cGUIObjScissorMask::DTI("cGUIObjScissorMask", &::cGUIObj2D::DTI, 240ul, 0u, 0u);

inline cGUIObjNull::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIObjNull::MyDTI cGUIObjNull::DTI("cGUIObjNull", &::cGUIObj2D::DTI, 224ul, 0u, 0u);

inline cGUIObjChildAnimationRoot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIObjChildAnimationRoot::MyDTI cGUIObjChildAnimationRoot::DTI("cGUIObjChildAnimationRoot", &::cGUIObjNull::DTI, 256ul, 0u, 2u);

inline cGUIObjPolygon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIObjPolygon::MyDTI cGUIObjPolygon::DTI("cGUIObjPolygon", &::cGUIObj2D::DTI, 256ul, 0u, 0u);

inline cGUIObjTexture::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIObjTexture::MyDTI cGUIObjTexture::DTI("cGUIObjTexture", &::cGUIObjPolygon::DTI, 320ul, 0u, 0u);

inline cGUIObjTextureSet::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIObjTextureSet::MyDTI cGUIObjTextureSet::DTI("cGUIObjTextureSet", &::cGUIObjTexture::DTI, 352ul, 0u, 0u);

inline cGUIObjMessage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIObjMessage::MyDTI cGUIObjMessage::DTI("cGUIObjMessage", &::cGUIObj2D::DTI, 464ul, 0u, 0u);

inline cGUIObjText::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIObjText::MyDTI cGUIObjText::DTI("cGUIObjText", &::cGUIObjMessage::DTI, 496ul, 0u, 0u);

inline bool cGUIObj2D::checkHitLine(const MtVector3* pLine, u32 lineNum, const MtVector3& pt) const {
    f32 total = 0.0f;
    for (u32 i = 0; i < lineNum; i++) {
        const u32 next = (i + 1 == lineNum) ? 0 : i + 1;
        const MtVector3 edge = pLine[next] - pLine[i];
        if (edge.lengthSq() <= 0.0f) {
            return false;
        }
        const f32 dot = edge.innerProduct(pt - pLine[i]);
        if (dot < 0.0f) {
            return false;
        }
        total += dot;
    }
    return total > 1.1920929e-07f;
}

inline void* cGUIObjColorAdjust::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cGUIObjColorAdjust::DTI)->memAlloc(sz, align, ::cGUIObjColorAdjust::DTI.::MtDTI::mID);
}

inline rGUIMessage* cGUIObjMessage::getMessageResource() const {
    if (mpResource != nullptr) {
        nGUI::MESSAGE* pMessage = mpResource->getMessageFromId(mMessageId);
        if (pMessage != nullptr) {
            return static_cast<rGUIMessage*>(pMessage->pMessage);
        }
    }
    return nullptr;
}

inline void* cGUIObjMessage::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cGUIObjMessage::DTI)->memAlloc(sz, align, ::cGUIObjMessage::DTI.getID());
}

inline void* cGUIObjNull::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cGUIObjNull::DTI)->memAlloc(sz, align, ::cGUIObjNull::DTI.::MtDTI::mID);
}

inline void cGUIObjRoot::createDrawList() {
    nGUI::DRAW_LIST* pList = mpDrawList;
    cGUIObject* pCurrent = mpChild;
    if (pCurrent == nullptr) {
        pList->type = nGUI::DRAW_LIST::TYPE_END;
        return;
    }
    bool backParent = false;
    do {
        if (backParent) {
            if (pCurrent->isDrawable()) {
                pList->type = nGUI::DRAW_LIST::TYPE_DRAW_END;
                pList->pObject = pCurrent;
                ++pList;
            }
            if (pCurrent->mpNext != nullptr) {
                pCurrent = pCurrent->mpNext;
                backParent = false;
            } else {
                pCurrent = pCurrent->mpParent;
            }
        } else {
            if (pCurrent->isVisible()) {
                if (pCurrent->isDrawable()) {
                    pList->type = nGUI::DRAW_LIST::TYPE_DRAW_BEGIN;
                    pList->pObject = pCurrent;
                    ++pList;
                }
                if (pCurrent->mpChild != nullptr) {
                    pCurrent = pCurrent->mpChild;
                    continue;
                }
                if (pCurrent->isDrawable()) {
                    pList->type = nGUI::DRAW_LIST::TYPE_DRAW_END;
                    pList->pObject = pCurrent;
                    ++pList;
                }
            }
            if (pCurrent->mpNext != nullptr) {
                pCurrent = pCurrent->mpNext;
            } else {
                pCurrent = pCurrent->mpParent;
                backParent = true;
            }
        }
    } while (pCurrent != this);
    pList->type = nGUI::DRAW_LIST::TYPE_END;
}

inline void* cGUIObjRoot::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cGUIObjRoot::DTI)->memAlloc(sz, align, ::cGUIObjRoot::DTI.::MtDTI::mID);
}

inline void cGUIObjScissorMask::calcScissorMask(MtRect& rect) const {
    MtVector3 pos[4];
    calcBoundingPosition(pos, MtFloat2(static_cast<f32>(mSize.w), static_cast<f32>(mSize.h)), 1.0f);
    rect.l = rect.r = static_cast<s32>(pos[0].x);
    rect.t = rect.b = static_cast<s32>(pos[0].y);
    for (u32 i = 1; i < 4; i++) {
        rect.l = std::min(static_cast<s32>(pos[i].x), rect.l);
        rect.t = std::min(static_cast<s32>(pos[i].y), rect.t);
        rect.r = std::max(static_cast<s32>(pos[i].x), rect.r);
        rect.b = std::max(static_cast<s32>(pos[i].y), rect.b);
    }
}

inline void* cGUIObjText::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cGUIObjText::DTI)->memAlloc(sz, align, ::cGUIObjText::DTI.getID());
}

inline void cGUIObjText::setCondition(u32 v) {
    if (mCondition != v) {
        u32 oldCondition = mCondition;
        mCondition = v;
        if (getUnit() != nullptr) {
            getUnit()->callbackTextCondition(this, v, oldCondition);
        }
    }
}

inline void cGUIObjTexture::updateSamplerState() {
    if (mpUnit == nullptr) {
        return;
    }
    if (mpUnit->isForceSamplerLinear(this)) {
        const u32 oldState = mSamplerState;
        u32 state = oldState;
        switch (oldState) {
        case nGUI::SamplerState::SAMPLER_WrapPoint:
            state = nGUI::SamplerState::SAMPLER_WrapLinear;
            break;
        case nGUI::SamplerState::SAMPLER_ClampPoint:
            state = nGUI::SamplerState::SAMPLER_ClampLinear;
            break;
        }
        if (state != oldState) {
            mSamplerState = state;
            setUpdateDraw();
            mOldSamplerState = oldState;
            mSamplerChangeFlag = 1;
        }
    } else if (mSamplerChangeFlag) {
        setSamplerState(mOldSamplerState);
        mSamplerChangeFlag = 0;
    }
}

inline void cGUIObjTextureSet::operator delete(void* p_addr) {
    // unproven
    ::MtMemoryAllocator::getAllocator(::cGUIObjTextureSet::DTI)->memFree(p_addr);
}

inline void* cGUIObjTextureSet::operator new(size_t sz, u32 align) {
    // unproven
    return ::cGUIObjTextureSet::getAllocator()->memAlloc(sz, align, ::cGUIObjTextureSet::DTI.getID());
}

inline cGUIObject::cGUIObject() : mId(static_cast<u32>(-1)), mCurrentFrame(-1.0f), mFrameCount(0), mLoopStartFrame(0), mPriority(0), mParentResolutionAdjust(1), mAnimateParamNum(0), mpParamWork(nullptr), mpChild(nullptr), mpNext(nullptr), mpParent(nullptr), mpUnit(nullptr), mpResource(nullptr), mpObjectInfo(nullptr) {
    mMat = MtMatrix::Identity;
    mAttr = ATTR_VISIBLE | ATTR_UPDATE_MATRIX | ATTR_UPDATE_PRIORITY;
    mDeleteChild = true;
}

inline cGUIObjRoot* cGUIObject::getRoot() {
    cGUIObject* pObj = this;
    do {
        if (pObj->isKindOf(cGUIObjRoot::DTI)) {
            return static_cast<cGUIObjRoot*>(pObj);
        }
        pObj = pObj->mpParent;
    } while (pObj != nullptr);
    return nullptr;
}


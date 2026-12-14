// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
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
#include "cDraw.h"
#include "cGUIInstance.h"
#include "cGUIObject.h"
#include "cGUIVariable.h"
#include "cResource.h"
#include "cUnit.h"
#include "nDrawConstantTable.h"
#include "nGUI.h"
#include "nGUIDraw.h"
#include "rGUI.h"
#include "sCamera.h"
#include "sGUI.h"
#include "sMain.h"
#include "uCoord.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void uGUI::usage() {
}

const MtDTI& uGUI::getDTI() const {
    return uGUI::DTI;
}

__attribute__((noinline)) uGUI::~uGUI() {
    DDON_STUB("uGUI::~uGUI")
    /* stub */
}

__attribute__((weak)) void uGUI::setup() {
}

__attribute__((weak)) void uGUI::move() {
}

void uGUI::moveAfter() {
    play((mDeltaTime * mFramerate) / (sMain::mpInstance)->mFps);
}

__attribute__((weak)) void uGUI::draw(cDraw* pDraw) {
    DDON_STUB("uGUI::draw")
    /* stub */
}

__attribute__((weak)) void uGUI::draw3D(nGUI::Draw& drawObj) {
    DDON_STUB("uGUI::draw3D")
    /* stub */
}

__attribute__((weak)) void uGUI::draw2D(nGUI::Draw& drawObj) {
    DDON_STUB("uGUI::draw2D")
    /* stub */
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

MT_CTSTR uGUI::getName() {
    // Approximate from the ELF
    rGUI* v0_0 = mpResource;
    unsigned int i0_1;
    int v0_3;
    if (v0_0 == nullptr) {
        return this->cUnit::getName();
    } else {
        i0_1 = 0;
        v0_3 = 0;
    }
    for (;;) {
        if (v0_0->mPath[i0_1] == 0) {
            break;
        } else {
            if (v0_0->mPath[i0_1] == 92) {
                v0_3 = static_cast<int>(i0_1 + 1u);
            }
            i0_1 = i0_1 + 1u;
        }
    }
    return &v0_0->mPath[v0_3];
}

__attribute__((weak)) void uGUI::setResource(rGUI* pResource) {
    DDON_STUB("uGUI::setResource")
    /* stub */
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

static auto ddon_emit_0x01b61a30 __attribute__((used)) = &uGUI::getResource;

bool uGUI::isPlay() const {
    // Approximate from the ELF
    return static_cast<bool>(mAttr & 1u);
}

void uGUI::setPlay(bool v) {
    // Approximate from the ELF
    if (mpInstanceRoot != nullptr) {
        if (v) {
            if ((mAttr & 1u) == 0) {
                mPlayTime = 0.0f;
                mPlayTimeOld = 0.0f;
                mFlowFrame = 0.0f;
                mFlowFrameOld = -1.0f;
                mStackCount = 0;
                if (mpResource != nullptr) {
                    mpPlayingFlow = mpResource->mpHeader->startFlowAdrs;
                    if (((mAttr >> 8) & 16u) == 0) {
                        initInstance(static_cast<cGUIInstance*>(mpInstanceRoot));
                    }
                }
            }
            mAttr = mAttr | 1u;
        } else {
            mpPlayingFlow = nullptr;
            mAttr = mAttr & 0xFFFFEFFEu;
        }
    } else {
        mAttr = mAttr & 0xFFFFFFFEu;
    }
}

bool uGUI::isWait() const {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 832)) & 2) >> 1);
}

static auto ddon_emit_0x01b61ac0 __attribute__((used)) = &uGUI::setWait;

static auto ddon_emit_0x01b61a40 __attribute__((used)) = &uGUI::setVirtualScreen;

bool uGUI::isVirtualScreen() const {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 832)) & 4) >> 2);
}

static auto ddon_emit_0x01b61a70 __attribute__((used)) = &uGUI::setUseViewInstance;

bool uGUI::isUseViewInstance() const {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 832)) & 8) >> 3);
}

static auto ddon_emit_0x01b61a90 __attribute__((used)) = &uGUI::setManual3DPriority;

bool uGUI::isManual3DPriority() const {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 834)) & 16) >> 4);
}

static auto ddon_emit_0x01b61b40 __attribute__((used)) = &uGUI::setDrawStencil;

bool uGUI::isDrawStencil() const {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 832)) & 16) >> 4);
}

static auto ddon_emit_0x01b61b60 __attribute__((used)) = &uGUI::setStencilRef;

u8 uGUI::getStencilRef() const {
    // Approximate from the ELF
    return static_cast<u8>(mStencilRef);
}

static auto ddon_emit_0x01b61af0 __attribute__((used)) = &uGUI::setPriority;

static auto ddon_emit_0x01b61ae0 __attribute__((used)) = &uGUI::getPriority;

static auto ddon_emit_0x01b61b20 __attribute__((used)) = &uGUI::setScreenLayer;

static auto ddon_emit_0x01b61b10 __attribute__((used)) = &uGUI::getScreenLayer;

cGUIVariable* uGUI::getVariable(u32 id) const {
    // Approximate from the ELF
    if (mVariableArray.mLength != 0) {
        u32 i = 0;
        do {
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mVariableArray.mpArray[i]) + 8)) == id) {
                return static_cast<cGUIVariable*>(mVariableArray.mpArray[i]);
            }
            i += 1u;
        } while (i < mVariableArray.mLength);
    }
    return nullptr;
}

cGUIVariable* uGUI::getVariableFromName(MT_CTSTR pName) const {
    // Approximate from the ELF
    u32 v0_8 = mVariableArray.mLength;
    MtObject* f0;
    if (v0_8 == 0) {
        f0 = nullptr;
    } else {
        MtObject* * v0_9 = mVariableArray.mpArray;
        for (u32 i = 0;;) {
            MtObject* t0 = v0_9[i];
            if (strcmp(reinterpret_cast<const char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 16)), pName) != 0) {
                if ((i + 1u) < v0_8) {
                    i = i + 1u;
                } else {
                    break;
                }
            } else {
                f0 = t0;
                return static_cast<cGUIVariable*>(f0);
            }
        }
        f0 = nullptr;
    }
    return static_cast<cGUIVariable*>(f0);
}

__attribute__((weak)) bool uGUI::isHitInstance(cGUIInstance* pInstance, const MtVector3& pt, f32 ratio) const {
    DDON_STUB("uGUI::isHitInstance")
    return {};
}

__attribute__((weak)) void uGUI::clear() {
    DDON_STUB("uGUI::clear")
    /* stub */
}

__attribute__((weak)) void uGUI::calcMatrix(const MtRect& viewport) {
    DDON_STUB("uGUI::calcMatrix")
    /* stub */
}

__attribute__((weak)) void uGUI::play(f32 delta) {
    DDON_STUB("uGUI::play")
    /* stub */
}

nGUI::FLOW* uGUI::getFlow(const u32 id) const {
    // Approximate from the ELF
    if (mpResource != nullptr) {
        u32 v0_0 = mpResource->mpHeader->flowNum;
        if (v0_0 != 0) {
            unsigned int i0_1 = 0;
            for (nGUI::FLOW* p0_2 = mpResource->mpHeader->pFlow;;) {
                if (p0_2->id == id) {
                    return p0_2;
                } else {
                    if ((i0_1 + 1u) < v0_0) {
                        i0_1 += 1u;
                        p0_2 += 1;
                    } else {
                        break;
                    }
                }
            }
        }
    }
    return nullptr;
}

cGUIVariable* uGUI::createVariable(const MtDTI& dti) {
    // Approximate from the ELF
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
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 12) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 12)) | 1;
            u32 t1 = mVariableId;
            mVariableId = t1 + 1u;
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t0) + 8) = t1;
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

void* uGUI::memAlloc(u32 size) {
    return uGUI::getAllocator()->memAlloc(size, 16u);
}

void uGUI::memFree(void* p_addr) {
    uGUI::getAllocator()->memFree(p_addr);
}

void uGUI::updateResolutionAdjustScale(const MtSize& defaultSize, const MtSize& viewSize) {
    // Approximate from the ELF
    unsigned int i0_0 = 0;
    MtVector2* p0_2 = &mResolutionAdjustScale[0];
    float v0_3 = static_cast<float>(viewSize.w) / static_cast<float>(defaultSize.w);
    float v0_4 = static_cast<float>(viewSize.h) / static_cast<float>(defaultSize.h);
    float v0_5 = !((static_cast<float>(viewSize.w) / static_cast<float>(defaultSize.w)) > (static_cast<float>(viewSize.h) / static_cast<float>(defaultSize.h))) ? (static_cast<float>(viewSize.w) / static_cast<float>(defaultSize.w)) : (static_cast<float>(viewSize.h) / static_cast<float>(defaultSize.h));
    float v0_6 = !((static_cast<float>(viewSize.h) / static_cast<float>(defaultSize.h)) > (static_cast<float>(viewSize.w) / static_cast<float>(defaultSize.w))) ? (static_cast<float>(viewSize.w) / static_cast<float>(defaultSize.w)) : (static_cast<float>(viewSize.h) / static_cast<float>(defaultSize.h));
    float v0_7 = !((!((static_cast<float>(viewSize.w) / static_cast<float>(defaultSize.w)) > (static_cast<float>(viewSize.h) / static_cast<float>(defaultSize.h))) ? (static_cast<float>(viewSize.w) / static_cast<float>(defaultSize.w)) : (static_cast<float>(viewSize.h) / static_cast<float>(defaultSize.h))) > 1.0f) ? (!((static_cast<float>(viewSize.w) / static_cast<float>(defaultSize.w)) > (static_cast<float>(viewSize.h) / static_cast<float>(defaultSize.h))) ? (static_cast<float>(viewSize.w) / static_cast<float>(defaultSize.w)) : (static_cast<float>(viewSize.h) / static_cast<float>(defaultSize.h))) : 1.0f;
    float v0_8 = !(1.0f > (!((static_cast<float>(viewSize.h) / static_cast<float>(defaultSize.h)) > (static_cast<float>(viewSize.w) / static_cast<float>(defaultSize.w))) ? (static_cast<float>(viewSize.w) / static_cast<float>(defaultSize.w)) : (static_cast<float>(viewSize.h) / static_cast<float>(defaultSize.h)))) ? (!((static_cast<float>(viewSize.h) / static_cast<float>(defaultSize.h)) > (static_cast<float>(viewSize.w) / static_cast<float>(defaultSize.w))) ? (static_cast<float>(viewSize.w) / static_cast<float>(defaultSize.w)) : (static_cast<float>(viewSize.h) / static_cast<float>(defaultSize.h))) : 1.0f;
    float v0_10 = !(1.0f > (!((static_cast<float>(viewSize.w) / static_cast<float>(defaultSize.w)) > (static_cast<float>(viewSize.h) / static_cast<float>(defaultSize.h))) ? (static_cast<float>(viewSize.w) / static_cast<float>(defaultSize.w)) : (static_cast<float>(viewSize.h) / static_cast<float>(defaultSize.h)))) ? (!((static_cast<float>(viewSize.w) / static_cast<float>(defaultSize.w)) > (static_cast<float>(viewSize.h) / static_cast<float>(defaultSize.h))) ? (static_cast<float>(viewSize.w) / static_cast<float>(defaultSize.w)) : (static_cast<float>(viewSize.h) / static_cast<float>(defaultSize.h))) : 1.0f;
    float v0_11 = !((!((static_cast<float>(viewSize.h) / static_cast<float>(defaultSize.h)) > (static_cast<float>(viewSize.w) / static_cast<float>(defaultSize.w))) ? (static_cast<float>(viewSize.w) / static_cast<float>(defaultSize.w)) : (static_cast<float>(viewSize.h) / static_cast<float>(defaultSize.h))) > 1.0f) ? (!((static_cast<float>(viewSize.h) / static_cast<float>(defaultSize.h)) > (static_cast<float>(viewSize.w) / static_cast<float>(defaultSize.w))) ? (static_cast<float>(viewSize.w) / static_cast<float>(defaultSize.w)) : (static_cast<float>(viewSize.h) / static_cast<float>(defaultSize.h))) : 1.0f;
    float v0_12 = !(1.0f > (static_cast<float>(viewSize.w) / static_cast<float>(defaultSize.w))) ? (static_cast<float>(viewSize.w) / static_cast<float>(defaultSize.w)) : 1.0f;
    float v0_13 = !(1.0f > (static_cast<float>(viewSize.h) / static_cast<float>(defaultSize.h))) ? (static_cast<float>(viewSize.h) / static_cast<float>(defaultSize.h)) : 1.0f;
    float v0_14 = !((static_cast<float>(viewSize.w) / static_cast<float>(defaultSize.w)) > 1.0f) ? (static_cast<float>(viewSize.w) / static_cast<float>(defaultSize.w)) : 1.0f;
    for (float v0_15 = !((static_cast<float>(viewSize.h) / static_cast<float>(defaultSize.h)) > 1.0f) ? (static_cast<float>(viewSize.h) / static_cast<float>(defaultSize.h)) : 1.0f;;) {
        switch (i0_0 - 2u) {
            case 0:
            {
                p0_2->x = v0_3;
                p0_2->y = v0_4;
                i0_0 += 1u;
                p0_2 += 1;
                break;
            }
            case 1:
            {
                p0_2->x = v0_12;
                p0_2->y = v0_13;
                i0_0 += 1u;
                p0_2 += 1;
                break;
            }
            case 2:
            {
                p0_2->x = v0_14;
                p0_2->y = v0_15;
                i0_0 += 1u;
                p0_2 += 1;
                break;
            }
            case 3:
            {
                p0_2->y = v0_5;
                p0_2->x = p0_2->y;
                i0_0 += 1u;
                p0_2 += 1;
                break;
            }
            case 4:
            {
                p0_2->y = v0_10;
                p0_2->x = p0_2->y;
                i0_0 += 1u;
                p0_2 += 1;
                break;
            }
            case 5:
            {
                p0_2->y = v0_7;
                p0_2->x = p0_2->y;
                i0_0 += 1u;
                p0_2 += 1;
                break;
            }
            case 6:
            {
                p0_2->y = v0_6;
                p0_2->x = p0_2->y;
                i0_0 += 1u;
                p0_2 += 1;
                break;
            }
            case 7:
            {
                p0_2->y = v0_8;
                p0_2->x = p0_2->y;
                i0_0 += 1u;
                p0_2 += 1;
                break;
            }
            case 8:
            {
                p0_2->y = v0_11;
                p0_2->x = p0_2->y;
                return;
            }
            default:
            {
                p0_2->x = MtVector2::One.x;
                p0_2->y = MtVector2::One.y;
                if ((i0_0 + 1u) == 11) {
                    goto loop_f04854_end;
                } else {
                    i0_0 += 1u;
                    p0_2 += 1;
                }
                break;
            }
        }
    }
    loop_f04854_end:;
}

cGUIInstance* uGUI::getInstance(const u32 id, bool isAssert) const {
    if (mpInstanceRoot != nullptr) {
        return mpInstanceRoot->getInstanceFromId(id);
    } else {
        return nullptr;
    }
}

cGUIInstance* uGUI::getInstanceFromName(MT_CTSTR name) const {
    // Approximate from the ELF
    if (mpResource != nullptr) {
        u32 v0_8 = mpResource->mpHeader->instanceNum;
        if (v0_8 != 0) {
            unsigned int i0_3 = 0;
            for (nGUI::INSTANCE* pInstance = mpResource->mpHeader->pInstance;;) {
                if (strcmp(pInstance->pName, name) == 0) {
                    if (mpInstanceRoot != nullptr) {
                        return mpInstanceRoot->getInstanceFromId(pInstance->id);
                    } else {
                        return nullptr;
                    }
                } else {
                    if ((i0_3 + 1u) < v0_8) {
                        i0_3 += 1u;
                        pInstance += 1;
                    } else {
                        break;
                    }
                }
            }
        }
    }
    return nullptr;
}

bool uGUI::isForceSamplerLinear(cGUIObject* pObj) const {
    return false;
}

void uGUI::deleteInstance(cGUIInstance* pInstance) {
    // Approximate from the ELF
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

__attribute__((weak)) cGUIInstance* uGUI::duplicateInstance(cGUIInstance* pInstance) {
    DDON_STUB("uGUI::duplicateInstance")
    return nullptr;
}

cGUIInstance* uGUI::getParentInstance(cGUIInstance* pInstance) const {
    return pInstance->mpParent;
}

void uGUI::updateInstanceMatrix(cGUIInstance* pInstance) {
    // Approximate from the ELF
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

__attribute__((weak)) cGUIObject* uGUI::allocGUIObject(const MtDTI* pdti) {
    DDON_STUB("uGUI::allocGUIObject")
    return nullptr;
}

__attribute__((weak)) void* uGUI::allocBufferForDuplicateInstance(u32 AllocSize) {
    DDON_STUB("uGUI::allocBufferForDuplicateInstance")
    return nullptr;
}

__attribute__((weak)) bool uGUI::deleteDuplicateInstance(cGUIInstance* pInstance) {
    DDON_STUB("uGUI::deleteDuplicateInstance")
    return {};
}

__attribute__((weak)) bool uGUI::isEndFlowAnimation(bool checkAnimationInstance) const {
    DDON_STUB("uGUI::isEndFlowAnimation")
    return {};
}

__attribute__((weak)) bool uGUI::isEndAnimation(cGUIInstance* pInstance) const {
    DDON_STUB("uGUI::isEndAnimation")
    return {};
}

__attribute__((weak)) void uGUI::evChangeFlow(const nGUI::FLOW* pNewFlow, const nGUI::FLOW* pNowFlow) {
}

__attribute__((weak)) void uGUI::evEnd() {
}

__attribute__((weak)) bool uGUI::setPlayingFlow(const nGUI::FLOW* pFlow, bool callEvent) {
    DDON_STUB("uGUI::setPlayingFlow")
    return {};
}

nGUI::FLOW* uGUI::getPlayingFlow() const {
    return mpPlayingFlow;
}

bool uGUI::moveFlowStart(const nGUI::FLOW* pFlow) {
    // Approximate from the ELF
    return setPlayingFlow(reinterpret_cast<const nGUI::FLOW*>(*reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(pFlow) + 24)), true);
}

bool uGUI::moveFlowEnd(const nGUI::FLOW* pFlow) {
    // Approximate from the ELF
    if (mStackCount != 0) {
        if (setPlayingFlow(reinterpret_cast<const nGUI::FLOW*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mpStack[mStackCount - 1u]) + 24)) + 8)), true)) {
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
    // Approximate from the ELF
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
    // Approximate from the ELF
    nGUI::PROCESS_WORK* t0 = mpProcessWork;
    const unsigned int t1 = *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(pFlow) + 24);
    nGUI::FLOW_PROCESS* pProcess = t0[t1].pFlow;
    u32 t2 = mAttr;
    mAttr = t2 & 0xFFFFDFFFu;
    nGUI::PROCESS_WORK* pProcessWork;
    if (((t2 >> 8) & 2u) != 0) {
        doAnimation(&t0[t1], false);
        pProcessWork = &t0[t1];
    } else {
        mAttr = t2 | 8192u;
        u32 t3 = pProcess->actionNum;
        if (t3 != 0) {
            nGUI::ACTION* pAction = pProcess->actionAdrs;
            unsigned int i0_3 = 0;
            for (nGUI::ACTION* p0_9 = pAction;;) {
                doAction(p0_9);
                if ((i0_3 + 1u) < pProcess->actionNum) {
                    i0_3 += 1u;
                    p0_9 += 1;
                } else {
                    break;
                }
            }
        }
        if (mpResource->mpHeader->instExeParamNum != 0) {
            nGUI::PARAM_WORK* pParamWork = mpInstExeParam;
            for (unsigned int i2_9 = 0;;) {
                const u32 t4 = pFlow->id;
                float t5 = -1.0f;
                nGUI::playProperty(static_cast<float>(t4), t5, pParamWork, true);
                if ((i2_9 + 1u) < mpResource->mpHeader->instExeParamNum) {
                    pParamWork += 1;
                    i2_9 += 1u;
                } else {
                    break;
                }
            }
        }
        if (pProcess->endConditionType != 3) {
            pProcessWork = &t0[t1];
        } else {
            u32 v4_0 = mVariableArray.mLength;
            if (v4_0 == 0) {
                pProcessWork = &t0[t1];
            } else {
                u32 v4_1 = pProcess->endConditionParam;
                MtObject* * v4_2 = mVariableArray.mpArray;
                pProcessWork = &t0[t1];
                for (unsigned int i4_4 = 0;;) {
                    cGUIVariable* pVariable = static_cast<cGUIVariable*>(v4_2[i4_4]);
                    u32 t6 = pVariable->mId;
                    if (t6 != v4_1) {
                        if ((i4_4 + 1u) < v4_0) {
                            i4_4 = i4_4 + 1u;
                        } else {
                            break;
                        }
                    } else {
                        if (pVariable != nullptr) {
                            s32 t7 = pVariable->getS32();
                            mProcessVariable = t7;
                        }
                        break;
                    }
                }
            }
        }
        doAnimation(pProcessWork, true);
        unsigned char t8 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 833);
        mAttr = mAttr | 512u;
    }
    if (doEndCondition(pProcessWork)) {
        nGUI::FLOW* t10 = pProcess->nextAdrs;
        bool t11 = setPlayingFlow(t10, true);
        return t11;
    } else {
        return false;
    }
}

__attribute__((weak)) void uGUI::doAction(const nGUI::ACTION* pAction) {
    DDON_STUB("uGUI::doAction")
    /* stub */
}

void uGUI::doAnimation(const nGUI::PROCESS_WORK* pProcess, bool forcePlay) {
    // Approximate from the ELF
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

__attribute__((weak)) bool uGUI::doEndCondition(const nGUI::PROCESS_WORK* pProcess) {
    DDON_STUB("uGUI::doEndCondition")
    return {};
}

__attribute__((weak)) bool uGUI::isAnimationEnd(const cGUIInstance* pInstance) {
    DDON_STUB("uGUI::isAnimationEnd")
    return {};
}

bool uGUI::moveFlowInput(const nGUI::FLOW* pFlow) {
    return false;
}

__attribute__((weak)) bool uGUI::moveFlowSwitch(const nGUI::FLOW* pFlow) {
    DDON_STUB("uGUI::moveFlowSwitch")
    return {};
}

__attribute__((weak)) bool uGUI::moveFlowFunction(const nGUI::FLOW* pFlow) {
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
    // Approximate from the ELF
    nGUI::FLOW* v1_1;
    if (id != 0xFFFFFFFFu) {
        if (mpResource != nullptr) {
            u32 v0_1 = mpResource->mpHeader->flowNum;
            if (v0_1 == 0) {
                return 0xFFFFFFFF;
            } else {
                nGUI::FLOW* p0_0 = mpResource->mpHeader->pFlow;
                for (unsigned int i0_2 = 0;;) {
                    if (p0_0->id != id) {
                        if ((i0_2 + 1u) >= v0_1) {
                            return 0xFFFFFFFF;
                        } else {
                            p0_0 += 1;
                            i0_2 += 1u;
                        }
                    } else {
                        v1_1 = p0_0;
                        break;
                    }
                }
            }
        } else {
            return 0xFFFFFFFF;
        }
    } else {
        v1_1 = getPlayingFlow();
    }
    if (v1_1 != nullptr) {
        if (v1_1->type == 2) {
            return mpProcessWork[*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v1_1) + 24)].pFlow->endConditionType;
        }
    }
    return 0xFFFFFFFF;
}

__attribute__((weak)) bool uGUI::checkSwitchCondition(const nGUI::SWITCH_CONDITION* const pCondition) {
    DDON_STUB("uGUI::checkSwitchCondition")
    return {};
}

inline uGUI::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUI::MyDTI uGUI::DTI("uGUI", &::uCoord::DTI, 1088ul, 0u, 0u);

MtObject* uGUI::MyDTI::newInstance() const {
    return new (16u) uGUI;
}

template MtTypedArray<cGUIInstance>::~MtTypedArray();

template MtTypedArray<cGUIObject>::~MtTypedArray();

template MtTypedArray<cGUIVariable>::~MtTypedArray();


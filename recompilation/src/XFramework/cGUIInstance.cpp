// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cGUIInstance.h"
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
#include "cDraw.h"
#include "cGUIObject.h"
#include "cGUIVariable.h"
#include "nGUI.h"
#include "nGUIDraw.h"
#include "rGUI.h"
#include "sCamera.h"
#include "uGUI.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cGUIInstAnimControl::getDTI() const {
    return cGUIInstAnimControl::DTI;
}

void* cGUIInstAnimControl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cGUIInstAnimControl::cGUIInstAnimControl() : mAnimSectionNum(0), mNowValue(-1), mSectionCurrentFrame(0.0f), mUseSequence(false), mpAnimSection(nullptr), mpNowAnimSection(nullptr) {
}

MtUI* cGUIInstAnimControl::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGUIInstAnimControl::createProperty(MtPropertyList& s) {
    this->cGUIInstAnimation::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Variable", reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimVariable::getVariableId), reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimVariable::setVariableId), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "UseSequence", reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimControl::isUseSequence), reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimControl::setUseSequence), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

__attribute__((weak)) void cGUIInstAnimControl::init() {
    DDON_STUB("cGUIInstAnimControl::init")
    /* stub */
}

bool cGUIInstAnimControl::isAnimationEnd() const {
    return mpNowAnimSection == nullptr;
}

__attribute__((weak)) void cGUIInstAnimControl::restart() {
    DDON_STUB("cGUIInstAnimControl::restart")
    /* stub */
}

void cGUIInstAnimControl::resetCurrentFrame() {
    restart();
}

void cGUIInstAnimControl::play(f32 delta) {
    if (mpVariable == nullptr) {
        return;
    }
    if (mUseSequence) {
        playSequence(delta);
    } else {
        playSection(delta);
    }
}

void cGUIInstAnimControl::setUseSequence(bool v) {
    mUseSequence = v;
}

bool cGUIInstAnimControl::isUseSequence() const {
    return mUseSequence;
}

__attribute__((weak)) void cGUIInstAnimControl::playSection(f32 delta) {
    DDON_STUB("cGUIInstAnimControl::playSection")
    /* stub */
}

__attribute__((weak)) void cGUIInstAnimControl::playSequence(f32 delta) {
    DDON_STUB("cGUIInstAnimControl::playSequence")
    /* stub */
}

__attribute__((weak)) void cGUIInstAnimControl::setExtendData(void* pData) {
    mAnimSectionNum = *static_cast<u32*>(pData);
    mpAnimSection = reinterpret_cast<nGUI::ANIM_SECTION*>(static_cast<u32*>(pData) + 1);
}

void cGUIInstAnimControl::copyExtendData(cGUIInstance* pInstance) {
    cGUIInstAnimControl* pDist = static_cast<cGUIInstAnimControl*>(pInstance);
    pDist->mAnimSectionNum = mAnimSectionNum;
    pDist->mpAnimSection = mpAnimSection;
}

inline cGUIInstAnimControl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIInstAnimControl::MyDTI cGUIInstAnimControl::DTI("cGUIInstAnimControl", &::cGUIInstAnimVariable::DTI, 320ul, 0u, 0u);

__attribute__((weak)) MtObject* cGUIInstAnimControl::MyDTI::newInstance() const {
    // workaround
    return new (MtMemoryAllocator::getAllocator(cGUIInstAnimControl::DTI)->memAlloc(sizeof(cGUIInstAnimControl), 16u, cGUIInstAnimControl::DTI.getID())) cGUIInstAnimControl;
}

const MtDTI& cGUIInstAnimVariable::getDTI() const {
    return cGUIInstAnimVariable::DTI;
}

void* cGUIInstAnimVariable::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cGUIInstAnimVariable::cGUIInstAnimVariable() : mVariableId(0xffffffff), mpVariable(nullptr) {
}

MtUI* cGUIInstAnimVariable::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGUIInstAnimVariable::createProperty(MtPropertyList& s) {
    this->cGUIInstAnimation::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Variable", reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimVariable::getVariableId), reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimVariable::setVariableId), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

__attribute__((weak)) void cGUIInstAnimVariable::init() {
    DDON_STUB("cGUIInstAnimVariable::init")
    /* stub */
}

void cGUIInstAnimVariable::setVariableId(u32 id) {
    mVariableId = id;
    mpVariable = nullptr;
    if (mpUnit == nullptr) {
        return;
    }
    mpVariable = mpUnit->getVariable(id);
}

static auto ddon_emit_0x01b71ad0 __attribute__((used)) = &cGUIInstAnimVariable::getVariableId;

bool cGUIInstAnimVariable::isAnimationEnd() const {
    return true;
}

__attribute__((weak)) void cGUIInstAnimVariable::play(f32 delta) {
    DDON_STUB("cGUIInstAnimVariable::play")
    /* stub */
}

inline cGUIInstAnimVariable::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIInstAnimVariable::MyDTI cGUIInstAnimVariable::DTI("cGUIInstAnimVariable", &::cGUIInstAnimation::DTI, 288ul, 0u, 0u);

__attribute__((weak)) MtObject* cGUIInstAnimVariable::MyDTI::newInstance() const {
    // workaround
    return new (MtMemoryAllocator::getAllocator(cGUIInstAnimVariable::DTI)->memAlloc(sizeof(cGUIInstAnimVariable), 16u, cGUIInstAnimVariable::DTI.getID())) cGUIInstAnimVariable;
}

cGUIInstAnimControl::~cGUIInstAnimControl() {
    // Approximate from the ELF
}

const MtDTI& cGUIInstAnimation::getDTI() const {
    return cGUIInstAnimation::DTI;
}

void* cGUIInstAnimation::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cGUIInstAnimation::cGUIInstAnimation() : mCurrentFrame(0.0f), mStopFrame(-1.0f), mMaskType(0), mBillboard(0), mFoundation(0), mSpeed(1.0f), mResourceId(0xffffffff), mAnimationId(0xffffffff), mpObject(nullptr), mpObjRoot(nullptr) {
    mAttr |= ATTR_PLAYABLE;
    mDeleteGUIObject = 1;
    mDelete_pObjectBuffer = 1;
}

cGUIInstAnimation::~cGUIInstAnimation() {
    DDON_STUB("cGUIInstAnimation::~cGUIInstAnimation")
    /* stub */
}

MtUI* cGUIInstAnimation::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

__attribute__((weak)) void cGUIInstAnimation::createProperty(MtPropertyList& s) {
    this->cGUIInstNull::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "ResourceId", reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::getResourceId), reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::setResourceId), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "AnimationId", reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::getAnimationId), reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::setAnimationId), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "SequenceId", reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::getSequenceId), reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::setSequenceId), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "Speed", reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::getSpeed), reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::setSpeed), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Mask", reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::getMaskType), reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::setMaskType), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Foundation", reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::isFoundation), reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::setFoundation), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Billboard", reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::getBillboard), reinterpret_cast<MT_MFUNC>(&::cGUIInstAnimation::setBillboard), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

void cGUIInstAnimation::createEventProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "Frame Reset", static_cast<MT_MFUNC>(&::cGUIInstAnimation::resetCurrentFrame), 10u);
}

void cGUIInstAnimation::init() {
    // Approximate from the ELF
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
    if (mpParent != nullptr) {
        mpParent->mAttr = mpParent->mAttr | 0x40000u;
    }
    if (mInitParamNum <= 0u) {
        mCurrentFrame = -1.0f;
        mStopFrame = -1.0f;
        if (mpObjRoot != nullptr) {
            mpObjRoot->msgInit();
        }
        return;
    }
    unsigned int i3 = 0;
    nGUI::INIT_PARAM* p8 = mpInitParam;
    do {
        nGUI::initProperty(static_cast<MtObject*>(this), p8);
        i3 += 1u;
        p8 += static_cast<int>(1);
    } while (i3 < mInitParamNum);
    mCurrentFrame = -1.0f;
    mStopFrame = -1.0f;
    if (mpObjRoot != nullptr) {
        mpObjRoot->msgInit();
    }
}

void cGUIInstAnimation::clear() {
    // Approximate from the ELF
    mAnimationId = 0xFFFFFFFF;
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 232)) >> 8) & 2u) != 0) {
        if (mpObjRoot != nullptr) {
            delete mpObjRoot;
            mpObjRoot = nullptr;
        }
    }
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 232)) >> 8) & 4u) != 0) {
        cGUIObject* * t0 = mpObject;
        if (t0 != nullptr) {
            MtMemoryAllocator::getAllocator(cGUIInstance::DTI)->memFree(static_cast<void*>(t0));
            mpObject = nullptr;
        }
    } else {
        mpObject = nullptr;
    }
}

static auto ddon_emit_0x01b718d0 __attribute__((used)) = &cGUIInstAnimation::setMaskType;

static auto ddon_emit_0x01b718c0 __attribute__((used)) = &cGUIInstAnimation::getMaskType;

static auto ddon_emit_0x01b718b0 __attribute__((used)) = &cGUIInstAnimation::setSpeed;

static auto ddon_emit_0x01b718a0 __attribute__((used)) = &cGUIInstAnimation::getSpeed;

static auto ddon_emit_0x01b71900 __attribute__((used)) = &cGUIInstAnimation::setFoundation;

static auto ddon_emit_0x01b718f0 __attribute__((used)) = &cGUIInstAnimation::isFoundation;

void cGUIInstAnimation::setResourceId(u32 id) {
    // Approximate from the ELF
    if (mResourceId == id) {
        return;
    }
    mResourceId = id;
    if (mpObjRoot == nullptr) {
        return;
    }
    u32 animationId = mAnimationId;
    if (animationId != 0xFFFFFFFFu) {
        if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 232)) >> 8) & 2u) != 0) {
            delete mpObjRoot;
            mpObjRoot = nullptr;
        }
        if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 232)) >> 8) & 4u) != 0) {
            cGUIObject* * t0 = mpObject;
            if (t0 != nullptr) {
                MtMemoryAllocator::getAllocator(cGUIInstance::DTI)->memFree(static_cast<void*>(t0));
                mpObject = nullptr;
            }
            mAnimationId = 0xFFFFFFFF;
            setAnimationId(animationId);
        } else {
            mAnimationId = 0xFFFFFFFF;
            setAnimationId(animationId);
        }
    } else {
        setAnimationId(animationId);
    }
}

static auto ddon_emit_0x01b71880 __attribute__((used)) = &cGUIInstAnimation::getResourceId;

__attribute__((weak)) void cGUIInstAnimation::setAnimationId(u32 id) {
    // Approximate from the ELF
    if (mAnimationId == id) {
        if (mpObjRoot != nullptr) {
            return;
        }
    }
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 232)) >> 8) & 2u) != 0) {
        if (mpObjRoot != nullptr) {
            delete mpObjRoot;
            mpObjRoot = nullptr;
        }
    }
    unsigned int v1_0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 232);
    if (((v1_0 >> 8) & 4u) != 0) {
        cGUIObject* * t0 = mpObject;
        if (t0 != nullptr) {
            MtMemoryAllocator::getAllocator(cGUIInstance::DTI)->memFree(static_cast<void*>(t0));
            mpObject = nullptr;
        }
    }
    mAnimationId = id;
    rGUI* pResource;
    if (id == 0xFFFFFFFFu) {
        return;
    } else {
        rGUI* v3_0 = mpResource;
        u32 v3_3 = mResourceId;
        if (v3_3 == 0xFFFFFFFFu) {
            pResource = v3_0;
        } else {
            if (v3_0 == nullptr) {
                return;
            } else {
                nGUI::GUIRESOURCE* v4_0 = v3_0->getGUIResourceFromId(v3_3);
                if (v4_0 == nullptr) {
                    return;
                }
                pResource = static_cast<rGUI*>(v4_0->pResource);
            }
        }
    }
    cGUIObjRoot* v6_0;
    if (pResource == nullptr) {
        return;
    } else {
        bool IsAllocByPlacementNew = false;
        v6_0 = cGUIInstAnimation::createAnimation(mpUnit, pResource, id, mpObject, IsAllocByPlacementNew);
        mpObjRoot = v6_0;
        unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 232);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 232) = static_cast<unsigned int>((static_cast<unsigned long>(!IsAllocByPlacementNew) * 1024) | static_cast<unsigned long>(t1 & 0xFFFFFBFFu));
        if (mpObjRoot == nullptr) {
            return;
        } else {
            if (mpUnit->mIsPlacementNewMode) {
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 232) = static_cast<unsigned int>(((static_cast<unsigned long>(!IsAllocByPlacementNew) * 1024) | static_cast<unsigned long>(t1 & 0xFFFFFBFFu)) & 0xFFFFFDFFul);
            }
        }
    }
    v6_0->setInstanceId(mId);
    if (mpObjRoot != nullptr) {
        mpObjRoot->setParentResolutionAdjust((((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 144)) >> 16) & 15u) == 0) ? ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 144)) >> 20) : ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 144)) >> 16)) & 15u);
    }
    return;
}

static auto ddon_emit_0x01b71890 __attribute__((used)) = &cGUIInstAnimation::getAnimationId;

__attribute__((weak)) cGUIObjRoot* cGUIInstAnimation::createAnimation(uGUI* pUnit, rGUI* pResource, u32 animationId, cGUIObject* * & pObjectTable, bool& IsAllocByPlacementNew) {
    DDON_STUB("cGUIInstAnimation::createAnimation")
    return nullptr;
}

void cGUIInstAnimation::setSequenceId(u32 id) {
    if (mpObjRoot == nullptr) {
        return;
    }
    if (mpObjRoot->mpPlayingSequence != nullptr) {
        if (mpObjRoot->mpPlayingSequence->id != id) {
            mpObjRoot->setSequenceId(id);
            mCurrentFrame = 0.0f;
        }
    } else {
        if (id != 0xFFFFFFFFu) {
            mpObjRoot->setSequenceId(id);
            mCurrentFrame = 0.0f;
        }
    }
}

u32 cGUIInstAnimation::getSequenceId() const {
    if (mpObjRoot != nullptr) {
        if (mpObjRoot->mpPlayingSequence != nullptr) {
            return mpObjRoot->mpPlayingSequence->id;
        } else {
            return 0xFFFFFFFF;
        }
    } else {
        return 1;
    }
}

void cGUIInstAnimation::setBillboard(u32 type) {
    // Approximate from the ELF
    if (mBillboard == type) {
        return;
    }
    mBillboard = type;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b71920 __attribute__((used)) = &cGUIInstAnimation::getBillboard;

void cGUIInstAnimation::resetCurrentFrame() {
    if (mpObjRoot == nullptr) {
        return;
    }
    if (mCurrentFrame == 0.0f) {
        return;
    }
    mCurrentFrame = 0.0f;
    setCurrentFrame(static_cast<cGUIObject*>(mpObjRoot), 0.0f, false);
}

void cGUIInstAnimation::setCurrentFrame(f32 frame, bool changeFixFrame) {
    if (mpObjRoot == nullptr) {
        return;
    }
    if (mCurrentFrame == frame) {
        return;
    }
    mCurrentFrame = frame;
    setCurrentFrame(static_cast<cGUIObject*>(mpObjRoot), frame, changeFixFrame);
}

bool cGUIInstAnimation::isAnimationEnd() const {
    // Approximate from the ELF
    if (mpObjRoot != nullptr) {
        if (mStopFrame >= 0.0f) {
            if (mCurrentFrame >= mStopFrame) {
                return true;
            }
        } else {
            if (mpObjRoot->mpPlayingSequence != nullptr) {
                if (mCurrentFrame >= static_cast<float>(mpObjRoot->mpPlayingSequence->frameCount)) {
                    return true;
                }
            } else {
                if (mCurrentFrame >= 0.0f) {
                    return true;
                }
            }
        }
        return false;
    } else {
        return true;
    }
}

void cGUIInstAnimation::gotoAndPlay(f32 frame, bool changeFixFrame) {
    // Approximate from the ELF
    if (mpObjRoot == nullptr) {
        return;
    }
    mCurrentFrame = frame;
    setCurrentFrame(static_cast<cGUIObject*>(mpObjRoot), frame, changeFixFrame);
    mpObjRoot->msgPlay(0.0f, true);
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 88) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 88)) | 2;
}

void cGUIInstAnimation::gotoAndStop(f32 frame, bool changeFixFrame) {
    // Approximate from the ELF
    if (mpObjRoot == nullptr) {
        return;
    }
    mCurrentFrame = frame;
    setCurrentFrame(static_cast<cGUIObject*>(mpObjRoot), frame, changeFixFrame);
    mpObjRoot->msgPlay(0.0f, true);
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 88) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 88)) & 253;
}

u32 cGUIInstAnimation::getFrameCount() const {
    if (mpObjRoot != nullptr) {
        if (mpObjRoot->mpPlayingSequence != nullptr) {
            return mpObjRoot->mpPlayingSequence->frameCount;
        }
    }
    return 0;
}

void cGUIInstAnimation::setResolutionAdjust(u32 type) {
    // Approximate from the ELF
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 144);
    if (mResolutionAdjust == type) {
        return;
    }
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 144) = ((type & 15u) * 0x10000u) | (t0 & 0xFFF0FFFFu);
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
    setChildResolutionAdjust(static_cast<cGUIInstance*>(this), (((((((type & 15u) * 0x10000u) | (t0 & 0xFFF0FFFFu)) >> 16) & 15u) == 0) ? (t0 >> 20) : ((((type & 15u) * 0x10000u) | (t0 & 0xFFF0FFFFu)) >> 16)) & 15u);
    if (mpObjRoot == nullptr) {
        return;
    }
    mpObjRoot->setParentResolutionAdjust((((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 144)) >> 16) & 15u) == 0) ? ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 144)) >> 20) : ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 144)) >> 16)) & 15u);
}

void cGUIInstAnimation::play(f32 delta) {
    // Approximate from the ELF
    f32 j0;
    cGUIObjRoot* t0 = mpObjRoot;
    if (t0 == nullptr) {
        return;
    }
    f32 t1 = mSpeed;
    f32 t2 = mCurrentFrame;
    if (0.0f > t2) {
        mCurrentFrame = 0.0f;
        j0 = 0.0f;
    } else {
        float t3 = 65535.0f;
        if (t3 > t2) {
            mCurrentFrame = t2 + (t1 * delta);
            j0 = t2 + (t1 * delta);
        } else {
            j0 = t2;
        }
    }
    f32 t4 = mStopFrame;
    if (t4 >= 0.0f) {
        if (j0 >= t4) {
            setCurrentFrame(static_cast<cGUIObject*>(t0), t4, false);
            cGUIObjRoot* t5 = mpObjRoot;
            t5->msgPlay(0.0f, false);
            unsigned char t8 = *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 88);
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 88) = t8 & 253;
            mStopFrame = -1.0f;
        } else {
            t0->msgPlay(t1 * delta, false);
        }
    } else {
        t0->msgPlay(t1 * delta, false);
    }
}

__attribute__((weak)) void cGUIInstAnimation::beginDraw(nGUI::Draw& drawObj) {
    DDON_STUB("cGUIInstAnimation::beginDraw")
    /* stub */
}

__attribute__((weak)) void cGUIInstAnimation::draw(nGUI::Draw& drawObj) {
    DDON_STUB("cGUIInstAnimation::draw")
    /* stub */
}

__attribute__((weak)) void cGUIInstAnimation::drawFinaly(nGUI::Draw& drawObj) {
    DDON_STUB("cGUIInstAnimation::drawFinaly")
    /* stub */
}

__attribute__((weak)) void cGUIInstAnimation::endDraw(nGUI::Draw& drawObj) {
    DDON_STUB("cGUIInstAnimation::endDraw")
    /* stub */
}

__attribute__((weak)) void cGUIInstAnimation::calcMatrix(const MtMatrix& wmat) {
    DDON_STUB("cGUIInstAnimation::calcMatrix")
    /* stub */
}

void cGUIInstAnimation::invisible() {
    if (mpObjRoot == nullptr) {
        return;
    }
    mpObjRoot->msgInvisible();
}

__attribute__((weak)) bool cGUIInstAnimation::checkHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay, const MtMatrix* const pInvViewMat) const {
    DDON_STUB("cGUIInstAnimation::checkHit")
    return {};
}

__attribute__((weak)) MtAABB cGUIInstAnimation::calcBoundingBox(const MtMatrix* pInvViewMat) const {
    DDON_STUB("cGUIInstAnimation::calcBoundingBox")
    __builtin_unreachable();
}

__attribute__((weak)) void cGUIInstAnimation::setParentResolutionAdjust(u32 type) {
    DDON_STUB("cGUIInstAnimation::setParentResolutionAdjust")
    /* stub */
}

__attribute__((weak)) void cGUIInstAnimation::setCurrentFrame(cGUIObject* pObject, f32 frame, bool changeFixFrame) {
    // Approximate from the ELF
    pObject->setCurrentFrame(frame, changeFixFrame);
    const MtDTI& t0 = pObject->getDTI();
    MT_CTSTR v0_1 = cGUIObjChildAnimationRoot::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            return;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
    for (cGUIObject* pChild = pObject->mpChild;;) {
        if (pChild == nullptr) {
            break;
        } else {
            setCurrentFrame(pChild, frame, changeFixFrame);
            pChild = pChild->mpNext;
        }
    }
}

inline cGUIInstAnimation::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIInstAnimation::MyDTI cGUIInstAnimation::DTI("cGUIInstAnimation", &::cGUIInstNull::DTI, 272ul, 0u, 0u);

__attribute__((weak)) MtObject* cGUIInstAnimation::MyDTI::newInstance() const {
    // workaround
    return new (MtMemoryAllocator::getAllocator(cGUIInstAnimation::DTI)->memAlloc(sizeof(cGUIInstAnimation), 16u, cGUIInstAnimation::DTI.getID())) cGUIInstAnimation;
}

cGUIInstAnimVariable::~cGUIInstAnimVariable() {
    // Approximate from the ELF
}

cGUIInstScissorMask::~cGUIInstScissorMask() {
    DDON_STUB("cGUIInstScissorMask::~cGUIInstScissorMask")
    /* stub */
}

const MtDTI& cGUIInstNull::getDTI() const {
    return cGUIInstNull::DTI;
}

void* cGUIInstNull::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cGUIInstNull::cGUIInstNull() {
    mDrawPass = 0;
    mDepthState = 0;
    mAlignment = 0;
    mColorControl = 2;
    mResolutionAdjust = 0;
    mParentResolutionAdjust = 1;
    mReferencePosition = 1;
    mReferenceRotation = 1;
    mReferenceScaleX = 3;
    mReferenceScaleY = 3;
    mReferenceScaleZ = 3;
    mAmbientColor.rgba = 0;
    mColorScale = MtVector4(1.0f, 1.0f, 1.0f, 1.0f);
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mPosition.z = 0.0f;
    mPosition.w = 0.0f;
    mScale.x = 1.0f;
    mScale.y = 1.0f;
    mScale.z = 1.0f;
    mScale.w = 0.0f;
    mRotation.x = 0.0f;
    mRotation.y = 0.0f;
    mRotation.z = 0.0f;
    mRotation.w = 0.0f;
}

MtUI* cGUIInstNull::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

__attribute__((weak)) void cGUIInstNull::createProperty(MtPropertyList& s) {
    this->cGUIInstance::createProperty(s);
    if (cGUIInstNull::DTI == getDTI()) {
        s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "DrawPass", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getDrawPass), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setDrawPass), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
        s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "DepthState", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getDepthState), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setDepthState), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    }
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Alignment", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getAlignment), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setAlignment), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    if (getDTI().getID() == cGUIInstNull::DTI.getID()) {
        s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "ResolutionAdjust", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getResolutionAdjust), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setResolutionAdjust), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    }
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "ReferencePosition", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::isReferencePosition), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setReferencePosition), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "ReferenceRotation", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::isReferenceRotation), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setReferenceRotation), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "ReferenceScaleX", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getReferenceScaleX), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setReferenceScaleX), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "ReferenceScaleY", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getReferenceScaleY), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setReferenceScaleY), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "ReferenceScaleZ", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getReferenceScaleZ), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setReferenceScaleZ), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "PosX", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getPositionX), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setPositionX), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "PosY", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getPositionY), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setPositionY), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "PosZ", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getPositionZ), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setPositionZ), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "SclX", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getScaleX), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setScaleX), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "SclY", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getScaleY), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setScaleY), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "SclZ", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getScaleZ), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setScaleZ), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "RotationX", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getRotationX), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setRotationX), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "RotationY", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getRotationY), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setRotationY), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "RotationZ", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getRotationZ), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setRotationZ), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "Rotation", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getRotationZ), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setRotationZ), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "ColorControl", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getColorControl), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setColorControl), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_VECTOR4, "ColorScale", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getColorScale), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setColorScale), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_COLOR, "AmbientColor", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getAmbientColor), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setAmbientColor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_F32, "Saturation", reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::getSaturation), reinterpret_cast<MT_MFUNC>(&::cGUIInstNull::setSaturation), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

static auto ddon_emit_0x01b71640 __attribute__((used)) = &cGUIInstNull::setDrawPass;

static auto ddon_emit_0x01b71630 __attribute__((used)) = &cGUIInstNull::getDrawPass;

static auto ddon_emit_0x01b71670 __attribute__((used)) = &cGUIInstNull::setDepthState;

static auto ddon_emit_0x01b71660 __attribute__((used)) = &cGUIInstNull::getDepthState;

void cGUIInstNull::setAlignment(u32 align) {
    // Approximate from the ELF
    if (mAlignment == align) {
        return;
    }
    mAlignment = align;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b71690 __attribute__((used)) = &cGUIInstNull::getAlignment;

void cGUIInstNull::setColorControl(u32 type) {
    if (mColorControl == type) {
        return;
    }
    mColorControl = type;
}

static auto ddon_emit_0x01b717c0 __attribute__((used)) = &cGUIInstNull::getColorControl;

void cGUIInstNull::setResolutionAdjust(u32 type) {
    // Approximate from the ELF
    unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 144);
    if (mResolutionAdjust != type) {
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 144) = ((type & 15u) * 0x10000u) | (t0 & 0xFFF0FFFFu);
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
        setChildResolutionAdjust(static_cast<cGUIInstance*>(this), (((((((type & 15u) * 0x10000u) | (t0 & 0xFFF0FFFFu)) >> 16) & 15u) == 0) ? (t0 >> 20) : ((((type & 15u) * 0x10000u) | (t0 & 0xFFF0FFFFu)) >> 16)) & 15u);
    }
}

static auto ddon_emit_0x01b716a0 __attribute__((used)) = &cGUIInstNull::getResolutionAdjust;

__attribute__((weak)) void cGUIInstNull::setReferencePosition(bool v) {
    if (isReferencePosition() == v) {
        return;
    }
    mReferencePosition = v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 0x5a) |= 1;
}

static auto ddon_emit_0x01b716b0 __attribute__((used)) = &cGUIInstNull::isReferencePosition;

__attribute__((weak)) void cGUIInstNull::setReferenceRotation(bool v) {
    if (isReferenceRotation() == v) {
        return;
    }
    mReferenceRotation = v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 0x5a) |= 1;
}

static auto ddon_emit_0x01b716c0 __attribute__((used)) = &cGUIInstNull::isReferenceRotation;

void cGUIInstNull::setReferenceScaleX(u32 type) {
    // Approximate from the ELF
    if (mReferenceScaleX == type) {
        return;
    }
    mReferenceScaleX = type;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b716d0 __attribute__((used)) = &cGUIInstNull::getReferenceScaleX;

void cGUIInstNull::setReferenceScaleY(u32 type) {
    // Approximate from the ELF
    if (mReferenceScaleY == type) {
        return;
    }
    mReferenceScaleY = type;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b716e0 __attribute__((used)) = &cGUIInstNull::getReferenceScaleY;

void cGUIInstNull::setReferenceScaleZ(u32 type) {
    // Approximate from the ELF
    if (mReferenceScaleZ == type) {
        return;
    }
    mReferenceScaleZ = type;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b716f0 __attribute__((used)) = &cGUIInstNull::getReferenceScaleZ;

void cGUIInstNull::setPosition(const MtVector4& pos) {
    // Approximate from the ELF
    if (mPosition.x == pos.x) {
        if (mPosition.y == pos.y) {
            if (mPosition.z == pos.z) {
                if (mPosition.w != pos.w) {
                    mPosition.x = pos.x;
                    mPosition.y = pos.y;
                    mPosition.z = pos.z;
                    mPosition.w = pos.w;
                    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
                }
            } else {
                mPosition.x = pos.x;
                mPosition.y = pos.y;
                mPosition.z = pos.z;
                mPosition.w = pos.w;
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
            }
        } else {
            mPosition.x = pos.x;
            mPosition.y = pos.y;
            mPosition.z = pos.z;
            mPosition.w = pos.w;
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
        }
    } else {
        mPosition.x = pos.x;
        mPosition.y = pos.y;
        mPosition.z = pos.z;
        mPosition.w = pos.w;
        *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
    }
}

void cGUIInstNull::setPositionX(f32 v) {
    // Approximate from the ELF
    if (mPosition.x == v) {
        return;
    }
    mPosition.x = v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b71700 __attribute__((used)) = &cGUIInstNull::getPositionX;

void cGUIInstNull::setPositionY(f32 v) {
    // Approximate from the ELF
    if (mPosition.y == v) {
        return;
    }
    mPosition.y = v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b71710 __attribute__((used)) = &cGUIInstNull::getPositionY;

void cGUIInstNull::setPositionZ(f32 v) {
    // Approximate from the ELF
    if (mPosition.z == v) {
        return;
    }
    mPosition.z = v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b71720 __attribute__((used)) = &cGUIInstNull::getPositionZ;

void cGUIInstNull::setScaleX(f32 v) {
    // Approximate from the ELF
    if (mScale.x == v) {
        return;
    }
    mScale.x = v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b71730 __attribute__((used)) = &cGUIInstNull::getScaleX;

void cGUIInstNull::setScaleY(f32 v) {
    // Approximate from the ELF
    if (mScale.y == v) {
        return;
    }
    mScale.y = v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b71740 __attribute__((used)) = &cGUIInstNull::getScaleY;

void cGUIInstNull::setScaleZ(f32 v) {
    // Approximate from the ELF
    if (mScale.z == v) {
        return;
    }
    mScale.z = v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b71750 __attribute__((used)) = &cGUIInstNull::getScaleZ;

void cGUIInstNull::setRotationX(f32 v) {
    // Approximate from the ELF
    if (mRotation.x == (0.017453294f * v)) {
        return;
    }
    mRotation.x = 0.017453294f * v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b71760 __attribute__((used)) = &cGUIInstNull::getRotationX;

void cGUIInstNull::setRotationY(f32 v) {
    // Approximate from the ELF
    if (mRotation.y == (0.017453294f * v)) {
        return;
    }
    mRotation.y = 0.017453294f * v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b71780 __attribute__((used)) = &cGUIInstNull::getRotationY;

void cGUIInstNull::setRotationZ(f32 v) {
    // Approximate from the ELF
    if (mRotation.z == (0.017453294f * v)) {
        return;
    }
    mRotation.z = 0.017453294f * v;
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 90)) | 1;
}

static auto ddon_emit_0x01b717a0 __attribute__((used)) = &cGUIInstNull::getRotationZ;

void cGUIInstNull::setColorScale(const MtVector4& color) {
    // Approximate from the ELF
    mColorScale.x = color.x;
    mColorScale.y = color.y;
    mColorScale.z = color.z;
    mColorScale.w = color.w;
}

static auto ddon_emit_0x01b717d0 __attribute__((used)) = &cGUIInstNull::getColorScale;

void cGUIInstNull::setAmbientColor(const MtColor& color) {
    mAmbientColor.rgba = color.rgba;
}

MtColor cGUIInstNull::getAmbientColor() const {
    MtColor result;
    result.rgba = mAmbientColor.rgba;
    return result;
}

static auto ddon_emit_0x01b71810 __attribute__((used)) = &cGUIInstNull::setSaturation;

static auto ddon_emit_0x01b71800 __attribute__((used)) = &cGUIInstNull::getSaturation;

__attribute__((weak)) void cGUIInstNull::beginDraw(nGUI::Draw& drawObj) {
    DDON_STUB("cGUIInstNull::beginDraw")
    /* stub */
}

void cGUIInstNull::draw(nGUI::Draw& drawObj) {
    setCDrawPass(drawObj);
}

void cGUIInstNull::endDraw(nGUI::Draw& drawObj) {
    // Approximate from the ELF
    if (((static_cast<unsigned int>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 144)) >> 12) & 15u) == 1) {
        drawObj.setColorAttribute(false, 0.0f);
    } else {
        if (((static_cast<unsigned int>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 144)) >> 12) & 15u) == 0) {
            if (mColorScale.x == MtVector4::One.x) {
                if (mColorScale.y == MtVector4::One.y) {
                    if (mColorScale.z == MtVector4::One.z) {
                        if (mColorScale.w == MtVector4::One.w) {
                            if (((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 144)) >> 32) != 0) {
                                drawObj.popColorConstantBuffer();
                            }
                        } else {
                            drawObj.popColorConstantBuffer();
                        }
                    } else {
                        drawObj.popColorConstantBuffer();
                    }
                } else {
                    drawObj.popColorConstantBuffer();
                }
            } else {
                drawObj.popColorConstantBuffer();
            }
        }
    }
}

__attribute__((weak)) void cGUIInstNull::calcMatrix(const MtMatrix& wmat) {
    DDON_STUB("cGUIInstNull::calcMatrix")
    /* stub */
}

__attribute__((weak)) void cGUIInstNull::setCDrawPass(nGUI::Draw& drawObj) {
    DDON_STUB("cGUIInstNull::setCDrawPass")
    /* stub */
}

void cGUIInstNull::setParentResolutionAdjust(u32 type) {
    mParentResolutionAdjust = type;
}

__attribute__((weak)) void cGUIInstNull::setChildResolutionAdjust(cGUIInstance* pInstance, u32 type) {
    DDON_STUB("cGUIInstNull::setChildResolutionAdjust")
    /* stub */
}

inline cGUIInstNull::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIInstNull::MyDTI cGUIInstNull::DTI("cGUIInstNull", &::cGUIInstance::DTI, 224ul, 0u, 0u);

__attribute__((weak)) MtObject* cGUIInstNull::MyDTI::newInstance() const {
    // workaround
    return new (MtMemoryAllocator::getAllocator(cGUIInstNull::DTI)->memAlloc(sizeof(cGUIInstNull), 16u, cGUIInstNull::DTI.getID())) cGUIInstNull;
}

const MtDTI& cGUIInstRoot::getDTI() const {
    return cGUIInstRoot::DTI;
}

void* cGUIInstRoot::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(cGUIInstRoot::DTI)->memAlloc(sz, align, cGUIInstRoot::DTI.mID);
}

cGUIInstRoot::cGUIInstRoot() {
    mAttr |= ATTR_EXECUTE;
}

cGUIInstRoot::~cGUIInstRoot() {
    DDON_STUB("cGUIInstRoot::~cGUIInstRoot")
    /* stub */
}

MtUI* cGUIInstRoot::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

__attribute__((weak)) void cGUIInstRoot::createProperty(MtPropertyList& s) {
    this->cGUIInstance::createProperty(s);
    if (MtProperty* t1 = s.find("Mouse Reaction")) {
        t1->mAttr |= MtProperty::ATTR_READONLY;
    }
    if (MtProperty* t4 = s.find("Play")) {
        t4->mAttr |= MtProperty::ATTR_READONLY;
    }
    if (MtProperty* t7 = s.find("Priority")) {
        t7->mAttr |= MtProperty::ATTR_READONLY;
    }
    if (MtProperty* t10 = s.find("Visible")) {
        t10->mAttr |= MtProperty::ATTR_READONLY;
    }
    s << MtProperty(static_cast<MtObject*>(this), "Event00", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "Event01", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 1u);
    s << MtProperty(static_cast<MtObject*>(this), "Event02", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 2u);
    s << MtProperty(static_cast<MtObject*>(this), "Event03", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 3u);
    s << MtProperty(static_cast<MtObject*>(this), "Event04", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 4u);
    s << MtProperty(static_cast<MtObject*>(this), "Event05", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 5u);
    s << MtProperty(static_cast<MtObject*>(this), "Event06", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 6u);
    s << MtProperty(static_cast<MtObject*>(this), "Event07", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 7u);
    s << MtProperty(static_cast<MtObject*>(this), "Event08", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 8u);
    s << MtProperty(static_cast<MtObject*>(this), "Event09", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 9u);
    s << MtProperty(static_cast<MtObject*>(this), "Event10", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 10u);
    s << MtProperty(static_cast<MtObject*>(this), "Event11", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 11u);
    s << MtProperty(static_cast<MtObject*>(this), "Event12", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 12u);
    s << MtProperty(static_cast<MtObject*>(this), "Event13", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 13u);
    s << MtProperty(static_cast<MtObject*>(this), "Event14", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 14u);
    s << MtProperty(static_cast<MtObject*>(this), "Event15", reinterpret_cast<MT_MFUNC32>(&cGUIInstRoot::triggerEvent), 0u, 15u);
}

void cGUIInstRoot::calcMatrix(const MtMatrix& wmat) {
    // Approximate from the ELF
    if ((mAttr & 0x10000u) == 0) {
        return;
    }
    mMat.m[0].x = wmat.m[0].x;
    mMat.m[0].y = wmat.m[0].y;
    mMat.m[0].z = wmat.m[0].z;
    mMat.m[0].w = wmat.m[0].w;
    mMat.m[1].x = wmat.m[1].x;
    mMat.m[1].y = wmat.m[1].y;
    mMat.m[1].z = wmat.m[1].z;
    mMat.m[1].w = wmat.m[1].w;
    mMat.m[2].x = wmat.m[2].x;
    mMat.m[2].y = wmat.m[2].y;
    mMat.m[2].z = wmat.m[2].z;
    mMat.m[2].w = wmat.m[2].w;
    mMat.m[3].x = wmat.m[3].x;
    mMat.m[3].y = wmat.m[3].y;
    mMat.m[3].z = wmat.m[3].z;
    mMat.m[3].w = wmat.m[3].w;
}

void cGUIInstRoot::triggerEvent(u32 eventNo) {
    uGUI* t0 = mpUnit;
    if (t0 == nullptr) {
        return;
    }
    nGUI::FLOW* t1 = t0->getPlayingFlow();
    if (t1 == nullptr) {
        return;
    }
    t0->callbackFlowEvent(t1->id, eventNo);
}

inline cGUIInstRoot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIInstRoot::MyDTI cGUIInstRoot::DTI("cGUIInstRoot", &::cGUIInstance::DTI, 144ul, 0u, 2u);

__attribute__((weak)) MtObject* cGUIInstRoot::MyDTI::newInstance() const {
    return new (16u) cGUIInstRoot;
}

const MtDTI& cGUIInstScissorMask::getDTI() const {
    return cGUIInstScissorMask::DTI;
}

void* cGUIInstScissorMask::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

cGUIInstScissorMask::cGUIInstScissorMask() : mSize(128, 128) {
    *reinterpret_cast<volatile u32*>(reinterpret_cast<u8*>(this) + 0xe0) |= 3u;
}

MtUI* cGUIInstScissorMask::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGUIInstScissorMask::createProperty(MtPropertyList& s) {
    this->cGUIInstNull::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Enable", reinterpret_cast<MT_MFUNC>(&::cGUIInstScissorMask::isEnableScissor), reinterpret_cast<MT_MFUNC>(&::cGUIInstScissorMask::setEnableScissor), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_SIZE, "Size", reinterpret_cast<MT_MFUNC>(&::cGUIInstScissorMask::getSize), reinterpret_cast<MT_MFUNC>(&::cGUIInstScissorMask::setSize), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

void cGUIInstScissorMask::setEnableScissor(bool v) {
    // Approximate from the ELF
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 224) = static_cast<unsigned int>(static_cast<unsigned long>((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 224)) & 0xFFFFFFFEu) | static_cast<unsigned long>(v));
}

bool cGUIInstScissorMask::isEnableScissor() const {
    // Approximate from the ELF
    return static_cast<bool>((*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 224)) & 1u);
}

void cGUIInstScissorMask::setSize(const MtSize& size) {
    if (size.wh == mSize.wh) {
        return;
    }
    mSize.w = static_cast<s32>(static_cast<unsigned int>(size.wh));
    mSize.h = size.h;
    mUpdateSize = 1;
}

MtSize cGUIInstScissorMask::getSize() const {
    MtSize result;
    result.wh = mSize.wh;
    return result;
}

__attribute__((weak)) void cGUIInstScissorMask::calcMatrix(const MtMatrix& wmat) {
    DDON_STUB("cGUIInstScissorMask::calcMatrix")
    /* stub */
}

__attribute__((weak)) void cGUIInstScissorMask::beginDraw(nGUI::Draw& drawObj) {
    DDON_STUB("cGUIInstScissorMask::beginDraw")
    /* stub */
}

__attribute__((weak)) void cGUIInstScissorMask::endDraw(nGUI::Draw& drawObj) {
    DDON_STUB("cGUIInstScissorMask::endDraw")
    /* stub */
}

__attribute__((weak)) bool cGUIInstScissorMask::checkHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay, const MtMatrix* const pInvViewMat) const {
    DDON_STUB("cGUIInstScissorMask::checkHit")
    return {};
}

inline cGUIInstScissorMask::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIInstScissorMask::MyDTI cGUIInstScissorMask::DTI("cGUIInstScissorMask", &::cGUIInstNull::DTI, 272ul, 0u, 0u);

__attribute__((weak)) MtObject* cGUIInstScissorMask::MyDTI::newInstance() const {
    // workaround
    return new (MtMemoryAllocator::getAllocator(cGUIInstScissorMask::DTI)->memAlloc(sizeof(cGUIInstScissorMask), 16u, cGUIInstScissorMask::DTI.getID())) cGUIInstScissorMask;
}

const MtDTI& cGUIInstance::getDTI() const {
    return cGUIInstance::DTI;
}

cGUIInstance::~cGUIInstance() {
    // Approximate from the ELF
    if (mIsDeleteChild) {
        if (mpChild != nullptr) {
            for (cGUIInstance* v0_5 = mpChild;;) {
                cGUIInstance* t0 = v0_5->mpNext;
                delete v0_5;
                if (t0 != nullptr) {
                    v0_5 = t0;
                } else {
                    break;
                }
            }
        }
    }
}

MtUI* cGUIInstance::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cGUIInstance::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mId", &mId, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Visible", reinterpret_cast<MT_MFUNC>(&::cGUIInstance::isVisible), reinterpret_cast<MT_MFUNC>(&::cGUIInstance::setVisible), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Play", reinterpret_cast<MT_MFUNC>(&::cGUIInstance::isPlay), reinterpret_cast<MT_MFUNC>(&::cGUIInstance::setPlay), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_BOOL, "Mouse Reaction", reinterpret_cast<MT_MFUNC>(&::cGUIInstance::isMouseReaction), reinterpret_cast<MT_MFUNC>(&::cGUIInstance::setMouseReaction), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "Priority", reinterpret_cast<MT_MFUNC>(&::cGUIInstance::getPriority), reinterpret_cast<MT_MFUNC>(&::cGUIInstance::setPriority), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
}

__attribute__((weak)) void cGUIInstance::createEditProperty(MtPropertyList& s) {
}

__attribute__((weak)) void cGUIInstance::createEventProperty(MtPropertyList& s) {
}

void cGUIInstance::init() {
    // Approximate from the ELF
    mAttr = mAttr | 0x10000u;
    if (mpParent != nullptr) {
        mpParent->mAttr = mpParent->mAttr | 0x40000u;
    }
    if (mInitParamNum <= 0u) {
        return;
    }
    u32 i = 0;
    nGUI::INIT_PARAM* p8 = mpInitParam;
    do {
        nGUI::initProperty(static_cast<MtObject*>(this), p8);
        i += 1u;
        p8 += static_cast<int>(1);
    } while (i < mInitParamNum);
}

__attribute__((weak)) void cGUIInstance::clear() {
}

__attribute__((weak)) void cGUIInstance::msgPlay(f32 delta) {
    DDON_STUB("cGUIInstance::msgPlay")
    /* stub */
}

__attribute__((weak)) void cGUIInstance::msgDraw(nGUI::Draw& drawObj) {
    DDON_STUB("cGUIInstance::msgDraw")
    /* stub */
}

__attribute__((weak)) void cGUIInstance::msgCalcMatrix(const MtMatrix& wmat) {
    DDON_STUB("cGUIInstance::msgCalcMatrix")
    /* stub */
}

__attribute__((weak)) u32 cGUIInstance::msgCheckHit(const MtVector3& pt, bool checkMouseReaction, f32 ratio, const MtRay* const pRay, const MtMatrix* const pInvViewMat) {
    DDON_STUB("cGUIInstance::msgCheckHit")
    return {};
}

void cGUIInstance::setPriority(u32 prio) {
    if (mPriority == prio) {
        return;
    }
    mPriority = (prio <= 0xFFFFu) ? prio : 0xFFFFu;
    if (mpParent == nullptr) {
        return;
    }
    mpParent->mAttr = mpParent->mAttr | 0x40000u;
}

static auto ddon_emit_0x01b71600 __attribute__((used)) = &cGUIInstance::getPriority;

bool cGUIInstance::isVisible() const {
    // Approximate from the ELF
    return static_cast<bool>(mAttr & 1u);
}

__attribute__((weak)) void cGUIInstance::setVisible(bool v) {
    if (static_cast<bool>(mAttr & ATTR_VISIBLE) == v) {
        return;
    }
    if (v) {
        mAttr |= ATTR_VISIBLE;
    } else {
        mAttr &= ~ATTR_VISIBLE;
    }
}

bool cGUIInstance::isPlay() const {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 88)) & 2) >> 1);
}

static auto ddon_emit_0x01b715b0 __attribute__((used)) = &cGUIInstance::setPlay;

bool cGUIInstance::isMouseReaction() const {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 88)) & 4) >> 2);
}

static auto ddon_emit_0x01b715e0 __attribute__((used)) = &cGUIInstance::setMouseReaction;

__attribute__((weak)) void cGUIInstance::setExecute(bool v) {
    if (static_cast<bool>(mAttr & ATTR_EXECUTE) == v) {
        return;
    }
    if (v) {
        mAttr |= ATTR_EXECUTE;
    } else {
        mAttr &= ~ATTR_EXECUTE;
    }
}

bool cGUIInstance::isAnimationEnd() const {
    return true;
}

__attribute__((weak)) void cGUIInstance::setExecuteTree(bool e) {
    DDON_STUB("cGUIInstance::setExecuteTree")
    /* stub */
}

void cGUIInstance::addChild(cGUIInstance* pInstance) {
    // Approximate from the ELF
    if (pInstance != nullptr) {
        pInstance->mpParent = this;
    }
    cGUIInstance* v0_0;
    if (mpChild == nullptr) {
        mpChild = pInstance;
        mAttr = mAttr | 0x40000u;
        return;
    } else {
        v0_0 = mpChild;
    }
    for (;;) {
        if (v0_0->mpNext != nullptr) {
            v0_0 = v0_0->mpNext;
        } else {
            break;
        }
    }
    v0_0->mpNext = pInstance;
    mAttr = mAttr | 0x40000u;
}

cGUIInstance* cGUIInstance::getInstanceFromId(u32 id) {
    // Approximate from the ELF
    cGUIInstance* v1_0;
    if (mId == id) {
        v1_0 = this;
    } else {
        for (cGUIInstance* pChild = mpChild;;) {
            if (pChild == nullptr) {
                v1_0 = nullptr;
                break;
            } else {
                cGUIInstance* pInstance = pChild->getInstanceFromId(id);
                if (pInstance != nullptr) {
                    v1_0 = pInstance;
                    break;
                } else {
                    pChild = pChild->mpNext;
                }
            }
        }
    }
    return v1_0;
}

__attribute__((weak)) cGUIInstance* cGUIInstance::getDuplicateInstanceFromId(u32 id) const {
    DDON_STUB("cGUIInstance::getDuplicateInstanceFromId")
    return nullptr;
}

__attribute__((weak)) MtRect cGUIInstance::getBoundingBox2D() const {
    DDON_STUB("cGUIInstance::getBoundingBox2D")
    __builtin_unreachable();
}

__attribute__((weak)) MtAABB cGUIInstance::getBoundingBox3D(const MtMatrix* pInvViewMat) const {
    DDON_STUB("cGUIInstance::getBoundingBox3D")
    __builtin_unreachable();
}

bool cGUIInstance::checkHit(const MtVector3& pt, f32 ratio, const MtRay* const pRay, const MtMatrix* const pInvViewMat) const {
    return false;
}

__attribute__((weak)) void cGUIInstance::calcBillboardMatrix(MtMatrix& mat, const u32 type, const MtMatrix* pInvViewMat) const {
    DDON_STUB("cGUIInstance::calcBillboardMatrix")
    /* stub */
}

__attribute__((weak)) MtAABB cGUIInstance::calcBoundingBox(const MtMatrix* pInvViewMat) const {
    DDON_STUB("cGUIInstance::calcBoundingBox")
    __builtin_unreachable();
}

bool cGUIInstance::isUpdateParentMatrix() const {
    // Approximate from the ELF
    return static_cast<bool>(static_cast<unsigned long>(*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 90)) >> 7);
}

void cGUIInstance::setupParent() {
    // Approximate from the ELF
    for (cGUIInstance* pChild = mpChild;;) {
        if (pChild == nullptr) {
            break;
        } else {
            pChild->mpParent = this;
            pChild->setupParent();
            pChild = pChild->mpNext;
        }
    }
}

inline cGUIInstance::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGUIInstance::MyDTI cGUIInstance::DTI("cGUIInstance", &::MtObject::DTI, 144ul, 0u, 1u);

MtObject* cGUIInstance::MyDTI::newInstance() const {
    return nullptr;
}

cGUIInstNull::~cGUIInstNull() {
    // Approximate from the ELF
}

inline cGUIInstance::cGUIInstance() {
    mId = 0xffffffff;
    mPriority = 0;
    mDuplicateId = 0xffffffff;
    mDrawView = 0xf;
    mInitParamNum = 0;
    mpInitParam = nullptr;
    mpChild = nullptr;
    mpNext = nullptr;
    mpParent = nullptr;
    mpUnit = nullptr;
    mpResource = nullptr;
    mAttr = ATTR_VISIBLE | ATTR_PLAY | ATTR_UPDATE_MATRIX | ATTR_UPDATE_PRIORITY;
    mIsDeleteChild = true;
}


// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <system_error>
#include "cScenario.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "cAreaHit.h"
#include "cScenarioElement.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rScenario.h"
#include "sAreaHit.h"
#include "sInputManager.h"
#include "sOmManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cScenario::getDTI() const {
    return cScenario::DTI;
}

void* cScenario::operator new(size_t sz, u32 align) {
    return cScenario::getAllocator()->memAlloc(sz, align, cScenario::DTI.getID());
}

cScenario::cScenario(SCENARIO_PRIO_ENUM prio) {
    mpParam = new (16u) cScenarioParam;
    mSysStatus = 0;
    mStatus = 0;
    mDetectOld = 0;
    mpActionEnd = nullptr;
    mpActionMain = nullptr;
    mpActionInit = nullptr;
    mpArg = nullptr;
    mpArea = nullptr;
}

cScenario::~cScenario() {
    if (mpParam != nullptr) {
        delete mpParam;
        mpParam = nullptr;
    }
    if (mpArg != nullptr) {
        delete mpArg;
        mpArg = nullptr;
    }
    releaseArea();
    sOmManager::getInstance()->deleteWarpList(this);
}

void cScenario::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "Param", reinterpret_cast<MT_MFUNC>(&::cScenario::getParam), reinterpret_cast<MT_MFUNC>(&::cScenario::setParam), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "Arg", reinterpret_cast<MT_MFUNC>(&::cScenario::getArg), reinterpret_cast<MT_MFUNC>(&::cScenario::setArg), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_CLASSREF, "Shape", reinterpret_cast<MT_MFUNC>(&::cScenario::getAreaShape), reinterpret_cast<MT_MFUNC>(&::cScenario::setAreaShape), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mStatus", &mStatus, 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_STRING, "Name", reinterpret_cast<MT_MFUNC>(&::cScenario::getName), reinterpret_cast<MT_MFUNC>(&::cScenario::setName), 130u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mPriority", reinterpret_cast<MT_MFUNC>(&::cScenario::getPriority), reinterpret_cast<MT_MFUNC>(&::cScenario::setDummyU32), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mTaskType", reinterpret_cast<MT_MFUNC>(&::cScenario::getTaskType), reinterpret_cast<MT_MFUNC>(&::cScenario::setDummyU32), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_U32, "mBootType", reinterpret_cast<MT_MFUNC>(&::cScenario::getBootType), reinterpret_cast<MT_MFUNC>(&::cScenario::setDummyU32), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "AreaHit", reinterpret_cast<MtObject* *>(&mpArea), 0u, 0u);
}

MtUI* cScenario::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

__attribute__((weak)) void cScenario::init(SCENARIO_TASK_ENUM task) {
    DDON_STUB("cScenario::init")
    /* stub */
}

void cScenario::setup() {
    mStatus = mpParam->mStatus;
    if (mpParam->mTaskType != 1) {
        return;
    }
    sOmManager::getInstance()->addWarpList(static_cast<MtObject*>(this));
}

__attribute__((weak)) void cScenario::move() {
    DDON_STUB("cScenario::move")
    /* stub */
}

__attribute__((weak)) void cScenario::reqActionEnd() {
    DDON_STUB("cScenario::reqActionEnd")
    /* stub */
}

cScenarioParam* cScenario::getParam() {
    return mpParam;
}

void cScenario::setParam(cScenarioParam* pParam) {
    if (mpParam != nullptr) {
        delete mpParam;
        mpParam = nullptr;
    }
    mpParam = pParam;
}

cAreaHit* cScenario::createArea() {
    releaseArea();
    cAreaHit* pArea = sAreaHit::getInstance()->create(AREAHIT_SHAPE_TYPE_NONE, static_cast<MtObject*>(nullptr));
    if (pArea != nullptr) {
        pArea->mpOwner = static_cast<MtObject*>(this);
        pArea->mAttr = mpParam->getDetectAttr();
        pArea->mbEnable = true;
        mSysStatus = mSysStatus | 1u;
    }
    mpArea = pArea;
    return mpArea;
}

void cScenario::releaseArea() {
    if (getSysStatus(SYS_STATUS_SET_AREA)) {
        sAreaHit::getInstance()->release(mpArea);
        mpArea = nullptr;
        setSysStatus(SYS_STATUS_SET_AREA, false);
    } else if (mpArea != nullptr) {
        delete mpArea;
        mpArea = nullptr;
    }
}

void cScenario::setAreaShape(AreaHitShape* pShape) {
    if (pShape == nullptr) {
        return;
    }
    cAreaHit* pArea = getArea();
    if (pArea == nullptr) {
        pArea = createArea();
    }
    if (pArea == nullptr) {
        return;
    }
    pArea->copyShape(pShape);
    if (pShape->getAngleFlag()) {
        pArea->setAttribute(0x2000000);
    }
    if (pShape->getTowardFlag()) {
        pArea->setAttribute(0x4000000);
    }
    delete pShape;
}

AreaHitShape* cScenario::getAreaShape() {
    if (getArea() != nullptr) {
        return getArea()->getShapePtr();
    } else {
        return nullptr;
    }
}

void cScenario::setName(const MtString& name) {
    // Approximate from the ELF
    if (getArea() == nullptr) {
        return;
    }
    AreaHitShape* pShape = getArea()->getShapePtr();
    if (pShape == nullptr) {
        return;
    }
    MtString::STRING* t0 = name.value;
    if (t0 != nullptr) {
        sceAtomicAdd32Relaxed(&t0->ref, 1);
        if (t0 != pShape->mName.value) {
            if (pShape->mName.value != nullptr) {
                if (sceAtomicAdd32Relaxed(&pShape->mName.value->ref, -1) == 1) {
                    (MtString::mpAllocator)->memFree(static_cast<void*>(pShape->mName.value));
                }
                pShape->mName.value = nullptr;
            }
            pShape->mName.value = t0;
            sceAtomicAdd32Relaxed(&t0->ref, 1);
        }
        if (sceAtomicAdd32Relaxed(&t0->ref, -1) == 1) {
            (MtString::mpAllocator)->memFree(static_cast<void*>(t0));
        }
    } else {
        if (t0 != pShape->mName.value) {
            if (pShape->mName.value != nullptr) {
                if (sceAtomicAdd32Relaxed(&pShape->mName.value->ref, -1) == 1) {
                    (MtString::mpAllocator)->memFree(static_cast<void*>(pShape->mName.value));
                }
                pShape->mName.value = nullptr;
            }
            pShape->mName.value = t0;
        }
    }
}

MT_CTSTR cScenario::getName() {
    return "";
}

void cScenario::setArg(cScenarioArg* pArg) {
    if (mpArg != nullptr) {
        delete mpArg;
        mpArg = nullptr;
    }
    mpArg = pArg;
    if (pArg == nullptr) {
        return;
    }
    pArg->mpScenario = this;
}

cScenarioArg* cScenario::getArg() {
    return mpArg;
}

SCENARIO_TASK_ENUM cScenario::getTaskType() {
    return static_cast<SCENARIO_TASK_ENUM>(mpParam->mTaskType);
}

SCENARIO_BOOT_ENUM cScenario::getBootType() {
    return static_cast<SCENARIO_BOOT_ENUM>(mpParam->mBootType);
}

bool cScenario::isEnable() {
    if ((mStatus & 4u) != 0) {
        return false;
    } else {
        return (mStatus & 34u) == 0;
    }
}

bool cScenario::isHit() {
    return static_cast<bool>(mStatus & 1u);
}

bool cScenario::isDead() {
    return (mStatus & 34u) != 0;
}

void cScenario::kill() {
    mStatus = mStatus | 2u;
}

bool cScenario::isDone() {
    return static_cast<bool>(static_cast<unsigned long>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 56)) & 8) >> 3);
}

bool cScenario::checkStatus(u32 st) {
    return (st & mStatus) != 0;
}

void cScenario::setStatus(u32 st, bool b) {
    if (b) {
        mStatus = st | mStatus;
    } else {
        mStatus = mStatus & (~st);
    }
}

bool cScenario::isDetect() {
    if (getArea() != nullptr) {
        if (getCheckType() == 1) {
            return mpParam->mDetectAttr == (mpParam->mDetectAttr & getArea()->mDetect);
        } else {
            if (getCheckType() == 0) {
                return (getArea()->getDetectionInfo() & mpParam->mDetectAttr) != 0;
            } else {
                return false;
            }
        }
    } else {
        return false;
    }
}

SCENARIO_PRIO_ENUM cScenario::getPriority() {
    return static_cast<SCENARIO_PRIO_ENUM>(mpParam->mPriority);
}

void cScenario::setDummyU32(u32) {
}

void cScenario::copyData(cScenarioData* pSrc) {
    if (pSrc == nullptr) {
        return;
    }
    if (mpParam != nullptr && pSrc->mpParam != nullptr) {
        *mpParam = *pSrc->mpParam;
    }
    if (pSrc->getShape() != nullptr) {
        AreaHitShape* pahd = new (16u) AreaHitShape;
        AreaHitShape* pahs = pSrc->getShape();
        *pahd = *pahs;
        if (pahd != nullptr) {
            cAreaHit* t1 = getArea();
            if (t1 == nullptr) {
                t1 = createArea();
            }
            if (t1 != nullptr) {
                t1->copyShape(pahd);
                if (*reinterpret_cast<bool*>(reinterpret_cast<char*>(pahd) + 0x1c)) {
                    t1->mAttr |= 0x02000000u;
                }
                if (*reinterpret_cast<bool*>(reinterpret_cast<char*>(pahd) + 0x1d)) {
                    t1->mAttr |= 0x04000000u;
                }
                delete pahd;
            }
        }
    }
    if (mpArg != nullptr && pSrc->getArg() != nullptr) {
        *mpArg = *pSrc->getArg();
    }
}

MtObject* cScenario::MyDTI::newInstance() const {
    return new (16u) cScenario(SCENARIO_PRIO_04_DEF);
}

const MtDTI& cScenarioArg::getDTI() const {
    return cScenarioArg::DTI;
}

cScenarioArg::cScenarioArg(cScenario* pSce) {
    mpScenario = pSce;
    mFFree3 = 0.0f;
    mFFree1 = 0.0f;
    mFFree2 = 0.0f;
    mSFree3 = 0;
    mFFree0 = 0.0f;
    mSFree1 = 0;
    mSFree2 = 0;
    mRno0 = 0;
    mRno1 = 0;
    mRno2 = 0;
    mRno3 = 0;
    mSFree0 = 0;
}

cScenarioArg::~cScenarioArg() {
}

cScenarioArg& cScenarioArg::operator=(const cScenarioArg& s) {
    return *this;
}

void cScenarioArg::createProperty(MtPropertyList& s) {
}

MtUI* cScenarioArg::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* cScenarioArg::MyDTI::newInstance() const {
    // workaround
    return new (::MtMemoryAllocator::getAllocator(::cScenarioArg::DTI)->memAlloc(sizeof(cScenarioArg), 16u, ::cScenarioArg::DTI.getID())) cScenarioArg(nullptr);
}

const MtDTI& cScenarioParam::getDTI() const {
    return cScenarioParam::DTI;
}

cScenarioParam::~cScenarioParam() {
}

cScenarioParam& cScenarioParam::operator=(const cScenarioParam& s) {
    mStatus = s.mStatus;
    mDetectAttr = s.mDetectAttr;
    mTaskType = s.mTaskType;
    mBootType = s.mBootType;
    mCheckType = s.mCheckType;
    mPriority = s.mPriority;
    return *this;
}

void cScenarioParam::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mTaskType", &mTaskType, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBootType", &mBootType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStatus", &mStatus, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDetectAttr", &mDetectAttr, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mCheckType", &mCheckType, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPriority", &mPriority, 1u, 0u);
}

MtUI* cScenarioParam::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* cScenarioParam::MyDTI::newInstance() const {
    return new (16u) cScenarioParam;
}

inline cScenario::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cScenario::MyDTI cScenario::DTI("cScenario", &::MtObject::DTI, 72ul, 0u, 0u);

inline cScenarioParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cScenarioParam::MyDTI cScenarioParam::DTI("cScenarioParam", &::MtObject::DTI, 32ul, 0u, 0u);

inline cScenarioArg::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cScenarioArg::MyDTI cScenarioArg::DTI("cScenarioArg", &::MtObject::DTI, 56ul, 0u, 0u);


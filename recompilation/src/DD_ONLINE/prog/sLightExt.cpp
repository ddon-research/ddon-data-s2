// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sLightExt.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtDataWriter.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtStream.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nDDOIO.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rTable.h"
#include "sFlag.h"
#include "sGame.h"
#include "../../XFramework/sResource.h"
#include "../../XFramework/sUnit.h"
#include "sWeatherManager.h"
#include "../../XFramework/uLight.h"
#include "uLightExt.h"
#include "uSkyLight.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

sLightExt* sLightExt::mpInstance;

MtObject* sLightExt::MyDTI::newInstance() const {
    return new (16u) sLightExt;
}

void* sLightExt::operator new(size_t sz, u32 align) {
    return sLightExt::getAllocator()->memAlloc(sz, align, sLightExt::DTI.getID());
}

sLightExt::sLightExt() {
    sLightExt::mpInstance = this;
    mRno = 0;
    mbEnableActorLight2 = true;
    mbDispSunDir = false;
    mpuTargetModel = nullptr;
    mprActorLight = nullptr;
    mpuActorLight = nullptr;
    mZoneFadeFrame = 30.0f;
    mbIsEditRoom = false;
}

sLightExt::~sLightExt() {
    sLightExt::mpInstance = nullptr;
}

void sLightExt::reset() {
}

__attribute__((weak)) void sLightExt::move() {
    DDON_STUB("sLightExt::move")
    /* stub */
}

void sLightExt::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mbEnableActorLight2", &mbEnableActorLight2, 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mbDispSunDir", &mbDispSunDir, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpuActorLight", reinterpret_cast<MtObject* *>(&mpuActorLight), 16u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mprActorLight", "resource", static_cast<void*>(&mprActorLight), 2u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpuTargetModel", reinterpret_cast<MtObject* *>(&mpuTargetModel), 16u, 0u);
}

void sLightExt::stageInit(s32 bind_type) {
    mpuActorLight = new (16u) uPointLightExt;
    if (mpuActorLight != nullptr) {
        mprActorLight = static_cast<rActorLight*>(sResource::getInstance()->create(rActorLight::DTI, "param\\actorlight", 1u));
        u64 u_group = (u64(1) << 55) | (u64(1) << 59);
        sUnit::getInstance()->addTop(LINE_23, mpuActorLight, u_group);
        mpuActorLight->mBind.mBindType = bind_type;
        mpuActorLight->mBind.mJointNo = 4;
        mpuActorLight->setGroup(16);
        mpuActorLight->setDisableZone(true);
        MtVector3 mColor(3.184f, 4.0f, 3.908f);
        f32 mBalance = -0.5f;
        MtFloat2 mShadowAtten(0.8f, 0.0f);
        MtVector3 mPos(20.0f, -40.0f, 50.0f);
        f32 mStart = 50.0f;
        f32 mEnd = 150.0f;
        mpuActorLight->setBaseLightColor(mColor);
        mpuActorLight->setMode(uLight::MODE_BALANCE);
        mpuActorLight->setBalance(mBalance);
        mpuActorLight->setShadowAtten(mShadowAtten);
        mpuActorLight->setPos(mPos);
        mpuActorLight->setAttenuation(mStart, mEnd);
    }
}

void sLightExt::stageFinal() {
    if (mpuActorLight != nullptr) {
        mpuActorLight->kill();
        mpuActorLight = nullptr;
    }
    if (mprActorLight == nullptr) {
        return;
    }
    mprActorLight->release();
    mprActorLight = nullptr;
}

void sLightExt::requestStateTransSpritDragon() {
    u32 v0_8 = mStateTransSpritDragonArray.mLength;
    if (v0_8 != 0) {
        for (u32 ArrayIdx = 0;;) {
            static_cast<cStateTransitionFromGameInfo*>(mStateTransSpritDragonArray.mpArray[ArrayIdx])->start();
            if (v0_8 != (ArrayIdx + 1u)) {
                ArrayIdx = ArrayIdx + 1u;
            } else {
                break;
            }
        }
    }
}

void sLightExt::forceStateTransEndSpritDragon() {
    u32 v0_8 = mStateTransSpritDragonArray.mLength;
    if (v0_8 != 0) {
        for (u32 ArrayIdx = 0;;) {
            static_cast<cStateTransitionFromGameInfo*>(mStateTransSpritDragonArray.mpArray[ArrayIdx])->forceEnd();
            if (v0_8 != (ArrayIdx + 1u)) {
                ArrayIdx = ArrayIdx + 1u;
            } else {
                break;
            }
        }
    }
}

void sLightExt::addStateTransSpritDragon(cStateTransitionFromGameInfo* pAdd) {
    lock();
    mStateTransSpritDragonArray.add(pAdd);
    unlock();
}

void sLightExt::relStateTransSpritDragon(cStateTransitionFromGameInfo* pRel) {
    lock();
    for (u32 ArrayIdx = 0; ArrayIdx < mStateTransSpritDragonArray.length(); ArrayIdx++) {
        if (mStateTransSpritDragonArray.at(ArrayIdx) == pRel) {
            mStateTransSpritDragonArray.erase(ArrayIdx);
            ArrayIdx--;
        }
    }
    unlock();
}

MtObject* cActorLight::MyDTI::newInstance() const {
    return new (16u) cActorLight;
}

s32 cActorLight::getStageNo() {
    return mStageNo;
}

void cActorLight::setStageNo(s32 no) {
    mStageNo = no;
}

void cActorLight::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_S32, "mStageNo", reinterpret_cast<MT_MFUNC>(&::cActorLight::getStageNo), reinterpret_cast<MT_MFUNC>(&::cActorLight::setStageNo), 128u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mName", &mName, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mColor", &mColor, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mBalance", &mBalance, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ShadowGroup0", &mShadowAtten.x, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "ShadowGroup1", &mShadowAtten.y, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mPos", &mPos, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStart", &mStart, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEnd", &mEnd, 0u, 0u);
}

MtUI* cActorLight::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

MtObject* rActorLight::MyDTI::newInstance() const {
    return new (16u) rActorLight;
}

const MtDTI& cActorLight::getDTI() const {
    return cActorLight::DTI;
}

const MtDTI& sLightExt::getDTI() const {
    return sLightExt::DTI;
}

const MtDTI& rActorLight::getDTI() const {
    return rActorLight::DTI;
}

MT_CTSTR rActorLight::getExt() const {
    return "ali";
}

bool rActorLight::load(MtStream& in) {
    MtDataReader r(in, 4096u);
    return loadData(r);
}

bool rActorLight::save(MtStream& out) {
    MtDataWriter w(out, MtDataWriter::DEFAULT_BUFFERSIZE, MtDataWriter::DEFAULT_LABELSIZE);
    return saveData(w);
}

const MtDTI& rActorLight::getDataDTI() {
    return cActorLight::DTI;
}

u16 rActorLight::getDataVersion() {
    return 1;
}

bool rActorLight::loadData(MtDataReader& in) {
    bool ret = false;
    u32 magic = in.readU32();
    u32 version = in.readU16();
    if (magic == rTable::mMagic && version == cActorLight::DATA_VERSION) {
        u32 dmy = in.readU16();
        u32 Num = in.readU32();
        for (u32 i = 0; i < Num; i++) {
            cActorLight* pObj = new (16u) cActorLight;
            if (pObj != nullptr) {
                if (loadData(in, pObj)) {
                    mArray.add(pObj);
                }
            }
        }
        ret = true;
    }
    return ret;
}

inline sLightExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sLightExt::MyDTI sLightExt::DTI("sLightExt", &::cSystem::DTI, 96ul, 0u, 0u);

inline cActorLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cActorLight::MyDTI cActorLight::DTI("cActorLight", &::MtObject::DTI, 96ul, 0u, 0u);

inline rActorLight::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rActorLight::MyDTI rActorLight::DTI("rActorLight", &::rTable::DTI, 176ul, 0u, 0u);

template MtTypedArray<cStateTransitionFromGameInfo>::~MtTypedArray();


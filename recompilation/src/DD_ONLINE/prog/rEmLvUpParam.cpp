// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rEmLvUpParam.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../generated/shared/nDDOIO.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

#ifndef DDON_SIGNATURE_PROBE
extern template __attribute__((noinline)) void rTbl2<cEmLvUpParam>::allocData(unsigned int);
#endif

const MtDTI& cEmLvUpParam::getDTI() const {
    return cEmLvUpParam::DTI;
}

void* cEmLvUpParam::operator new(size_t sz, u32 align) {
    return cEmLvUpParam::getAllocator()->memAlloc(sz, align, cEmLvUpParam::DTI.getID());
}

__attribute__((noinline)) cEmLvUpParam::cEmLvUpParam() {
        this->mLv = 1;
        for (u32 i = 0; i < 10; i++) {
            this->mHp_Cor[i] = 1.0f;
            this->mShP_Cor[i] = 1.0f;
            this->mBlP_Cor[i] = 1.0f;
        }
        this->mOcd_Cor = 1.0f;
        this->mAttackWepPhys_Cor = 1.0f;
        this->mAttackWepMagic_Cor = 1.0f;
        this->mDefenceWepPhys_Cor = 1.0f;
        this->mDefenceWepMagic_Cor = 1.0f;
        this->mAttackBasePhys_Cor = 1.0f;
        this->mAttackBaseMagic_Cor = 1.0f;
        this->mDefenceBasePhys_Cor = 1.0f;
        this->mDefenceBaseMagic_Cor = 1.0f;
        this->mPower_Cor = 1.0f;
        this->mGuardDefBase_Cor = 1.0f;
        this->mDownP_Cor = 1.0f;
        this->mShakeP_Cor = 1.0f;
        this->mGuardDefWep_Cor = 1.0f;
}

void cEmLvUpParam::copy(const cEmLvUpParam* pParam) {
    // Approximate from the ELF
    mLv = pParam->mLv;
    mAttackBasePhys_Cor = pParam->mAttackBasePhys_Cor;
    mHp_Cor[0] = pParam->mHp_Cor[0];
    mShP_Cor[0] = pParam->mShP_Cor[0];
    mBlP_Cor[0] = pParam->mBlP_Cor[0];
    mHp_Cor[1] = pParam->mHp_Cor[1];
    mShP_Cor[1] = pParam->mShP_Cor[1];
    mBlP_Cor[1] = pParam->mBlP_Cor[1];
    mHp_Cor[2] = pParam->mHp_Cor[2];
    mShP_Cor[2] = pParam->mShP_Cor[2];
    mBlP_Cor[2] = pParam->mBlP_Cor[2];
    mHp_Cor[3] = pParam->mHp_Cor[3];
    mShP_Cor[3] = pParam->mShP_Cor[3];
    mBlP_Cor[3] = pParam->mBlP_Cor[3];
    mHp_Cor[4] = pParam->mHp_Cor[4];
    mShP_Cor[4] = pParam->mShP_Cor[4];
    mBlP_Cor[4] = pParam->mBlP_Cor[4];
    mHp_Cor[5] = pParam->mHp_Cor[5];
    mShP_Cor[5] = pParam->mShP_Cor[5];
    mBlP_Cor[5] = pParam->mBlP_Cor[5];
    mHp_Cor[6] = pParam->mHp_Cor[6];
    mShP_Cor[6] = pParam->mShP_Cor[6];
    mBlP_Cor[6] = pParam->mBlP_Cor[6];
    mHp_Cor[7] = pParam->mHp_Cor[7];
    mShP_Cor[7] = pParam->mShP_Cor[7];
    mBlP_Cor[7] = pParam->mBlP_Cor[7];
    mHp_Cor[8] = pParam->mHp_Cor[8];
    mShP_Cor[8] = pParam->mShP_Cor[8];
    mBlP_Cor[8] = pParam->mBlP_Cor[8];
    mHp_Cor[9] = pParam->mHp_Cor[9];
    mShP_Cor[9] = pParam->mShP_Cor[9];
    mBlP_Cor[9] = pParam->mBlP_Cor[9];
    mOcd_Cor = pParam->mOcd_Cor;
    mAttackWepPhys_Cor = pParam->mAttackWepPhys_Cor;
    mAttackWepMagic_Cor = pParam->mAttackWepMagic_Cor;
    mDefenceWepPhys_Cor = pParam->mDefenceWepPhys_Cor;
    mDefenceWepMagic_Cor = pParam->mDefenceWepMagic_Cor;
    mAttackBasePhys_Cor = pParam->mAttackBasePhys_Cor;
    mAttackBaseMagic_Cor = pParam->mAttackBaseMagic_Cor;
    mDefenceBasePhys_Cor = pParam->mDefenceBasePhys_Cor;
    mDefenceBaseMagic_Cor = pParam->mDefenceBaseMagic_Cor;
    mPower_Cor = pParam->mPower_Cor;
    mGuardDefBase_Cor = pParam->mGuardDefBase_Cor;
    mGuardDefWep_Cor = pParam->mGuardDefWep_Cor;
    mDownP_Cor = pParam->mDownP_Cor;
    mShakeP_Cor = pParam->mShakeP_Cor;
}

inline cEmLvUpParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cEmLvUpParam::MyDTI cEmLvUpParam::DTI("cEmLvUpParam", &::MtObject::DTI, 192ul, 0u, 0u);

__attribute__((weak)) MtObject* cEmLvUpParam::MyDTI::newInstance() const {
    DDON_STUB("cEmLvUpParam::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& rEmLvUpParam::getDTI() const {
    return rEmLvUpParam::DTI;
}

__attribute__((weak)) bool rEmLvUpParam::loadData(MtDataReader& in, cEmLvUpParam* pData) {
        pData->mLv = in.readU32();
        u32 i = 0;
        do {
            pData->mHp_Cor[i] = in.readF32();
            pData->mShP_Cor[i] = in.readF32();
            pData->mBlP_Cor[i] = in.readF32();
        } while (++i < 10);
        pData->mOcd_Cor = in.readF32();
        pData->mAttackWepPhys_Cor = in.readF32();
        pData->mAttackWepMagic_Cor = in.readF32();
        pData->mDefenceWepPhys_Cor = in.readF32();
        pData->mDefenceWepMagic_Cor = in.readF32();
        pData->mAttackBasePhys_Cor = in.readF32();
        pData->mAttackBaseMagic_Cor = in.readF32();
        pData->mDefenceBasePhys_Cor = in.readF32();
        pData->mDefenceBaseMagic_Cor = in.readF32();
        pData->mPower_Cor = in.readF32();
        pData->mGuardDefBase_Cor = in.readF32();
        pData->mGuardDefWep_Cor = in.readF32();
        pData->mDownP_Cor = in.readF32();
        pData->mShakeP_Cor = in.readF32();
        return true;
}

MT_CTSTR rEmLvUpParam::getExt() const {
    return "lup";
}

u32 rEmLvUpParam::getDataVersion() const {
    return 7;
}

inline rEmLvUpParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rEmLvUpParam::MyDTI rEmLvUpParam::DTI("rEmLvUpParam", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* rEmLvUpParam::MyDTI::newInstance() const {
    return new (16u) rEmLvUpParam;
}

template cEmLvUpParam* rTbl2<cEmLvUpParam>::getData(unsigned int);

template bool rTbl2<cEmLvUpParam>::load(MtStream&);

template bool rTbl2<cEmLvUpParam>::loadCore(MtDataReader&);

template const cEmLvUpParam* rTbl2<cEmLvUpParam>::getData(unsigned int) const;

template unsigned int rTbl2<cEmLvUpParam>::getDataNum() const;

// Approximate from the ELF
template rTbl2<cEmLvUpParam>::~rTbl2();


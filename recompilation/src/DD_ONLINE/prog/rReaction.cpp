// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "rReaction.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtObject.h"
#include "../../generated/shared/nDDOIO.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

#ifndef DDON_SIGNATURE_PROBE
extern template __attribute__((noinline)) void rTbl2<cReaction>::allocData(unsigned int);
#endif

MtObject* cReaction::cCondition::MyDTI::newInstance() const {
    return new (16u) cReaction::cCondition;
}

MtObject* cReaction::cTrigger::MyDTI::newInstance() const {
    return new (16u) cReaction::cTrigger;
}

MtObject* cReaction::cAction::MyDTI::newInstance() const {
    return new (16u) cReaction::cAction;
}

MtObject* cReaction::MyDTI::newInstance() const {
    return new (16u) cReaction;
}

MtObject* rReaction::MyDTI::newInstance() const {
    return new (16u) rReaction;
}

bool rReaction::loadData(MtDataReader& r, cReaction* pData) {
    pData->mReactTrigger.mTrigger = r.readU32();
    pData->mReactTrigger.mParam = r.readU32();
    pData->mReactTrigger.mParam1 = r.readU32();
    pData->mReactTrigger.mCount = r.readU32();
    for (u32 i = 0; i < cReaction::REACT_COND_NUM; i++) {
        cReaction::cCondition* ptr = &pData->mReactCondition[i];
        ptr->mCondition = r.readU32();
        ptr->mParam0 = r.readU64();
        ptr->mParam1 = r.readU64();
        ptr->mCkAndOR = r.readU32();
        bool t0 = false;
        if (r.mSeekPt < r.mBufsiz || r.refill()) {
            u8 t2 = r.mBuffer[r.mSeekPt];
            r.mSeekPt = r.mSeekPt + 1;
            t0 = t2 != 0;
        }
        ptr->mReverse = t0;
    }
    bool t1 = false;
    if (r.mSeekPt < r.mBufsiz || r.refill()) {
        u8 t2 = r.mBuffer[r.mSeekPt];
        r.mSeekPt = r.mSeekPt + 1;
        t1 = t2 != 0;
    }
    pData->mAllCondition = t1;
    for (u32 i = 0; i < cReaction::REACT_ACT_NUM; i++) {
        cReaction::cAction* ptr = &pData->mReactAction[i];
        ptr->mPercent = r.readU32();
        ptr->mActNoLand = r.readU32();
        ptr->mActNoAir = r.readU32();
        ptr->mActNoDown = r.readU32();
    }
    pData->mForceReaction = r.readU32();
    pData->mOptionFlg = r.readU32();
    return true;
}

const MtDTI& rReaction::getDTI() const {
    return rReaction::DTI;
}

MT_CTSTR rReaction::getExt() const {
    return "rac";
}

u32 rReaction::getDataVersion() const {
    return 13;
}

const MtDTI& cReaction::getDTI() const {
    return cReaction::DTI;
}

const MtDTI& cReaction::cAction::getDTI() const {
    return cReaction::cAction::DTI;
}

const MtDTI& cReaction::cTrigger::getDTI() const {
    return cReaction::cTrigger::DTI;
}

const MtDTI& cReaction::cCondition::getDTI() const {
    return cReaction::cCondition::DTI;
}

inline cReaction::cCondition::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cReaction::cCondition::MyDTI cReaction::cCondition::DTI("cReaction::cCondition", &::MtObject::DTI, 40ul, 0u, 0u);

inline cReaction::cTrigger::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cReaction::cTrigger::MyDTI cReaction::cTrigger::DTI("cReaction::cTrigger", &::MtObject::DTI, 24ul, 0u, 0u);

inline cReaction::cAction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cReaction::cAction::MyDTI cReaction::cAction::DTI("cReaction::cAction", &::MtObject::DTI, 24ul, 0u, 0u);

inline cReaction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cReaction::MyDTI cReaction::DTI("cReaction", &::MtObject::DTI, 312ul, 0u, 0u);

inline rReaction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rReaction::MyDTI rReaction::DTI("rReaction", &::rTbl2Base::DTI, 128ul, 0u, 0u);

template cReaction* rTbl2<cReaction>::getData(unsigned int);

template bool rTbl2<cReaction>::load(MtStream&);

template bool rTbl2<cReaction>::loadCore(MtDataReader&);

template const cReaction* rTbl2<cReaction>::getData(unsigned int) const;

template unsigned int rTbl2<cReaction>::getDataNum() const;

template rTbl2<cReaction>::~rTbl2();

template void rTbl2<cReaction>::allocData(unsigned int);


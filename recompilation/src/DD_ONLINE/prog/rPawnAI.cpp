// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "rPawnAI.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCRC.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cAIObject.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cEquipData.h"
#include "cGeneralPoint.h"
#include "cItemParam.h"
#include "cPawnActInterface.h"
#include "cpJob05.h"
#include "cpOcdCtrl.h"
#include "../../generated/shared/nDDOIO.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nJobParam.h"
#include "nPawn.h"
#include "../../generated/shared/nSound.constants.h"
#include "rAIPawnSkillParam.h"
#include "rItemList.h"
#include "rTbl2.h"
#include "sAIPawnSys.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uHuman.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

#ifndef DDON_SIGNATURE_PROBE
extern template __attribute__((noinline)) void rTbl2<cPawnAIAction>::allocData(unsigned int);
#endif

bool isAIPawnOnActiveSoul(uCharacter& target);
bool isAIPawnOnActiveFieldIron(uCharacter& target);
bool isAIPawnStateCheckElmGuard(uCharacter& target);
bool isAIPawnOnActiveCircleSaint(uCharacter& target);
bool isAIPawnOnActiveFieldAttack(uCharacter& target);
bool isAIPawnOnActiveFieldDefence(uCharacter& target);
bool isAIPawnOnActiveCircleHealing(uCharacter& target);

const MtDTI& cPawnAIActInter::getDTI() const {
    return cPawnAIActInter::DTI;
}

cPawnAIActInter::~cPawnAIActInter() {
}

inline cPawnAIActInter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnAIActInter::MyDTI cPawnAIActInter::DTI("cPawnAIActInter", &::cAIResource::DTI, 24ul, 0u, 0u);

MtObject* cPawnAIActInter::MyDTI::newInstance() const {
    return new (16u) cPawnAIActInter;
}

const MtDTI& cPawnAIAction::getDTI() const {
    return cPawnAIAction::DTI;
}

cPawnAIAction::~cPawnAIAction() {
}

u32 cPawnAIAction::getPawnActID() const {
    return mPawnActID;
}

u32 cPawnAIAction::getPawnAIActInterNum() const {
    return mpActInters.mLength;
}

cPawnAIActInter* cPawnAIAction::getPawnAIActInter(u32 idx) {
    if (idx < mpActInters.mLength) {
        return static_cast<cPawnAIActInter*>(mpActInters.getBuffer()[static_cast<int>(idx)]);
    } else {
        return nullptr;
    }
}

u32 cPawnAIAction::convPawnActID(MT_CTSTR name) {
    return MtCRC::getCRC(name, 0xFFFFFFFFu);
}

__attribute__((weak)) bool cPawnAIAction::isEnableActInterPre(uCharacter& owner, const cPawnAIActComCheckFlag& checkFlag) const {
    DDON_STUB("cPawnAIAction::isEnableActInterPre")
    return {};
}

__attribute__((weak)) s32 cPawnAIAction::getEnableActInterRate(uCharacter& owner, cGeneralPoint* pTarget, MtString* pLog, const cPawnEnableArea* pEnableArea, const MtVector3* pEnableAreaPos) const {
    DDON_STUB("cPawnAIAction::getEnableActInterRate")
    return {};
}

bool cPawnAIAction::isEffectiveActInter(uCharacter& owner) const {
    // Approximate from the ELF
    if (owner.uDDOModel::mIsHuman) {
        u8 t0 = cContextInterface::getJob(owner.mContextInterface.mpContextInstance);
        if (mJustRangeJob != 255) {
            if (mJustRangeJob == static_cast<int>(t0)) {
                u32 act_no = mJustRangeActNo;
                if (act_no != 0xFFFFFFFFu) {
                    u8 t1 = cContextInterface::getJob(owner.mContextInterface.mpContextInstance);
                    if (t1 != 5) {
                        if (t1 == 4) {
                            if (static_cast<int>(act_no) <= 8199) {
                                if (static_cast<int>(act_no) <= 4122) {
                                    if (act_no == 4096) {
                                        if (isAIPawnOnActiveFieldAttack(owner)) {
                                            return false;
                                        }
                                    } else {
                                        if (act_no == 4101) {
                                            if (isAIPawnOnActiveFieldDefence(owner)) {
                                                return false;
                                            }
                                        }
                                    }
                                } else {
                                    if (act_no == 4123) {
                                        if (isAIPawnOnActiveSoul(owner)) {
                                            return false;
                                        }
                                    } else {
                                        if (act_no == 4128) {
                                            if (isAIPawnOnActiveFieldIron(owner)) {
                                                return false;
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (act_no == 8208) {
                                    if (isAIPawnOnActiveCircleSaint(owner)) {
                                        return false;
                                    }
                                } else {
                                    if (act_no == 8200) {
                                        if (isAIPawnOnActiveCircleHealing(owner)) {
                                            return false;
                                        }
                                    }
                                }
                            }
                            return true;
                        } else {
                            if (t1 == 3) {
                                if (act_no == 4102) {
                                    cpOcdCtrl* p_ocd_ctrl = owner.getOcdCtrlPtr();
                                    if (p_ocd_ctrl != nullptr) {
                                        if (p_ocd_ctrl->isOcdActive(12292u)) {
                                            return false;
                                        } else {
                                            return true;
                                        }
                                    } else {
                                        return false;
                                    }
                                } else {
                                    return true;
                                }
                            } else {
                                return true;
                            }
                        }
                    } else {
                        if (act_no == 4116) {
                            uHuman* p_hm = static_cast<uHuman*>(&owner);
                            cpJob05* p_job05 = p_hm->mpJob05;
                            if (p_job05->mSaintWallInfo.mIsActive) {
                                return false;
                            }
                        } else {
                            if (act_no == 4096) {
                                if (isAIPawnStateCheckElmGuard(owner)) {
                                    return false;
                                }
                            }
                        }
                        return true;
                    }
                } else {
                    return true;
                }
            } else {
                return false;
            }
        } else {
            return true;
        }
    } else {
        return true;
    }
}

__attribute__((weak)) bool cPawnAIAction::isActInterGroup(uCharacter* pOwner, const cAIPawnActionGroupFlag& flag) {
    DDON_STUB("cPawnAIAction::isActInterGroup")
    return {};
}

__attribute__((weak)) void cPawnAIAction::getActInterOcd(uCharacter& owner, cAIPawnOcdArray& dst) {
    DDON_STUB("cPawnAIAction::getActInterOcd")
    /* stub */
}

s32 cPawnAIAction::getJustRangeActNo() const {
    return mJustRangeActNo;
}

__attribute__((weak)) void cPawnAIAction::findActInterfaceFromGroup(MtTypedArray<cPawnAIAction>* pDst, uCharacter* pOwner, MtTypedArray<cPawnAIAction>& src, u32 group) {
    DDON_STUB("cPawnAIAction::findActInterfaceFromGroup")
    /* stub */
}

void cPawnAIAction::findActInterfaceFromGroup(MtTypedArray<cPawnAIAction>* pDst, uCharacter* pOwner, MtTypedArray<cPawnAIAction>& src, const cAIPawnActionGroupFlag& group) {
    u32 num = src.mLength;
    MtRandom::instance.nrand();
    if (num != 0) {
        for (unsigned int i0_9 = 0;;) {
            MtObject* t0 = src.getBuffer()[static_cast<int>(i0_9)];
            if (t0 != nullptr) {
                if (static_cast<cPawnAIAction*>(t0)->isActInterGroup(pOwner, group)) {
                    u32 t1 = pDst->mLength;
                    u32 t2 = pDst->mBufsiz;
                    if (t1 < t2) {
                        pDst->mLength = t1 + 1u;
                        pDst->mpArray[t1] = t0;
                    } else {
                        void* t3 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t2 + 32u) * 8, 16u);
                        memset(t3, 0, static_cast<size_t>(t2 + 32u) * 8);
                        memcpy(t3, static_cast<const void*>(pDst->mpArray), static_cast<size_t>(pDst->mLength) * 8);
                        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(pDst->mpArray));
                        pDst->mpArray = static_cast<MtObject* *>(t3);
                        pDst->mBufsiz = t2 + 32u;
                        u32 t4 = pDst->mLength;
                        pDst->mLength = t4 + 1u;
                        pDst->mpArray[t4] = t0;
                    }
                }
            }
            if (num != (i0_9 + 1u)) {
                i0_9 += 1u;
            } else {
                break;
            }
        }
    }
}

cPawnAIAction* cPawnAIAction::findActInterfaceFromID(MtTypedArray<rPawnAIAction>& res, u32 id) {
    u32 res_num = res.length();
    for (u32 i = 0; i < res_num; i++) {
        cPawnAIAction* p_act = cPawnAIAction::findActInterfaceFromID(res[i], id);
        if (p_act != nullptr) {
            return p_act;
        }
    }
    return nullptr;
}

cPawnAIAction* cPawnAIAction::findActInterfaceFromID(MtTypedArray<cPawnAIAction>& src, u32 id) {
    if (src.mLength != 0) {
        u32 i = 0;
        do {
            cPawnAIAction* p_ai_act = static_cast<cPawnAIAction*>(src.getBuffer()[static_cast<int>(i)]);
            if (p_ai_act != nullptr) {
                if (p_ai_act->mPawnActID == id) {
                    return p_ai_act;
                }
            }
            i += 1u;
        } while (i < src.mLength);
    }
    return nullptr;
}

void cPawnAIAction::load(MtDataReader& r) {
    mPawnActID = r.readU32();
    cAIPawnActionGroupFlag* held0 = &mGroup;
    u32 t0 = r.readU32();
    r.read(static_cast<void*>(held0), t0 * 4u);
    mLifeFrame = r.readF32();
    mStandOffFrame = r.readF32();
    cPawnAIActComCtrlFlag* held1 = &mPawnAIActComCtrlFlag;
    u32 t1 = r.readU32();
    r.read(static_cast<void*>(held1), t1 * 4u);
    mPawnAIActComCtrlOrderID = r.readU32();
    cPawnAIActCancelFlag* held2 = &mPawnAIActCancelFlag;
    u32 t2 = r.readU32();
    r.read(static_cast<void*>(held2), t2 * 4u);
    nDDOIO::readMtArray(r, mpActInters);
    cPawnAIActComCheckFlag* held3 = &mPawnAIActComEnableFlag;
    u32 t3 = r.readU32();
    cPawnAIActComCheckFlag* held4 = &mPawnAIActComDisableFlag;
    r.read(static_cast<void*>(held3), t3 * 4u);
    u32 t4 = r.readU32();
    r.read(static_cast<void*>(held4), t4 * 4u);
    mProperTargetType = r.readU32();
    mStaminaRateMin = r.readF32();
    mStaminaRateMax = r.readF32();
    mUseRateFromStaminaVeryLow = r.readF32();
    mUseRateFromStaminaLow = r.readF32();
    mUseRateFromStaminaMiddleLow = r.readF32();
    mUseRateFromStaminaMiddleHigh = r.readF32();
    mUseRateFromStaminaHigh = r.readF32();
    mUseRateFromStaminaVeryHigh = r.readF32();
    mSupportHpRateMin = r.readF32();
    mSupportHpRateMax = r.readF32();
    cAIPawnActSupportFlag* held5 = &mSupportPawnActFlag;
    u32 t5 = r.readU32();
    r.read(static_cast<void*>(held5), t5 * 4u);
    nDDOIO::readData(r, mEnableJobFlag);
    nDDOIO::readData(r, mUseRate);
    nDDOIO::readData(r, mUseRangeMin);
    nDDOIO::readData(r, mUseRangeMax);
    nDDOIO::readData(r, mEnableJobCharge);
    nDDOIO::readData(r, mJustRangeActNo);
    nDDOIO::readData(r, mJustRangeJob);
    nDDOIO::readData(r, mAIPawnGroupThinkID);
}

inline cPawnAIAction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPawnAIAction::MyDTI cPawnAIAction::DTI("cPawnAIAction", &::cAIResource::DTI, 176ul, 0u, 0u);

MtObject* cPawnAIAction::MyDTI::newInstance() const {
    return new (16u) cPawnAIAction;
}

const MtDTI& rPawnAIAction::getDTI() const {
    return rPawnAIAction::DTI;
}

rPawnAIAction::~rPawnAIAction() {
}

bool rPawnAIAction::loadData(MtDataReader& r, cPawnAIAction* pData) {
    pData->load(r);
    return true;
}

MT_CTSTR rPawnAIAction::getExt() const {
    return "paa";
}

u32 rPawnAIAction::getDataVersion() const {
    return 68;
}

bool rPawnAIAction::loadCore(MtDataReader& r) {
    u32 dat_num;
    r.readU32();
    r.readU32();
    readDataValue(r, dat_num);
    allocData(dat_num);
    cPawnAIAction* p_dat = mpData;
    for (u32 i = 0; i < dat_num; i++) {
        if (!loadData(r, &p_dat[i])) {
            return false;
        }
    }
    return true;
}

inline rPawnAIAction::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rPawnAIAction::MyDTI rPawnAIAction::DTI("rPawnAIAction", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* rPawnAIAction::MyDTI::newInstance() const {
    return new (16u) rPawnAIAction;
}

template MtTypedArray<cPawnAIActInter>::~MtTypedArray();

template void nDDOIO::readMtArray(MtDataReader&, MtTypedArray<cPawnAIActInter>&);

template cPawnAIAction* rTbl2<cPawnAIAction>::getData(unsigned int);

template bool rTbl2<cPawnAIAction>::load(MtStream&);

template bool rTbl2<cPawnAIAction>::loadCore(MtDataReader&);

template const cPawnAIAction* rTbl2<cPawnAIAction>::getData(unsigned int) const;

template unsigned int rTbl2<cPawnAIAction>::getDataNum() const;

template rTbl2<cPawnAIAction>::~rTbl2();

template void rTbl2<cPawnAIAction>::allocData(unsigned int);


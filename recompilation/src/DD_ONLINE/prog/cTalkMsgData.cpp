// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include "cTalkMsgData.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/rGUIMessage.h"
#include "rMsgSet.h"
#include "rSituationMsgCtrl.h"
#include "../../XFramework/rSoundStreamRequest.h"
#include "sArchiveManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cTalkMsgData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkMsgData::MyDTI cTalkMsgData::DTI("cTalkMsgData", &::MtObject::DTI, 80ul, 0u, 0u);

MtObject* cTalkMsgData::MyDTI::newInstance() const {
    return new (16u) cTalkMsgData;
}

void* cTalkMsgData::operator new(size_t sz, u32 align) {
    return cTalkMsgData::getAllocator()->memAlloc(sz, align, cTalkMsgData::DTI.getID());
}

cTalkMsgData::cTalkMsgData() {
    mpSituation = nullptr;
    mpMsgSetData = nullptr;
    mpMsgData = nullptr;
    mpDispedMsgNo = nullptr;
    mDispGrpNo = 0;
    mDispPageNo = 0;
    reset();
}

void cTalkMsgData::reset() {
    if (mpMsgData != nullptr) {
        mpMsgData->release();
        mpMsgData = nullptr;
    }
    if (mpMsgSetData != nullptr) {
        mpMsgSetData->release();
        mpMsgSetData = nullptr;
    }
    if (mpSituation != nullptr) {
        mpSituation->release();
        mpSituation = nullptr;
    }
    for (u32 i = 0; i < mVoiceReqData.length(); i++) {
        if (mVoiceReqData[i]->mpRequest != nullptr) {
            mVoiceReqData[i]->mpRequest->release();
            mVoiceReqData[i]->mpRequest = nullptr;
        }
    }
    mVoiceReqData.deleteAll(true);
    mVoiceReqData.erase();
    getAllocator()->memFree(mpDispedMsgNo);
    mpDispedMsgNo = nullptr;
}

cTalkMsgData::~cTalkMsgData() {
    reset();
}

void cTalkMsgData::createProperty(MtPropertyList& s) {
}

MtUI* cTalkMsgData::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

void cTalkMsgData::setMsgData(rGUIMessage* pMsgData) {
    mpMsgData = pMsgData;
    if (pMsgData == nullptr) {
        return;
    }
    pMsgData->addRef();
}

void cTalkMsgData::setMsgSetData(rMsgSet* pMsgSetData) {
    if (pMsgSetData == nullptr) {
        return;
    }
    mpMsgSetData = pMsgSetData;
    pMsgSetData->addRef();
    if (mpDispedMsgNo != nullptr) {
        ::operator delete(static_cast<void*>(mpDispedMsgNo));
        mpDispedMsgNo = nullptr;
        void* t0 = MtMemoryAllocator::getAllocator(cTalkMsgData::DTI)->memAlloc(static_cast<size_t>(pMsgSetData->mArray.mLength) * 4, 16u);
        mpDispedMsgNo = static_cast<s32*>(t0);
        memset(t0, 255, static_cast<size_t>(pMsgSetData->mArray.mLength) * 4);
    } else {
        void* t0 = MtMemoryAllocator::getAllocator(cTalkMsgData::DTI)->memAlloc(static_cast<size_t>(pMsgSetData->mArray.mLength) * 4, 16u);
        mpDispedMsgNo = static_cast<s32*>(t0);
        memset(t0, 255, static_cast<size_t>(pMsgSetData->mArray.mLength) * 4);
    }
}

void cTalkMsgData::setVoiceReqTblFromQuest(u32 QuestNo) {
    u32 npcIdList[32];
    u32 setNum = 0;
    memset(npcIdList, 0xff, sizeof(npcIdList));
    for (u32 i = 0; i < getGrpDataNum(); i++) {
        bool isSame = false;
        u32 chkNpcId = getTalkNpcId(i);
        for (u32 j = 0; j < setNum + 1; j++) {
            if (npcIdList[j] == chkNpcId) {
                isSame = true;
                break;
            }
        }
        if (!isSame) {
            npcIdList[setNum] = chkNpcId;
            setNum++;
        }
    }
    MtString arcName;
    arcName.format("q%08d", QuestNo);
    MtString resId;
    for (u32 i = 0; i < setNum; i++) {
        resId.format("RES_ID_STQ_N%04d", npcIdList[i]);
        rSoundStreamRequest* pRes = static_cast<rSoundStreamRequest*>(sArchiveManager::getInstance()->createRes(arcName.ptr(), resId.ptr(), 0x80, false));
        if (pRes != nullptr) {
            cVoiceReqTbl* pData = new cVoiceReqTbl();
            if (pData != nullptr) {
                pData->mpRequest = pRes;
                pData->mNpcId = npcIdList[i];
                mVoiceReqData.add(pData);
            }
        }
    }
}

u32 cTalkMsgData::getGrpDataNum() {
    if (mpMsgSetData != nullptr) {
        return mpMsgSetData->getMsgGroupNum();
    } else {
        return 0;
    }
}

void cTalkMsgData::setVoiceReqTblFromEvent(u32 StageNo, u32 EventNo) {
    MT_CHAR LoadPath[1024];
    snprintf(LoadPath, sizeof(LoadPath), "%s\\st%04d\\ev%03d\\st%04d_ev%03d", "sound\\stream\\ev\\jp", StageNo, EventNo, StageNo, EventNo);
    setVoiceReqTblCore(MtString(LoadPath));
}

void cTalkMsgData::setVoiceReqTblCore(MtString Path) {
    u32 npcIdList[32];
    u32 setNum = 0;
    memset(npcIdList, 0xff, sizeof(npcIdList));
    MT_CHAR LoadPath[1024];
    for (u32 i = 0; i < getGrpDataNum(); i++) {
        bool isSame = false;
        u32 chkNpcId = getTalkNpcId(i);
        for (u32 j = 0; j < setNum + 1; j++) {
            if (npcIdList[j] == chkNpcId) {
                isSame = true;
                break;
            }
        }
        if (!isSame) {
            npcIdList[setNum] = chkNpcId;
            setNum++;
        }
    }
    for (u32 i = 0; i < setNum; i++) {
        snprintf(LoadPath, sizeof(LoadPath), "%s_n%04d", Path.ptr(), npcIdList[i]);
        rSoundStreamRequest* pRes = static_cast<rSoundStreamRequest*>(sArchiveManager::getInstance()->createRes(rSoundStreamRequest::DTI, LoadPath, 1, false));
        if (pRes != nullptr) {
            cVoiceReqTbl* pData = new cVoiceReqTbl();
            if (pData != nullptr) {
                pData->mpRequest = pRes;
                pData->mNpcId = npcIdList[i];
                mVoiceReqData.add(pData);
            }
        }
    }
}

void cTalkMsgData::setDispGrpNo(u32 GrpNo) {
    mDispGrpNo = GrpNo;
    mDispPageNo = 0;
}

void cTalkMsgData::setDispGrpSerialNo(u32 SerialNo) {
    mDispPageNo = 0;
    if (mpMsgSetData != nullptr) {
        if (mpMsgSetData->mArray.mLength != 0) {
            unsigned int i0_3 = 0;
            for (rMsgSet* v0_5 = mpMsgSetData;;) {
                rMsgSet::cMsgGroup* t0 = v0_5->getGroupData(i0_3);
                if (t0 != nullptr) {
                    if (t0->mGroupSerial == SerialNo) {
                        mDispGrpNo = i0_3;
                        return;
                    }
                }
                if ((i0_3 + 1u) < mpMsgSetData->mArray.mLength) {
                    i0_3 += 1u;
                    v0_5 = mpMsgSetData;
                } else {
                    break;
                }
            }
        }
    } else {
        mDispGrpNo = 0;
    }
}

bool cTalkMsgData::addDispPageNo() {
    u32 t0 = mDispPageNo;
    mDispPageNo = t0 + 1u;
    if (mpMsgSetData != nullptr) {
        rMsgSet::cMsgGroup* t1 = mpMsgSetData->getGroupData(mDispGrpNo);
        if (t1 != nullptr) {
            return (t0 + 1u) < t1->getMsgDataNum();
        } else {
            return false;
        }
    } else {
        return false;
    }
}

u32 cTalkMsgData::getDispPageNum() {
    if (mpMsgSetData != nullptr) {
        rMsgSet::cMsgGroup* pGrpData = mpMsgSetData->getGroupData(mDispGrpNo);
        if (pGrpData != nullptr) {
            return pGrpData->getMsgDataNum();
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

u32 cTalkMsgData::getDispTime() {
    u32 b0_12;
    if (mpMsgSetData == nullptr) {
        b0_12 = 0;
    } else {
        rMsgSet::cMsgGroup* pGroup = mpMsgSetData->getGroupData(mDispGrpNo);
        if (pGroup == nullptr) {
            b0_12 = 0;
        } else {
            const u32 msgNum = pGroup->getMsgDataNum();
            if (msgNum == 0) {
                b0_12 = 0;
            } else {
                unsigned int i0_3 = 0;
                b0_12 = 0;
                for (;;) {
                    rMsgSet::cMsgData* pData = pGroup->getMsgData(i0_3);
                    if (pData != nullptr) {
                        b0_12 = b0_12 + pData->mDispTime;
                    }
                    if (msgNum != (i0_3 + 1u)) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
        }
    }
    return b0_12;
}

MT_CTSTR cTalkMsgData::getMessage(u32 GrpNo, u32 PageNo) {
    mDispGrpNo = GrpNo;
    mDispPageNo = PageNo;
    if (mpMsgSetData != nullptr) {
        if (mpMsgData != nullptr) {
            rMsgSet::cMsgGroup* t0 = mpMsgSetData->getGroupData(GrpNo);
            if (t0 != nullptr) {
                rMsgSet::cMsgData* t1 = t0->getMsgData(mDispPageNo);
                if (t1 != nullptr) {
                    return mpMsgData->getMessage(t1->getGmdIndex());
                } else {
                    return "";
                }
            } else {
                return "";
            }
        } else {
            return "";
        }
    } else {
        return "";
    }
}

MT_CTSTR cTalkMsgData::getMessage() {
    if (mpMsgSetData != nullptr) {
        if (mpMsgData != nullptr) {
            rMsgSet::cMsgGroup* pGrpData = mpMsgSetData->getGroupData(mDispGrpNo);
            if (pGrpData != nullptr) {
                rMsgSet::cMsgData* pMsgData = pGrpData->getMsgData(mDispPageNo);
                if (pMsgData != nullptr) {
                    return mpMsgData->getMessage(pMsgData->getGmdIndex());
                } else {
                    return "";
                }
            } else {
                return "";
            }
        } else {
            return "";
        }
    } else {
        return "";
    }
}

void cTalkMsgData::setDispGrpNoFromGrpType(u32 GrpType, bool IsChkHistory, bool IsForceUseGrp) {
    if (mpMsgSetData == nullptr) {
        setDispGrpNo(0);
        return;
    }
    s32 groupNum = mpMsgSetData->getMsgGroupNum();
    u32 grpNo = 0;
    u32 msgNum = 0;
    u32* pGroupArray = new u32[groupNum];
    memset(pGroupArray, 0, sizeof(u32) * groupNum);
    for (s32 i = 0; i < groupNum; i++) {
        rMsgSet::cMsgGroup* pGrpData = mpMsgSetData->getGroupData(i);
        if (pGrpData != nullptr) {
            if (pGrpData->mGroupType == GrpType) {
                bool isRegister = true;
                if (IsChkHistory) {
                    for (s32 j = 0; j < groupNum; j++) {
                        if (mpDispedMsgNo[j] == i) {
                            isRegister = false;
                            break;
                        }
                    }
                }
                if (isRegister) {
                    pGroupArray[msgNum] = i;
                    msgNum++;
                }
            }
        }
    }
    if (msgNum != 0) {
        grpNo = pGroupArray[MtRandom::getInstance().randomU32() % msgNum];
    }
    delete[] pGroupArray;
    setDispGrpNo(grpNo);
    for (s32 i = 0; i < groupNum; i++) {
        if (mpDispedMsgNo[i] == -1) {
            if (groupNum - 1 == i) {
                memset(mpDispedMsgNo, 0xff, sizeof(s32) * groupNum);
            } else {
                mpDispedMsgNo[i] = grpNo;
            }
            break;
        }
    }
    if (msgNum == 0 && IsChkHistory && IsForceUseGrp) {
        for (s32 i = 0; i < groupNum; i++) {
            if (mpDispedMsgNo[i] != -1) {
                rMsgSet::cMsgGroup* pGrpData = mpMsgSetData->getGroupData(mpDispedMsgNo[i]);
                if (pGrpData != nullptr) {
                    if (pGrpData->mGroupType == GrpType) {
                        mpDispedMsgNo[i] = -1;
                    }
                }
            }
        }
        setDispGrpNoFromGrpType(GrpType, true, false);
    }
}

bool cTalkMsgData::isExistGrpType(u32 GrpType, bool IsChkHistory) {
    bool b1_0;
    if (mpMsgSetData == nullptr) {
        b1_0 = false;
    } else {
        s32 groupNum = mpMsgSetData->getMsgGroupNum();
        if (groupNum > 0) {
            int i0_3 = 0;
            rMsgSet* v0_5 = mpMsgSetData;
            s32 j;
            for (;;) {
                rMsgSet::cMsgGroup* t0 = v0_5->getGroupData(static_cast<u32>(i0_3));
                if (t0 != nullptr) {
                    if (t0->mGroupType != GrpType) {
                        if ((i0_3 + 1) >= groupNum) {
                            break;
                        } else {
                            i0_3 += 1;
                            v0_5 = mpMsgSetData;
                        }
                    } else {
                        if (!IsChkHistory) {
                            b1_0 = true;
                            return b1_0;
                        } else {
                            s32* v1_1 = mpDispedMsgNo;
                            b1_0 = true;
                            j = 0;
                            for (;;) {
                                if (v1_1[j] == i0_3) {
                                    goto loop_583f44_end;
                                } else {
                                    if ((j + 1) < groupNum) {
                                        j = j + 1;
                                    } else {
                                        return b1_0;
                                    }
                                }
                            }
                            break;
                        }
                    }
                } else {
                    if ((i0_3 + 1) >= groupNum) {
                        break;
                    } else {
                        i0_3 += 1;
                        v0_5 = mpMsgSetData;
                    }
                }
            }
            loop_583f44_end:;
            b1_0 = false;
        } else {
            b1_0 = false;
        }
    }
    return b1_0;
}

u32 cTalkMsgData::getTalkNpcId() {
    if (mpMsgSetData != nullptr) {
        if (mpMsgData != nullptr) {
            rMsgSet::cMsgGroup* pGrpData = mpMsgSetData->getGroupData(mDispGrpNo);
            if (pGrpData != nullptr) {
                return pGrpData->getNpcId();
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

bool cTalkMsgData::isDispNpcName() {
    if (mpMsgSetData != nullptr) {
        if (mpMsgData != nullptr) {
            rMsgSet::cMsgGroup* pGrpData = mpMsgSetData->getGroupData(mDispGrpNo);
            if (pGrpData != nullptr) {
                return !pGrpData->mNameDispOff;
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

u32 cTalkMsgData::getDispGrpType() {
    if (mpMsgSetData != nullptr) {
        if (mpMsgData != nullptr) {
            rMsgSet::cMsgGroup* pGrpData = mpMsgSetData->getGroupData(mDispGrpNo);
            if (pGrpData != nullptr) {
                return pGrpData->getGroupType();
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

u32 cTalkMsgData::getDispMsgType() {
    if (mpMsgSetData != nullptr) {
        if (mpMsgData != nullptr) {
            rMsgSet::cMsgGroup* pGrpData = mpMsgSetData->getGroupData(mDispGrpNo);
            if (pGrpData != nullptr) {
                if (getDispPageNo() < pGrpData->mMsgData.mLength) {
                    rMsgSet::cMsgData* pMsgData = pGrpData->getMsgData(getDispPageNo());
                    if (pMsgData != nullptr) {
                        return pMsgData->getMsgType();
                    } else {
                        return 0;
                    }
                } else {
                    return 0;
                }
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

s32 cTalkMsgData::getVoiceReqNo() {
    if (mpMsgSetData != nullptr) {
        rMsgSet::cMsgGroup* pGrp = mpMsgSetData->getGroupData(mDispGrpNo);
        if (pGrp != nullptr) {
            rMsgSet::cMsgData* pMsgData = pGrp->getMsgData(mDispPageNo - 1u);
            if (pMsgData != nullptr) {
                return pMsgData->getVoiceReqNo();
            } else {
                return -1;
            }
        } else {
            return -1;
        }
    } else {
        return -1;
    }
}

u32 cTalkMsgData::getSetMotionNo() {
    if (mpMsgSetData != nullptr) {
        rMsgSet::cMsgGroup* pGrp = mpMsgSetData->getGroupData(mDispGrpNo);
        if (pGrp != nullptr) {
            rMsgSet::cMsgData* pMsgData = pGrp->getMsgData(mDispPageNo - 1u);
            if (pMsgData != nullptr) {
                return pMsgData->getSetMotionNo();
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

rSoundStreamRequest* cTalkMsgData::getVoiceReqResource(u32 NpcId) {
    for (u32 i = 0; i < mVoiceReqData.length(); i++) {
        if (mVoiceReqData[i]->mNpcId == NpcId) {
            return mVoiceReqData[i]->mpRequest;
        }
    }
    return nullptr;
}

const MtDTI& cTalkMsgData::getDTI() const {
    return cTalkMsgData::DTI;
}

cVoiceReqTbl::~cVoiceReqTbl() {
    if (mpRequest == nullptr) {
        return;
    }
    mpRequest->release();
    mpRequest = nullptr;
}

template MtTypedArray<cVoiceReqTbl>::~MtTypedArray();


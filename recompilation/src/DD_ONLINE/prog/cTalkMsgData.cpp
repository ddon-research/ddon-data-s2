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
#include "../../XFramework/rSoundStreamRequest.h"
#include "sArchiveManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void elf_v_ZdlPv(void*) __asm__("_ZdlPv");

const MtDTI& cTalkMsgData::getDTI() const {
    return cTalkMsgData::DTI;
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

cTalkMsgData::~cTalkMsgData() {
    reset();
}

__attribute__((weak)) void cTalkMsgData::createProperty(MtPropertyList& s) {
}

MtUI* cTalkMsgData::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

__attribute__((weak)) void cTalkMsgData::reset() {
    DDON_STUB("cTalkMsgData::reset")
    /* stub */
}

void cTalkMsgData::setMsgData(rGUIMessage* pMsgData) {
    mpMsgData = pMsgData;
    if (pMsgData == nullptr) {
        return;
    }
    pMsgData->addRef();
}

void cTalkMsgData::setMsgSetData(rMsgSet* pMsgSetData) {
    // Approximate from the ELF
    if (pMsgSetData == nullptr) {
        return;
    }
    mpMsgSetData = pMsgSetData;
    pMsgSetData->addRef();
    if (mpDispedMsgNo != nullptr) {
        elf_v_ZdlPv(static_cast<void*>(mpDispedMsgNo));
        mpDispedMsgNo = nullptr;
        void* t1 = MtMemoryAllocator::getAllocator(cTalkMsgData::DTI)->memAlloc(static_cast<size_t>(pMsgSetData->mArray.mLength) * 4, 16u);
        mpDispedMsgNo = static_cast<s32*>(t1);
        memset(t1, 255, static_cast<size_t>(pMsgSetData->mArray.mLength) * 4);
    } else {
        void* t1 = MtMemoryAllocator::getAllocator(cTalkMsgData::DTI)->memAlloc(static_cast<size_t>(pMsgSetData->mArray.mLength) * 4, 16u);
        mpDispedMsgNo = static_cast<s32*>(t1);
        memset(t1, 255, static_cast<size_t>(pMsgSetData->mArray.mLength) * 4);
    }
}

__attribute__((weak)) void cTalkMsgData::setVoiceReqTblFromQuest(u32 QuestNo) {
    DDON_STUB("cTalkMsgData::setVoiceReqTblFromQuest")
    /* stub */
}

__attribute__((weak)) void cTalkMsgData::setVoiceReqTblFromEvent(u32 StageNo, u32 EventNo) {
    DDON_STUB("cTalkMsgData::setVoiceReqTblFromEvent")
    /* stub */
}

__attribute__((weak)) void cTalkMsgData::setVoiceReqTblCore(MtString Path) {
    DDON_STUB("cTalkMsgData::setVoiceReqTblCore")
    /* stub */
}

void cTalkMsgData::setDispGrpNo(u32 GrpNo) {
    mDispGrpNo = GrpNo;
    mDispPageNo = 0;
}

void cTalkMsgData::setDispGrpSerialNo(u32 SerialNo) {
    // Approximate from the ELF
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

__attribute__((weak)) u32 cTalkMsgData::getDispTime() {
    DDON_STUB("cTalkMsgData::getDispTime")
    return {};
}

MT_CTSTR cTalkMsgData::getMessage(u32 GrpNo, u32 PageNo) {
    // Approximate from the ELF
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

u32 cTalkMsgData::getGrpDataNum() {
    if (mpMsgSetData != nullptr) {
        return mpMsgSetData->getMsgGroupNum();
    } else {
        return 0;
    }
}

__attribute__((weak)) void cTalkMsgData::setDispGrpNoFromGrpType(u32 GrpType, bool IsChkHistory, bool IsForceUseGrp) {
    DDON_STUB("cTalkMsgData::setDispGrpNoFromGrpType")
    /* stub */
}

bool cTalkMsgData::isExistGrpType(u32 GrpType, bool IsChkHistory) {
    // Approximate from the ELF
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

__attribute__((weak)) rSoundStreamRequest* cTalkMsgData::getVoiceReqResource(u32 NpcId) {
    DDON_STUB("cTalkMsgData::getVoiceReqResource")
    return nullptr;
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

inline cTalkMsgData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cTalkMsgData::MyDTI cTalkMsgData::DTI("cTalkMsgData", &::MtObject::DTI, 80ul, 0u, 0u);

__attribute__((weak)) MtObject* cTalkMsgData::MyDTI::newInstance() const {
    return new (16u) cTalkMsgData;
}

cVoiceReqTbl::~cVoiceReqTbl() {
    if (mpRequest == nullptr) {
        return;
    }
    mpRequest->release();
    mpRequest = nullptr;
}

template MtTypedArray<cVoiceReqTbl>::~MtTypedArray();


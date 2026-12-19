// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include "cAcquirementData.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "../../XFramework/cResource.h"
#include "cUIObject.h"
#include "rAcquirement.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUIMessage.h"
#include "sArchiveManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cAcquirement::cCustomSkillData::getDTI() const {
    return cAcquirement::cCustomSkillData::DTI;
}

void* cAcquirement::cCustomSkillData::operator new(size_t sz, u32 align) {
    return ::cAcquirement::cCustomSkillData::getAllocator()->memAlloc(sz, align, ::cAcquirement::cCustomSkillData::DTI.getID());
}

cAcquirement::cCustomSkillData::cCustomSkillData() {
    DDON_STUB("cAcquirement::cCustomSkillData::cCustomSkillData")
    /* stub */
}

__attribute__((noinline)) cAcquirement::cCustomSkillData::~cCustomSkillData() {
    DDON_STUB("cAcquirement::cCustomSkillData::~cCustomSkillData")
    /* stub */
}

bool cAcquirement::cCustomSkillData::isComplete() const {
    if (mpData != nullptr) {
        if (mpMsgInfo != nullptr) {
            return mpMsgCommand != nullptr;
        }
    }
    return false;
}

const rAcquirement::cCustomSkillData* cAcquirement::cCustomSkillData::getDataFromId(u32 skill_id) const {
    // Approximate from the ELF
    rAcquirement::cCustomSkillData* v2_0;
    if (mpData == nullptr) {
        v2_0 = nullptr;
    } else {
        u32 v0_9 = mpData->getDataNum();
        if (v0_9 == 0) {
            v2_0 = nullptr;
        } else {
            for (unsigned int i0_2 = 0;;) {
                rAcquirement::cCustomSkillData* t0 = mpData->getData(i0_2);
                if (t0 != nullptr) {
                    if (t0->mId == skill_id) {
                        v2_0 = t0;
                        break;
                    }
                }
                if ((i0_2 + 1u) < v0_9) {
                    i0_2 += 1u;
                } else {
                    v2_0 = nullptr;
                    break;
                }
            }
        }
    }
    return v2_0;
}

const rAcquirement::cCustomSkillData* cAcquirement::cCustomSkillData::getData(u32 index) const {
    if (mpData != nullptr) {
        if (index < mpData->getDataNum()) {
            return mpData->getData(index);
        }
    }
    return nullptr;
}

u32 cAcquirement::cCustomSkillData::length() const {
    if (mpData != nullptr) {
        return mpData->getDataNum();
    } else {
        return 0;
    }
}

__attribute__((weak)) u32 cAcquirement::cCustomSkillData::getIconId(u32 skill_id) const {
    DDON_STUB("cAcquirement::cCustomSkillData::getIconId")
    return {};
}

__attribute__((weak)) u32 cAcquirement::cCustomSkillData::getNameIndex(u32 skill_id) const {
    DDON_STUB("cAcquirement::cCustomSkillData::getNameIndex")
    return {};
}

MT_CTSTR cAcquirement::cCustomSkillData::getInfoMsg(u32 skill_id, u32 lv) const {
    // Approximate from the ELF
    if (mpData != nullptr) {
        u32 v0_10 = mpData->getDataNum();
        if (v0_10 != 0) {
            for (unsigned int i0_3 = 0;;) {
                rAcquirement::cCustomSkillData* t0 = mpData->getData(i0_3);
                if (t0 != nullptr) {
                    if (t0->mId == skill_id) {
                        if (mpMsgInfo != nullptr) {
                            if (t0->mMsgNameIndex < mpMsgInfo->mMessageNum) {
                                return mpMsgInfo->getMessage(t0->mMsgNameIndex);
                            }
                        }
                        return "";
                    }
                }
                if ((i0_3 + 1u) < v0_10) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    return "";
}

MT_CTSTR cAcquirement::cCustomSkillData::getCommandMsg(u32 skill_id, u32 lv) const {
    // Approximate from the ELF
    if (mpData != nullptr) {
        u32 v0_10 = mpData->getDataNum();
        if (v0_10 != 0) {
            for (unsigned int i0_3 = 0;;) {
                rAcquirement::cCustomSkillData* t0 = mpData->getData(i0_3);
                if (t0 != nullptr) {
                    if (t0->mId == skill_id) {
                        if (mpMsgCommand != nullptr) {
                            if (t0->mMsgNameIndex < mpMsgCommand->mMessageNum) {
                                return mpMsgCommand->getMessage(t0->mMsgNameIndex);
                            }
                        }
                        return "";
                    }
                }
                if ((i0_3 + 1u) < v0_10) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    return "";
}

void cAcquirement::cCustomSkillData::releaseResource() {
    if (mpData != nullptr) {
        mpData->release();
        mpData = nullptr;
    }
    if (mpMsgInfo != nullptr) {
        mpMsgInfo->release();
        mpMsgInfo = nullptr;
    }
    if (mpMsgCommand == nullptr) {
        return;
    }
    mpMsgCommand->release();
    mpMsgCommand = nullptr;
}

void cAcquirement::cCustomSkillData::loadResource() {
    // Approximate from the ELF
    if (mpData == nullptr) {
        sArchiveManager* t0 = ::sArchiveManager::getInstance();
        ARC_TAGID t1 = mTag;
        mpData = static_cast<rAcquirement::rCustomSkillData*>(t0->createRes(t1, ::rArchiveListArray::convSearchId("RES_ID_COSTOM_SKILL_DATA_CSD"), 129u, false));
        if (mpMsgInfo == nullptr) {
            sArchiveManager* t2 = ::sArchiveManager::getInstance();
            ARC_TAGID t3 = mTag;
            mpMsgInfo = static_cast<rGUIMessage*>(t2->createRes(t3, ::rArchiveListArray::convSearchId("RES_ID_CUSTOM_SKILL_INFO_GMD"), 129u, false));
            if (mpMsgCommand == nullptr) {
                sArchiveManager* t4 = ::sArchiveManager::getInstance();
                ARC_TAGID t5 = mTag;
                mpMsgCommand = static_cast<rGUIMessage*>(t4->createRes(t5, ::rArchiveListArray::convSearchId("RES_ID_CUSTOM_SKILL_COMMAND_GMD"), 129u, false));
            }
        } else {
            if (mpMsgCommand == nullptr) {
                sArchiveManager* t4 = ::sArchiveManager::getInstance();
                ARC_TAGID t5 = mTag;
                mpMsgCommand = static_cast<rGUIMessage*>(t4->createRes(t5, ::rArchiveListArray::convSearchId("RES_ID_CUSTOM_SKILL_COMMAND_GMD"), 129u, false));
            }
        }
    } else {
        if (mpMsgInfo == nullptr) {
            sArchiveManager* t2 = ::sArchiveManager::getInstance();
            ARC_TAGID t3 = mTag;
            mpMsgInfo = static_cast<rGUIMessage*>(t2->createRes(t3, ::rArchiveListArray::convSearchId("RES_ID_CUSTOM_SKILL_INFO_GMD"), 129u, false));
            if (mpMsgCommand == nullptr) {
                sArchiveManager* t4 = ::sArchiveManager::getInstance();
                ARC_TAGID t5 = mTag;
                mpMsgCommand = static_cast<rGUIMessage*>(t4->createRes(t5, ::rArchiveListArray::convSearchId("RES_ID_CUSTOM_SKILL_COMMAND_GMD"), 129u, false));
            }
        } else {
            if (mpMsgCommand == nullptr) {
                sArchiveManager* t4 = ::sArchiveManager::getInstance();
                ARC_TAGID t5 = mTag;
                mpMsgCommand = static_cast<rGUIMessage*>(t4->createRes(t5, ::rArchiveListArray::convSearchId("RES_ID_CUSTOM_SKILL_COMMAND_GMD"), 129u, false));
            }
        }
    }
}

inline cAcquirement::cCustomSkillData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAcquirement::cCustomSkillData::MyDTI cAcquirement::cCustomSkillData::DTI("cAcquirement::cCustomSkillData", &::cAcquirement::cSkillDataBase::DTI, 72ul, 0u, 0u);

__attribute__((weak)) MtObject* cAcquirement::cCustomSkillData::MyDTI::newInstance() const {
    DDON_STUB("cAcquirement::cCustomSkillData::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cAcquirement::cNormalSkillData::getDTI() const {
    return cAcquirement::cNormalSkillData::DTI;
}

void* cAcquirement::cNormalSkillData::operator new(size_t sz, u32 align) {
    return ::cAcquirement::cNormalSkillData::getAllocator()->memAlloc(sz, align, ::cAcquirement::cNormalSkillData::DTI.getID());
}

cAcquirement::cNormalSkillData::cNormalSkillData() {
    DDON_STUB("cAcquirement::cNormalSkillData::cNormalSkillData")
    /* stub */
}

__attribute__((noinline)) cAcquirement::cNormalSkillData::~cNormalSkillData() {
    DDON_STUB("cAcquirement::cNormalSkillData::~cNormalSkillData")
    /* stub */
}

bool cAcquirement::cNormalSkillData::isComplete() const {
    if (mpData != nullptr) {
        if (mpMsgInfo != nullptr) {
            return mpMsgCommand != nullptr;
        }
    }
    return false;
}

const rAcquirement::cNormalSkillData* cAcquirement::cNormalSkillData::getDataFromSkillIndex(u32 skill_index) const {
    // Approximate from the ELF
    rAcquirement::cNormalSkillData* v2_0;
    if (mpData == nullptr) {
        v2_0 = nullptr;
    } else {
        u32 v0_9 = mpData->getDataNum();
        if (v0_9 == 0) {
            v2_0 = nullptr;
        } else {
            for (unsigned int i0_2 = 0;;) {
                rAcquirement::cNormalSkillData* t0 = mpData->getData(i0_2);
                if (t0 != nullptr) {
                    if (t0->mIndex == skill_index) {
                        v2_0 = t0;
                        break;
                    }
                }
                if ((i0_2 + 1u) < v0_9) {
                    i0_2 += 1u;
                } else {
                    v2_0 = nullptr;
                    break;
                }
            }
        }
    }
    return v2_0;
}

const rAcquirement::cNormalSkillData* cAcquirement::cNormalSkillData::getDataFromPreIndex(u32 pre_index) const {
    // Approximate from the ELF
    rAcquirement::cNormalSkillData* v2_0;
    if (mpData == nullptr) {
        v2_0 = nullptr;
    } else {
        u32 v0_9 = mpData->getDataNum();
        if (v0_9 == 0) {
            v2_0 = nullptr;
        } else {
            for (unsigned int i0_2 = 0;;) {
                rAcquirement::cNormalSkillData* t0 = mpData->getData(i0_2);
                if (t0 != nullptr) {
                    if (t0->mPreSkillIndex == pre_index) {
                        v2_0 = t0;
                        break;
                    }
                }
                if ((i0_2 + 1u) < v0_9) {
                    i0_2 += 1u;
                } else {
                    v2_0 = nullptr;
                    break;
                }
            }
        }
    }
    return v2_0;
}

const rAcquirement::cNormalSkillData* cAcquirement::cNormalSkillData::getData(u32 index) const {
    if (mpData != nullptr) {
        if (index < mpData->getDataNum()) {
            return mpData->getData(index);
        }
    }
    return nullptr;
}

u32 cAcquirement::cNormalSkillData::length() const {
    if (mpData != nullptr) {
        return mpData->getDataNum();
    } else {
        return 0;
    }
}

__attribute__((weak)) u32 cAcquirement::cNormalSkillData::getMsgIndex(u32 skill_index) const {
    DDON_STUB("cAcquirement::cNormalSkillData::getMsgIndex")
    return {};
}

__attribute__((weak)) u32 cAcquirement::cNormalSkillData::getIconId(u32 skill_index) const {
    DDON_STUB("cAcquirement::cNormalSkillData::getIconId")
    return {};
}

void cAcquirement::cNormalSkillData::releaseResource() {
    if (mpData != nullptr) {
        mpData->release();
        mpData = nullptr;
    }
    if (mpMsgInfo != nullptr) {
        mpMsgInfo->release();
        mpMsgInfo = nullptr;
    }
    if (mpMsgCommand == nullptr) {
        return;
    }
    mpMsgCommand->release();
    mpMsgCommand = nullptr;
}

void cAcquirement::cNormalSkillData::loadResource() {
    // Approximate from the ELF
    if (mpData == nullptr) {
        sArchiveManager* t0 = ::sArchiveManager::getInstance();
        ARC_TAGID t1 = mTag;
        mpData = static_cast<rAcquirement::rNormalSkillData*>(t0->createRes(t1, ::rArchiveListArray::convSearchId("RES_ID_NORMAL_SKILL_DATA_NSD"), 129u, false));
        if (mpMsgInfo == nullptr) {
            sArchiveManager* t2 = ::sArchiveManager::getInstance();
            ARC_TAGID t3 = mTag;
            mpMsgInfo = static_cast<rGUIMessage*>(t2->createRes(t3, ::rArchiveListArray::convSearchId("RES_ID_NORMAL_SKILL_INFO_GMD"), 129u, false));
            if (mpMsgCommand == nullptr) {
                sArchiveManager* t4 = ::sArchiveManager::getInstance();
                ARC_TAGID t5 = mTag;
                mpMsgCommand = static_cast<rGUIMessage*>(t4->createRes(t5, ::rArchiveListArray::convSearchId("RES_ID_NORMAL_SKILL_COMMAND_GMD"), 129u, false));
            }
        } else {
            if (mpMsgCommand == nullptr) {
                sArchiveManager* t4 = ::sArchiveManager::getInstance();
                ARC_TAGID t5 = mTag;
                mpMsgCommand = static_cast<rGUIMessage*>(t4->createRes(t5, ::rArchiveListArray::convSearchId("RES_ID_NORMAL_SKILL_COMMAND_GMD"), 129u, false));
            }
        }
    } else {
        if (mpMsgInfo == nullptr) {
            sArchiveManager* t2 = ::sArchiveManager::getInstance();
            ARC_TAGID t3 = mTag;
            mpMsgInfo = static_cast<rGUIMessage*>(t2->createRes(t3, ::rArchiveListArray::convSearchId("RES_ID_NORMAL_SKILL_INFO_GMD"), 129u, false));
            if (mpMsgCommand == nullptr) {
                sArchiveManager* t4 = ::sArchiveManager::getInstance();
                ARC_TAGID t5 = mTag;
                mpMsgCommand = static_cast<rGUIMessage*>(t4->createRes(t5, ::rArchiveListArray::convSearchId("RES_ID_NORMAL_SKILL_COMMAND_GMD"), 129u, false));
            }
        } else {
            if (mpMsgCommand == nullptr) {
                sArchiveManager* t4 = ::sArchiveManager::getInstance();
                ARC_TAGID t5 = mTag;
                mpMsgCommand = static_cast<rGUIMessage*>(t4->createRes(t5, ::rArchiveListArray::convSearchId("RES_ID_NORMAL_SKILL_COMMAND_GMD"), 129u, false));
            }
        }
    }
}

inline cAcquirement::cNormalSkillData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAcquirement::cNormalSkillData::MyDTI cAcquirement::cNormalSkillData::DTI("cAcquirement::cNormalSkillData", &::cAcquirement::cSkillDataBase::DTI, 72ul, 0u, 0u);

__attribute__((weak)) MtObject* cAcquirement::cNormalSkillData::MyDTI::newInstance() const {
    DDON_STUB("cAcquirement::cNormalSkillData::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cAcquirement::cSkillDataBase::getDTI() const {
    return cAcquirement::cSkillDataBase::DTI;
}

cAcquirement::cSkillDataBase::~cSkillDataBase() {
    DDON_STUB("cAcquirement::cSkillDataBase::~cSkillDataBase")
    /* stub */
}

void cAcquirement::cSkillDataBase::release() {
    releaseResource();
    cArcLoaderBase* const t0 = ::sArchiveManager::INVALID_TICKET;
    if (mTicket != t0) {
        ::sArchiveManager::getInstance()->returnTicket(mTicket);
        mTicket = t0;
    }
    mTag = 0;
    mJobId = 0;
}

__attribute__((weak)) void cAcquirement::cSkillDataBase::load(u32 job_id) {
    mCS.lock();
    if (mJobId != job_id) {
        releaseResource();
        const TICKET t1 = mTicket;
        const TICKET t2 = sArchiveManager::INVALID_TICKET;
        if (t1 != t2) {
            sArchiveManager::getInstance()->returnTicket(t1);
            mTicket = t2;
        }
        mTag = 0;
        mJobId = 0;
        if (job_id != 0) {
            mJobId = job_id;
            MtString str;
            str.format(mTagStr.ptr(), job_id);
            mTag = rArchiveListArray::convTagId(str.ptr());
            loadResource();
            if (!isComplete()) {
                mTicket = sArchiveManager::getInstance()->IssueTicket();
                if (mTicket != t2) {
                    sArchiveManager::getInstance()->addTagEx(mTicket, mTag);
                    sArchiveManager::getInstance()->attestationTicket(mTicket);
                }
            }
        }
    }
    mCS.unlock();
}

bool cAcquirement::cSkillDataBase::updateLoad() {
    // Approximate from the ELF
    cArcLoaderBase* const t0 = ::sArchiveManager::INVALID_TICKET;
    if (mTicket != t0) {
        if (::sArchiveManager::getInstance()->isTicketLoadFinish(mTicket)) {
            if (::scePthreadMutexLock(&mCS.mCSection) != 0) {
                ::abort();
            }
            loadResource();
            if (t0 != mTicket) {
                ::sArchiveManager::getInstance()->returnTicket(mTicket);
                mTicket = t0;
            }
            if (::scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                ::abort();
            }
            return true;
        } else {
            return false;
        }
    } else {
        return true;
    }
}

bool cAcquirement::cSkillDataBase::isComplete() const {
    return true;
}

MT_CTSTR cAcquirement::cSkillDataBase::getMsg(rGUIMessage* pRes, u32 index) const {
    if (pRes != nullptr) {
        if (index < pRes->mMessageNum) {
            return pRes->getMessage(index);
        }
    }
    return "";
}

inline cAcquirement::cSkillDataBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAcquirement::cSkillDataBase::MyDTI cAcquirement::cSkillDataBase::DTI("cAcquirement::cSkillDataBase", &::cUIObject::DTI, 48ul, 0u, 0u);

__attribute__((weak)) MtObject* cAcquirement::cSkillDataBase::MyDTI::newInstance() const {
    DDON_STUB("cAcquirement::cSkillDataBase::MyDTI::newInstance")
    return nullptr;
}


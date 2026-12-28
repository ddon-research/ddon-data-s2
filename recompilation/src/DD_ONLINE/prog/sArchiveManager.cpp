// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <sce_atomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sArchiveManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtFile.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "cArcLoader.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rArchive.h"
#include "rArchiveListArray.h"
#include "rArchiveListTag.h"
#include "res_ptr.h"
#include "../../XFramework/sResource.h"
#include "sResourceExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline sArchiveManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sArchiveManager::MyDTI sArchiveManager::DTI("sArchiveManager", &::cSystem::DTI, 0x7CE58ul, 0u, 0u);

sArchiveManager* sArchiveManager::mpInstance;

MtObject* sArchiveManager::MyDTI::newInstance() const {
    return new (16u) sArchiveManager;
}

void* sArchiveManager::operator new(size_t sz, u32 align) {
    return sArchiveManager::getAllocator()->memAlloc(sz, align, sArchiveManager::DTI.getID());
}

sArchiveManager::sArchiveManager() {
    setThreadSafe(true);
    mpInstance = this;
    mLastError = 0;
    memset(mprPack, 0, sizeof(mprPack));
    initTicket();
    initArcLoader();
    mArcLoaderMode = 0;
    mpAla = static_cast<rArchive*>(sResource::getInstance()->create(rArchive::DTI, "ps4_rom\\ala", 1));
    loadAlaFileAll();
    if (mpAla != nullptr) {
        mpAla->release();
        mpAla = nullptr;
    }
}

sArchiveManager::~sArchiveManager() {
    destroyTicketArchive();
    clearAlaFiles();
    if (mpAla != nullptr) {
        mpAla->release();
        mpAla = nullptr;
    }
    mpInstance = nullptr;
}

void sArchiveManager::reset() {
    clearAlaFiles();
}

void sArchiveManager::move() {
    if (sResource::getInstance()->mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&sResource::getInstance()->mCS.mCSection) != 0) {
            abort();
        }
    }
    moveTicket();
    moveArcLoader();
    if (!(sResource::getInstance()->mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&sResource::getInstance()->mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) void sArchiveManager::moveTicket() {
    DDON_STUB("sArchiveManager::moveTicket")
    /* stub */
}

void sArchiveManager::moveArcLoader() {
    u32 now_num = 256 < mArcLoaderReqIndex ? 256 : mArcLoaderReqIndex;
    for (u32 i = mArcLoaderNum; i < now_num; i++) {
        cArcLoaderBase* p_base = mArcLoaderStack[i];
        if (p_base) {
            p_base->updateLoadFilish();
        }
    }
    mArcLoaderNum = now_num;
    if (mArcLoaderRelease) {
        moveArcLoaderErase();
        mArcLoaderRelease = false;
    }
    if (mArcLoaderMode == 0) {
        mpArcLoaderActive = nullptr;
        pickArcLoaderInit();
        cArcLoaderBase* p_loader = pickArcLoader(cLocalFunc::pickFuncAll);
        while (moveArcLoaderLoadReq(p_loader)) {
            p_loader = pickArcLoader(cLocalFunc::pickFuncAll);
        }
    } else {
        if (!mpArcLoaderActive) {
            mpArcLoaderActive = pickArcLoader(cLocalFunc::pickFuncOnce);
        }
        moveArcLoaderLoadReq(mpArcLoaderActive);
    }
    u32 arc_loader_num = mArcLoaderNum;
    for (u32 i = 0; i < arc_loader_num; i++) {
        cArcLoaderBase* p_tmp = mArcLoaderStack[i];
        moveArcLoaderLoadFinish(p_tmp);
    }
    cArcLoaderBase* p_arc_loader = mpArcLoaderActive;
    if (p_arc_loader && p_arc_loader->isLoadFinish()) {
        mpArcLoaderActive = nullptr;
    }
    mArcLoaderReqIndex = mArcLoaderNum;
}

void sArchiveManager::loadAlaFile(u32 targetTagNo) {
    MT_CHAR tmp[32];
    
    snprintf(tmp, sizeof(tmp), "ala\\%02x", targetTagNo);
    
    cSystem::cAutoCriticalSection cs(this);
    if (mpArchiveListArray[targetTagNo].mpPtr == nullptr) {
        rArchiveListArray* p_res = static_cast<rArchiveListArray*>(
            sResource::getInstance()->create(rArchiveListArray::DTI, tmp, 1));
        mpArchiveListArray[targetTagNo] = p_res;
    
        if (p_res != nullptr) {
            p_res->release();
        }
    }
}

ARC_TAGID sArchiveManager::getArchiveListNodeOnTag(ARC_TAGID tagId, ARC_SEARCHID searchId) {
    if (tagId != 0) {
        u32 t0 = rArchiveListArray::convTargetTagtNo(tagId);
        loadAlaFile(t0);
        if (mpArchiveListArray.elems[(t0 <= 127u) ? t0 : 0u].mpPtr != nullptr) {
            cArchiveListNode* p_node = mpArchiveListArray.elems[(t0 <= 127u) ? t0 : 0u].mpPtr->searchListNode(tagId, searchId);
            if (p_node != nullptr) {
                return p_node->getTagId();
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

bool sArchiveManager::isEnableArcTag(ARC_TAGID tagId) {
    if (tagId != 0) {
        u32 t0 = rArchiveListArray::convTargetTagtNo(tagId);
        loadAlaFile(t0);
        if (mpArchiveListArray.elems[(t0 <= 127u) ? t0 : 0u].mpPtr != nullptr) {
            cArchiveListTag* t1 = mpArchiveListArray.elems[(t0 <= 127u) ? t0 : 0u].mpPtr->searchListTag(tagId);
            return t1 != nullptr;
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool sArchiveManager::isEnableArcRes(ARC_TAGID tagId, ARC_SEARCHID searchId) {
    if (tagId != 0) {
        u32 t0 = rArchiveListArray::convTargetTagtNo(tagId);
        loadAlaFile(t0);
        if (mpArchiveListArray.elems[(t0 <= 127u) ? t0 : 0u].mpPtr != nullptr) {
            cArchiveListNode* p_node = mpArchiveListArray.elems[(t0 <= 127u) ? t0 : 0u].mpPtr->searchListNode(tagId, searchId);
            if (p_node != nullptr) {
                return p_node->mResId != 0;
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

cResource* sArchiveManager::createRes(u64 resId, u32 mode, bool warningOff) {
    if (resId != 0) {
        return sResource::getInstance()->create(resId);
    } else {
        return nullptr;
    }
}

cResource* sArchiveManager::createRes(ARC_TAGID tag, ARC_SEARCHID searchId, u32 mode, bool warningOff) {
    if (tag != 0) {
        u32 t0 = rArchiveListArray::convTargetTagtNo(tag);
        loadAlaFile(t0);
        if (mpArchiveListArray.elems[(t0 <= 127u) ? t0 : 0u].mpPtr != nullptr) {
            cArchiveListNode* p_node = mpArchiveListArray.elems[(t0 <= 127u) ? t0 : 0u].mpPtr->searchListNode(tag, searchId);
            if (p_node != nullptr) {
                u64 res_id = p_node->mResId;
                if (res_id != 0) {
                    cResource* p_res = sResource::getInstance()->create(res_id);
                    if (p_res == nullptr) {
                        mLastError = 2;
                        return nullptr;
                    } else {
                        return p_res;
                    }
                } else {
                    return nullptr;
                }
            } else {
                mLastError = 1;
                return nullptr;
            }
        } else {
            mLastError = 1;
            return nullptr;
        }
    } else {
        mLastError = 1;
        return nullptr;
    }
}

cResource* sArchiveManager::createRes(const MtDTI& dti, MT_CTSTR path, u32 mode, bool warningOff) {
    if ((*path) != 0) {
        u64 resId = sResource::getInstance()->makeID(dti, path);
        cResource* p_res = sResource::getInstance()->create(resId);
        if (p_res == nullptr) {
            mLastError = 2;
        }
        return p_res;
    } else {
        cResource* p_res = sResource::getInstance()->create(0ul);
        if (p_res == nullptr) {
            mLastError = 2;
        }
        return p_res;
    }
}

cResource* sArchiveManager::createRes(MT_CTSTR tagName, MT_CTSTR searchName, u32 mode, bool warningOff) {
    ARC_TAGID t0 = rArchiveListArray::convTagId(tagName);
    ARC_SEARCHID t1 = rArchiveListArray::convSearchId(searchName);
    if (t0 != 0) {
        u32 t2 = rArchiveListArray::convTargetTagtNo(t0);
        loadAlaFile(t2);
        if (mpArchiveListArray.elems[(t2 <= 127u) ? t2 : 0u].mpPtr != nullptr) {
            cArchiveListNode* t3 = mpArchiveListArray.elems[(t2 <= 127u) ? t2 : 0u].mpPtr->searchListNode(t0, t1);
            if (t3 != nullptr) {
                if (t3->mResId != 0) {
                    cResource* t4 = sResource::getInstance()->create(t3->mResId);
                    if (t4 == nullptr) {
                        mLastError = 2;
                        return nullptr;
                    } else {
                        return t4;
                    }
                } else {
                    return nullptr;
                }
            } else {
                mLastError = 1;
                return nullptr;
            }
        } else {
            mLastError = 1;
            return nullptr;
        }
    } else {
        mLastError = 1;
        return nullptr;
    }
}

void sArchiveManager::setArcLoadMode(u32 mode) {
    mArcLoaderMode = mode;
}

u32 sArchiveManager::getTagLoadState(ARC_TAGID t) {
    if (t != 0) {
        u32 t0 = rArchiveListArray::convTargetTagtNo(t);
        loadAlaFile(t0);
        if (mpArchiveListArray.elems[(t0 <= 127u) ? t0 : 0u].mpPtr != nullptr) {
            cArchiveListTag* t1 = mpArchiveListArray.elems[(t0 <= 127u) ? t0 : 0u].mpPtr->searchListTag(t);
            if (t1 != nullptr) {
                MT_CTSTR p_path = t1->mpArcPath;
                if (p_path != nullptr) {
                    MT_CHAR path[64];
                    snprintf(path, 64ul, "%s%s", "ps4_rom\\", p_path);
                    cResource* t3 = static_cast<sResourceExt*>(sResource::getInstance())->findResourceTbl(rArchive::DTI, path);
                    if (t3 != nullptr) {
                        if ((t3->mState & 64u) == 0) {
                            if ((t3->mState & 16u) == 0) {
                                return (~(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t3) + 84))) & 1u;
                            } else {
                                return 2;
                            }
                        } else {
                            return 4;
                        }
                    } else {
                        return 6;
                    }
                } else {
                    return 5;
                }
            } else {
                return 5;
            }
        } else {
            return 5;
        }
    } else {
        return 5;
    }
}

MT_CTSTR sArchiveManager::getArchivePath(ARC_TAGID tag) {
    if (tag != 0) {
        u32 t0 = rArchiveListArray::convTargetTagtNo(tag);
        loadAlaFile(t0);
        if (mpArchiveListArray.elems[(t0 <= 127u) ? t0 : 0u].mpPtr != nullptr) {
            cArchiveListTag* p_tag = mpArchiveListArray.elems[(t0 <= 127u) ? t0 : 0u].mpPtr->searchListTag(tag);
            if (p_tag != nullptr) {
                return p_tag->mpArcPath;
            } else {
                return nullptr;
            }
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

void sArchiveManager::moveArcLoaderErase() {
    s32 del_idx = findEnableArcLoaderStack(0, false);
    s32 begin_idx = del_idx + 1;
    while (del_idx >= 0) {
        s32 enable_idx = findEnableArcLoaderStack(begin_idx, true);
        if (enable_idx < 0) {
            break;
        }
        cArcLoaderBase* p_tmp_del = mArcLoaderStack[del_idx];
        cArcLoaderBase* p_tmp_enable = mArcLoaderStack[enable_idx];
        mArcLoaderStack[del_idx] = p_tmp_enable;
        mArcLoaderStack[enable_idx] = p_tmp_del;
        p_tmp_enable->mHandle = static_cast<s16>(del_idx);
        begin_idx = enable_idx + 1;
        del_idx = findEnableArcLoaderStack(del_idx + 1, false);
    }
    s32 ref_num = mArcLoaderNum;
    for (s32 i = 0; i < ref_num; i++) {
        cArcLoaderBase* p_tmp = mArcLoaderStack[i];
        if (p_tmp == nullptr) {
            mArcLoaderNum = i;
            break;
        }
    }
}

bool sArchiveManager::moveArcLoaderLoadReq(cArcLoaderBase* pLoader) {
    MtProfiler::Profile __profile("", 0, false);
    if (pLoader == nullptr) {
        return false;
    }
    switch (pLoader->getStateArcLoader()) {
    case cArcLoaderBase::STATE_WAIT:
        pLoader->setStateArcLoader(cArcLoaderBase::STATE_STACK);
        break;
    case cArcLoaderBase::STATE_STACK:
        break;
    default:
        return true;
    }
    for (u32 req_idx = pLoader->mReqNum; req_idx < pLoader->mNum; ++req_idx, pLoader->mReqNum = req_idx) {
        rArchive* p_arc = pLoader->getArcPtr(req_idx);
        if (p_arc == nullptr) {
            if (sResource::getInstance()->mLoadNum >= 512) {
                return false;
            }
            ARC_TAGID ptag = pLoader->mpTag[req_idx];
            p_arc = loadArchiveTag(ptag, 2);
            pLoader->setArcPtrIndex(p_arc, req_idx);
            if (p_arc != nullptr) {
                u32 num = mArcLoaderNum;
                for (u32 i = 0; i < num; ++i) {
                    cArcLoaderBase* p_base = mArcLoaderStack[i];
                    if (p_base != pLoader) {
                        p_base->updateLoadFilishRes(ptag, p_arc);
                    }
                }
            }
        }
    }
    pLoader->setStateArcLoader(cArcLoaderBase::STATE_ACTIVE);
    return true;
}

void sArchiveManager::moveArcLoaderLoadFinish(cArcLoaderBase* pLoader) {
    if (pLoader == nullptr) {
        return;
    }
    if (!isArcLoaderLoadFinish(pLoader)) {
        return;
    }
    for (u32 req_idx = 0; req_idx < pLoader->mNum; req_idx++) {
        rArchive* p_arc = pLoader->getArcPtr(req_idx);
        if (p_arc != nullptr) {
            pLoader->setRetFlagArcLoader(p_arc->isCancel(), p_arc->isFailed());
        }
    }
    clearArcLoaderStack(pLoader);
    pLoader->setStateArcLoader(cArcLoaderBase::STATE_LOADED);
}

bool sArchiveManager::addArcLoader(cArcLoaderBase* pBase) {
    if (pBase->mHandle == -1) {
        int32_t t0 = sceAtomicAdd32Relaxed(&mArcLoaderReqIndex, 1);
        if (static_cast<unsigned int>(t0) > 255) {
            return false;
        } else {
            mArcLoaderStack.elems[static_cast<unsigned int>(t0)] = pBase;
            pBase->setStateArcLoaderWaitLoad(static_cast<short>(t0));
            return true;
        }
    } else {
        return true;
    }
}

void sArchiveManager::eraseArcLoader(cArcLoaderBase* pBase) {
    if (mpArcLoaderActive == pBase) {
        mpArcLoaderActive = nullptr;
    }
    
    pBase->setStateArcLoaderClear();
    
    if (pBase->mHandle != -1 && pBase != nullptr) {
        mArcLoaderStack.elems[static_cast<unsigned short>(pBase->mHandle) <= 255U
            ? static_cast<unsigned int>(pBase->mHandle)
            : 0U] = nullptr;
        mArcLoaderRelease = true;
        pBase->mHandle = -1;
    }
}

TICKET sArchiveManager::IssueTicket() {
    int32_t t0 = sceAtomicAdd32Relaxed(&mTicket3ReqIndex, 1);
    if (static_cast<unsigned int>(t0) <= 2047) {
        TICKET p_ticket = mTicket3Stack.elems[static_cast<unsigned int>(t0)];
        p_ticket->clear();
        p_ticket->mTicketEnable = 1;
        return p_ticket;
    } else {
        return nullptr;
    }
}

void sArchiveManager::returnTicket(TICKET ticket) {
    if (ticket == nullptr) {
        return;
    }
    ticket->clear();
    mTicket3Release = true;
}

bool sArchiveManager::annulmentTicketArchive(TICKET ticket) {
    if (ticket != nullptr) {
        ticket->releaseArc();
        return true;
    } else {
        return false;
    }
}

bool sArchiveManager::attestationTicket(TICKET ticket) {
    if (ticket != nullptr) {
        return ticket->loadReqTag();
    } else {
        return false;
    }
}

bool sArchiveManager::isTicketLoadFinish(TICKET ticket) {
    if (ticket != nullptr) {
        return ticket->loadReqTag();
    } else {
        return true;
    }
}

bool sArchiveManager::addTagEx(TICKET ticket, ARC_TAGID tag) {
    if (ticket != nullptr) {
        ticket->addTag(tag);
        return true;
    } else {
        return false;
    }
}

bool sArchiveManager::addTagEx(TICKET ticket, MT_CTSTR tagName) {
    ARC_TAGID t0 = rArchiveListArray::convTagId(tagName);
    if (ticket != nullptr) {
        ticket->addTag(t0);
        return true;
    } else {
        return false;
    }
}

void sArchiveManager::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
}

void sArchiveManager::initPack() {
    MtString fullpath;
    MtString path;
    MT_CTSTR rompath = "ps4_rom";
    u32 pnum = 64;
    for (u32 pcnt = 0; pcnt < pnum; pcnt++) {
        fullpath.format("%s\\%s\\pack\\pack%d.arc", sResource::getInstance()->getNativePath(), rompath, pcnt);
        if (MtFile::isExist(fullpath)) {
            path.format("%s\\pack\\pack%d", rompath, pcnt);
            mprPack[pcnt] = static_cast<rArchive*>(sResource::getInstance()->create(rArchive::DTI, path, sResource::MODE_ASYNC));
        }
    }
}

void sArchiveManager::finalPack() {
    for (u32 pcnt = 0; pcnt != 64; pcnt = pcnt + 1u) {
        if (mprPack[pcnt] != nullptr) {
            mprPack[pcnt]->cResource::release();
            mprPack[pcnt] = nullptr;
        }
    }
}

bool sArchiveManager::isPackOK() {
    u32 pcnt = 0;
    do {
        if (mprPack[pcnt] != nullptr) {
            if ((mprPack[pcnt]->::cResource::mState & 17u) != 1) {
                return false;
            }
        }
        pcnt += 1u;
    } while (pcnt <= 63u);
    return true;
}

const MtDTI& sArchiveManager::getDTI() const {
    return sArchiveManager::DTI;
}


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

const MtDTI& sArchiveManager::getDTI() const {
    return sArchiveManager::DTI;
}

void* sArchiveManager::operator new(size_t sz, u32 align) {
    return sArchiveManager::getAllocator()->memAlloc(sz, align, sArchiveManager::DTI.getID());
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

bool sArchiveManager::annulmentTicketArchive(TICKET ticket) {
    if (ticket != nullptr) {
        ticket->releaseArc();
        return true;
    } else {
        return false;
    }
}

__attribute__((weak)) void sArchiveManager::moveTicket() {
    DDON_STUB("sArchiveManager::moveTicket")
    /* stub */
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

__attribute__((weak)) void sArchiveManager::moveArcLoader() {
    DDON_STUB("sArchiveManager::moveArcLoader")
    /* stub */
}

void sArchiveManager::moveArcLoaderErase() {
    // Approximate from the ELF
    s32 v0_2 = mArcLoaderNum;
    if (v0_2 > 0) {
        int i0_0 = 0;
        int v1_1;
        unsigned int v1_3;
        s32 v1_4;
        unsigned int v2_2;
        cArcLoaderBase* v3_0;
        unsigned int v3_1;
        unsigned int v4_1;
        s32 enable_idx;
        s32 v4_4;
        s32 v6_5;
        for (;;) {
            if (mArcLoaderStack.elems[(static_cast<unsigned int>(i0_0) <= 255) ? i0_0 : 0] != nullptr) {
                if ((i0_0 + 1) < v0_2) {
                    i0_0 = i0_0 + 1;
                } else {
                    v6_5 = v0_2;
                    break;
                }
            } else {
                if (i0_0 <= -1) {
                    v6_5 = v0_2;
                } else {
                    v1_1 = i0_0;
                    v1_3 = i0_0;
                    v1_4 = v0_2;
                    for (;;) {
                        if (static_cast<int>(v1_3 + 1u) >= v1_4) {
                            v6_5 = v1_4;
                            goto loop_720fc0_end;
                        } else {
                            v2_2 = v1_3 + 1u;
                        }
                        for (;;) {
                            v3_0 = mArcLoaderStack.elems[(v2_2 <= 255u) ? v2_2 : 0u];
                            if (v3_0 != nullptr) {
                                v3_1 = (v2_2 <= 255u) ? v2_2 : 0u;
                                break;
                            } else {
                                if (static_cast<int>(v2_2 + 1u) < v1_4) {
                                    v2_2 += 1u;
                                } else {
                                    v6_5 = v1_4;
                                    goto loop_720fc0_end;
                                }
                            }
                        }
                        if (static_cast<int>(v2_2) <= -1) {
                            v6_5 = v1_4;
                            goto loop_720fc0_end;
                        } else {
                            cArcLoaderBase* t0 = mArcLoaderStack.elems[(static_cast<unsigned int>(v1_1) <= 255) ? static_cast<unsigned int>(v1_1) : 0u];
                            mArcLoaderStack.elems[(static_cast<unsigned int>(v1_1) <= 255) ? static_cast<unsigned int>(v1_1) : 0u] = v3_0;
                            mArcLoaderStack.elems[v3_1] = t0;
                            v3_0->mHandle = static_cast<s16>(static_cast<unsigned short>(v1_1));
                            v4_4 = mArcLoaderNum;
                            if ((v1_1 + 1) >= v4_4) {
                                v6_5 = v4_4;
                                goto loop_720fc0_end;
                            } else {
                                v4_1 = v1_1 + 1;
                                enable_idx = v2_2;
                            }
                        }
                        for (;;) {
                            if (mArcLoaderStack.elems[(v4_1 <= 255u) ? v4_1 : 0u] == nullptr) {
                                break;
                            } else {
                                if (static_cast<int>(v4_1 + 1u) < v4_4) {
                                    v4_1 += 1u;
                                } else {
                                    v6_5 = v4_4;
                                    goto loop_720fc0_end;
                                }
                            }
                        }
                        if (static_cast<int>(v4_1) > -1) {
                            v1_1 = v4_1;
                            v1_3 = enable_idx;
                            v1_4 = v4_4;
                        } else {
                            v6_5 = v4_4;
                            goto loop_720fc0_end;
                        }
                    }
                }
                break;
            }
        }
        loop_720fc0_end:;
        if (v6_5 > 0) {
            s32 i = 0;
            for (s32 ref_num = v6_5;;) {
                if (mArcLoaderStack.elems[(static_cast<unsigned int>(i) <= 255) ? i : 0] != nullptr) {
                    if ((i + 1) < ref_num) {
                        i = i + 1;
                    } else {
                        break;
                    }
                } else {
                    mArcLoaderNum = i;
                    return;
                }
            }
        }
    }
}

__attribute__((weak)) bool sArchiveManager::moveArcLoaderLoadReq(cArcLoaderBase* pLoader) {
    DDON_STUB("sArchiveManager::moveArcLoaderLoadReq")
    return {};
}

void sArchiveManager::moveArcLoaderLoadFinish(cArcLoaderBase* pLoader) {
    // Approximate from the ELF
    if (pLoader == nullptr) {
        return;
    } else {
        if (pLoader->getStateArcLoader() <= 1) {
            return;
        } else {
            if (pLoader->mNum == 0) {
                if (pLoader->mHandle != -1) {
                    mArcLoaderStack.elems[(static_cast<unsigned short>(pLoader->mHandle) <= 255) ? static_cast<unsigned int>(pLoader->mHandle) : 0u] = nullptr;
                    mArcLoaderRelease = true;
                    pLoader->mHandle = -1;
                }
                pLoader->setStateArcLoader(static_cast<u8>(3));
                return;
            } else {
                unsigned int i0_3 = 0;
                u8 v2_0;
                for (;;) {
                    rArchive* t0 = pLoader->getArcPtr(i0_3);
                    if (t0 != nullptr) {
                        if ((t0->mState & 81u) == 0) {
                            return;
                        }
                    }
                    v2_0 = pLoader->mNum;
                    if ((i0_3 + 1u) < v2_0) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
                if (v2_0 != 0) {
                    for (unsigned int i3_3 = 0;;) {
                        rArchive* t1 = pLoader->getArcPtr(i3_3);
                        if (t1 != nullptr) {
                            pLoader->setRetFlagArcLoader(static_cast<bool>(((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t1) + 84)) & 64u) >> 6), static_cast<bool>(((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(t1) + 84)) & 16u) >> 4));
                        }
                        if ((i3_3 + 1u) < pLoader->mNum) {
                            i3_3 += 1u;
                        } else {
                            break;
                        }
                    }
                }
                if (pLoader->mHandle != -1) {
                    mArcLoaderStack.elems[(static_cast<unsigned short>(pLoader->mHandle) <= 255) ? static_cast<unsigned int>(pLoader->mHandle) : 0u] = nullptr;
                    mArcLoaderRelease = true;
                    pLoader->mHandle = -1;
                }
                pLoader->setStateArcLoader(static_cast<u8>(3));
                return;
            }
        }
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

void sArchiveManager::setArcLoadMode(u32 mode) {
    mArcLoaderMode = mode;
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

__attribute__((noinline)) sArchiveManager::~sArchiveManager() {
    DDON_STUB("sArchiveManager::~sArchiveManager")
    /* stub */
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

void sArchiveManager::reset() {
    clearAlaFiles();
}

void sArchiveManager::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
}

__attribute__((weak)) void sArchiveManager::initPack() {
    DDON_STUB("sArchiveManager::initPack")
    /* stub */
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

inline sArchiveManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sArchiveManager::MyDTI sArchiveManager::DTI("sArchiveManager", &::cSystem::DTI, 0x7CE58ul, 0u, 0u);

sArchiveManager* sArchiveManager::mpInstance;

MtObject* sArchiveManager::MyDTI::newInstance() const {
    return new (16u) sArchiveManager;
}


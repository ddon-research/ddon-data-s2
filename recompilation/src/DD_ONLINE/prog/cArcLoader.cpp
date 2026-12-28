// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include "cArcLoader.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/rArchive.h"
#include "sArchiveManager.h"
#include "../../XFramework/sResource.h"
#include "sResourceExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cArcLoaderBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cArcLoaderBase::MyDTI cArcLoaderBase::DTI("cArcLoaderBase", &::MtObject::DTI, 48ul, 0u, 0u);

MtObject* cArcLoaderBase::MyDTI::newInstance() const {
    return new (16u) cArcLoaderBase;
}

void* cArcLoaderBase::operator new(size_t sz, u32 align) {
    return cArcLoaderBase::getAllocator()->memAlloc(sz, align, cArcLoaderBase::DTI.getID());
}

void cArcLoaderBase::operator delete(void* p_addr) {
    cArcLoaderBase::getAllocator()->memFree(p_addr);
}

cArcLoaderBase::cArcLoaderBase() {
    mppArc = nullptr;
    mMaxNum = 0;
    mPickedFlag = 0;
    mNum = 0;
    mReqNum = 0;
    mpTag = nullptr;
    mPri = 1;
    mState = 0;
    mRetFlag = 0;
    mHandle = -1;
    mTicketEnable = 1;
}

cArcLoaderBase::~cArcLoaderBase() {
    if ((sArchiveManager::mpInstance) != nullptr) {
        (sArchiveManager::mpInstance)->sArchiveManager::eraseArcLoader(this);
    }
    u8 v0_8 = mNum;
    if (v0_8 != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mppArc[i0_3] != nullptr) {
                mppArc[i0_3]->cResource::release();
                mppArc[i0_3] = nullptr;
            }
            if (v0_8 != (i0_3 + 1u)) {
                i0_3 = i0_3 + 1u;
            } else {
                break;
            }
        }
    }
    mNum = 0;
    mTicketEnable = 0;
}

void cArcLoaderBase::clear() {
    if ((sArchiveManager::mpInstance) != nullptr) {
        (sArchiveManager::mpInstance)->sArchiveManager::eraseArcLoader(this);
    }
    u8 v0_8 = mNum;
    if (v0_8 != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mppArc[i0_3] != nullptr) {
                mppArc[i0_3]->cResource::release();
                mppArc[i0_3] = nullptr;
            }
            if (v0_8 != (i0_3 + 1u)) {
                i0_3 = i0_3 + 1u;
            } else {
                break;
            }
        }
    }
    mNum = 0;
    mTicketEnable = 0;
}

void cArcLoaderBase::addTag(ARC_TAGID t) {
    if (mState != 0 || mHandle != -1) {
        if (sArchiveManager::getInstance() != nullptr) {
            sArchiveManager::getInstance()->eraseArcLoader(this);
        }
        const u32 t0 = mNum;
        for (u32 i = 0; i < t0; i++) {
            if (mppArc[i] != nullptr) {
                mppArc[i]->release();
                mppArc[i] = nullptr;
            }
        }
        mNum = 0;
        mTicketEnable = 0;
    }
    if (mNum < mMaxNum) {
        mpTag[mNum] = t;
        mNum = static_cast<u8>(mNum + 1);
    }
}

void cArcLoaderBase::releaseArc() {
    if ((sArchiveManager::mpInstance) != nullptr) {
        (sArchiveManager::mpInstance)->sArchiveManager::eraseArcLoader(this);
    }
    u8 v0_8 = mNum;
    if (v0_8 != 0) {
        for (u32 i = 0;;) {
            if (mppArc[i] != nullptr) {
                mppArc[i]->cResource::release();
                mppArc[i] = nullptr;
            }
            if (v0_8 != (i + 1u)) {
                i = i + 1u;
            } else {
                break;
            }
        }
    }
}

bool cArcLoaderBase::loadReqTag(ARC_TAGID t, s16 pri) {
    if (mHandle == -1) {
        if (mNum == 0) {
            addTag(t);
            setPrio(pri);
        }
    }
    return loadReqTag();
}

bool cArcLoaderBase::loadReqTag() {
    struct Local {
        static inline s32 loadReqTagCore(cArcLoaderBase* self) {
            if (!self->isArcLoad()) {
                if (!sArchiveManager::getInstance()->addArcLoader(self)) {
                    return 1;
                }
            }
            if (!self->isLoadFinish()) {
                return 1;
            }
            if (self->isResultFailed()) {
                return 0;
            }
            if (self->isResultCancel()) {
                return 4;
            }
            return 0;
        }
    };
    s32 ret = Local::loadReqTagCore(this);
    switch (ret) {
    case 0:
        return true;
    case 4:
        if (sArchiveManager::getInstance() != nullptr) {
            sArchiveManager::getInstance()->eraseArcLoader(this);
        }
        break;
    }
    return false;
}

bool cArcLoaderBase::isArcLoad() const {
    if (mHandle != -1) {
        return true;
    } else {
        return (mState & 254) == 2;
    }
}

bool cArcLoaderBase::isLoadFinish() const {
    return mState == 3;
}

void cArcLoaderBase::updateLoadFilish() {
    u8 v0_9 = mNum;
    if (v0_9 != 0) {
        for (u32 i = 0;;) {
            if (mppArc[i] == nullptr) {
                MT_CTSTR t0 = sArchiveManager::getInstance()->getArchivePath(mpTag[i]);
                if (t0 != nullptr) {
                    MT_CHAR path[64];
                    snprintf(path, 64ul, "%s%s", "ps4_rom\\", t0);
                    cResource* t2 = static_cast<sResourceExt*>(sResource::getInstance())->findResourceTbl(rArchive::DTI, path);
                    if (t2 != nullptr) {
                        mppArc[i] = static_cast<rArchive*>(t2);
                        t2->addRef();
                    }
                }
            }
            if (v0_9 != (i + 1u)) {
                i = i + 1u;
            } else {
                break;
            }
        }
    }
}

void cArcLoaderBase::updateLoadFilishRes(ARC_TAGID tag, rArchive* pRes) {
    if (pRes != nullptr) {
        u8 v0_8 = mNum;
        if (v0_8 != 0) {
            for (u32 i = 0;;) {
                if (mppArc[i] == nullptr) {
                    if (mpTag[i] == tag) {
                        mppArc[i] = pRes;
                        pRes->addRef();
                    }
                }
                if (v0_8 != (i + 1u)) {
                    i = i + 1u;
                } else {
                    break;
                }
            }
        }
    }
}

void cArcLoaderBase::setArcPtrIndex(rArchive* pArc, u32 index) {
    if (index < mNum) {
        mppArc[index] = pArc;
    }
}

rArchive* cArcLoaderBase::getArcPtr(u32 index) {
    if (index < mNum) {
        return mppArc[index];
    } else {
        return nullptr;
    }
}

ARC_TAGID cArcLoaderBase::getArcTag(u32 index) {
    if (index < mNum) {
        return mpTag[index];
    } else {
        return 0;
    }
}

void cArcLoaderBase::setArcPtr(rArchive* pArc, ARC_TAGID t, u32 index) {
    if (index >= mMaxNum) {
        return;
    }
    rArchive* p_arc = mppArc[index];
    if (p_arc == pArc) {
        return;
    }
    if (p_arc != nullptr) {
        p_arc->release();
    }
    mppArc[index] = pArc;
    mpTag[index] = t;
    pArc->addRef();
    mNum = index + 1 > mNum ? index + 1 : mNum;
}

u8 cArcLoaderBase::getStateArcLoader() const {
    return mState;
}

void cArcLoaderBase::setStateArcLoader(u8 state) {
    mState = state;
}

void cArcLoaderBase::setStateArcLoaderClear() {
    mState = 0;
    mReqNum = 0;
    mRetFlag = 0;
}

void cArcLoaderBase::setStateArcLoaderWaitLoad(s16 handle) {
    mHandle = handle;
    mState = 0;
    mReqNum = 0;
    mRetFlag = 0;
}

void cArcLoaderBase::onPickedFlag() {
    mPickedFlag = 1;
}

void cArcLoaderBase::offPickedFlag() {
    mPickedFlag = 0;
}

void cArcLoaderBase::setRetFlagArcLoader(bool isCancel, bool isFailed) {
    if (isCancel) {
        mRetFlag = mRetFlag | 1;
    } else {
        if (isFailed) {
            mRetFlag = mRetFlag | 2;
        }
    }
}

void cAsyncArc::releaseArc() {
    if ((sArchiveManager::mpInstance) != nullptr) {
        (sArchiveManager::mpInstance)->sArchiveManager::eraseArcLoader(static_cast<cArcLoaderBase*>(this));
    }
    u8 v0_8 = mNum;
    if (v0_8 != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mppArc[i0_3] != nullptr) {
                mppArc[i0_3]->cResource::release();
                mppArc[i0_3] = nullptr;
            }
            if (v0_8 != (i0_3 + 1u)) {
                i0_3 = i0_3 + 1u;
            } else {
                break;
            }
        }
    }
}

void cAsyncArc::cancelArc() {
    if ((sArchiveManager::mpInstance) == nullptr) {
        return;
    }
    (sArchiveManager::mpInstance)->sArchiveManager::eraseArcLoader(static_cast<cArcLoaderBase*>(this));
}

void cTagArcLoad::setupArcLoad() {
    if ((sArchiveManager::mpInstance) != nullptr) {
        (sArchiveManager::mpInstance)->sArchiveManager::eraseArcLoader(static_cast<cArcLoaderBase*>(this));
    }
    u8 v0_8 = mNum;
    if (v0_8 != 0) {
        for (unsigned int i0_3 = 0;;) {
            if (mppArc[i0_3] != nullptr) {
                mppArc[i0_3]->cResource::release();
                mppArc[i0_3] = nullptr;
            }
            if (v0_8 != (i0_3 + 1u)) {
                i0_3 = i0_3 + 1u;
            } else {
                break;
            }
        }
    }
    mNum = 0;
    mTicketEnable = 0;
}

void cTagArcLoad::setArcTagEx(ARC_TAGID tag) {
    addTag(tag);
}

void cTagArcLoad::startArcLoad() {
}

bool cTagArcLoad::moveArcTag() {
    return loadReqTag();
}

const MtDTI& cArcLoaderBase::getDTI() const {
    return cArcLoaderBase::DTI;
}


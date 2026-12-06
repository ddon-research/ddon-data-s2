// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_kernel.h>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "MtNetRanking.h"
#include "MtAllocator.h"
#include "MtDTI.h"
#include "MtMemoryAllocator.h"
#include "MtNetBuffer.h"
#include "MtNetContext.h"
#include "MtNetCore.h"
#include "MtNetDevice.h"
#include "MtNetMediator.h"
#include "MtNetObject.h"
#include "MtNetRequest.h"
#include "MtObject.h"
#include "MtProfiler.h"
#include "MtProperty.h"
#include "MtPropertyList.h"
#include "MtSynchronize.h"
#include "../generated/shared/_rtc.h"
#include "../generated/shared/np_npid.h"
#include "../generated/shared/np_ranking.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& MtNetRanking::getDTI() const {
    return MtNetRanking::DTI;
}

void* MtNetRanking::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(MtNetRanking::DTI)->memAlloc(sz, align, MtNetRanking::DTI.mID);
}

MtNetRanking::MtNetRanking() {
    DDON_STUB("MtNetRanking::MtNetRanking")
    /* stub */
}

MtNetRanking::MtNetRanking(MtNetContext* context) {
    DDON_STUB("MtNetRanking::MtNetRanking")
    /* stub */
}

__attribute__((noinline)) MtNetRanking::~MtNetRanking() {
    DDON_STUB("MtNetRanking::~MtNetRanking")
    /* stub */
}

void MtNetRanking::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mScoreList", static_cast<MtObject*>(&mScoreList), 4u, 0u);
    this->MtNetObject::createProperty(s);
}

void MtNetRanking::addListener(MtNetRanking::Listener* listener) {
    // Approximate from the ELF
    if (mIsThreadSafe) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        s32 t0 = mLockCount;
        mLockCount = t0 + 1;
        mpListener = listener;
        if (mIsThreadSafe) {
            mLockCount = t0;
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    } else {
        mpListener = listener;
    }
}

void MtNetRanking::removeListener(MtNetRanking::Listener* listener) {
    // Approximate from the ELF
    if (mIsThreadSafe) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
        s32 t0 = mLockCount;
        mLockCount = t0 + 1;
        mpListener = nullptr;
        if (mIsThreadSafe) {
            mLockCount = t0;
            if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
                abort();
            }
        }
    } else {
        mpListener = nullptr;
    }
}

__attribute__((weak)) void MtNetRanking::move() {
    DDON_STUB("MtNetRanking::move")
    /* stub */
}

__attribute__((weak)) void MtNetRanking::reqUpdate(u32* req_seq, MtNetRanking::Updater* updater_list, s32 updater_num) {
    DDON_STUB("MtNetRanking::reqUpdate")
    /* stub */
}

__attribute__((weak)) void MtNetRanking::reqGetScoreListByRange(u32* req_seq, s32 board_id, s32 offset, s32 max_num) {
    DDON_STUB("MtNetRanking::reqGetScoreListByRange")
    /* stub */
}

__attribute__((weak)) void MtNetRanking::reqGetScoreListByUniqueId(u32* req_seq, s32 board_id, MtNetUniqueId* uniq_id_list, s32 uniq_id_num) {
    DDON_STUB("MtNetRanking::reqGetScoreListByUniqueId")
    /* stub */
}

__attribute__((weak)) void MtNetRanking::reqGetAttach(u32* req_seq, s32 board_id, MtNetUniqueId* uniq_id, void* buf_ptr, s32 buf_size) {
    DDON_STUB("MtNetRanking::reqGetAttach")
    /* stub */
}

__attribute__((weak)) void MtNetRanking::cbAnsUpdateSucceed(MtNetRequest* req) {
    DDON_STUB("MtNetRanking::cbAnsUpdateSucceed")
    /* stub */
}

__attribute__((weak)) void MtNetRanking::cbAnsUpdateFail(MtNetRequest* req, MtNetError* net_err) {
    DDON_STUB("MtNetRanking::cbAnsUpdateFail")
    /* stub */
}

__attribute__((weak)) void MtNetRanking::cbAnsGetScoreListSucceed(MtNetRequest* req, MtNetRanking::ScoreList* list) {
    DDON_STUB("MtNetRanking::cbAnsGetScoreListSucceed")
    /* stub */
}

__attribute__((weak)) void MtNetRanking::cbAnsGetScoreListFail(MtNetRequest* req, MtNetError* net_err) {
    DDON_STUB("MtNetRanking::cbAnsGetScoreListFail")
    /* stub */
}

__attribute__((weak)) void MtNetRanking::cbAnsGetAttachSucceed(MtNetRequest* req, MtNetRanking::Attach* attach) {
    DDON_STUB("MtNetRanking::cbAnsGetAttachSucceed")
    /* stub */
}

__attribute__((weak)) void MtNetRanking::cbAnsGetAttachFail(MtNetRequest* req, MtNetError* net_err) {
    DDON_STUB("MtNetRanking::cbAnsGetAttachFail")
    /* stub */
}

bool MtNetRanking::canMoveRequest(MtNetRequest* req) {
    // Approximate from the ELF
    s32 t0 = req->getId();
    if (t0 == 2307) {
        if (mRequestController.isMove(2306)) {
            return false;
        }
    } else {
        if (t0 == 2306) {
            if (mRequestController.isMove(2307)) {
                return false;
            }
        }
    }
    return true;
}

__attribute__((weak)) s32 MtNetRanking::startRequest(MtNetRequest* req) {
    DDON_STUB("MtNetRanking::startRequest")
    return {};
}

s32 MtNetRanking::moveRequest(MtNetRequest* req) {
    // Approximate from the ELF
    if (req != nullptr) {
        switch (static_cast<unsigned int>(req->getId() - 2305)) {
            case 0:
            {
                return moveUpdate(req);
            }
            case 1:
            {
                return moveGetScoreListByRange(req);
            }
            case 2:
            {
                return moveGetScoreListByUniqueId(req);
            }
            case 4:
            {
                return moveGetAttach(req);
            }
            default:
            {
                return 0;
            }
        }
    } else {
        return 0;
    }
}

void MtNetRanking::endRequest(MtNetRequest* req) {
    if (req == nullptr) {
        return;
    }
    req->getId();
}

void MtNetRanking::startFailRequest(MtNetRequest* req) {
    // Approximate from the ELF
    MtNetError err;
    req->getFatal(&err);
    s32 t0 = req->getId();
    if (static_cast<unsigned int>(t0 - 2306) <= 1) {
        cbAnsGetScoreListFail(req, &err);
    } else {
        if (t0 == 2309) {
            cbAnsGetAttachFail(req, &err);
        } else {
            if (t0 == 2305) {
                cbAnsUpdateFail(req, &err);
            }
        }
    }
}

__attribute__((weak)) s32 MtNetRanking::moveUpdate(MtNetRequest* req) {
    DDON_STUB("MtNetRanking::moveUpdate")
    return {};
}

__attribute__((weak)) s32 MtNetRanking::moveGetScoreListByRange(MtNetRequest* req) {
    DDON_STUB("MtNetRanking::moveGetScoreListByRange")
    return {};
}

__attribute__((weak)) s32 MtNetRanking::moveGetScoreListByUniqueId(MtNetRequest* req) {
    DDON_STUB("MtNetRanking::moveGetScoreListByUniqueId")
    return {};
}

__attribute__((weak)) s32 MtNetRanking::moveGetAttach(MtNetRequest* req) {
    DDON_STUB("MtNetRanking::moveGetAttach")
    return {};
}

__attribute__((weak)) void MtNetRanking::serializeScoreOption(SceNpScoreGameInfo* info, MtNetRanking::ScoreOption* list, s32 num) {
    DDON_STUB("MtNetRanking::serializeScoreOption")
    /* stub */
}

__attribute__((weak)) void MtNetRanking::deserializeScoreOption(MtNetRanking::Score* score, SceNpScoreGameInfo* info) {
    DDON_STUB("MtNetRanking::deserializeScoreOption")
    /* stub */
}

inline MtNetRanking::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtNetRanking::MyDTI MtNetRanking::DTI("MtNetRanking", &::MtNetObject::DTI, 0x16E38ul, 0u, 0u);

__attribute__((weak)) MtObject* MtNetRanking::MyDTI::newInstance() const {
    DDON_STUB("MtNetRanking::MyDTI::newInstance")
    return nullptr;
}

MtNetRanking::ScoreList::~ScoreList() {
    DDON_STUB("MtNetRanking::ScoreList::~ScoreList")
    /* stub */
}

__attribute__((weak)) void MtNetRanking::ScoreList::createProperty(MtPropertyList& s) {
}

MtUI* MtNetRanking::ScoreList::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

const MtDTI& MtNetRanking::Score::getDTI() const {
    return MtNetRanking::Score::DTI;
}

MtNetRanking::Score::~Score() {
}

__attribute__((weak)) void MtNetRanking::Score::createProperty(MtPropertyList& s) {
    DDON_STUB("MtNetRanking::Score::createProperty")
    /* stub */
}

inline MtNetRanking::Score::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

MtNetRanking::Score::MyDTI MtNetRanking::Score::DTI("MtNetRanking::Score", &::MtNetObject::DTI, 344ul, 0u, 0u);

__attribute__((weak)) MtObject* MtNetRanking::Score::MyDTI::newInstance() const {
    DDON_STUB("MtNetRanking::Score::MyDTI::newInstance")
    return nullptr;
}


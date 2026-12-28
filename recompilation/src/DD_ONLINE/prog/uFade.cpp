// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uFade.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rScheduler.h"
#include "sArchiveManager.h"
#include "../../XFramework/sUnit.h"
#include "sWorkRate.h"
#include "../../XFramework/uScheduler.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uFade::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uFade::MyDTI uFade::DTI("uFade", &::cUnit::DTI, 96ul, 0u, 0u);

MtObject* uFade::MyDTI::newInstance() const {
    return new (16u) uFade(0, 30.0f);
}

void* uFade::operator new(size_t sz, u32 align) {
    return uFade::getAllocator()->memAlloc(sz, align, uFade::DTI.getID());
}

uFade::uFade(s32 type, f32 time) {
    mIsEnd = false;
    mIsStop = false;
    mIsSetScreenLayer = false;
    mpScheduler = nullptr;
    mFrameNow = 0.0f;
    mFadeType = -1;
    if (createScheduler(type)) {
        u32 t0 = mpScheduler->getFrameMax();
        if (0.0f >= time) {
            mFrameAdd = static_cast<float>(t0);
            mFrameNow = mFrameAdd;
            uScheduler* t1 = mpScheduler;
            u32 t2 = t1->getFrameMax();
            if (t1->mpScheduler != nullptr) {
                t1->mFrame = static_cast<float>(t2);
            }
            mIsEnd = true;
        } else {
            mFrameAdd = static_cast<float>(t0) / time;
        }
    } else {
        mFrameAdd = 0.0f;
        mIsEnd = true;
    }
}

bool uFade::createScheduler(s32 type) {
    if (type >= TYPE_NUM) {
        return false;
    }
    
    mFadeType = type;
    bool ret = false;
    rScheduler* rsrc = static_cast<rScheduler*>(
        sArchiveManager::getInstance()->createRes(rScheduler::DTI, mFadeSchedulerTbl[type], 1u, false));
    if (rsrc != nullptr) {
        mpScheduler = new (16u) uScheduler();
        if (mpScheduler != nullptr) {
            mpScheduler->setData(rsrc);
            mpScheduler->setFrame(0u);
            mpScheduler->setPause(false);
            mpScheduler->mLoop = false;
            sUnit::getInstance()->addBottom(LINE_25, mpScheduler, u64{0});
            ret = true;
        }
        rsrc->release();
    }
    return ret;
}

void uFade::kill() {
    if (mpScheduler != nullptr) {
        if (mpScheduler->isEnable()) {
            mpScheduler->kill();
        } else {
            mpScheduler = nullptr;
        }
    }
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) != 0) {
        return;
    }
    if ((mBeFlag - 1u) <= 1u) {
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
    }
}

void uFade::move() {
    nDDOUtility::updateUnitPtr(&mpScheduler);
    if (mpScheduler == nullptr) {
        mIsEnd = true;
        return;
    }
    if (mIsEnd) {
        return;
    }
    if (mIsStop) {
        return;
    }
    f32 time = 1.0f;
    if (sWorkRate::getInstance() != nullptr) {
        time = sWorkRate::getInstance()->calc(sWorkRate::WRB_GLOBAL);
    }
    f32 frameMax = mpScheduler->getFrameMax();
    if (mFrameNow >= frameMax) {
        mFrameNow = frameMax;
        mpScheduler->setFrame(mpScheduler->getFrameMax());
        mIsEnd = true;
    } else {
        mpScheduler->setFrame(static_cast<u32>(mFrameNow + 0.5f));
    }
    mFrameNow += time * mFrameAdd;
}

const MtDTI& uFade::getDTI() const {
    return uFade::DTI;
}


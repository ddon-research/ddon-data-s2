// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <system_error>
#include "uMovieExt.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rMovie.h"
#include "../../XFramework/rRenderTargetTexture.h"
#include "../../XFramework/rTexture.h"
#include "sArchiveManager.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "../../XFramework/uFilter.h"
#include "../../XFramework/uMovie.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uMovieExt::getDTI() const {
    return uMovieExt::DTI;
}

inline uMovieExt::uMovieExt() {
    mpIPF = nullptr;
    snprintf(&mFileName[0], 64ul, "");
    mAudioEnable = true;
    mIsLoop = false;
    mResult = RESULT_NONE;
}

uMovieExt::~uMovieExt() {
}

void uMovieExt::setup() {
    this->cUnit::setup();
    rRenderTargetTexture* pRenderTex = static_cast<rRenderTargetTexture*>(sArchiveManager::getInstance()->createRes("menu", "RES_ID_FULLSCREEN_TX", 1u, false));
    cResource* t0 = sArchiveManager::getInstance()->createRes(rMovieOnDisk::DTI, &mFileName[0], 1u, false);
    if (t0 != nullptr) {
        if (pRenderTex != nullptr) {
            setMovie(static_cast<rMovie*>(t0));
            setRenderTarget(pRenderTex);
            uImagePlaneFilter* t1 = new (16u) uImagePlaneFilter;
            if ((mpIPF = t1) != nullptr) {
                t1->mPass = 6;
                t1->mPriority = 0;
                t1->setTexture(static_cast<rTexture*>(pRenderTex));
                sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(mpIPF), sUnitExt::GPT_UI_SUB);
            }
            t0->release();
            pRenderTex->release();
        } else {
            t0->release();
        }
    } else {
        if (pRenderTex != nullptr) {
            pRenderTex->release();
        }
    }
}

void uMovieExt::kill() {
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) == 0) {
        if ((mBeFlag - 1u) <= 1u) {
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
        }
    }
    if (mpIPF == nullptr) {
        return;
    }
    mpIPF->kill();
    mpIPF = nullptr;
}

void uMovieExt::move() {
    this->uMovie::move();
    switch (static_cast<unsigned char>(this->cUnit::mRno)) {
        case 0:
        {
            if (mpIPF != nullptr) {
                if (mStatus == IDLE) {
                    play();
                    this->cUnit::mRno0 = static_cast<unsigned long>(this->cUnit::mRno) + 1;
                } else {
                    if (mStatus == EMPTY) {
                        mResult = RESULT_NG;
                        this->cUnit::mRno = (this->cUnit::mRno & 0xFFFFFF00u) | 4u;
                    }
                }
            } else {
                mResult = RESULT_NG;
                this->cUnit::mRno = (this->cUnit::mRno & 0xFFFFFF00u) | 4u;
            }
            break;
        }
        case 1:
        {
            if (mStatus == STOPPED) {
                shutdown();
                this->cUnit::mRno0 = static_cast<unsigned long>(this->cUnit::mRno) + 1;
            }
            break;
        }
        case 2:
        {
            if (mStatus == EMPTY) {
                shutdown();
                this->cUnit::mRno0 = static_cast<unsigned long>(this->cUnit::mRno) + 1;
            }
            break;
        }
        case 3:
        {
            mResult = RESULT_END;
            this->cUnit::mRno = (this->cUnit::mRno & 0xFFFFFF00u) | static_cast<unsigned char>(this->cUnit::mRno + 1u);
            break;
        }
        default:
        {
            break;
        }
    }
}

inline uMovieExt::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uMovieExt::MyDTI uMovieExt::DTI("uMovieExt", &::uMovie::DTI, 792ul, 0u, 0u);

MtObject* uMovieExt::MyDTI::newInstance() const {
    return new (16u) uMovieExt;
}


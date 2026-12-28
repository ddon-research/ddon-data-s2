// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cOpeningMovie.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/rScheduler.h"
#include "sArchiveManager.h"
#include "../../XFramework/sCamera.h"
#include "sCameraExt.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sInputManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uGUIEventSkip.h"
#include "uGUISystemMsg.h"
#include "../../XFramework/uMovie.h"
#include "../../XFramework/uScheduler.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cOpeningMovie::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOpeningMovie::MyDTI cOpeningMovie::DTI("cOpeningMovie", &::MtObject::DTI, 64ul, 0u, 0u);

MtObject* cOpeningMovie::MyDTI::newInstance() const {
    return new (16u) cOpeningMovie;
}

void* cOpeningMovie::operator new(size_t sz, u32 align) {
    return cOpeningMovie::getAllocator()->memAlloc(sz, align, cOpeningMovie::DTI.getID());
}

cOpeningMovie::cOpeningMovie() {
    mRno0 = 0;
    mRno1 = 0;
    mEndFadeType = 1;
    mMovieState = 0;
    mpMovie = nullptr;
    mpScheduler = nullptr;
    mMovieSyncTimer = 0.0f;
    mEventStreamReadyTimer = 0.0f;
    mpGUIDialog = nullptr;
    mpGUIEventSkip = nullptr;
}

cOpeningMovie::~cOpeningMovie() {
    sFlag::getInstance()->setFlag(4u, 13u, false, true, false);
    if (mpScheduler != nullptr) {
        mpScheduler->kill();
        mpScheduler = nullptr;
    }
    if (mpGUIEventSkip != nullptr) {
        mpGUIEventSkip->kill();
        mpGUIEventSkip = nullptr;
    }
    if (mpGUIDialog != nullptr) {
        mpGUIDialog->kill();
        mpGUIDialog = nullptr;
    }
    mpMovie = nullptr;
    static_cast<sCameraExt*>(sCamera::getInstance())->mRateFix = false;
}

void cOpeningMovie::initMovie(u32 type) {
    static MT_CTSTR sdl_path[2] = {
        "event\\st0101\\ev070\\st0101ev070",
        "event\\st0101\\ev071\\st0101ev071",
    };
    sFlag::getInstance()->setFlag(4u, 13u, true, true, false);
    mRno0 = 1;
    static_cast<sSoundExt*>(sSound::getInstance())->stopAllStream();
    static_cast<sSoundExt*>(sSound::getInstance())->stopAllSe();
    rScheduler* pSdl = static_cast<rScheduler*>(sArchiveManager::getInstance()->createRes(rScheduler::DTI, sdl_path[type & 1u], 1u, false));
    if (pSdl == nullptr) {
        return;
    }
    uScheduler* t0 = new (16u) uScheduler;
    if ((mpScheduler = t0) != nullptr) {
        t0->setData(pSdl);
        mpScheduler->mLoop = false;
        mpScheduler->setPause(true);
        sUnit::getInstance()->addBottom(LINE_1, static_cast<cUnit*>(mpScheduler), sUnitExt::GPT_SCHEDULER);
        mpScheduler->move();
        if (mpScheduler->mpScheduler != nullptr) {
            mpScheduler->mFrame = 0.0f;
            pSdl->release();
            uGUIEventSkip* t1 = new (16u) uGUIEventSkip(uGUIEventSkip::EVENT_SKIP_MODE);
            if ((mpGUIEventSkip = t1) != nullptr) {
                sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(t1), sUnitExt::GPT_UI_SUB);
            }
            static_cast<sCameraExt*>(sCamera::getInstance())->mRateFix = true;
        } else {
            pSdl->release();
            uGUIEventSkip* t1 = new (16u) uGUIEventSkip(uGUIEventSkip::EVENT_SKIP_MODE);
            if ((mpGUIEventSkip = t1) != nullptr) {
                sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(t1), sUnitExt::GPT_UI_SUB);
            }
            static_cast<sCameraExt*>(sCamera::getInstance())->mRateFix = true;
        }
    } else {
        pSdl->release();
        uGUIEventSkip* t1 = new (16u) uGUIEventSkip(uGUIEventSkip::EVENT_SKIP_MODE);
        if ((mpGUIEventSkip = t1) != nullptr) {
            sUnit::getInstance()->addBottom(LINE_18, static_cast<cUnit*>(t1), sUnitExt::GPT_UI_SUB);
        }
        static_cast<sCameraExt*>(sCamera::getInstance())->mRateFix = true;
    }
}

bool cOpeningMovie::moveMovie() {
    nDDOUtility::updateUnitPtr(&mpMovie);
    bool result = false;
    switch (mRno0) {
    case MOVE_R0_MOVIE_INIT:
        mMovieSyncTimer = 0.0f;
        mEventStreamReadyTimer = 0.0f;
        mRno0 = MOVE_R0_MOVIE_SYNC;
        mRno1 = MOVE_R1_SKIP_CHECK;
        static_cast<sSoundExt*>(sSound::getInstance())->initMasterVolumeParam();
        break;
    case MOVE_R0_MOVIE_SYNC:
        if (!syncMovie()) {
            s32 index = mpScheduler->getUnitIndex(uMovie::DTI, "Movie");
            if (index >= 0) {
                uMovie* pMovie = static_cast<uMovie*>(mpScheduler->getUnit(index));
                if (pMovie && pMovie->getStatus() == uMovie::EMPTY) {
                    mMovieSyncTimer += sMain::getInstance()->getDeltaTime();
                    if (mMovieSyncTimer > sMain::getInstance()->getFps() * 3.0f) {
                        sGame::getInstance()->fadeOut(5.0f, mEndFadeType);
                        mRno0 = MOVE_R0_MOVIE_WAIT_FADE;
                    }
                }
            }
            break;
        }
        if (!static_cast<sSoundExt*>(sSound::getInstance())->isEventStreamReady()) {
            mEventStreamReadyTimer += sMain::getInstance()->getDeltaTime();
            if (!(mEventStreamReadyTimer >= sMain::getInstance()->getFps() * 15.0f)) {
                break;
            }
        }
        if (mpMovie && mpMovie->isEnable()) {
            mpMovie->play();
        }
        if (mpScheduler) {
            mpScheduler->setPause(false);
        }
        mRno0 = MOVE_R0_MOVIE_MOVE;
        break;
    case MOVE_R0_MOVIE_MOVE:
        if (mpMovie && mpMovie->isEnable()) {
            if (mpMovie->getStatus() == uMovie::EMPTY || (mpMovie->getStatus() != uMovie::PLAYING && mMovieState == uMovie::PLAYING)) {
                sGame::getInstance()->fadeOut(0.0f, mEndFadeType);
                static_cast<sCameraExt*>(sCamera::getInstance())->resetRateFix();
                mRno0 = MOVE_R0_MOVIE_END;
                break;
            }
            mMovieState = mpMovie->getStatus();
        }
        if (!static_cast<sCameraExt*>(sCamera::getInstance())->isRateFix() && mpMovie && mpMovie->getStatus() == uMovie::PLAYING) {
            static_cast<sCameraExt*>(sCamera::getInstance())->setRateFix();
        }
        if (mRno1 == MOVE_R1_SKIP_CHECK) {
            if (checkSkipButton()) {
                if (mpGUIDialog) {
                    mpGUIDialog->kill();
                    mpGUIDialog = nullptr;
                }
                mpGUIDialog = new (16u) uGUISystemMsg(0, 0, false);
                if (mpGUIDialog) {
                    sUnit::getInstance()->addBottom(LINE_18, mpGUIDialog, sUnitExt::GPT_UI_SUB);
                    mpGUIDialog->setMode(2);
                    if (sGame::getInstance()->getPlayerMemberNum(true) >= 2) {
                        mpGUIDialog->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 144), -1);
                    } else {
                        mpGUIDialog->setText(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 372), -1);
                    }
                    mpGUIDialog->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 353), 0, static_cast<nHuman::JOB_ENUM>(255), -1, true);
                    mpGUIDialog->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4), 0, static_cast<nHuman::JOB_ENUM>(255), -1, true);
                    mpGUIDialog->setDefaultChoicePos(1, -1);
                    mpGUIDialog->setCancelChoicePos(1, -1);
                }
                sFlag::getInstance()->setFlagOn_Status(11);
                mRno1 = MOVE_R1_SKIP_WAIT;
            }
        } else {
            if (mpGUIDialog && mpGUIDialog->getResult() == uGUIBase::RESULT_EXIT) {
                if (mpGUIDialog->getChoicePos(-1) == 0) {
                    sGame::getInstance()->fadeOut(30.0f, mEndFadeType);
                    mRno0 = MOVE_R0_MOVIE_WAIT_FADE;
                    static_cast<sSoundExt*>(sSound::getInstance())->stopAllStreamToFade();
                    static_cast<sSoundExt*>(sSound::getInstance())->setMasterVolumeParam(2, 30.0f, 0.0f);
                } else {
                    mRno1 = MOVE_R1_SKIP_CHECK;
                }
                if (mpGUIDialog) {
                    mpGUIDialog->kill();
                    mpGUIDialog = nullptr;
                }
            }
            sFlag::getInstance()->setFlagOn_Status(11);
        }
        break;
    case MOVE_R0_MOVIE_WAIT_FADE:
        if (sGame::getInstance()->isFadeEnd()) {
            if (mpScheduler) {
                mpScheduler->setPause(true);
            }
            static_cast<sCameraExt*>(sCamera::getInstance())->resetRateFix();
            mRno0 = MOVE_R0_MOVIE_KILL;
        }
        break;
    case MOVE_R0_MOVIE_KILL:
        if (mpScheduler) {
            mpScheduler->kill();
            mpScheduler = nullptr;
        }
        mRno0 = MOVE_R0_MOVIE_END;
        break;
    default:
        static_cast<sSoundExt*>(sSound::getInstance())->initMasterVolumeParam();
        result = true;
        break;
    }
    return result;
}

const MtDTI& cOpeningMovie::getDTI() const {
    return cOpeningMovie::DTI;
}


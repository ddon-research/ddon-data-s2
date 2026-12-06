// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include "sSoundManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtSynchronize.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cComponentManager.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cSystem.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "cpNpc.h"
#include "../../generated/shared/nAbility.h"
#include "rArchiveListArray.h"
#include "rSoundAreaInfo.h"
#include "rSoundBossBgm.h"
#include "../../XFramework/rSoundStreamRequest.h"
#include "res_ptr.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sContextManager.h"
#include "sEnemyManager.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "sNpcManager.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "sUnitManager.h"
#include "sWeatherManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uCharacter.h"
#include "uControl.h"
#include "uControlNpc.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#include "uHuman.h"
#include "uPlayer.h"
#include "uSoundTrigger.h"
#include "uStageJoint.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void sSoundManager::final() {
    DDON_STUB("sSoundManager::final")
    /* stub */
}

__attribute__((weak)) void sSoundManager::initStage() {
    DDON_STUB("sSoundManager::initStage")
    /* stub */
}

void sSoundManager::startStage() {
    if (mIsFsm_222) {
        return;
    }
    if (mIsEvent_222) {
        return;
    }
    if (mIsQuest_222) {
        return;
    }
    mIsStage_222 = true;
    mIsBtl_222 = true;
}

__attribute__((weak)) void sSoundManager::finalStage() {
    DDON_STUB("sSoundManager::finalStage")
    /* stub */
}

__attribute__((weak)) void sSoundManager::clear_222() {
    DDON_STUB("sSoundManager::clear_222")
    /* stub */
}

__attribute__((weak)) void sSoundManager::move_222() {
    // Approximate from the ELF
    if (mIsEm_222) {
        if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
            if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isSplitSbc(sPlayerManager::getInstance()->getMyPlayer()->mPos)) {
                u32 t0 = getEmState();
                if (mEmState[0] != t0) {
                    mEmState[3] = mEmState[2];
                    mEmState[2] = mEmState[1];
                    mEmState[1] = mEmState[0];
                    mEmState[0] = t0;
                }
            }
        }
    }
    updateBtlState();
    if (mIsBtl_222) {
        updateBtl();
    }
    if (mIsStage_222) {
        updateStg();
    }
    if (mIsFsm_222) {
        updateFsm();
    }
    if (mIsQuest_222) {
        updateQuest();
    }
    if (mIsEvent_222) {
        if (sPlayerManager::getInstance()->getMyPlayer() != nullptr) {
            if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->isSplitSbc(sPlayerManager::getInstance()->getMyPlayer()->mPos)) {
                if (mEventState[0] != 0) {
                    mEventState[3] = mEventState[2];
                    mEventState[2] = mEventState[1];
                    mEventState[1] = mEventState[0];
                    mEventState[0] = 0;
                }
            }
        }
    }
    if (mpMusicNpc != nullptr) {
        if (!mpMusicNpc->isEnable()) {
            mpMusicNpc = nullptr;
        }
    }
    u32 num = mEmSetState.mLength;
    if (num != 0) {
        for (unsigned int i7_1 = 0;;) {
            if (mEmSetState.getBuffer()[static_cast<int>(i7_1)] != nullptr) {
                if (static_cast<cEmSetState*>(mEmSetState.getBuffer()[static_cast<int>(i7_1)])->mpuChr != nullptr) {
                    if (!static_cast<cEmSetState*>(mEmSetState.getBuffer()[static_cast<int>(i7_1)])->mpuChr->isEnable()) {
                        static_cast<cEmSetState*>(mEmSetState.getBuffer()[static_cast<int>(i7_1)])->mpuChr = nullptr;
                    }
                }
            }
            if (num != (i7_1 + 1u)) {
                i7_1 += 1u;
            } else {
                break;
            }
        }
    }
}

__attribute__((weak)) void sSoundManager::stopBtl() {
    DDON_STUB("sSoundManager::stopBtl")
    /* stub */
}

__attribute__((weak)) void sSoundManager::updateBtl() {
    DDON_STUB("sSoundManager::updateBtl")
    /* stub */
}

__attribute__((weak)) void sSoundManager::updateBtlBGMTemp() {
    DDON_STUB("sSoundManager::updateBtlBGMTemp")
    /* stub */
}

void sSoundManager::resumeBtl(rSoundStreamRequest* prBtl, u32 reqNo) {
    // Approximate from the ELF
    if (prBtl != nullptr) {
        if (reqNo != 0xFFFFFFFFu) {
            if (mprBtlPause != nullptr) {
                if (mBtlReqNoPause != 0xFFFFFFFFu) {
                    if (mbBtlPauseNoBgm) {
                        mbBtlPause = false;
                        mbBtlPauseNoBgm = false;
                        mprBtlPause->release();
                        mprBtlPause = nullptr;
                        mBtlReqNoPause = 0xFFFFFFFF;
                    } else {
                        if (prBtl == mprBtlPause) {
                            if (mBtlReqNoPause == reqNo) {
                                rSoundStreamRequest::Element* pelem = prBtl->getElement(reqNo);
                                if (pelem != nullptr) {
                                    const rSoundStreamRequest::SoundSource* psrc = pelem->mpSource;
                                    if (psrc != nullptr) {
                                        s32 lend = psrc->getLoopEnd();
                                        if (lend > -1) {
                                            if (mBtlPausePos <= 0x36EE800u) {
                                                if (static_cast<unsigned int>(lend) < (mBtlPausePos + 0x17700u)) {
                                                    if (mprBtlPause != nullptr) {
                                                        if (mBtlReqNoPause != 0xFFFFFFFFu) {
                                                            mbBtlPause = false;
                                                            mbBtlPauseNoBgm = false;
                                                            mprBtlPause->release();
                                                            mprBtlPause = nullptr;
                                                            mBtlReqNoPause = 0xFFFFFFFF;
                                                            mBtlPausePos = 0;
                                                        }
                                                    }
                                                } else {
                                                    static_cast<sSoundExt*>(sSound::getInstance())->fadeInStream(mprBtlPause, mBtlReqNoPause, reinterpret_cast<const uintptr>(this), 2000u);
                                                    if (mBtlPausePos != 0) {
                                                        static_cast<sSoundExt*>(sSound::getInstance())->setPlayPos(mprBtlPause, mBtlReqNoPause, reinterpret_cast<const uintptr>(this), mBtlPausePos);
                                                        mBtlPausePos = 0;
                                                    }
                                                    mbBtlPause = false;
                                                    if (mprBtlPause != nullptr) {
                                                        mprBtlPause->release();
                                                        mprBtlPause = nullptr;
                                                    }
                                                    mBtlReqNoPause = 0xFFFFFFFF;
                                                }
                                            } else {
                                                if (mprBtlPause != nullptr) {
                                                    if (mBtlReqNoPause != 0xFFFFFFFFu) {
                                                        mbBtlPause = false;
                                                        mbBtlPauseNoBgm = false;
                                                        mprBtlPause->release();
                                                        mprBtlPause = nullptr;
                                                        mBtlReqNoPause = 0xFFFFFFFF;
                                                        mBtlPausePos = 0;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (mprBtlPause != nullptr) {
                                                if (mBtlReqNoPause != 0xFFFFFFFFu) {
                                                    mbBtlPause = false;
                                                    mbBtlPauseNoBgm = false;
                                                    mprBtlPause->release();
                                                    mprBtlPause = nullptr;
                                                    mBtlReqNoPause = 0xFFFFFFFF;
                                                    mBtlPausePos = 0;
                                                }
                                            }
                                        }
                                    } else {
                                        if (mprBtlPause != nullptr) {
                                            if (mBtlReqNoPause != 0xFFFFFFFFu) {
                                                mbBtlPause = false;
                                                mbBtlPauseNoBgm = false;
                                                mprBtlPause->release();
                                                mprBtlPause = nullptr;
                                                mBtlReqNoPause = 0xFFFFFFFF;
                                                mBtlPausePos = 0;
                                            }
                                        }
                                    }
                                } else {
                                    if (mprBtlPause != nullptr) {
                                        if (mBtlReqNoPause != 0xFFFFFFFFu) {
                                            mbBtlPause = false;
                                            mbBtlPauseNoBgm = false;
                                            mprBtlPause->release();
                                            mprBtlPause = nullptr;
                                            mBtlReqNoPause = 0xFFFFFFFF;
                                            mBtlPausePos = 0;
                                        }
                                    }
                                }
                            } else {
                                mbBtlPause = false;
                                mbBtlPauseNoBgm = false;
                                mprBtlPause->release();
                                mprBtlPause = nullptr;
                                mBtlReqNoPause = 0xFFFFFFFF;
                                mBtlPausePos = 0;
                            }
                        } else {
                            mbBtlPause = false;
                            mbBtlPauseNoBgm = false;
                            mprBtlPause->release();
                            mprBtlPause = nullptr;
                            mBtlReqNoPause = 0xFFFFFFFF;
                            mBtlPausePos = 0;
                        }
                    }
                }
            }
        } else {
            if (mprBtlPause != nullptr) {
                if (mBtlReqNoPause != 0xFFFFFFFFu) {
                    mbBtlPause = false;
                    mbBtlPauseNoBgm = false;
                    mprBtlPause->release();
                    mprBtlPause = nullptr;
                    mBtlReqNoPause = 0xFFFFFFFF;
                    mBtlPausePos = 0;
                }
            }
        }
    } else {
        if (mprBtlPause != nullptr) {
            if (mBtlReqNoPause != 0xFFFFFFFFu) {
                mbBtlPause = false;
                mbBtlPauseNoBgm = false;
                mprBtlPause->release();
                mprBtlPause = nullptr;
                mBtlReqNoPause = 0xFFFFFFFF;
                mBtlPausePos = 0;
            }
        }
    }
}

__attribute__((weak)) u32 sSoundManager::getEmState() {
    DDON_STUB("sSoundManager::getEmState")
    return {};
}

u32 sSoundManager::getBattleInfoNum() const {
    return mEmSetState.mLength;
}

const uDDOModel* sSoundManager::getBattleInfoUnit(u32 index) const {
    if (index < mEmSetStateBtl.mLength) {
        if (mEmSetStateBtl.mpArray[index] != nullptr) {
            return mEmSetStateBtl[index]->mpuChr;
        }
    }
    return nullptr;
}

__attribute__((weak)) bool sSoundManager::isExistBattleStateEnemyId(u32 emID) {
    DDON_STUB("sSoundManager::isExistBattleStateEnemyId")
    return {};
}

u32 sSoundManager::getBattleStateAreaBossType() const {
    // Approximate from the ELF
    if (mEmSetStateBtl.mLength != 0) {
        u32 cnt = 0;
        do {
            if (mEmSetStateBtl.mpArray[cnt] != nullptr) {
                if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mEmSetStateBtl.mpArray[cnt]) + 40)) != 0) {
                    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mEmSetStateBtl.mpArray[cnt]) + 40)) + 9782)) != 0) {
                        return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(mEmSetStateBtl.mpArray[cnt]) + 40)) + 9776);
                    }
                }
            }
            cnt += 1u;
        } while (cnt < mEmSetStateBtl.mLength);
    }
    return 0;
}

sBattleState::SYS_BATTLE_STATE sSoundManager::getBattleState() const {
    return static_cast<sBattleState::SYS_BATTLE_STATE>(mBattleState);
}

__attribute__((weak)) void sSoundManager::updateBtlState() {
    DDON_STUB("sSoundManager::updateBtlState")
    /* stub */
}

u32 sSoundManager::getStgState() {
    // Approximate from the ELF
    if (mBtlStateSnd[0] == 0) {
        if (!mIsEvent_222) {
            if (mIsBar_222) {
                return static_cast<u32>(!static_cast<sSoundExt*>(sSound::getInstance())->checkStreamVoice(mprStg, mStgReqNo) ? 11 : 3);
            } else {
                rSoundAreaInfo* t0 = getSAR();
                if (t0 != nullptr) {
                    if (t0->isCycleStage()) {
                        if (mbCycleZone && sQuestManagerExt::getInstance()->isCycleContentsHolding()) {
                            return 9;
                        }
                    }
                }
                if (!mIsBase_222) {
                    if (mIsJukeBox_222) {
                        if (mIsJukeBoxChg) {
                            return 5;
                        } else {
                            return 4;
                        }
                    } else {
                        if (mIsNPC_222) {
                            return 6;
                        } else {
                            return 1;
                        }
                    }
                } else {
                    return 2;
                }
            }
        } else {
            return 7;
        }
    } else {
        return 10;
    }
}

__attribute__((weak)) void sSoundManager::updateStg() {
    DDON_STUB("sSoundManager::updateStg")
    /* stub */
}

__attribute__((weak)) void sSoundManager::updateStgBGMTemp() {
    DDON_STUB("sSoundManager::updateStgBGMTemp")
    /* stub */
}

__attribute__((weak)) void sSoundManager::releaseStg() {
    DDON_STUB("sSoundManager::releaseStg")
    /* stub */
}

void sSoundManager::reqAreaChg() {
    mbAreaChg = true;
}

void sSoundManager::resumeStg(rSoundStreamRequest* prStg, u32 reqNo) {
    // Approximate from the ELF
    if (prStg != nullptr) {
        if (reqNo != 0xFFFFFFFFu) {
            if (mbStgPauseNoBgm) {
                mbStgPause = false;
                mbStgPauseNoBgm = false;
                if (mprStgPause != nullptr) {
                    mprStgPause->release();
                    mprStgPause = nullptr;
                }
                mStgReqNoPause = 0xFFFFFFFF;
            } else {
                if (prStg == mprStgPause) {
                    if (mStgReqNoPause == reqNo) {
                        static_cast<sSoundExt*>(sSound::getInstance())->fadeInStream(prStg, reqNo, reinterpret_cast<const uintptr>(this), 2000u);
                        if (mStgPausePos != 0) {
                            static_cast<sSoundExt*>(sSound::getInstance())->setPlayPos(mprStgPause, mStgReqNoPause, reinterpret_cast<const uintptr>(this), mStgPausePos);
                            mStgPausePos = 0;
                        }
                        mbStgPause = false;
                        if (mprStgPause != nullptr) {
                            mprStgPause->release();
                            mprStgPause = nullptr;
                        }
                        mStgReqNoPause = 0xFFFFFFFF;
                    } else {
                        if (mprStgPause != nullptr) {
                            if (mStgReqNoPause != 0xFFFFFFFFu) {
                                mbStgPause = false;
                                mbStgPauseNoBgm = false;
                                mprStgPause->release();
                                mprStgPause = nullptr;
                                mStgReqNoPause = 0xFFFFFFFF;
                                mStgPausePos = 0;
                            }
                        }
                        static_cast<sSoundExt*>(sSound::getInstance())->fadeInStream(prStg, reqNo, reinterpret_cast<const uintptr>(this), 2000u);
                    }
                } else {
                    if (mprStgPause != nullptr) {
                        if (mStgReqNoPause != 0xFFFFFFFFu) {
                            mbStgPause = false;
                            mbStgPauseNoBgm = false;
                            mprStgPause->release();
                            mprStgPause = nullptr;
                            mStgReqNoPause = 0xFFFFFFFF;
                            mStgPausePos = 0;
                        }
                    }
                    static_cast<sSoundExt*>(sSound::getInstance())->fadeInStream(prStg, reqNo, reinterpret_cast<const uintptr>(this), 2000u);
                }
            }
        } else {
            if (mprStgPause != nullptr) {
                if (mStgReqNoPause != 0xFFFFFFFFu) {
                    mbStgPause = false;
                    mbStgPauseNoBgm = false;
                    mprStgPause->release();
                    mprStgPause = nullptr;
                    mStgReqNoPause = 0xFFFFFFFF;
                    mStgPausePos = 0;
                }
            }
        }
    } else {
        if (mprStgPause != nullptr) {
            if (mStgReqNoPause != 0xFFFFFFFFu) {
                mbStgPause = false;
                mbStgPauseNoBgm = false;
                mprStgPause->release();
                mprStgPause = nullptr;
                mStgReqNoPause = 0xFFFFFFFF;
                mStgPausePos = 0;
            }
        }
    }
}

void sSoundManager::resumeCycle(rSoundStreamRequest* prStg, u32 reqNo) {
    // Approximate from the ELF
    if (prStg != nullptr) {
        if (reqNo != 0xFFFFFFFFu) {
            if (mbCyclePauseNoBgm) {
                mbCyclePause = false;
                mbCyclePauseNoBgm = false;
                if (mprCyclePause != nullptr) {
                    mprCyclePause->release();
                    mprCyclePause = nullptr;
                }
                mCycleReqNoPause = 0xFFFFFFFF;
            } else {
                if (prStg == mprCyclePause) {
                    if (mCycleReqNoPause == reqNo) {
                        static_cast<sSoundExt*>(sSound::getInstance())->fadeInStream(prStg, reqNo, reinterpret_cast<const uintptr>(this), 2000u);
                        if (mCyclePausePos != 0) {
                            static_cast<sSoundExt*>(sSound::getInstance())->setPlayPos(mprCyclePause, mCycleReqNoPause, reinterpret_cast<const uintptr>(this), mCyclePausePos);
                            mCyclePausePos = 0;
                        }
                        mbCyclePause = false;
                        if (mprCyclePause != nullptr) {
                            mprCyclePause->release();
                            mprCyclePause = nullptr;
                        }
                        mCycleReqNoPause = 0xFFFFFFFF;
                    } else {
                        if (mprStgPause != nullptr) {
                            if (mStgReqNoPause != 0xFFFFFFFFu) {
                                mbStgPause = false;
                                mbStgPauseNoBgm = false;
                                mprStgPause->release();
                                mprStgPause = nullptr;
                                mStgReqNoPause = 0xFFFFFFFF;
                                mStgPausePos = 0;
                            }
                        }
                        static_cast<sSoundExt*>(sSound::getInstance())->fadeInStream(prStg, reqNo, reinterpret_cast<const uintptr>(this), 2000u);
                    }
                } else {
                    if (mprStgPause != nullptr) {
                        if (mStgReqNoPause != 0xFFFFFFFFu) {
                            mbStgPause = false;
                            mbStgPauseNoBgm = false;
                            mprStgPause->release();
                            mprStgPause = nullptr;
                            mStgReqNoPause = 0xFFFFFFFF;
                            mStgPausePos = 0;
                        }
                    }
                    static_cast<sSoundExt*>(sSound::getInstance())->fadeInStream(prStg, reqNo, reinterpret_cast<const uintptr>(this), 2000u);
                }
            }
        } else {
            if (mprCyclePause != nullptr) {
                if (mCycleReqNoPause != 0xFFFFFFFFu) {
                    mbCyclePause = false;
                    mbCyclePauseNoBgm = false;
                    mprCyclePause->release();
                    mprCyclePause = nullptr;
                    mCycleReqNoPause = 0xFFFFFFFF;
                    mCyclePausePos = 0;
                }
            }
        }
    } else {
        if (mprCyclePause != nullptr) {
            if (mCycleReqNoPause != 0xFFFFFFFFu) {
                mbCyclePause = false;
                mbCyclePauseNoBgm = false;
                mprCyclePause->release();
                mprCyclePause = nullptr;
                mCycleReqNoPause = 0xFFFFFFFF;
                mCyclePausePos = 0;
            }
        }
    }
}

__attribute__((weak)) void sSoundManager::updateFsm() {
    DDON_STUB("sSoundManager::updateFsm")
    /* stub */
}

void sSoundManager::startFsmReq(u32 bgmType, u32 reqNo) {
    // Approximate from the ELF
    if (bgmType <= 4u) {
        if (((21ul >> static_cast<unsigned long>(bgmType & 31u)) & 1ul) != 0) {
            if (mIsFsm_222) {
                mFsmState[0] = 4;
            }
            mIsFsm_222 = true;
            if (mprFsm != nullptr) {
                mprFsm->release();
                mprFsm = nullptr;
            }
            mFsmBgmType = bgmType;
            mFsmReqNoTemp = reqNo;
            if (mIsStage_222) {
                mIsStage_222 = false;
                static_cast<sSoundExt*>(sSound::getInstance())->fadeOutStream(mprStg, mStgReqNo, reinterpret_cast<const uintptr>(this), 2000u, sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
                releaseStg();
            }
            stopBtl();
        }
    }
}

__attribute__((weak)) void sSoundManager::endFsmReq(bool isNotNormal) {
    DDON_STUB("sSoundManager::endFsmReq")
    /* stub */
}

void sSoundManager::startFsmReq(rSoundStreamRequest* pr, u32 reqNo) {
    // Approximate from the ELF
    if (pr == nullptr) {
        return;
    }
    if (mIsFsm_222) {
        mFsmState[0] = 4;
    }
    mIsFsm_222 = true;
    if (mprFsm != nullptr) {
        mprFsm->release();
        mprFsm = nullptr;
    }
    mFsmBgmType = 6;
    mprFsmTemp = pr;
    pr->addRef();
    mFsmReqNoTemp = reqNo;
    if (mIsStage_222) {
        mIsStage_222 = false;
        static_cast<sSoundExt*>(sSound::getInstance())->fadeOutStream(mprStg, mStgReqNo, reinterpret_cast<const uintptr>(this), 2000u, sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
        releaseStg();
    }
    stopBtl();
}

__attribute__((weak)) void sSoundManager::updateQuest() {
    DDON_STUB("sSoundManager::updateQuest")
    /* stub */
}

void sSoundManager::startQuestReq(s32 reqNo, u32 resourceType, u32 bgmType) {
    // Approximate from the ELF
    if (resourceType <= 3u) {
        if (resourceType == 2) {
            if (mIsQuest_222) {
                mQuestState[0] = 4;
            }
            mIsQuest_222 = true;
            if (mIsStage_222) {
                mIsStage_222 = false;
                static_cast<sSoundExt*>(sSound::getInstance())->fadeOutStream(mprStg, mStgReqNo, reinterpret_cast<const uintptr>(this), 2000u, sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
                releaseStg();
            }
            stopBtl();
            if (mprQuest != nullptr) {
                mprQuest->release();
                mprQuest = nullptr;
            }
            mQuestBgmType = bgmType;
            mQuestReqNoTemp = static_cast<u32>(reqNo);
            mQuestResourceType = resourceType;
        }
    } else {
        if (mIsQuest_222) {
            mQuestState[0] = 4;
        }
        mIsQuest_222 = true;
        if (mIsStage_222) {
            mIsStage_222 = false;
            static_cast<sSoundExt*>(sSound::getInstance())->fadeOutStream(mprStg, mStgReqNo, reinterpret_cast<const uintptr>(this), 2000u, sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
            releaseStg();
        }
        stopBtl();
        if (mprQuest != nullptr) {
            mprQuest->release();
            mprQuest = nullptr;
        }
        mQuestBgmType = bgmType;
        mQuestReqNoTemp = static_cast<u32>(reqNo);
        mQuestResourceType = resourceType;
    }
}

__attribute__((weak)) void sSoundManager::endQuestReq(bool isNotNormal) {
    DDON_STUB("sSoundManager::endQuestReq")
    /* stub */
}

inline void sSoundManager::updateEvent() {
    if ((sPlayerManager::mpInstance)->mpMyPlayer == nullptr) {
        return;
    }
    if (!static_cast<aStage*>((sArea::mpInstance)->mpArea[2])->isSplitSbc((sPlayerManager::mpInstance)->mpMyPlayer->::uCoord::mPos)) {
        return;
    }
    if (mEventState[0] == 0) {
        return;
    }
    mEventState[3] = mEventState[2];
    mEventState[2] = mEventState[1];
    mEventState[1] = mEventState[0];
    mEventState[0] = 0;
}

void sSoundManager::startEventReq(bool on_stg, bool on_btl) {
    // Approximate from the ELF
    mIsEvent_222 = true;
    if (!on_stg) {
        if (mIsStage_222) {
            mIsStage_222 = false;
            static_cast<sSoundExt*>(sSound::getInstance())->fadeOutStream(mprStg, mStgReqNo, reinterpret_cast<const uintptr>(this), 2000u, sSoundExt::STREAM_SEARCH_KEY_RESOURCE_REQNO);
            releaseStg();
        }
    }
    if (!on_btl) {
        stopBtl();
    }
}

__attribute__((weak)) void sSoundManager::endEventReq(bool isNotNormal) {
    DDON_STUB("sSoundManager::endEventReq")
    /* stub */
}

void sSoundManager::startBarReq(rSoundStreamRequest* pRequest, u32 thisId, const MtVector3& pos) {
    mIsBar_222 = true;
    if (pRequest != mprBar) {
        if (mprBar != nullptr) {
            mprBar->release();
            mprBar = nullptr;
        }
        if (pRequest != nullptr) {
            pRequest->addRef();
        }
        mprBar = pRequest;
    }
    mBarPos.x = pos.x;
    mBarPos.y = pos.y;
    mBarPos.z = pos.z;
    mBarPos.pad_ = 0.0f;
}

void sSoundManager::endBarReq() {
    if (mprBar != nullptr) {
        mprBar->release();
        mprBar = nullptr;
    }
    mIsBar_222 = false;
}

void sSoundManager::startBaseReq(rSoundStreamRequest* pRequest, u32 reqNo, u32 thisId) {
    mIsBase_222 = true;
    if (pRequest != mprBase) {
        if (mprBase != nullptr) {
            mprBase->release();
            mprBase = nullptr;
        }
        if (pRequest != nullptr) {
            pRequest->addRef();
        }
        mprBase = pRequest;
    }
    mBaseReqNo = reqNo;
}

void sSoundManager::endBaseReq(rSoundStreamRequest* pRequest, u32 reqNo, u32 thisId) {
    if (mprBase != nullptr) {
        mprBase->release();
        mprBase = nullptr;
    }
    mIsBase_222 = false;
}

void sSoundManager::startJukeBox(u32 ability, u32 thisId, const MtVector3& pos) {
    if (mIsJukeBox_222) {
        if (mJukeBoxAbilityNo != ability) {
            mIsJukeBoxChg = true;
        }
    } else {
        mIsJukeBox_222 = true;
        mIsJukeBoxChg = false;
    }
    mJukeBoxAbilityNo = ability;
    mJukeBoxPos.x = pos.x;
    mJukeBoxPos.y = pos.y;
    mJukeBoxPos.z = pos.z;
    mJukeBoxPos.pad_ = 0.0f;
}

void sSoundManager::endJukeBox() {
    mIsJukeBox_222 = false;
    mIsJukeBoxChg = false;
}

void sSoundManager::setCycleZone(bool v) {
    // Approximate from the ELF
    if (mThreadSafe || (cSystem::mJobSafe)) {
        if (scePthreadMutexLock(&mCS.mCSection) != 0) {
            abort();
        }
    }
    mbCycleZone = v;
    if (!(mThreadSafe || (cSystem::mJobSafe))) {
        return;
    }
    if (scePthreadMutexUnlock(&mCS.mCSection) != 0) {
        abort();
    }
}

__attribute__((weak)) u32 sSoundManager::getAbilityBgmReqNo() {
    DDON_STUB("sSoundManager::getAbilityBgmReqNo")
    return {};
}

__attribute__((weak)) rSoundAreaInfo* sSoundManager::getSAR() {
    DDON_STUB("sSoundManager::getSAR")
    return nullptr;
}

u32 sSoundManager::getStageBgmReqNo() {
    rSoundAreaInfo* prsar = getSAR();
    if (prsar != nullptr) {
        if (sQuestManagerExt::getInstance()->isChangeBgmIsland()) {
            mIsSecond = true;
            if (prsar->mIsSecond) {
                if (prsar->mIsAmb2) {
                    if (sWeatherManager::getInstance()->getWeatherPhase() != sWeatherManager::WEATHER_PHASE_DAY) {
                        return prsar->mNightBgmNo2;
                    } else {
                        return prsar->mDayBgmNo2;
                    }
                } else {
                    return prsar->mBgmNo2;
                }
            } else {
                if (prsar->mIsAmb) {
                    if (sWeatherManager::getInstance()->getWeatherPhase() != sWeatherManager::WEATHER_PHASE_DAY) {
                        return prsar->getNightBgmNo();
                    } else {
                        return prsar->getDayBgmNo();
                    }
                } else {
                    return prsar->getNormalBgmNo();
                }
            }
        } else {
            if (mIsSecond) {
                if (prsar->mIsSecond) {
                    if (prsar->mIsAmb2) {
                        if (sWeatherManager::getInstance()->getWeatherPhase() != sWeatherManager::WEATHER_PHASE_DAY) {
                            return prsar->mNightBgmNo2;
                        } else {
                            return prsar->mDayBgmNo2;
                        }
                    } else {
                        return prsar->mBgmNo2;
                    }
                } else {
                    if (prsar->mIsAmb) {
                        if (sWeatherManager::getInstance()->getWeatherPhase() != sWeatherManager::WEATHER_PHASE_DAY) {
                            return prsar->getNightBgmNo();
                        } else {
                            return prsar->getDayBgmNo();
                        }
                    } else {
                        return prsar->getNormalBgmNo();
                    }
                }
            } else {
                if (prsar->mIsAmb) {
                    if (sWeatherManager::getInstance()->getWeatherPhase() != sWeatherManager::WEATHER_PHASE_DAY) {
                        return prsar->getNightBgmNo();
                    } else {
                        return prsar->getDayBgmNo();
                    }
                } else {
                    return prsar->getNormalBgmNo();
                }
            }
        }
    } else {
        return 0xFFFFFFFF;
    }
}

const MtDTI& sSoundManager::getDTI() const {
    return sSoundManager::DTI;
}

void* sSoundManager::operator new(size_t sz, u32 align) {
    return sSoundManager::getAllocator()->memAlloc(sz, align, sSoundManager::DTI.getID());
}

sSoundManager::sSoundManager() {
    DDON_STUB("sSoundManager::sSoundManager")
    /* stub */
}

sSoundManager::~sSoundManager() {
    DDON_STUB("sSoundManager::~sSoundManager")
    /* stub */
}

void sSoundManager::createProperty(MtPropertyList& s) {
    this->cSystem::createProperty(s);
}

void sSoundManager::init() {
    mAmbType = sWeatherManager::WEATHER_PHASE_DAY;
    mFadeOutSpd = 2000;
    mpMusicNpc = nullptr;
    clear_222();
}

__attribute__((weak)) void sSoundManager::reset() {
}

void sSoundManager::move() {
    move_222();
}

alignas(4) unsigned char sSoundManager_mBattleBgmChangeAbility_bytes[60] __asm__("_ZN13sSoundManager23mBattleBgmChangeAbilityE") = {0x23, 0x01, 0x00, 0x00, 0x24, 0x01, 0x00, 0x00, 0x25, 0x01, 0x00, 0x00, 0x26, 0x01, 0x00, 0x00, 0x27, 0x01, 0x00, 0x00, 0xcd, 0x01, 0x00, 0x00, 0xce, 0x01, 0x00, 0x00, 0xcf, 0x01, 0x00, 0x00, 0xd0, 0x01, 0x00, 0x00, 0xd1, 0x01, 0x00, 0x00, 0xd2, 0x01, 0x00, 0x00, 0xd3, 0x01, 0x00, 0x00, 0xd4, 0x01, 0x00, 0x00, 0xd5, 0x01, 0x00, 0x00, 0xd6, 0x01, 0x00, 0x00};

inline sSoundManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSoundManager::MyDTI sSoundManager::DTI("sSoundManager", &::cSystem::DTI, 704ul, 0u, 0u);

sSoundManager* sSoundManager::mpInstance;

const MtDTI& sSoundManager::cEmSetState::getDTI() const {
    return sSoundManager::cEmSetState::DTI;
}

sSoundManager::cEmSetState::~cEmSetState() {
    if (mprEm == nullptr) {
        return;
    }
    mprEm->release();
    mprEm = nullptr;
}

void sSoundManager::cEmSetState::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mbBGMTarget", &mbBGMTarget, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mbDead", &mbDead, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mbEscape", &mbEscape, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEmRank", &mEmRank, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpuChr", reinterpret_cast<MtObject* *>(&mpuChr), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEmReqNo", &mEmReqNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mEmWinReqNo", &mEmWinReqNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mbWin", &mbWin, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mbAdv", &mbAdv, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mbUseAdv", &mbUseAdv, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mprEm", "resource", static_cast<void*>(&mprEm), 0u, 0u);
}

__attribute__((weak)) bool sSoundManager::cEmSetState::sort(const sSoundManager::cEmSetState* _a, const sSoundManager::cEmSetState* _b, u32 param) {
    DDON_STUB("sSoundManager::cEmSetState::sort")
    return {};
}

inline sSoundManager::cEmSetState::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sSoundManager::cEmSetState::MyDTI sSoundManager::cEmSetState::DTI("sSoundManager::cEmSetState", &::MtObject::DTI, 56ul, 0u, 0u);

MtObject* sSoundManager::cEmSetState::MyDTI::newInstance() const {
    return new (16u) sSoundManager::cEmSetState;
}

__attribute__((weak)) MtObject* sSoundManager::MyDTI::newInstance() const {
    DDON_STUB("sSoundManager::MyDTI::newInstance")
    return nullptr;
}

template MtTypedArray<sSoundManager::cEmSetState>::~MtTypedArray();


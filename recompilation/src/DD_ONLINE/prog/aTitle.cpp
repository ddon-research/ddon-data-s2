// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <system_error>
#include "aTitle.h"
#include "Protocol/LoginSession/L2C.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtFile.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtRandom.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/ServerSetting.h"
#include "aBase.h"
#include "aMenu.h"
#include "../../XFramework/cArea.h"
#include "cAreaExt.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "cNetLoginServer.h"
#include "cNetSessionManager.h"
#include "../../XFramework/cResource.h"
#include "cStageEpvCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNet.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "rEffectProvider.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/rScheduler.h"
#include "../../XFramework/rSoundStreamRequest.h"
#include "rWeatherInfo.h"
#include "res_ptr.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sBrowser.h"
#include "../../XFramework/sCamera.h"
#include "sDDOMain.h"
#include "sDialogBase.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sHttpPatch.h"
#include "../../XFramework/sMain.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sPlayerManager.h"
#include "../../XFramework/sResource.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sWeatherManager.h"
#include "uGUIServerSelect.h"
#include "uGUITitle.h"
#include "../../XFramework/uScheduler.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline aTitle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

aTitle::MyDTI aTitle::DTI("aTitle", &::cAreaExt::DTI, 528ul, 0u, 0u);

MtObject* aTitle::MyDTI::newInstance() const {
    return new (16u) aTitle;
}

aTitle::aTitle() : mpGUITitle(nullptr), mprTitleBGM(nullptr), mpGUIServerSelect(nullptr) {
    mArcTicket = sArchiveManager::INVALID_TICKET;
    mDebugDraw = false;
    mIsEffectOffOld = false;
    mpBackScheduler = nullptr;
    mBackSchedulerNum = 0;
    mpSysGMDRes = nullptr;
    mDialogHandle = 0;
    mFTimer = 0.0f;
    mInputCursor = 0;
    memset(mUserID, 0, sizeof(mUserID));
    mIsFirstOption = false;
    if (sGUI::getInstance() != nullptr) {
        static_cast<sGUIExt*>(sGUI::getInstance())->clearQueueAnnounce();
        static_cast<sGUIExt*>(sGUI::getInstance())->clearAnnounce();
        static_cast<sGUIExt*>(sGUI::getInstance())->clearInfomation(true);
        static_cast<sGUIExt*>(sGUI::getInstance())->clearGainInfoQueue();
    }
}

aTitle::~aTitle() {
}

const MtDTI& aTitle::getParentType() {
    return aBase::DTI;
}

MT_CTSTR aTitle::getShaderSegment() {
    return "root";
}

bool aTitle::load() {
    bool t0 = this->cArea::load();
    if (this->cArea::mRno0 == 1) {
        if (t0) {
            if (sArchiveManager::getInstance()->isTicketLoadFinish(mArcTicket)) {
                if (static_cast<sSoundExt*>(sSound::getInstance())->isNoStopStreamArcLoadFinish()) {
                    this->cArea::mRno0 = 0;
                    return true;
                }
            }
        }
    } else {
        if (this->cArea::mRno0 == 0) {
            TICKET t1 = sArchiveManager::getInstance()->IssueTicket();
            mArcTicket = t1;
            sArchiveManager* t2 = sArchiveManager::getInstance();
            t2->addTagEx(t1, rArchiveListArray::convTagId("uGUITitle"));
            sArchiveManager* t3 = sArchiveManager::getInstance();
            TICKET t4 = mArcTicket;
            t3->addTagEx(t4, rArchiveListArray::convTagId("systemFlow"));
            sArchiveManager* t5 = sArchiveManager::getInstance();
            TICKET t6 = mArcTicket;
            t5->addTagEx(t6, rArchiveListArray::convTagId("title"));
            sArchiveManager* t7 = sArchiveManager::getInstance();
            TICKET t8 = mArcTicket;
            t7->addTagEx(t8, rArchiveListArray::convTagId("uGUICalibration"));
            sArchiveManager::getInstance()->attestationTicket(mArcTicket);
            sSound* t9 = sSound::getInstance();
            static_cast<sSoundExt*>(t9)->addNoStopStreamArcTicket(rArchiveListArray::convTagId("bgm_system"));
            this->cArea::mRno0 = 1;
            return false;
        }
    }
    return false;
}

void aTitle::init() {
    sDialogBase::getInstance()->setReqReturnTitle(false);
    if (sCamera::getInstance()) {
        sCamera::getInstance()->setBGColor(MtColor(0xff000000));
    }
    loadSoundResource();
    loadResTitleWeather();
    rEffectProvider* p_epv = static_cast<rEffectProvider*>(sArchiveManager::getInstance()->createRes("title", "RES_ID_EPV", 1, false));
    mStageEpvCtrl.setEffectProvider(p_epv);
    mStageEpvCtrl.setEffectProviderIndex(0, 1, 2);
    mStageEpvCtrl.setOfsPos(MtVector3::Zero);
    if (p_epv) {
        p_epv->release();
    }
    uScheduler* p_schr = new (16u) uScheduler;
    mpBackScheduler = p_schr;
    if (p_schr) {
        MT_CHAR res_id_name[32];
        mBackSchedulerNum = 0;
        for (u32 i = 0; i < 10; i++) {
            snprintf(res_id_name, sizeof(res_id_name), "RES_ID_SCHR_%02d", i);
            rScheduler* p_res = static_cast<rScheduler*>(sArchiveManager::getInstance()->createRes("title", res_id_name, 0x81, false));
            if (p_res) {
                mBackSchedulerRes[mBackSchedulerNum] = p_res;
                mBackSchedulerNum++;
                p_res->release();
            }
        }
        rndBackSchuduler();
        u32 max_frm = p_schr->getFrameMax();
        if (max_frm > 100) {
            u32 frm = MtRandom::getInstance().randomU32() % (max_frm * 9 / 10);
            p_schr->setFrame(frm);
        }
        p_schr->setLoop(false);
        sUnit::getInstance()->addBottom(LINE_1, p_schr, static_cast<u64>(0));
    }
    if (sGame::getInstance()->isFadeOut()) {
        sGame::getInstance()->fadeIn(0.0f, 0);
    }
    static_cast<sUnitExt*>(sUnit::getInstance())->setCommandCacheFlag(false);
    mpSysGMDRes = static_cast<rGUIMessage*>(sArchiveManager::getInstance()->createRes(rArchiveListArray::convTagId("systemFlow"), rArchiveListArray::convSearchId("RES_ID_SYSTEM_MESSASGE_GMD"), 1, false));
    sFlag::getInstance()->setFlagOn_SystemFix(10);
    static_cast<sNetworkExt*>(sNetwork::getInstance())->setIsAvailableDialog(true);
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->clearAll();
    static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clearAll();
    sPlayerManager::getInstance()->setIsCheckHpMaxOver(false);
}

void aTitle::loadResTitleWeather() {
    if ((sWeatherManager::mpInstance) == nullptr) {
        return;
    }
    releaseTitleWeather();
    rWeatherParamInfoTbl* p_weather_param = static_cast<rWeatherParamInfoTbl*>(sArchiveManager::getInstance()->createRes("title", "RES_ID_WEATHER_PRM", 1u, false));
    sWeatherManager::getInstance()->setWeatherParamInfoTbl(p_weather_param);
    if (p_weather_param != nullptr) {
        p_weather_param->release();
        rWeatherStageInfo* p_weather_stage = static_cast<rWeatherStageInfo*>(sArchiveManager::getInstance()->createRes("title", "RES_ID_WEATHER_STAGE", 1u, false));
        sWeatherManager::getInstance()->setWeatherStageInfo(p_weather_stage);
        if (p_weather_stage != nullptr) {
            p_weather_stage->release();
            rWeatherParamEfcInfo* p_efc_info = static_cast<rWeatherParamEfcInfo*>(sArchiveManager::getInstance()->createRes("title", "RES_ID_WEATHER_EFC_INF", 1u, false));
            sWeatherManager::getInstance()->setWeatherParamEfcInfo(p_efc_info);
            if (p_efc_info != nullptr) {
                p_efc_info->release();
            }
            sWeatherManager::getInstance()->setSyncGame(false);
            sWeatherManager::getInstance()->clearEventParams();
            sWeatherManager::getInstance()->clearQuestWeatherParams();
        } else {
            rWeatherParamEfcInfo* p_efc_info = static_cast<rWeatherParamEfcInfo*>(sArchiveManager::getInstance()->createRes("title", "RES_ID_WEATHER_EFC_INF", 1u, false));
            sWeatherManager::getInstance()->setWeatherParamEfcInfo(p_efc_info);
            if (p_efc_info != nullptr) {
                p_efc_info->release();
            }
            sWeatherManager::getInstance()->setSyncGame(false);
            sWeatherManager::getInstance()->clearEventParams();
            sWeatherManager::getInstance()->clearQuestWeatherParams();
        }
    } else {
        rWeatherStageInfo* p_weather_stage = static_cast<rWeatherStageInfo*>(sArchiveManager::getInstance()->createRes("title", "RES_ID_WEATHER_STAGE", 1u, false));
        sWeatherManager::getInstance()->setWeatherStageInfo(p_weather_stage);
        if (p_weather_stage != nullptr) {
            p_weather_stage->release();
            rWeatherParamEfcInfo* p_efc_info = static_cast<rWeatherParamEfcInfo*>(sArchiveManager::getInstance()->createRes("title", "RES_ID_WEATHER_EFC_INF", 1u, false));
            sWeatherManager::getInstance()->setWeatherParamEfcInfo(p_efc_info);
            if (p_efc_info != nullptr) {
                p_efc_info->release();
            }
            sWeatherManager::getInstance()->setSyncGame(false);
            sWeatherManager::getInstance()->clearEventParams();
            sWeatherManager::getInstance()->clearQuestWeatherParams();
        } else {
            rWeatherParamEfcInfo* p_efc_info = static_cast<rWeatherParamEfcInfo*>(sArchiveManager::getInstance()->createRes("title", "RES_ID_WEATHER_EFC_INF", 1u, false));
            sWeatherManager::getInstance()->setWeatherParamEfcInfo(p_efc_info);
            if (p_efc_info != nullptr) {
                p_efc_info->release();
            }
            sWeatherManager::getInstance()->setSyncGame(false);
            sWeatherManager::getInstance()->clearEventParams();
            sWeatherManager::getInstance()->clearQuestWeatherParams();
        }
    }
}

__attribute__((weak)) void aTitle::move() {
    DDON_STUB("aTitle::move")
    /* stub */
}

void aTitle::updateTitleWeatherReturnMovie() {
    if (mpGUITitle == nullptr) {
        return;
    }
    bool t0 = mpGUITitle->mIsEffectOff;
    if (t0 == mIsEffectOffOld) {
        return;
    }
    uScheduler* p_schr = mpBackScheduler;
    if (t0) {
        sWeatherManager::getInstance()->clearWeatherStageUnit();
        sWeatherManager::getInstance()->resetEffectColorUpdateTime();
        mStageEpvCtrl.deleteEffect();
        if (p_schr != nullptr) {
            p_schr->setPause(true);
        }
    } else {
        sWeatherManager::getInstance()->setEffectColorUpdateTime(2.0f);
        sWeatherManager::getInstance()->setupWeatherStageUnit();
        sWeatherManager::getInstance()->setWeatherMoonEnable(false);
        sWeatherManager::getInstance()->resetWeather();
        if (p_schr != nullptr) {
            p_schr->setPause(false);
        }
    }
    mIsEffectOffOld = t0;
}

s32 aTitle::moveVerCheck() {
    static_cast<sGUIExt*>(sGUI::getInstance())->reqDispCommIndicator();
    s32 v0_3;
    cNetLoginServer* v0_4;
    sHttpPatch* v1_4;
    sHttpPatch* v2_4;
    switch ((this->cArea::mRno >> 8) & 255u) {
        case 0:
        {
            sHttpPatch::getInstance()->mIsAbort = false;
            mFTimer = sMain::getInstance()->getFps() * 55.0f;
            this->cArea::mRno1 = 3;
            return 0;
        }
        case 1:
        {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->reqTitleUpdateCheck();
            this->cArea::mRno1 = 2;
            return 0;
        }
        case 2:
        {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->moveTitleUpdateCheck()) {
                this->cArea::mRno1 = 3;
                return 0;
            } else {
                return 0;
            }
            break;
        }
        case 3:
        {
            sHttpPatch::getInstance()->reqExeVerCheck();
            this->cArea::mRno1 = 4;
            return 0;
        }
        case 4:
        {
            if (sHttpPatch::getInstance()->mIsAbort) {
                v2_4 = sHttpPatch::getInstance();
                goto region_16e8c;
            } else {
                if (0.0f >= mFTimer) {
                    sHttpPatch::getInstance()->abortUpdate();
                    v2_4 = sHttpPatch::getInstance();
                    goto region_16e8c;
                } else {
                    mFTimer = mFTimer - sMain::getInstance()->mDeltaTime;
                    v2_4 = sHttpPatch::getInstance();
                    goto region_16e8c;
                }
            }
            break;
        }
        case 5:
        {
            sHttpPatch::getInstance()->reqNormalVerCheck();
            this->cArea::mRno1 = 6;
            return 0;
        }
        case 6:
        {
            if (sHttpPatch::getInstance()->mIsAbort) {
                v1_4 = sHttpPatch::getInstance();
                goto region_16eca;
            } else {
                if (0.0f >= mFTimer) {
                    sHttpPatch::getInstance()->abortUpdate();
                    v1_4 = sHttpPatch::getInstance();
                    goto region_16eca;
                } else {
                    mFTimer = mFTimer - sMain::getInstance()->mDeltaTime;
                    v1_4 = sHttpPatch::getInstance();
                    goto region_16eca;
                }
            }
            break;
        }
        case 7:
        {
            static_cast<sGUIExt*>(sGUI::getInstance())->deleteSystemMsg();
            v0_4 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer();
            if (sHttpPatch::getInstance()->getErrorCode() != -1) {
                v0_3 = sHttpPatch::getInstance()->getErrorCode() | 268435456;
            } else {
                v0_3 = 1073741829;
            }
            break;
        }
        case 8:
        {
            MtFile::setCurrentPath(sResource::getInstance()->mResourcePath.ptr());
            return 2;
        }
        default:
        {
            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                MtFile::setCurrentPath(sResource::getInstance()->mResourcePath.ptr());
                return 4;
            } else {
                return 0;
            }
            break;
        }
    }
    v0_4->reqSpecialError(v0_3, 7, false, false);
    this->cArea::mRno1 = 9;
    return 0;
    region_16eca:;
    if (v1_4->mNormalVerCheckRno == 99) {
        if (v1_4->isError()) {
            this->cArea::mRno = (this->cArea::mRno & 0xFFFF00FFu) | 1792u;
        } else {
            this->cArea::mRno = (this->cArea::mRno & 0xFFFF00FFu) | 2048u;
        }
    }
    return 0;
    region_16e8c:;
    if (v2_4->mExeVerCheckRno == 99) {
        if (v2_4->isError()) {
            this->cArea::mRno1 = 7;
        } else {
            if (v2_4->isUpdateExeGameApp()) {
                this->cArea::mRno = (this->cArea::mRno & 0xFFFF00FFu) | 2048u;
            } else {
                this->cArea::mRno = (this->cArea::mRno & 0xFFFF00FFu) | 1280u;
            }
        }
    }
    return 0;
}

s32 aTitle::moveConnectLoginServer() {
    s32 ans = 0;
    if (mRno1 != CONNECT_LOGIN_R1_EXIT_FAILED) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
            mRno1 = CONNECT_LOGIN_R1_EXIT_FAILED;
        }
    }
    switch (mRno1) {
        case CONNECT_LOGIN_R1_INIT:
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->isConnectServer()) {
                mRno1 = CONNECT_LOGIN_R1_EXIT_SUCCESS;
            } else {
                mDialogHandle = 0xFFFFFFFF;
                mRno1 = CONNECT_LOGIN_R1_CONNECT_REQ;
            }
            break;
        case CONNECT_LOGIN_R1_CONNECT_REQ:
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->reqConnectServer();
            mRno1 = CONNECT_LOGIN_R1_CONNECT_WAIT;
            break;
        case CONNECT_LOGIN_R1_CONNECT_WAIT:
            switch (static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->connectServerFlow()) {
                case 2:
                    mRno1 = CONNECT_LOGIN_R1_EXIT_SUCCESS;
                    break;
                case 4:
                    mRno1 = CONNECT_LOGIN_R1_EXIT_FAILED;
                    break;
            }
            break;
        case CONNECT_LOGIN_R1_EXIT_SUCCESS:
            ans = 2;
            break;
        default:
            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
                ans = 4;
            }
            break;
    }
    return ans;
}

s32 aTitle::moveGetGameSetting() {
    s32 ans = 0;
    switch (mRno1) {
    case GET_GAME_SETTING_R1_INIT:
        mDialogHandle = 0xFFFFFFFF;
        mRno1 = GET_GAME_SETTING_R1_REQ;
        break;
    case GET_GAME_SETTING_R1_REQ:
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->getGameSetting();
        mRno1 = GET_GAME_SETTING_R1_WAIT;
        break;
    case GET_GAME_SETTING_R1_WAIT:
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->getStatus(cNetLoginServer::COM_GET_GAME_SETTING) != sNetworkExt::NET_STAT_REQ) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->getStatus(cNetLoginServer::COM_GET_GAME_SETTING) == sNetworkExt::NET_STAT_ERROR) {
                mRno1 = GET_GAME_SETTING_R1_EXIT_FAILED;
                static_cast<sGUIExt*>(sGUI::getInstance())->deleteSystemMsg();
            } else {
                mRno1 = GET_GAME_SETTING_R1_EXIT_SUCCESS;
                const CLoginSetting& setting = static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->getGetGameSettingPacket()->m_LoginSetting;
                static_cast<sNetworkExt*>(sNetwork::getInstance())->getSessionManager()->setLobbyMemberMaxNum(100);
                static_cast<sNetworkExt*>(sNetwork::getInstance())->setCharacterMaxNum(setting.m_ucCharacterNumMax);
                static_cast<sNetworkExt*>(sNetwork::getInstance())->setClanMemberMax(setting.m_unClanMemberMax);
                static_cast<sNetworkExt*>(sNetwork::getInstance())->setFriendListMax(setting.m_unFriendListMax);
                static_cast<sNetworkExt*>(sNetwork::getInstance())->setAFKLogoutTime(setting.m_unNoOperationTimeOutTime);
            }
        }
        break;
    case GET_GAME_SETTING_R1_EXIT_SUCCESS:
        ans = 2;
        break;
    default:
        if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
            ans = 4;
        }
        break;
    }
    return ans;
}

void aTitle::final() {
    static_cast<sSoundExt*>(sSound::getInstance())->stopAllStreamEx();
    static_cast<sSoundExt*>(sSound::getInstance())->stopAllSe();
    if (mpBackScheduler != nullptr) {
        mpBackScheduler->kill();
        mpBackScheduler = nullptr;
    }
    mBackSchedulerRes[0].releasePtr();
    mBackSchedulerRes[1].releasePtr();
    mBackSchedulerRes[2].releasePtr();
    mBackSchedulerRes[3].releasePtr();
    mBackSchedulerRes[4].releasePtr();
    mBackSchedulerRes[5].releasePtr();
    mBackSchedulerRes[6].releasePtr();
    mBackSchedulerRes[7].releasePtr();
    mBackSchedulerRes[8].releasePtr();
    mBackSchedulerRes[9].releasePtr();
    mStageEpvCtrl.releaseEpvCtrl();
    releaseTitleWeather();
    if (mprTitleBGM != nullptr) {
        mprTitleBGM->release();
        mprTitleBGM = nullptr;
    }
    sBrowser::getInstance()->close();
    this->cAreaExt::final();
    if (mpGUITitle != nullptr) {
        mpGUITitle->kill();
        mpGUITitle = nullptr;
    }
    if (mpGUIServerSelect != nullptr) {
        mpGUIServerSelect->kill();
        mpGUIServerSelect = nullptr;
    }
    if (mpSysGMDRes != nullptr) {
        mpSysGMDRes->release();
        mpSysGMDRes = nullptr;
        cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
        if (mArcTicket != t0) {
            sArchiveManager::getInstance()->returnTicket(mArcTicket);
            mArcTicket = t0;
        }
        static_cast<sUnitExt*>(sUnit::getInstance())->mIsUseCommandCache = true;
        sUnit::getInstance()->mbDrawCommandCacheEnableUpdate = true;
    } else {
        cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
        if (mArcTicket != t0) {
            sArchiveManager::getInstance()->returnTicket(mArcTicket);
            mArcTicket = t0;
        }
        static_cast<sUnitExt*>(sUnit::getInstance())->mIsUseCommandCache = true;
        sUnit::getInstance()->mbDrawCommandCacheEnableUpdate = true;
    }
}

void aTitle::releaseTitleWeather() {
    if (sWeatherManager::getInstance() == nullptr) {
        return;
    }
    sWeatherManager::getInstance()->endEventWeather();
    sWeatherManager::getInstance()->clearWeatherStageUnit();
    sWeatherManager::getInstance()->releaseWeatherEffectParam();
    sWeatherManager::getInstance()->releaseWeatherParamEfcInfo();
    sWeatherManager::getInstance()->releaseWeatherStageInfo();
    sWeatherManager::getInstance()->releaseWeatherParamInfoTbl();
    sWeatherManager::getInstance()->clearEventParams();
    sWeatherManager::getInstance()->clearQuestWeatherParams();
}

const MtDTI& aTitle::getDTI() const {
    return aTitle::DTI;
}


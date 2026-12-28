// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "aMenu.h"
#include "Protocol/PacketData/Common.h"
#include "Protocol/PacketData/Item.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCharSet.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/PacketData/ServerSetting.h"
#include "aBase.h"
#include "aTitle.h"
#include "../../XFramework/cArea.h"
#include "cAreaExt.h"
#include "cCharacterData.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cMenuBase.h"
#include "cNetGameServer.h"
#include "cNetLoginServer.h"
#include "cNetSessionManager.h"
#include "cOpeningMovie.h"
#include "cPlayPointInfo.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nCharacterData.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/rSoundStreamRequest.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sBazaarManager.h"
#include "../../XFramework/sCamera.h"
#include "sChat.h"
#include "sContextManager.h"
#include "sCraftManager.h"
#include "sDialogBase.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/sMain.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uCharacterEdit.h"
#include "uCharacterSelect.h"
#include "uGUIBase.h"
#include "uGUICharacterSelect.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline aMenu::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

aMenu::MyDTI aMenu::DTI("aMenu", &::cAreaExt::DTI, 224ul, 0u, 0u);

MtObject* aMenu::MyDTI::newInstance() const {
    return new (16u) aMenu;
}

aMenu::aMenu() : mprTitleBGM(nullptr), mCharCursor(0), mCharNum(0), mElementNum(0), mIsNewCreate(false), mIsClanNotice(false), mpOpening(nullptr) {
    mpCharacterSelect = nullptr;
    mpGUISystemMsgCancelWait = nullptr;
    mpGUISystemMsgLoginWait = nullptr;
    mDialogHandle = 0xffffffffu;
    mpCharData = nullptr;
    memset(mCharLastNameSjis, 0, sizeof(mCharLastNameSjis));
    memset(mCharFirstNameSjis, 0, sizeof(mCharFirstNameSjis));
    snprintf(mCharFirstNameSjis, sizeof(mCharFirstNameSjis), "%s", "HogeHage");
    snprintf(mCharLastNameSjis, sizeof(mCharLastNameSjis), "%s", "Hoge");
    MT_CHAR tmpFirstName[13];
    MT_CHAR tmpLastName[9];
    MtCharset::convertSJIStoUTF8(mCharFirstNameSjis, sizeof(mCharFirstNameSjis), tmpFirstName, sizeof(tmpFirstName));
    MtCharset::convertSJIStoUTF8(mCharLastNameSjis, sizeof(mCharLastNameSjis), tmpLastName, sizeof(tmpLastName));
    mCharacterName.setFirstName(tmpFirstName);
    mCharacterName.setLastName(tmpLastName);
    mArcTicket = sArchiveManager::INVALID_TICKET;
    mpCharacterEdit = nullptr;
    mIsBgmCall = false;
    mLoadNgFlag = false;
    mpSE = nullptr;
    mOldLoginWaitNum = 0u;
    mLoginWaitTimer = 0.0f;
}

aMenu::~aMenu() {
}

const MtDTI& aMenu::getParentType() {
    return aBase::DTI;
}

bool aMenu::load() {
    bool t0 = this->cArea::load();
    if (this->cArea::mRno0 == 1) {
        if (t0) {
            if (sArchiveManager::getInstance()->isTicketLoadFinish(mArcTicket)) {
                if (mpSE != nullptr) {
                    mpSE->release();
                    mpSE = nullptr;
                    sArchiveManager* t1 = sArchiveManager::getInstance();
                    ARC_TAGID t2 = rArchiveListArray::convTagId("uGUIServerSelect");
                    mpSE = static_cast<rSoundRequest*>(t1->createRes(t2, rArchiveListArray::convSearchId("RES_ID_ID_TITLE_SRQR"), 129u, false));
                } else {
                    sArchiveManager* t1 = sArchiveManager::getInstance();
                    ARC_TAGID t2 = rArchiveListArray::convTagId("uGUIServerSelect");
                    mpSE = static_cast<rSoundRequest*>(t1->createRes(t2, rArchiveListArray::convSearchId("RES_ID_ID_TITLE_SRQR"), 129u, false));
                }
                this->cArea::mRno0 = 0;
                return true;
            }
        }
    } else {
        if (this->cArea::mRno0 == 0) {
            TICKET t3 = sArchiveManager::getInstance()->IssueTicket();
            mArcTicket = t3;
            sArchiveManager* t4 = sArchiveManager::getInstance();
            t4->addTagEx(t3, rArchiveListArray::convTagId("menu"));
            sArchiveManager* t5 = sArchiveManager::getInstance();
            TICKET t6 = mArcTicket;
            t5->addTagEx(t6, rArchiveListArray::convTagId("bgm_system"));
            sArchiveManager* t7 = sArchiveManager::getInstance();
            TICKET t8 = mArcTicket;
            t7->addTagEx(t8, rArchiveListArray::convTagId("Human"));
            sArchiveManager* t9 = sArchiveManager::getInstance();
            TICKET t10 = mArcTicket;
            t9->addTagEx(t10, rArchiveListArray::convTagId("character_edit_common"));
            sArchiveManager* t11 = sArchiveManager::getInstance();
            TICKET t12 = mArcTicket;
            t11->addTagEx(t12, rArchiveListArray::convTagId("uGUIServerSelect"));
            sArchiveManager* t13 = sArchiveManager::getInstance();
            TICKET t14 = mArcTicket;
            t13->addTagEx(t14, rArchiveListArray::convTagId("uGUICharacterSelect"));
            sArchiveManager::getInstance()->attestationTicket(mArcTicket);
            if (mprTitleBGM == nullptr) {
                sArchiveManager* t15 = sArchiveManager::getInstance();
                ARC_TAGID t16 = rArchiveListArray::convTagId("bgm_system");
                cResource* t17 = t15->createRes(t16, rArchiveListArray::convSearchId("RES_ID_BGM_SYSTEM_STQR"), 1u, false);
                mprTitleBGM = static_cast<rSoundStreamRequest*>(t17);
                if (static_cast<sSoundExt*>(sSound::getInstance())->checkNoStopStream(static_cast<rSoundStreamRequest*>(t17)) == nullptr) {
                    mIsBgmCall = true;
                }
            } else {
                if (static_cast<sSoundExt*>(sSound::getInstance())->checkNoStopStream(mprTitleBGM) == nullptr) {
                    mIsBgmCall = true;
                }
            }
            this->cArea::mRno0 = 1;
            return false;
        }
    }
    return false;
}

void aMenu::init() {
    cAreaExt::init();
    if (mIsBgmCall) {
        static_cast<sSoundExt*>(sSound::getInstance())->setNoStopStream(mprTitleBGM, &aMenu::DTI);
        static_cast<sSoundExt*>(sSound::getInstance())->requestStream(mprTitleBGM, 0x1e, reinterpret_cast<uintptr>(this), nullptr, nullptr);
    }
    if (mLoadNgFlag) {
        mRno0 = MOVE_R0_TO_TITLE;
    }
    // workaround
    reinterpret_cast<unsigned char*>(sGame::getInstance())[0x34d0] = true;
}

__attribute__((weak)) void aMenu::move() {
    DDON_STUB("aMenu::move")
    /* stub */
}

s32 aMenu::moveMovie() {
    s32 result = MOVIE_RESULT_CONTINUE;
    switch (this->cArea::mRno1) {
    case MOVE_R1_MOVIE_INIT:
        sGame::getInstance()->fadeOut(15.0f, 0);
        this->cArea::mRno1 = MOVE_R1_MOVIE_FADE_WAIT;
        if (mpOpening != nullptr) {
            delete mpOpening;
            mpOpening = nullptr;
        }
        mpOpening = new (16u) cOpeningMovie;
        break;
    case MOVE_R1_MOVIE_FADE_WAIT:
        if (sGame::getInstance()->isFadeOut()) {
            if (mpCharacterSelect != nullptr) {
                mpCharacterSelect->kill();
                mpCharacterSelect = nullptr;
            }
            this->cArea::mRno1 = MOVE_R1_MOVIE_FADE_WAIT_SETUP;
        }
        break;
    case MOVE_R1_MOVIE_FADE_WAIT_SETUP:
        sCamera::getInstance()->setBGColor(MtColor::Black);
        sGame::getInstance()->fadeIn(0.0f, 0);
        if (mpOpening != nullptr) {
            mpOpening->initMovie(mCharNum);
            this->cArea::mRno1 = MOVE_R1_MOVIE_MOVE;
        }
        break;
    case MOVE_R1_MOVIE_MOVE:
        if (mpOpening != nullptr) {
            if (mpOpening->moveMovie()) {
                this->cArea::mRno1 = MOVE_R1_MOVIE_END_INIT;
            }
        }
        break;
    case MOVE_R1_MOVIE_END_INIT:
        if (mpOpening != nullptr) {
            delete mpOpening;
            mpOpening = nullptr;
        }
        this->cArea::mRno1 = MOVE_R1_MOVIE_END_LOOP;
        break;
    case MOVE_R1_MOVIE_END_LOOP:
        if (sGame::getInstance()->isFadeOut()) {
            result = MOVIE_RESULT_NEW_END;
        }
        break;
    case MOVE_R1_MOVIE_CHICE_MODE:
        switch (mGUIDialog.getDialogPos()) {
        case 0:
            result = MOVIE_RESULT_END;
            break;
        case 1:
            result = MOVIE_RESULT_NEW_END;
            break;
        }
        break;
    default:
        result = MOVIE_RESULT_END;
        break;
    }
    return result;
}

__attribute__((weak)) s32 aMenu::moveDecideGameServer() {
    DDON_STUB("aMenu::moveDecideGameServer")
    return {};
}

s32 aMenu::moveConnectGameServer() {
    s32 ans = 0;
    if (mRno1 != 99) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
            mRno1 = 99;
        }
    }
    switch (mRno1) {
    case 0:
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
            mRno1 = 8;
        } else {
            mDialogHandle = -1;
            mRno1 = 1;
        }
        break;
    case 1:
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->connectServer();
        mLoginWaitTimer = sMain::getInstance()->getFps() * 55.0f;
        mRno1 = 2;
        break;
    case 2: {
        static_cast<sGUIExt*>(sGUI::getInstance())->reqDispCommIndicator();
        sNetworkExt::NET_STAT state = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGameSvConnectStatus();
        if (mLoginWaitTimer <= 0.0f) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->disconnect(true);
        } else {
            mLoginWaitTimer -= sMain::getInstance()->getDeltaTime();
            if (state != sNetworkExt::NET_STAT_ERROR) {
                if (state == sNetworkExt::NET_STAT_SUCCESS) {
                    mRno1 = 3;
                    mLoginWaitTimer = sMain::getInstance()->getFps() * 45.0f;
                }
                break;
            }
        }
        mRno1 = 99;
        static_cast<sNetworkExt*>(sNetwork::getInstance())->requestNetworkErrorDialog(0x40000001);
        break;
    }
    case 3:
        static_cast<sGUIExt*>(sGUI::getInstance())->reqDispCommIndicator();
        if (mLoginWaitTimer <= 0.0f) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->disconnect(true);
            mRno1 = 99;
            static_cast<sNetworkExt*>(sNetwork::getInstance())->requestNetworkErrorDialog(0x40000001);
        } else {
            mLoginWaitTimer -= sMain::getInstance()->getDeltaTime();
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isReceivedOpenKey()) {
                mRno1 = 4;
            }
        }
        break;
    case 4:
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->clientChallenge();
        mRno1 = 5;
        break;
    case 5: {
        sNetworkExt::NET_STAT state = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_CLIENT_CHALLENGE);
        if (state == sNetworkExt::NET_STAT_REQ) {
            break;
        }
        if (state == sNetworkExt::NET_STAT_SUCCESS) {
            mRno1 = 6;
        } else {
            mRno1 = 99;
        }
        break;
    }
    case 6: {
        if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
            mRno1 = 99;
            break;
        }
        MT_CHAR SessionKey[64];
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getSessionKey(SessionKey);
        static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->login(SessionKey);
        mRno1 = 7;
        break;
    }
    case 7: {
        sNetworkExt::NET_STAT state = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getLoginStatus();
        if (state == sNetworkExt::NET_STAT_REQ) {
            break;
        }
        if (state == sNetworkExt::NET_STAT_SUCCESS) {
            mRno1 = 8;
        } else {
            mRno1 = 99;
        }
        break;
    }
    case 8:
        return 2;
    default:
        return static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog() ? 0 : 4;
    }
    return ans;
}

s32 aMenu::moveDisconnectLoginServer() {
    s32 ans = 0;
    if (mRno1 != 99) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
            mRno1 = 99;
        }
    }
    switch (mRno1) {
        case 0:
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->isConnectServer()) {
                mDialogHandle = 0xffffffff;
                mRno1 = 1;
            } else {
                ans = 2;
            }
            break;
        case 1:
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->logout();
            mRno1 = 2;
            break;
        case 2:
            switch (static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->getStatus(cNetLoginServer::COM_LOGOUT)) {
                case sNetworkExt::NET_STAT_SUCCESS:
                    mRno1 = 3;
                    break;
                case sNetworkExt::NET_STAT_ERROR:
                    mRno1 = 99;
                    break;
                default:
                    break;
            }
            break;
        case 3:
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->disconnect(false);
            mRno1 = 4;
            break;
        case 4:
            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getLoginServer()->isConnectServer()) {
                mRno1 = 5;
            }
            break;
        case 5:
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

s32 aMenu::moveDisconnectGameServer() {
    s32 ans = 0;
    if (mRno1 != 99) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
            mRno1 = 99;
        }
    }
    switch (mRno1) {
        case 0:
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
                mDialogHandle = 0xffffffff;
                mRno1 = 1;
            } else {
                ans = 2;
            }
            break;
        case 1:
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->logout();
            mRno1 = 2;
            break;
        case 2:
            if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isConnectServer()) {
                mRno1 = 3;
            }
            break;
        case 3:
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

s32 aMenu::moveConnectLoginServer() {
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
        case sNetworkExt::NET_STAT_SUCCESS:
            mRno1 = CONNECT_LOGIN_R1_EXIT_SUCCESS;
            break;
        case sNetworkExt::NET_STAT_ERROR:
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

void aMenu::final() {
    static_cast<sSoundExt*>(sSound::getInstance())->releaseNoStopStream(mprTitleBGM);
    static_cast<sSoundExt*>(sSound::getInstance())->stopAllStream();
    static_cast<sSoundExt*>(sSound::getInstance())->stopAllSe();
    if (mpOpening != nullptr) {
        delete mpOpening;
        mpOpening = nullptr;
    }
    if (mpSE != nullptr) {
        mpSE->release();
        mpSE = nullptr;
    }
    releaseSoundResource();
    if (mpGUISystemMsgLoginWait != nullptr) {
        mpGUISystemMsgLoginWait->kill();
        mpGUISystemMsgLoginWait = nullptr;
    }
    if (mpGUISystemMsgCancelWait != nullptr) {
        mpGUISystemMsgCancelWait->kill();
        mpGUISystemMsgCancelWait = nullptr;
    }
    if (mpCharacterSelect != nullptr) {
        mpCharacterSelect->kill();
        mpCharacterSelect = nullptr;
    }
    if (mpCharacterEdit != nullptr) {
        mpCharacterEdit->kill();
        mpCharacterEdit = nullptr;
    }
    cAreaExt::final();
    sDialogBase::getInstance()->closeDialog(mDialogHandle);
    if (mpCharData != nullptr) {
        delete[] mpCharData;
        mpCharData = nullptr;
    }
    if (mArcTicket != sArchiveManager::INVALID_TICKET) {
        sArchiveManager::getInstance()->returnTicket(mArcTicket);
        mArcTicket = sArchiveManager::INVALID_TICKET;
    }
    static_cast<sSoundExt*>(sSound::getInstance())->returnTicketNoStopAtream();
}

MT_CTSTR aMenu::getShaderSegment() {
    return "root";
}

const MtDTI& aMenu::getDTI() const {
    return aMenu::DTI;
}

template MtTypedArray<CDataCommonU32>::~MtTypedArray();


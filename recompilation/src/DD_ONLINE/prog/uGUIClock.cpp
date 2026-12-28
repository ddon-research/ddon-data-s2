// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIClock.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../MT/MtTime.h"
#include "cCharacterData.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "cNetSessionManager.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIInfo.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIClock::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIClock::MyDTI uGUIClock::DTI("uGUIClock", &::uGUIBase::DTI, 2528ul, 0u, 0u);

MtObject* uGUIClock::MyDTI::newInstance() const {
    return new (16u) uGUIClock;
}

void* uGUIClock::operator new(size_t sz, u32 align) {
    return uGUIClock::getAllocator()->memAlloc(sz, align, uGUIClock::DTI.getID());
}

uGUIClock::uGUIClock() : uGUIBase(0u, false) {
    memset(static_cast<void*>(&mpGUIRes), 0, 188ul);
    mBaseF = mBaseF | 32u;
    mEndType = 1;
    setArcTag(rArchiveListArray::convTagId("uGUIClock"), 0u, false);
}

uGUIClock::~uGUIClock() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes == nullptr) {
        return;
    }
    mpGMDRes->release();
    mpGMDRes = nullptr;
}

void uGUIClock::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIClock::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_TIME_GUI"), 129u, 1438687034l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIClock::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(11u), true);
    setPlay(true);
    setInstNull(static_cast<cGUIInstNull*>(getInstance(4u, false)), true);
    mGUIClockInst.Null = static_cast<cGUIInstNull*>(getInstance(4u, false));
    mGUIClockInst.Null_all = static_cast<cGUIInstNull*>(getInstance(5u, false));
    mGUIClockInst.msg_mail = static_cast<cGUIInstAnimation*>(getInstance(8u, false));
    mGUIClockInst.msg_info = static_cast<cGUIInstAnimation*>(getInstance(19u, false));
    mGUIClockInst.msg_time = static_cast<cGUIInstAnimation*>(getInstance(20u, false));
    mGUIClockInst.msg_type = static_cast<cGUIInstAnimation*>(getInstance(23u, false));
    mGUIClockInst.msg_server = static_cast<cGUIInstAnimation*>(getInstance(24u, false));
    mGUIClockInst.indicator = static_cast<cGUIInstAnimation*>(getInstance(27u, false));
    mGUIClockInst.fix_online = static_cast<cGUIInstAnimation*>(getInstance(29u, false));
    cGUIInstance* pParent = getInstance(30u, false);
    s32 SizeX = getVariableParamS32FromId(1u);
    if (pParent != nullptr) {
        cGUIInstance* t0 = ManageDuplicate(pParent, pParent->getParent());
        if ((mGUIClockInst.msg_count[0] = static_cast<cGUIInstAnimation*>(t0)) != nullptr) {
            static_cast<cGUIInstNull*>(t0)->setPositionX(static_cast<cGUIInstNull*>(t0)->mPosition.x);
            setInstanceExecuteTree(static_cast<cGUIInstance*>(mGUIClockInst.msg_count[0]), true);
            if (mGUIClockInst.msg_count[0] != nullptr) {
                mGUIClockInst.msg_count[0]->cGUIInstance::setVisible(false);
                cGUIObject* t1 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_count[0]), 4u);
                mGUIClockObj.msg_count_m_time[0] = static_cast<cGUIObjMessage*>(t1);
                setObjectMessage(t1, "00:00", 0u, false);
                cGUIInstance* t2 = ManageDuplicate(pParent, pParent->getParent());
                if ((mGUIClockInst.msg_count[1] = static_cast<cGUIInstAnimation*>(t2)) != nullptr) {
                    static_cast<cGUIInstNull*>(t2)->setPositionX(static_cast<cGUIInstNull*>(t2)->mPosition.x - static_cast<float>(static_cast<unsigned int>(SizeX)));
                    setInstanceExecuteTree(static_cast<cGUIInstance*>(mGUIClockInst.msg_count[1]), true);
                    if (mGUIClockInst.msg_count[1] != nullptr) {
                        mGUIClockInst.msg_count[1]->cGUIInstance::setVisible(false);
                        cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_count[1]), 4u);
                        mGUIClockObj.msg_count_m_time[1] = static_cast<cGUIObjMessage*>(t3);
                        setObjectMessage(t3, "00:00", 0u, false);
                        pParent->setVisible(false);
                        mIconOnlineStatus.setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(mGUIClockInst.fix_online));
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_type), 2u);
                        mGUIClockObj.msg_type = static_cast<cGUIObjMessage*>(t4);
                        setObjectMessage(t4, "", 0u, false);
                        cGUIObject* t5 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_time), 2u);
                        mGUIClockObj.msg_time = static_cast<cGUIObjMessage*>(t5);
                        setObjectMessage(t5, "00:00", 0u, false);
                        cGUIObject* t6 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_server), 2u);
                        mGUIClockObj.msg_server = static_cast<cGUIObjMessage*>(t6);
                        setObjectMessage(t6, "0", 0u, false);
                        cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_info), 9u);
                        mGUIClockObj.msg_info = static_cast<cGUIObjMessage*>(t7);
                        setObjectMessage(t7, "000", 0u, false);
                    } else {
                        cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(nullptr), 4u);
                        mGUIClockObj.msg_count_m_time[1] = static_cast<cGUIObjMessage*>(t3);
                        setObjectMessage(t3, "00:00", 0u, false);
                        pParent->setVisible(false);
                        mIconOnlineStatus.setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(mGUIClockInst.fix_online));
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_type), 2u);
                        mGUIClockObj.msg_type = static_cast<cGUIObjMessage*>(t4);
                        setObjectMessage(t4, "", 0u, false);
                        cGUIObject* t5 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_time), 2u);
                        mGUIClockObj.msg_time = static_cast<cGUIObjMessage*>(t5);
                        setObjectMessage(t5, "00:00", 0u, false);
                        cGUIObject* t6 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_server), 2u);
                        mGUIClockObj.msg_server = static_cast<cGUIObjMessage*>(t6);
                        setObjectMessage(t6, "0", 0u, false);
                        cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_info), 9u);
                        mGUIClockObj.msg_info = static_cast<cGUIObjMessage*>(t7);
                        setObjectMessage(t7, "000", 0u, false);
                    }
                } else {
                    pParent->setVisible(false);
                    mIconOnlineStatus.setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(mGUIClockInst.fix_online));
                    cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_type), 2u);
                    mGUIClockObj.msg_type = static_cast<cGUIObjMessage*>(t4);
                    setObjectMessage(t4, "", 0u, false);
                    cGUIObject* t5 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_time), 2u);
                    mGUIClockObj.msg_time = static_cast<cGUIObjMessage*>(t5);
                    setObjectMessage(t5, "00:00", 0u, false);
                    cGUIObject* t6 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_server), 2u);
                    mGUIClockObj.msg_server = static_cast<cGUIObjMessage*>(t6);
                    setObjectMessage(t6, "0", 0u, false);
                    cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_info), 9u);
                    mGUIClockObj.msg_info = static_cast<cGUIObjMessage*>(t7);
                    setObjectMessage(t7, "000", 0u, false);
                }
            } else {
                cGUIObject* t1 = getObjectFromId(static_cast<cGUIInstance*>(nullptr), 4u);
                mGUIClockObj.msg_count_m_time[0] = static_cast<cGUIObjMessage*>(t1);
                setObjectMessage(t1, "00:00", 0u, false);
                cGUIInstance* t2 = ManageDuplicate(pParent, pParent->getParent());
                if ((mGUIClockInst.msg_count[1] = static_cast<cGUIInstAnimation*>(t2)) != nullptr) {
                    static_cast<cGUIInstNull*>(t2)->setPositionX(static_cast<cGUIInstNull*>(t2)->mPosition.x - static_cast<float>(static_cast<unsigned int>(SizeX)));
                    setInstanceExecuteTree(static_cast<cGUIInstance*>(mGUIClockInst.msg_count[1]), true);
                    if (mGUIClockInst.msg_count[1] != nullptr) {
                        mGUIClockInst.msg_count[1]->cGUIInstance::setVisible(false);
                        cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_count[1]), 4u);
                        mGUIClockObj.msg_count_m_time[1] = static_cast<cGUIObjMessage*>(t3);
                        setObjectMessage(t3, "00:00", 0u, false);
                        pParent->setVisible(false);
                        mIconOnlineStatus.setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(mGUIClockInst.fix_online));
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_type), 2u);
                        mGUIClockObj.msg_type = static_cast<cGUIObjMessage*>(t4);
                        setObjectMessage(t4, "", 0u, false);
                        cGUIObject* t5 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_time), 2u);
                        mGUIClockObj.msg_time = static_cast<cGUIObjMessage*>(t5);
                        setObjectMessage(t5, "00:00", 0u, false);
                        cGUIObject* t6 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_server), 2u);
                        mGUIClockObj.msg_server = static_cast<cGUIObjMessage*>(t6);
                        setObjectMessage(t6, "0", 0u, false);
                        cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_info), 9u);
                        mGUIClockObj.msg_info = static_cast<cGUIObjMessage*>(t7);
                        setObjectMessage(t7, "000", 0u, false);
                    } else {
                        cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(nullptr), 4u);
                        mGUIClockObj.msg_count_m_time[1] = static_cast<cGUIObjMessage*>(t3);
                        setObjectMessage(t3, "00:00", 0u, false);
                        pParent->setVisible(false);
                        mIconOnlineStatus.setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(mGUIClockInst.fix_online));
                        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_type), 2u);
                        mGUIClockObj.msg_type = static_cast<cGUIObjMessage*>(t4);
                        setObjectMessage(t4, "", 0u, false);
                        cGUIObject* t5 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_time), 2u);
                        mGUIClockObj.msg_time = static_cast<cGUIObjMessage*>(t5);
                        setObjectMessage(t5, "00:00", 0u, false);
                        cGUIObject* t6 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_server), 2u);
                        mGUIClockObj.msg_server = static_cast<cGUIObjMessage*>(t6);
                        setObjectMessage(t6, "0", 0u, false);
                        cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_info), 9u);
                        mGUIClockObj.msg_info = static_cast<cGUIObjMessage*>(t7);
                        setObjectMessage(t7, "000", 0u, false);
                    }
                } else {
                    pParent->setVisible(false);
                    mIconOnlineStatus.setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(mGUIClockInst.fix_online));
                    cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_type), 2u);
                    mGUIClockObj.msg_type = static_cast<cGUIObjMessage*>(t4);
                    setObjectMessage(t4, "", 0u, false);
                    cGUIObject* t5 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_time), 2u);
                    mGUIClockObj.msg_time = static_cast<cGUIObjMessage*>(t5);
                    setObjectMessage(t5, "00:00", 0u, false);
                    cGUIObject* t6 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_server), 2u);
                    mGUIClockObj.msg_server = static_cast<cGUIObjMessage*>(t6);
                    setObjectMessage(t6, "0", 0u, false);
                    cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_info), 9u);
                    mGUIClockObj.msg_info = static_cast<cGUIObjMessage*>(t7);
                    setObjectMessage(t7, "000", 0u, false);
                }
            }
        } else {
            cGUIInstance* t2 = ManageDuplicate(pParent, pParent->getParent());
            if ((mGUIClockInst.msg_count[1] = static_cast<cGUIInstAnimation*>(t2)) != nullptr) {
                static_cast<cGUIInstNull*>(t2)->setPositionX(static_cast<cGUIInstNull*>(t2)->mPosition.x - static_cast<float>(static_cast<unsigned int>(SizeX)));
                setInstanceExecuteTree(static_cast<cGUIInstance*>(mGUIClockInst.msg_count[1]), true);
                if (mGUIClockInst.msg_count[1] != nullptr) {
                    mGUIClockInst.msg_count[1]->cGUIInstance::setVisible(false);
                    cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_count[1]), 4u);
                    mGUIClockObj.msg_count_m_time[1] = static_cast<cGUIObjMessage*>(t3);
                    setObjectMessage(t3, "00:00", 0u, false);
                    pParent->setVisible(false);
                    mIconOnlineStatus.setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(mGUIClockInst.fix_online));
                    cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_type), 2u);
                    mGUIClockObj.msg_type = static_cast<cGUIObjMessage*>(t4);
                    setObjectMessage(t4, "", 0u, false);
                    cGUIObject* t5 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_time), 2u);
                    mGUIClockObj.msg_time = static_cast<cGUIObjMessage*>(t5);
                    setObjectMessage(t5, "00:00", 0u, false);
                    cGUIObject* t6 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_server), 2u);
                    mGUIClockObj.msg_server = static_cast<cGUIObjMessage*>(t6);
                    setObjectMessage(t6, "0", 0u, false);
                    cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_info), 9u);
                    mGUIClockObj.msg_info = static_cast<cGUIObjMessage*>(t7);
                    setObjectMessage(t7, "000", 0u, false);
                } else {
                    cGUIObject* t3 = getObjectFromId(static_cast<cGUIInstance*>(nullptr), 4u);
                    mGUIClockObj.msg_count_m_time[1] = static_cast<cGUIObjMessage*>(t3);
                    setObjectMessage(t3, "00:00", 0u, false);
                    pParent->setVisible(false);
                    mIconOnlineStatus.setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(mGUIClockInst.fix_online));
                    cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_type), 2u);
                    mGUIClockObj.msg_type = static_cast<cGUIObjMessage*>(t4);
                    setObjectMessage(t4, "", 0u, false);
                    cGUIObject* t5 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_time), 2u);
                    mGUIClockObj.msg_time = static_cast<cGUIObjMessage*>(t5);
                    setObjectMessage(t5, "00:00", 0u, false);
                    cGUIObject* t6 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_server), 2u);
                    mGUIClockObj.msg_server = static_cast<cGUIObjMessage*>(t6);
                    setObjectMessage(t6, "0", 0u, false);
                    cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_info), 9u);
                    mGUIClockObj.msg_info = static_cast<cGUIObjMessage*>(t7);
                    setObjectMessage(t7, "000", 0u, false);
                }
            } else {
                pParent->setVisible(false);
                mIconOnlineStatus.setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(mGUIClockInst.fix_online));
                cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_type), 2u);
                mGUIClockObj.msg_type = static_cast<cGUIObjMessage*>(t4);
                setObjectMessage(t4, "", 0u, false);
                cGUIObject* t5 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_time), 2u);
                mGUIClockObj.msg_time = static_cast<cGUIObjMessage*>(t5);
                setObjectMessage(t5, "00:00", 0u, false);
                cGUIObject* t6 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_server), 2u);
                mGUIClockObj.msg_server = static_cast<cGUIObjMessage*>(t6);
                setObjectMessage(t6, "0", 0u, false);
                cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_info), 9u);
                mGUIClockObj.msg_info = static_cast<cGUIObjMessage*>(t7);
                setObjectMessage(t7, "000", 0u, false);
            }
        }
    } else {
        mIconOnlineStatus.setup(static_cast<uGUIBase*>(this), static_cast<cGUIInstance*>(mGUIClockInst.fix_online));
        cGUIObject* t4 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_type), 2u);
        mGUIClockObj.msg_type = static_cast<cGUIObjMessage*>(t4);
        setObjectMessage(t4, "", 0u, false);
        cGUIObject* t5 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_time), 2u);
        mGUIClockObj.msg_time = static_cast<cGUIObjMessage*>(t5);
        setObjectMessage(t5, "00:00", 0u, false);
        cGUIObject* t6 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_server), 2u);
        mGUIClockObj.msg_server = static_cast<cGUIObjMessage*>(t6);
        setObjectMessage(t6, "0", 0u, false);
        cGUIObject* t7 = getObjectFromId(static_cast<cGUIInstance*>(mGUIClockInst.msg_info), 9u);
        mGUIClockObj.msg_info = static_cast<cGUIObjMessage*>(t7);
        setObjectMessage(t7, "000", 0u, false);
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIClock::updateInit);
}

void uGUIClock::updateInit() {
    if (mGUIClockObj.msg_server != nullptr) {
        if (!sGame::getInstance()->isPlayPrologue()) {
            MtStringEx<32> str;
            u32 server = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getCurrentServerNo();
            if (server != 0) {
                cGUIUtility::getServerLobbyStr(str, server, 0, 1);
            } else {
                str = "";
            }
            MtString dispStr;
            dispStr.format("%s:%s", static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 0x42), str.ptr());
            mGUIClockObj.msg_server->setMessage(dispStr.ptr());
        } else {
            mGUIClockObj.msg_server->setMessage("");
        }
    }
    setNextFunc(&uGUIClock::updateWait);
}

void uGUIClock::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDRes == nullptr) {
        return;
    }
    mpGMDRes->release();
    mpGMDRes = nullptr;
}

void uGUIClock::updateWait() {
    updateDisp();
}

void uGUIClock::updateDisp() {
    if (mGUIClockInst.Null == nullptr || mGUIClockInst.Null->getDTI() != cGUIInstNull::DTI) {
        return;
    }
    mGUIClockInst.Null->setVisible(true);
    bool is_visible = true;
    cCharacterData* const char_data = sGame::getInstance()->getCharData();
    const cCharacterData::stOptionData& option_data = char_data->mCharData.mOption;
    MtVector4 color_scale(1.0f, 1.0f, 1.0f, option_data.mAlphaHUDCmn / 100.0f);
    cGUIUtility::setColorScale(getInstNull(), color_scale);
    dispTime();
    dispInfo();
    dispMail();
    dispServer();
    dispPop();
    dispCount();
    if (mGUIClockInst.fix_online != nullptr) {
        bool is_online_status = true;
        u8 online_status = 0;
        const cContextInstHm* pPlInfo = sContextManager::getInstance()->getContextMyPlayer();
        if (pPlInfo != nullptr) {
            online_status = cContextInterface::getOnlineStatus(pPlInfo);
        }
        mIconOnlineStatus.setOnlineStatus(online_status);
        const bool is_visible_online_status = is_visible && is_online_status;
        mIconOnlineStatus.setVisible(is_visible_online_status);
        mIconOnlineStatus.setExecute(is_visible_online_status);
    }
}

void uGUIClock::dispTime() {
    if (mGUIClockObj.msg_time == nullptr || mGUIClockObj.msg_time->getDTI() != cGUIObjMessage::DTI) {
        return;
    }
    if (mGUIClockObj.msg_type == nullptr || mGUIClockObj.msg_type->getDTI() != cGUIObjMessage::DTI) {
        return;
    }
    MtTime time;
    u32 min;
    u32 hour;
    MtString strTime;
    cCharacterData* pCharData = sGame::getInstance()->getCharData();
    bool dispclock = pCharData->getOptionData().mIsClockDispTime;
    mGUIClockInst.msg_time->setVisible(dispclock);
    mGUIClockInst.msg_type->setVisible(dispclock);
    if (dispclock) {
        MtString strType;
        u8 typevalue = pCharData->getOptionData().mClockDispType;
        switch (typevalue) {
        default:
            hour = sGame::getInstance()->getGameHour();
            min = sGame::getInstance()->getGameMinute();
            strType = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 63);
            break;
        case 2:
            time = MtTime::getCurrent();
            hour = time.getHour();
            min = time.getMinute();
            strType = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 64);
            break;
        case 1:
            time = static_cast<sNetworkExt*>(sNetwork::getInstance())->getWorldServerTime();
            hour = time.getHour();
            min = time.getMinute();
            strType = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 65);
            break;
        case 3:
            mGUIClockInst.Null->setVisible(false);
            hour = 0;
            min = 0;
            break;
        }
        setObjectMessage(mGUIClockObj.msg_type, strType, 0, false);
        if (mOldHour != hour || mOldMin != min) {
            strTime.format("%02d:%02d", hour, min);
            setObjectMessage(mGUIClockObj.msg_time, strTime, 0, false);
            mOldHour = hour;
            mOldMin = min;
        }
    }
}

void uGUIClock::dispInfo() {
    if (mGUIClockObj.msg_info == nullptr || mGUIClockObj.msg_info->getDTI() != cGUIObjMessage::DTI) {
        return;
    }
    u32 infoNum = uGUIInfo::setFlagList(nullptr);
    if (infoNum == 0) {
        mOldInfoNum = 0;
        mGUIClockInst.msg_info->setVisible(false);
        return;
    }
    if (infoNum != mOldInfoNum) {
        mGUIClockInst.msg_info->setVisible(true);
        MtString strInfo;
        strInfo.format("%d", infoNum);
        setObjectMessage(mGUIClockObj.msg_info, strInfo.ptr(), 0, false);
        mOldInfoNum = infoNum;
    }
}

__attribute__((weak)) void uGUIClock::dispCount() {
    DDON_STUB("uGUIClock::dispCount")
    /* stub */
}

const MtDTI& uGUIClock::getDTI() const {
    return uGUIClock::DTI;
}


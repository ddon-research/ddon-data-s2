// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uGUIGachaAnnounce.h"
#include "Protocol/PacketData/BoxGacha.h"
#include "Protocol/PacketData/Gacha.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/UserSession/S2C.h"
#include "cControl.h"
#include "cEfcHandle.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/nGUI.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "rEffectProvider.h"
#include "../../XFramework/rGUI.h"
#include "rItemList.h"
#include "../../XFramework/rSoundRequest.h"
#include "../../XFramework/sEffect.h"
#include "sEffectExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "uEffect2DExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIEventSkip.h"
#include "../../XFramework/uScreenSpace.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace {
static const u32 rank_seq_tbl[5] = {
    1000000,
    1000001,
    1000002,
    1000003,
    1000004,
};
}

namespace {
static const s32 req_se_id[5] = {
    1,
    11,
    21,
    31,
    31,
};
}

namespace {
static const u32 rank_effect[5] = {
    3,
    2,
    1,
    0,
    0,
};
}

namespace {
static const f32 rank_frame_tbl[5] = {
    0x0p+0f,
    0x1p+0f,
    0x1p+1f,
    0x1.8p+1f,
    0x1p+2f,
};
}

inline uGUIGachaAnnounce::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIGachaAnnounce::MyDTI uGUIGachaAnnounce::DTI("uGUIGachaAnnounce", &::uGUIBase::DTI, 3040ul, 0u, 0u);

MtObject* uGUIGachaAnnounce::MyDTI::newInstance() const {
    return new (16u) uGUIGachaAnnounce;
}

void* uGUIGachaAnnounce::operator new(size_t sz, u32 align) {
    return uGUIGachaAnnounce::getAllocator()->memAlloc(sz, align, uGUIGachaAnnounce::DTI.getID());
}

uGUIGachaAnnounce::uGUIGachaAnnounce() : uGUIBase(0u, false) {
    mpButtonCtrl = nullptr;
    mpEffectRes = nullptr;
    mpSeRes = nullptr;
    mpInstNull = nullptr;
    mpGUIRes = nullptr;
    mpScreenSpace = nullptr;
    mpGUISkip = nullptr;
    mIsCallingEffect = false;
    mBox = false;
    mGetItemNum = 0;
    mAnnounceItemNum = 0;
    mSelectResult = 0;
    mOldFlowId = 0;
    mBaseF |= 80u;
    mEndType = 1u;
    uGUIBase::setArcTag(rArchiveListArray::convTagId("uGUIGachaAnnounce"), 0u, false);
}

uGUIGachaAnnounce::~uGUIGachaAnnounce() {
    if (mpGUISkip != nullptr) {
        mpGUISkip->kill();
        mpGUISkip = nullptr;
    }
    if (mpSeRes != nullptr) {
        mpSeRes->release();
        mpSeRes = nullptr;
    }
    if (mpEffectRes != nullptr) {
        mpEffectRes->release();
        mpEffectRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIGachaAnnounce::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GACHA_ANNOUNCE_GUI"), 129u, 1433988814l))) == nullptr)) {
        return false;
    }
    if ((mpEffectRes == nullptr) && ((mpEffectRes = static_cast<rEffectProvider*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_P_UI005_EPV"), 129u, 0l))) == nullptr)) {
        return false;
    }
    if ((mpSeRes == nullptr) && ((mpSeRes = static_cast<rSoundRequest*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_ID_GACHA_SRQR"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUIGachaAnnounce::setup() {
    DDON_STUB("uGUIGachaAnnounce::setup")
    /* stub */
}

u32 uGUIGachaAnnounce::evCtrlDecide(cControl::Message* msg) {
    nGUI::FLOW* pFlow = getPlayingFlow();
    if (pFlow != nullptr) {
        if (pFlow->id == 11) {
            setInputEvent(66u);
        } else {
            if (msg != nullptr) {
                msg->changeSE = 0;
            }
        }
    }
    return 0;
}

u32 uGUIGachaAnnounce::evCtrlStart(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

void uGUIGachaAnnounce::updateInit() {
    MtStringEx<128> tmp;
    tmp.format("");
    setObjectMessage(static_cast<cGUIObject*>(mMain.mpObjMsgItem), &tmp.mStr[0], 0u, false);
    nUserSession::CPacket_S2C_BOX_GACHA_BUY_RES* v0_0;
    if (mBox) {
        v0_0 = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getBoxGachaBuyPacket();
    } else {
        v0_0 = reinterpret_cast<nUserSession::CPacket_S2C_BOX_GACHA_BUY_RES*>(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGachaBuyPacket());
    }
    mGetItemNum = v0_0->m_BoxGachaItemList.mLength;
    if (mpGUISkip != nullptr) {
        setupItem();
        setPlay(true);
        setPlayingFlow(getFlow(8u), true);
        setSequenceId(mMain.mpInstAnmAnnounce, rank_seq_tbl[mMain.mRank], false);
        mIsCallingEffect = false;
        mMain.mpObjTexCntrl->setVisible(false);
        mMain.mpObjMouseover->setVisible(false);
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(2u, static_cast<u32>(req_se_id[mMain.mRank]));
        mpGUISkip->mIsDisp = true;
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGachaAnnounce::updateWait);
    }
}

void uGUIGachaAnnounce::updatePtr() {
    if (mpGUISkip != nullptr) {
        if (!mpGUISkip->isEnable()) {
            mpGUISkip = nullptr;
        }
    }
    if (mpScreenSpace == nullptr) {
        return;
    }
    if (mpScreenSpace->isEnable()) {
        return;
    }
    mpScreenSpace = nullptr;
}

void uGUIGachaAnnounce::kill() {
    this->uGUIBase::kill();
    if (mpGUISkip != nullptr) {
        mpGUISkip->kill();
        mpGUISkip = nullptr;
    }
    if (mpScreenSpace != nullptr) {
        mpScreenSpace->kill();
        mpScreenSpace = nullptr;
    }
    if (mpSeRes != nullptr) {
        mpSeRes->release();
        mpSeRes = nullptr;
    }
    if (mpEffectRes != nullptr) {
        mpEffectRes->release();
        mpEffectRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIGachaAnnounce::setupItem() {
    MtStringEx<256> tmp;
    u32 itemListLength = 0;
    u32 itemId = 0;
    u32 itemNum = 0;
    
    if (mBox) {
        itemListLength = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getBoxGachaBuyPacket()->m_BoxGachaItemList.length();
    } else {
        itemListLength = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGachaBuyPacket()->m_GachaItemList.length();
    }
    
    if (mAnnounceItemNum < itemListLength) {
        if (mBox) {
            const CDataBoxGachaItemInfo* pGachaItemInfo = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getBoxGachaBuyPacket()->m_BoxGachaItemList[mAnnounceItemNum];
            mMain.mRank = pGachaItemInfo->m_unRank - 1;
            itemId = pGachaItemInfo->m_unItemId;
            itemNum = pGachaItemInfo->m_unItemNum;
        } else {
            const CDataGachaItemInfo* pGachaItemInfo = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGachaBuyPacket()->m_GachaItemList[mAnnounceItemNum];
            mMain.mRank = pGachaItemInfo->m_unRank - 1;
            itemId = pGachaItemInfo->m_unItemId;
            itemNum = pGachaItemInfo->m_unItemNum;
        }
    
        if (itemId != 0) {
            rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(itemId);
            if (pParam != nullptr) {
                nCharacter::E_WALLET_POINT_TYPE walletType = sItemManager::getInstance()->isCurrency(itemId);
                if (walletType != nCharacter::WALLET_POINT_TYPE_INVALID) {
                    s32 point = sItemManager::getInstance()->getWalletItemToPoint(itemId, itemNum, walletType);
                    MtString name;
                    cGUIUtility::makePointString(point, walletType, name, false);
                    setObjectMessage(mMain.mpObjMsgItem, name, 0, false);
                } else {
                    tmp.format("%s x%d", pParam->getItemName(), itemNum);
                    setObjectMessage(mMain.mpObjMsgItem, tmp, 0, false);
                }
                mMain.mIcon.setIconFromParam(pParam);
                mMain.mIcon.setNum(itemNum);
            } else {
                setObjectMessage(mMain.mpObjMsgItem, "", 0, false);
                mMain.mIcon.setEmpty();
                mMain.mIcon.setNum(0);
            }
        }
    }
    
    ++mAnnounceItemNum;
}

void uGUIGachaAnnounce::moveAfter() {
    uGUIBase::moveAfter();
    nGUI::FLOW* pFlow = getPlayingFlow();
    if (pFlow == nullptr) {
        return;
    }
    switch (pFlow->id) {
    case 8: {
        f32 end_frame = mMain.mpInstAnmAnnounce->getFrameCount();
        f32 now_frame = mMain.mpInstAnmAnnounce->getCurrentFrame();
        if (end_frame - now_frame <= -mMain.mEffectCallFrameOffset[mMain.mRank] && !mIsCallingEffect) {
            mIsCallingEffect = true;
            callEffect(rank_effect[mMain.mRank]);
        } else if (mMain.mpInstAnmAnnounce->isAnimationEnd() && !mIsCallingEffect) {
            mIsCallingEffect = true;
            callEffect(rank_effect[mMain.mRank]);
        }
        mMain.mpInstNullIcon->setColorScale(mMain.mpObjColorAdjust->getColorScale());
        mOldFlowId = pFlow->id;
        break;
    }
    case 11:
        mIsCallingEffect = false;
        if (mOldFlowId != 11 && mMain.mpInstAnmAnnounce->getSequenceId() == 1) {
            mMain.mpObjTexRank->setCurrentFrame(rank_frame_tbl[mMain.mRank], true);
            mMain.mpObjTexSetItem[0]->setVisible(false);
            mMain.mpObjTexSetRank[0]->setVisible(false);
            mMain.mpObjTexSetItem[mMain.mRank]->setVisible(true);
            mMain.mpObjTexSetRank[mMain.mRank]->setVisible(true);
            mMain.mpObjTexCntrl->setVisible(true);
            mMain.mpObjMouseover->setVisible(true);
            mOldFlowId = pFlow->id;
        }
        break;
    default:
        mOldFlowId = pFlow->id;
        break;
    }
}

void uGUIGachaAnnounce::callEffect(u32 element_no) {
    if (mpEffectRes != nullptr) {
        sEffectExt::EfcParam dummy_param;
        cEfcHandle* pEffectHandle = static_cast<sEffectExt*>(sEffect::getInstance())->setEffect(mpEffectRes, 0, element_no, dummy_param, nullptr);
        if (pEffectHandle != nullptr) {
            for (u32 i = 0u; i < 8u; ++i) {
                uEffect2DExt* pEffect = static_cast<sEffectExt*>(sEffect::getInstance())->getEffect2DUnit(pEffectHandle, i);
                if (pEffect != nullptr) {
                    pEffect->setDrawView(64u);
                }
            }
        }
    }
    if (mpScreenSpace != nullptr) {
        uScreenSpace* pUnit = mpScreenSpace;
        typedef u32 t0 __attribute__((may_alias));
        t0& flags = *reinterpret_cast<t0*>(reinterpret_cast<u8*>(static_cast<cUnit*>(pUnit)) + 0x10);
        const u32 mask = ((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10) | 7u;
        const u32 drawn = ((cUnit::UATTR_DRAW | cUnit::UATTR_VISIBLE) << 10) | cUnit::BEFLAG_MOVE;
        const u32 old = flags & mask;
        flags |= cUnit::UATTR_DRAW << 10;
        if (old == drawn && (flags & mask) != drawn) {
            pUnit->callbackChangeVisibleTrueToFalse();
        }
        mpScreenSpace->setMove(true);
    }
}

void uGUIGachaAnnounce::updateWait() {
}

void uGUIGachaAnnounce::updateExit() {
    end();
}

void uGUIGachaAnnounce::moveInput() {
    if (mGetItemNum == 0) {
        return;
    }
    if (mpButtonCtrl != nullptr) {
        mpButtonCtrl->execute();
    }
    mMain.mIcon.uGUIBase::cReferenceUIIconItem::update();
}

void uGUIGachaAnnounce::moveEvent() {
    if (getInputEvent() == 67) {
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGachaAnnounce::updateExit);
    } else {
        if (getInputEvent() == 66) {
            evDecide();
        }
    }
}

void uGUIGachaAnnounce::evDecide() {
    nGUI::FLOW* pFlow = getPlayingFlow();
    if (pFlow == nullptr) {
        return;
    }
    if (pFlow->id != 11) {
        return;
    }
    if (mAnnounceItemNum < mGetItemNum) {
        setupItem();
        setPlay(true);
        setPlayingFlow(getFlow(8u), true);
        setSequenceId(mMain.mpInstAnmAnnounce, rank_seq_tbl[mMain.mRank], false);
        mIsCallingEffect = false;
        mMain.mpObjTexCntrl->setVisible(false);
        mMain.mpObjMouseover->setVisible(false);
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(2u, static_cast<u32>(req_se_id[mMain.mRank]));
    } else {
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIGachaAnnounce::updateExit);
    }
}

const MtDTI& uGUIGachaAnnounce::getDTI() const {
    return uGUIGachaAnnounce::DTI;
}


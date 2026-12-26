// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpOmGather.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/UserSession/S2C.h"
#include "Protocol/PacketData/Stage.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cComponentManager.h"
#include "cNetGameServer.h"
#include "cOmComponent.h"
#include "cOmControl.h"
#include "../../XFramework/cUnit.h"
#include "cpActionRequest.h"
#include "cpComponent.h"
#include "cpOmBlink.h"
#include "cpOmComponent.h"
#include "cpRootComponent.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nDDOModel.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "rLayoutGroupParam.h"
#include "../../XFramework/sArea.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sOmManager.h"
#include "sQuestManagerExt.h"
#include "sSetManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uGUIPick01.h"
#include "uHuman.h"
#include "uOmModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& ItemGetInfo::getDTI() const {
    return ItemGetInfo::DTI;
}

MtObject* ItemGetInfo::MyDTI::newInstance() const {
    return new (16u) ItemGetInfo;
}

const MtDTI& cGatherItemList::getDTI() const {
    return cGatherItemList::DTI;
}

void cGatherItemList::operator delete(void* p_addr) {
    cGatherItemList::getAllocator()->memFree(p_addr);
}

cGatherItemList::cGatherItemList() : mRno(0), mError(false), mAppearEnemy(false), mGatherType(0), mGroupId(0), mLayerNo(0), mPosId(0) {
    clearItemGetInfo();
    mItemUID = "";
}

bool cGatherItemList::move() {
    switch (mRno) {
    case GATHER_REQ:
        if (getItemList(mGroupId, mLayerNo, mPosId, mItemUID)) {
            mRno = GATHER_WAIT;
        }
        break;
    case GATHER_WAIT:
        if (getStatus() == sNetworkExt::NET_STAT_ERROR) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog();
            mRno = GATHER_END;
            mError = true;
            return false;
        }
        break;
    default:
        break;
    }
    return true;
}

void cGatherItemList::reqGather(u32 groupId, u32 layerNo, u32 posId, u32 type) {
    mGroupId = groupId;
    mLayerNo = layerNo;
    mPosId = posId;
    mGatherType = type;
    if (mRno != 0) {
        if (mRno == 3) {
            mRno = 1;
        }
    } else {
        mRno = 1;
    }
    mItemGetInfo[0].mID = 0;
    mItemGetInfo[0].mItemID = 0;
    mItemGetInfo[0].mNum = 0;
    mItemGetInfo[1].mID = 0;
    mItemGetInfo[1].mItemID = 0;
    mItemGetInfo[1].mNum = 0;
    mItemGetInfo[2].mID = 0;
    mItemGetInfo[2].mItemID = 0;
    mItemGetInfo[2].mNum = 0;
    mItemGetInfo[3].mID = 0;
    mItemGetInfo[3].mItemID = 0;
    mItemGetInfo[3].mNum = 0;
    mItemGetInfo[4].mID = 0;
    mItemGetInfo[4].mItemID = 0;
    mItemGetInfo[4].mNum = 0;
    mItemGetInfo[5].mID = 0;
    mItemGetInfo[5].mItemID = 0;
    mItemGetInfo[5].mNum = 0;
    mItemGetInfo[6].mID = 0;
    mItemGetInfo[6].mItemID = 0;
    mItemGetInfo[6].mNum = 0;
    mItemGetInfo[7].mID = 0;
    mItemGetInfo[7].mItemID = 0;
    mItemGetInfo[7].mNum = 0;
    mItemGetInfo[8].mID = 0;
    mItemGetInfo[8].mItemID = 0;
    mItemGetInfo[8].mNum = 0;
    mItemGetInfo[9].mID = 0;
    mItemGetInfo[9].mItemID = 0;
    mItemGetInfo[9].mNum = 0;
    mError = false;
}

void cGatherItemList::reqGatherAgain() {
    if (mRno == 3) {
        mRno = 1;
    }
    mItemGetInfo[0].mID = 0;
    mItemGetInfo[0].mItemID = 0;
    mItemGetInfo[0].mNum = 0;
    mItemGetInfo[1].mID = 0;
    mItemGetInfo[1].mItemID = 0;
    mItemGetInfo[1].mNum = 0;
    mItemGetInfo[2].mID = 0;
    mItemGetInfo[2].mItemID = 0;
    mItemGetInfo[2].mNum = 0;
    mItemGetInfo[3].mID = 0;
    mItemGetInfo[3].mItemID = 0;
    mItemGetInfo[3].mNum = 0;
    mItemGetInfo[4].mID = 0;
    mItemGetInfo[4].mItemID = 0;
    mItemGetInfo[4].mNum = 0;
    mItemGetInfo[5].mID = 0;
    mItemGetInfo[5].mItemID = 0;
    mItemGetInfo[5].mNum = 0;
    mItemGetInfo[6].mID = 0;
    mItemGetInfo[6].mItemID = 0;
    mItemGetInfo[6].mNum = 0;
    mItemGetInfo[7].mID = 0;
    mItemGetInfo[7].mItemID = 0;
    mItemGetInfo[7].mNum = 0;
    mItemGetInfo[8].mID = 0;
    mItemGetInfo[8].mItemID = 0;
    mItemGetInfo[8].mNum = 0;
    mItemGetInfo[9].mID = 0;
    mItemGetInfo[9].mItemID = 0;
    mItemGetInfo[9].mNum = 0;
}

bool cGatherItemList::isItemGetListComplete() {
    if (mRno == 3) {
        return !mAppearEnemy;
    } else {
        return false;
    }
}

bool cGatherItemList::isError() const {
    return mError;
}

bool cGatherItemList::isAppearEnemy() const {
    if (mGatherType != 0) {
        return false;
    } else {
        return mAppearEnemy;
    }
}

u32 cGatherItemList::getItemGetInfoNum() const {
    u32 num = 0;
    for (u32 i = 0; i < 10; i++) {
        if (mItemGetInfo[i].mItemID != 0) {
            num++;
        }
    }
    return num;
}

ItemGetInfo* cGatherItemList::getItemGetInfo(u32 idx) {
    if (idx <= 9u) {
        return &mItemGetInfo[idx];
    } else {
        return nullptr;
    }
}

__attribute__((weak)) void cGatherItemList::setItemGetList(const GatheringItemElementVec& list) {
    DDON_STUB("cGatherItemList::setItemGetList")
    /* stub */
}

u32 cGatherItemList::getItemListGroupId() {
    if (mGatherType != 2) {
        if (mGatherType == 1) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getDropItemListPacket() != nullptr) {
                return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getDropItemListPacket()->m_LayoutId.m_unGroupID;
            }
        } else {
            if (mGatherType == 0) {
                return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGatheringItemListGroupId();
            }
        }
        return 0;
    } else {
        return 77;
    }
}

u32 cGatherItemList::getItemListLayerNo() {
    if (mGatherType == 1) {
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getDropItemListPacket() != nullptr) {
            return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getDropItemListPacket()->m_LayoutId.m_ucLayerNo;
        }
    } else {
        if (mGatherType == 0) {
            return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGatheringItemListLayerNo();
        }
    }
    return 0;
}

u32 cGatherItemList::getItemListPosId() {
    if (mGatherType != 2) {
        if (mGatherType == 1) {
            if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getDropItemListPacket() != nullptr) {
                return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getDropItemListPacket()->Id();
            }
        } else {
            if (mGatherType == 0) {
                return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGatheringItemListPosId();
            }
        }
        return 0;
    } else {
        return mPosId;
    }
}

bool cGatherItemList::getItemList(u32 groupId, u32 layerNo, u32 posId, MT_CTSTR UID) {
    // Approximate from the ELF
    mItemGetInfo[0].mID = 0;
    mItemGetInfo[0].mItemID = 0;
    mItemGetInfo[0].mNum = 0;
    mItemGetInfo[1].mID = 0;
    mItemGetInfo[1].mItemID = 0;
    mItemGetInfo[1].mNum = 0;
    mItemGetInfo[2].mID = 0;
    mItemGetInfo[2].mItemID = 0;
    mItemGetInfo[2].mNum = 0;
    mItemGetInfo[3].mID = 0;
    mItemGetInfo[3].mItemID = 0;
    mItemGetInfo[3].mNum = 0;
    mItemGetInfo[4].mID = 0;
    mItemGetInfo[4].mItemID = 0;
    mItemGetInfo[4].mNum = 0;
    mItemGetInfo[5].mID = 0;
    mItemGetInfo[5].mItemID = 0;
    mItemGetInfo[5].mNum = 0;
    mItemGetInfo[6].mID = 0;
    mItemGetInfo[6].mItemID = 0;
    mItemGetInfo[6].mNum = 0;
    mItemGetInfo[7].mID = 0;
    mItemGetInfo[7].mItemID = 0;
    mItemGetInfo[7].mNum = 0;
    mItemGetInfo[8].mID = 0;
    mItemGetInfo[8].mItemID = 0;
    mItemGetInfo[8].mNum = 0;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 264) = 0;
    mItemGetInfo[9].mNum = 0;
    CDataStageLayoutID frame80(nLayout::createStageLayoutId(static_cast<u32>(sGame::getInstance()->getStageNo()), layerNo, groupId));
    sGame* t0 = sGame::getInstance();
    if ((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(reinterpret_cast<char*>(t0) + t0->getSelfMemberIndex()) + 216)) != 0) {
        if (mGatherType != 2) {
            if (mGatherType == 1) {
                return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getDropItemList(frame80, posId);
            } else {
                if (mGatherType == 0) {
                    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getGatheringItemList(frame80, posId, UID);
                } else {
                    return false;
                }
            }
        } else {
            return static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPawnExpeditionRewardDropItemList(sGame::getInstance()->getStageNo(), static_cast<s32>(groupId), static_cast<s32>(posId));
        }
    } else {
        return false;
    }
}

MtObject* cGatherItemList::MyDTI::newInstance() const {
    return new (16u) cGatherItemList;
}

const MtDTI& cpOmGather::getDTI() const {
    return cpOmGather::DTI;
}

void* cpOmGather::operator new(size_t sz, u32 align) {
    return cpOmGather::getAllocator()->memAlloc(sz, align, cpOmGather::DTI.getID());
}

cpOmGather::cpOmGather() : mRno(0u) {
    mDetailBehavior = 0;
    mpGUIPick = nullptr;
    mIsRquestItemList = false;
}

cpOmGather::~cpOmGather() {
}

void cpOmGather::kill() {
    if (mbLoopAct) {
        if (mpTouchUnit != nullptr) {
            if (mDetailBehavior == 0) {
                setPLAct(198u, false);
            } else {
                setPLAct(201u, false);
            }
        }
    }
    this->cpOmBase::kill();
}

void cpOmGather::setOwner(MtObject* pOwner) {
    this->cpOmBase::setOwner(pOwner);
    mpModel = static_cast<uOmModel*>(pOwner);
}

void cpOmGather::setup() {
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mOmComp.mpOmControl == nullptr) {
        return;
    }
    if (mpModel->mOmComp.mpOmControl->mLot.mListStat != 255) {
        return;
    }
    setGatherEmpty();
}

__attribute__((weak)) void cpOmGather::move() {
    DDON_STUB("cpOmGather::move")
    /* stub */
}

void cpOmGather::updatePtr() {
    this->cpOmBase::updatePtr();
    if (mpModel != nullptr) {
        if (!mpModel->isEnable()) {
            mpModel = nullptr;
        }
    }
    if (mpTouchUnit != nullptr) {
        if (!mpTouchUnit->isEnable()) {
            mpTouchUnit = nullptr;
        }
    }
    if (mpGUIPick == nullptr) {
        return;
    }
    if (mpGUIPick->isEnable()) {
        return;
    }
    mpGUIPick = nullptr;
}

void cpOmGather::setTouch(uDDOModel* pUnit) {
    if (!isCanTouch(pUnit)) {
        return;
    }
    if (mpTouchUnit != nullptr || mpTouchUnit == pUnit) {
        return;
    }
    mpTouchUnit = pUnit;
    if (mpModel != nullptr && mpModel->mOmComp.mpOmControl != nullptr && mpModel->mOmComp.mpOmControl->mLot.mListStat == 255) {
        mRno = 4;
        return;
    }
    u32 layerNo = 0;
    if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->isRandStage() && mpModel->getGroupParam() != nullptr) {
        layerNo = mpModel->getGroupParam()->getLayer();
    }
    u32 t0 = mpModel->getLayoutId().mGroup;
    u32 t1 = mpModel->getSetNo();
    mGatherItem.mGroupId = t0;
    mGatherItem.mLayerNo = layerNo;
    mGatherItem.mPosId = t1;
    mGatherItem.mGatherType = 0;
    if (mGatherItem.mRno == 0 || mGatherItem.mRno == 3) {
        mGatherItem.mRno = 1;
    }
    mGatherItem.clearItemGetInfo();
    mGatherItem.mError = false;
    mRno = 1;
    u32 actNo = 199;
    if (mDetailBehavior == 0) {
        actNo = 196;
    }
    setPLAct(actNo, true);
}

void cpOmGather::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    if (mpTouchUnit != nullptr) {
        if (mpModel != nullptr) {
            if (mpModel->mOmComp.mpOmControl != nullptr) {
                if (mpModel->mOmComp.mpOmControl->mLot.mListStat == 255) {
                    static_cast<uHuman*>(mpTouchUnit)->callbackGatherEnd();
                }
            }
        }
    }
    if (mpModel != nullptr) {
        if (mpModel->mOmComp.mpOmControl != nullptr) {
            if (mpModel->mOmComp.mpOmControl->mLot.mListStat == 255) {
                setGatherEmpty();
            }
        }
    }
    if (mpTouchUnit != nullptr) {
        if ((mRno - 1u) <= 2u) {
            if (type == nDDOModel::TOUCH_RELEASE_NOT_FOUND) {
                if (mDetailBehavior != 0) {
                    setPLAct(201u, false);
                } else {
                    setPLAct(198u, false);
                }
            }
            mRno = 0;
        }
    }
    if (type == nDDOModel::TOUCH_RELEASE_DAMAGE) {
        mRno = 7;
        setPLAct(0u, false);
    }
    deleteGUISingleton();
    mpTouchUnit = nullptr;
}

void cpOmGather::cancelTouch() {
    deleteGUISingleton();
    mpTouchUnit = nullptr;
}

u32 cpOmGather::getGatherStatus() {
    if (mpModel != nullptr) {
        if (mpModel->mOmComp.mpOmControl != nullptr) {
            return mpModel->mOmComp.mpOmControl->mLot.mListStat;
        }
    }
    return 0;
}

void cpOmGather::setGatherStatus(u32 status) {
    uOmModel* t0 = mpModel;
    if (t0 == nullptr) {
        return;
    }
    cOmControl* t1 = t0->mOmComp.mpOmControl;
    if (t1 == nullptr) {
        return;
    }
    t1->mLot.mListStat = status;
    sSetManager* t2 = sSetManager::getInstance();
    nLayout::stLayoutID frame64(t0->getLayoutId());
    u32 t4 = frame64.mLayoutID;
    uOmModel* t5 = mpModel;
    s32 t6 = t5->getSetNo();
    t2->setGatherItemStatus(t4 >> 10, static_cast<const u32>(t6), status);
}

void cpOmGather::setGatherEmpty() {
    uOmModel* puom = mpModel;
    if (puom == nullptr) {
        return;
    }
    cOmControl* pctrl = puom->mOmComp.mpOmControl;
    if (pctrl == nullptr) {
        return;
    }
    puom->mPartsDisp[0] = puom->mPartsDisp[0] & 0xFFFFF7FFu;
    puom->setObjCollisionLayerOn(0u, false);
    if (puom->mComponentMgr.getRootComponent() != nullptr) {
        cpOmBlink* p_blink = static_cast<cpOmBlink*>(puom->mComponentMgr.getRootComponent()->find(cpOmBlink::DTI, true, true));
        if (p_blink != nullptr) {
            p_blink->setBlinkOff();
        }
        puom->mOmComp.finishFx(0, puom);
        puom->mOmComp.finishFx(1, puom);
        puom->mOmComp.keyOffSe();
        puom->mOmComp.mpOmControl->mbMapNone = true;
        if (pctrl->mOmID == 520171) {
            puom->mOmComp.setEffect(6, puom);
        }
    } else {
        puom->mOmComp.finishFx(0, puom);
        puom->mOmComp.finishFx(1, puom);
        puom->mOmComp.keyOffSe();
        puom->mOmComp.mpOmControl->mbMapNone = true;
        if (pctrl->mOmID == 520171) {
            puom->mOmComp.setEffect(6, puom);
        }
    }
}

void cpOmGather::requestGatherAgain() {
    mIsRquestItemList = true;
}

void cpOmGather::reqGatherEnd() {
    if (mpTouchUnit == nullptr) {
        return;
    }
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->mOmComp.mpOmControl == nullptr) {
        return;
    }
    if (mpModel->mOmComp.mpOmControl->mLot.mListStat != 255) {
        return;
    }
    static_cast<uHuman*>(mpTouchUnit)->callbackGatherEnd();
}

MtObject* cpOmGather::MyDTI::newInstance() const {
    return new (16u) cpOmGather;
}

const MtDTI& cpOmPawnDrop::getDTI() const {
    return cpOmPawnDrop::DTI;
}

void* cpOmPawnDrop::operator new(size_t sz, u32 align) {
    return cpOmPawnDrop::getAllocator()->memAlloc(sz, align, cpOmPawnDrop::DTI.getID());
}

cpOmPawnDrop::cpOmPawnDrop() {
    mRno = 0;
    mDropGroupId = -1;
    mDropLayerNo = -1;
    mDropPosId = -1;
    mDropBoxId = 0x1869F;
    mAllItemsTaken = false;
    mpGUIPick = nullptr;
}

cpOmPawnDrop::~cpOmPawnDrop() {
}

void cpOmPawnDrop::setup() {
    cpComponent::setup();
    
    uOmModel* puom = mpModel;
    if (puom == nullptr) {
        return;
    }
    cOmControl* pctrl = puom->getOmCtrl();
    if (pctrl == nullptr) {
        return;
    }
    
    if (getDropStatus() == 0xff) { mpModel->mOmComp.eraseObjCollision(mpModel); } mDropGroupId = nLayout::getUniqueIDLayoutGroup((*static_cast<cOmControl* const volatile*>(&mpModel->mOmComp.mpOmControl))->mLot.mUniqueId);
    mDropPosId = mpModel->mOmComp.mpOmControl->mLot.mSetNo;
    if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->isRandStage()) {
        mDropLayerNo = static_cast<u32>(mDropGroupId) / 10;
    } else {
        mDropLayerNo = 0;
    }
    mDropBoxId = sSetManager::getInstance()->getPawnExpeditionBoxId(mDropGroupId, mDropPosId);
}

__attribute__((weak)) void cpOmPawnDrop::move() {
    DDON_STUB("cpOmPawnDrop::move")
    /* stub */
}

void cpOmPawnDrop::updatePtr() {
    this->cpOmBase::updatePtr();
    if (mpTouchUnit != nullptr) {
        if (!mpTouchUnit->isEnable()) {
            mpTouchUnit = nullptr;
        }
    }
    if (mpGUIPick == nullptr) {
        return;
    }
    if (mpGUIPick->isEnable()) {
        return;
    }
    mpGUIPick = nullptr;
}

void cpOmPawnDrop::createProperty(MtPropertyList& s) {
    this->cpOmBase::createProperty(s);
}

void cpOmPawnDrop::setTouch(uDDOModel* pUnit) {
    if (mpTouchUnit != nullptr) {
        return;
    }
    if (pUnit == mpTouchUnit) {
        return;
    }
    if (mDropGroupId > -1) {
        if (mDropPosId > -1) {
            if (mpModel != nullptr) {
                if (mpModel->mOmComp.mpOmControl->mLot.mListStat != 255) {
                    mpTouchUnit = pUnit;
                    mGatherItem.mGroupId = static_cast<u32>(mDropGroupId);
                    mGatherItem.mLayerNo = static_cast<u32>(mDropLayerNo);
                    mGatherItem.mPosId = static_cast<u32>(mDropPosId);
                    mGatherItem.mGatherType = 2;
                    if (mGatherItem.mRno != 0) {
                        if (mGatherItem.mRno == 3) {
                            mGatherItem.mRno = 1;
                        }
                    } else {
                        mGatherItem.mRno = 1;
                    }
                    mGatherItem.mItemGetInfo[0].mID = 0;
                    mGatherItem.mItemGetInfo[0].mItemID = 0;
                    mGatherItem.mItemGetInfo[0].mNum = 0;
                    mGatherItem.mItemGetInfo[1].mID = 0;
                    mGatherItem.mItemGetInfo[1].mItemID = 0;
                    mGatherItem.mItemGetInfo[1].mNum = 0;
                    mGatherItem.mItemGetInfo[2].mID = 0;
                    mGatherItem.mItemGetInfo[2].mItemID = 0;
                    mGatherItem.mItemGetInfo[2].mNum = 0;
                    mGatherItem.mItemGetInfo[3].mID = 0;
                    mGatherItem.mItemGetInfo[3].mItemID = 0;
                    mGatherItem.mItemGetInfo[3].mNum = 0;
                    mGatherItem.mItemGetInfo[4].mID = 0;
                    mGatherItem.mItemGetInfo[4].mItemID = 0;
                    mGatherItem.mItemGetInfo[4].mNum = 0;
                    mGatherItem.mItemGetInfo[5].mID = 0;
                    mGatherItem.mItemGetInfo[5].mItemID = 0;
                    mGatherItem.mItemGetInfo[5].mNum = 0;
                    mGatherItem.mItemGetInfo[6].mID = 0;
                    mGatherItem.mItemGetInfo[6].mItemID = 0;
                    mGatherItem.mItemGetInfo[6].mNum = 0;
                    mGatherItem.mItemGetInfo[7].mID = 0;
                    mGatherItem.mItemGetInfo[7].mItemID = 0;
                    mGatherItem.mItemGetInfo[7].mNum = 0;
                    mGatherItem.mItemGetInfo[8].mID = 0;
                    mGatherItem.mItemGetInfo[8].mItemID = 0;
                    mGatherItem.mItemGetInfo[8].mNum = 0;
                    mGatherItem.mItemGetInfo[9].mID = 0;
                    mGatherItem.mItemGetInfo[9].mItemID = 0;
                    mGatherItem.mItemGetInfo[9].mNum = 0;
                    mGatherItem.mError = false;
                    mRno = 1;
                }
            } else {
                mpTouchUnit = pUnit;
                mGatherItem.mGroupId = static_cast<u32>(mDropGroupId);
                mGatherItem.mLayerNo = static_cast<u32>(mDropLayerNo);
                mGatherItem.mPosId = static_cast<u32>(mDropPosId);
                mGatherItem.mGatherType = 2;
                if (mGatherItem.mRno != 0) {
                    if (mGatherItem.mRno == 3) {
                        mGatherItem.mRno = 1;
                    }
                } else {
                    mGatherItem.mRno = 1;
                }
                mGatherItem.mItemGetInfo[0].mID = 0;
                mGatherItem.mItemGetInfo[0].mItemID = 0;
                mGatherItem.mItemGetInfo[0].mNum = 0;
                mGatherItem.mItemGetInfo[1].mID = 0;
                mGatherItem.mItemGetInfo[1].mItemID = 0;
                mGatherItem.mItemGetInfo[1].mNum = 0;
                mGatherItem.mItemGetInfo[2].mID = 0;
                mGatherItem.mItemGetInfo[2].mItemID = 0;
                mGatherItem.mItemGetInfo[2].mNum = 0;
                mGatherItem.mItemGetInfo[3].mID = 0;
                mGatherItem.mItemGetInfo[3].mItemID = 0;
                mGatherItem.mItemGetInfo[3].mNum = 0;
                mGatherItem.mItemGetInfo[4].mID = 0;
                mGatherItem.mItemGetInfo[4].mItemID = 0;
                mGatherItem.mItemGetInfo[4].mNum = 0;
                mGatherItem.mItemGetInfo[5].mID = 0;
                mGatherItem.mItemGetInfo[5].mItemID = 0;
                mGatherItem.mItemGetInfo[5].mNum = 0;
                mGatherItem.mItemGetInfo[6].mID = 0;
                mGatherItem.mItemGetInfo[6].mItemID = 0;
                mGatherItem.mItemGetInfo[6].mNum = 0;
                mGatherItem.mItemGetInfo[7].mID = 0;
                mGatherItem.mItemGetInfo[7].mItemID = 0;
                mGatherItem.mItemGetInfo[7].mNum = 0;
                mGatherItem.mItemGetInfo[8].mID = 0;
                mGatherItem.mItemGetInfo[8].mItemID = 0;
                mGatherItem.mItemGetInfo[8].mNum = 0;
                mGatherItem.mItemGetInfo[9].mID = 0;
                mGatherItem.mItemGetInfo[9].mItemID = 0;
                mGatherItem.mItemGetInfo[9].mNum = 0;
                mGatherItem.mError = false;
                mRno = 1;
            }
        }
    }
}

void cpOmPawnDrop::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    if (mpModel != nullptr) {
        if (mpModel->mOmComp.mpOmControl->mLot.mListStat == 255) {
            mpModel->mOmComp.eraseObjCollision(mpModel);
            sOmManager::getInstance()->releaseOmCtrl(mpModel->mOmComp.mpOmControl);
        }
    }
    if (mRno == 3) {
        if (mpGUIPick != nullptr) {
            mRno = 5;
        }
    }
    deleteGUISingleton();
    mpTouchUnit = nullptr;
}

void cpOmPawnDrop::cancelTouch() {
    deleteGUISingleton();
    mpTouchUnit = nullptr;
}

MtObject* cpOmPawnDrop::MyDTI::newInstance() const {
    return new (16u) cpOmPawnDrop;
}

inline cGatherItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGatherItemList::MyDTI cGatherItemList::DTI("cGatherItemList", &::MtObject::DTI, 280ul, 0u, 0u);

inline ItemGetInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

ItemGetInfo::MyDTI ItemGetInfo::DTI("ItemGetInfo", &::MtObject::DTI, 24ul, 0u, 0u);

inline cpOmGather::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmGather::MyDTI cpOmGather::DTI("cpOmGather", &::cpOmBase::DTI, 560ul, 0u, 0u);

inline cpOmPawnDrop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmPawnDrop::MyDTI cpOmPawnDrop::DTI("cpOmPawnDrop", &::cpOmBase::DTI, 560ul, 0u, 0u);


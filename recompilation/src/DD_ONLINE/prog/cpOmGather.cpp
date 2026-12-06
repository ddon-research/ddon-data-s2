// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include "cpOmGather.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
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
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpComponent.h"
#include "cpOmBlink.h"
#include "cpOmComponent.h"
#include "cpRootComponent.h"
#include "../../generated/shared/nDDOMath.h"
#include "../../generated/shared/nDDOModel.h"
#include "nLayout.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "rLayoutGroupParam.h"
#include "../../XFramework/rModel.h"
#include "../../XFramework/sArea.h"
#include "sEnemyManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "sOmManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sResource.h"
#include "sSetManager.h"
#include "../../XFramework/sSound.h"
#include "sSoundExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "sUnitManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uCharacter.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uGUIPick01.h"
#include "uHuman.h"
#include "../../XFramework/uModel.h"
#include "uOmModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& ItemGetInfo::getDTI() const {
    return ItemGetInfo::DTI;
}

inline ItemGetInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

ItemGetInfo::MyDTI ItemGetInfo::DTI("ItemGetInfo", &::MtObject::DTI, 24ul, 0u, 0u);

MtObject* ItemGetInfo::MyDTI::newInstance() const {
    return new (16u) ItemGetInfo;
}

const MtDTI& cGatherItemList::getDTI() const {
    return cGatherItemList::DTI;
}

__attribute__((weak)) void cGatherItemList::operator delete(void* p_addr) {
    cGatherItemList::getAllocator()->memFree(p_addr);
}

cGatherItemList::cGatherItemList() {
    DDON_STUB("cGatherItemList::cGatherItemList")
    /* stub */
}

cGatherItemList::~cGatherItemList() {
    // Approximate from the ELF
}

__attribute__((weak)) bool cGatherItemList::move() {
    DDON_STUB("cGatherItemList::move")
    return {};
}

__attribute__((weak)) void cGatherItemList::reqGather(u32 groupId, u32 layerNo, u32 posId, u32 type) {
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

__attribute__((weak)) u32 cGatherItemList::getItemGetInfoNum() const {
    DDON_STUB("cGatherItemList::getItemGetInfoNum")
    return {};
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
    mItemGetInfo[9].mID = 0;
    mItemGetInfo[9].mItemID = 0;
    mItemGetInfo[9].mNum = 0;
    CDataStageLayoutID frame80(nLayout::createStageLayoutId(static_cast<u32>(sGame::getInstance()->getStageNo()), layerNo, groupId));
    sGame* t0 = sGame::getInstance();
    if (t0->mIsParty[t0->getSelfMemberIndex()]) {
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

inline cGatherItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cGatherItemList::MyDTI cGatherItemList::DTI("cGatherItemList", &::MtObject::DTI, 280ul, 0u, 0u);

__attribute__((weak)) MtObject* cGatherItemList::MyDTI::newInstance() const {
    DDON_STUB("cGatherItemList::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cpOmFell::getDTI() const {
    return cpOmFell::DTI;
}

void* cpOmFell::operator new(size_t sz, u32 align) {
    return cpOmFell::getAllocator()->memAlloc(sz, align, cpOmFell::DTI.getID());
}

cpOmFell::cpOmFell() {
    DDON_STUB("cpOmFell::cpOmFell")
    /* stub */
}

cpOmFell::~cpOmFell() {
    DDON_STUB("cpOmFell::~cpOmFell")
    /* stub */
}

void cpOmFell::setup() {
    // Approximate from the ELF
    uOmModel* puom = mpModel;
    if (puom == nullptr) {
        return;
    }
    if (puom->mOmComp.mpOmControl == nullptr) {
        return;
    }
    if (getGatherStatus() != 255) {
        return;
    }
    mRno = 10;
    puom->mOmComp.eraseObjCollision(puom);
    mpModel->mPartsDisp[0] = mpModel->mPartsDisp[0] & 0xFFFFF7FFu;
    setGatherEmpty();
}

__attribute__((weak)) void cpOmFell::move() {
    DDON_STUB("cpOmFell::move")
    /* stub */
}

void cpOmFell::setTouch(uDDOModel* pUnit) {
    // Approximate from the ELF
    mDetailBehavior = 3;
    uDDOModel* t0 = mpTouchUnit;
    if (t0 != nullptr) {
        return;
    }
    if (pUnit == t0) {
        return;
    }
    mpTouchUnit = pUnit;
    uOmModel* t1 = mpModel;
    if (t1 != nullptr) {
        if (getGatherStatus() == 255) {
            mRno = 10;
        } else {
            uOmModel* t3 = mpModel;
            if (t3->getGroupParam() != nullptr) {
                uOmModel* t5 = mpModel;
                const cGroupParam* t6 = t5->getGroupParam();
                u32 t8 = t6->getLayer();
                uOmModel* t9 = mpModel;
                nLayout::stLayoutID frame64(t9->getLayoutId());
                u32 t11 = frame64.mLayoutID;
                uOmModel* t12 = mpModel;
                s32 t13 = t12->getSetNo();
                mGatherItem.reqGather(t11 >> 10, t8, static_cast<u32>(t13), 0u);
                if (getGatherStatus() == 2) {
                    mbFellOK = true;
                    mRno = 4;
                } else {
                    mRno = 1;
                }
            } else {
                uOmModel* t9 = mpModel;
                nLayout::stLayoutID frame64(t9->getLayoutId());
                u32 t11 = frame64.mLayoutID;
                uOmModel* t12 = mpModel;
                s32 t13 = t12->getSetNo();
                mGatherItem.reqGather(t11 >> 10, 0u, static_cast<u32>(t13), 0u);
                if (getGatherStatus() == 2) {
                    mbFellOK = true;
                    mRno = 4;
                } else {
                    mRno = 1;
                }
            }
        }
    } else {
        mRno = 10;
    }
}

void cpOmFell::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    // Approximate from the ELF
    reqGatherEnd();
    if (mpModel != nullptr) {
        if (mpModel->mOmComp.mpOmControl != nullptr) {
            if (getGatherStatus() == 255) {
                mpModel->mPartsDisp[0] = mpModel->mPartsDisp[0] & 0xFFFFF7FFu;
                mpModel->mOmComp.eraseObjCollision(mpModel);
                setGatherEmpty();
            }
        }
    }
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
    mpTouchUnit = nullptr;
}

void cpOmFell::cancelTouch() {
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
    mpTouchUnit = nullptr;
}

inline cpOmFell::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmFell::MyDTI cpOmFell::DTI("cpOmFell", &::cpOmGather::DTI, 560ul, 0u, 0u);

__attribute__((weak)) MtObject* cpOmFell::MyDTI::newInstance() const {
    DDON_STUB("cpOmFell::MyDTI::newInstance")
    return nullptr;
}

cpOmMine::~cpOmMine() {
    DDON_STUB("cpOmMine::~cpOmMine")
    /* stub */
}

cpOmOnDesk::~cpOmOnDesk() {
    DDON_STUB("cpOmOnDesk::~cpOmOnDesk")
    /* stub */
}

cpOmTreasureBox::~cpOmTreasureBox() {
    DDON_STUB("cpOmTreasureBox::~cpOmTreasureBox")
    /* stub */
}

const MtDTI& cpOmGather::getDTI() const {
    return cpOmGather::DTI;
}

void* cpOmGather::operator new(size_t sz, u32 align) {
    return cpOmGather::getAllocator()->memAlloc(sz, align, cpOmGather::DTI.getID());
}

cpOmGather::cpOmGather() {
    DDON_STUB("cpOmGather::cpOmGather")
    /* stub */
}

cpOmGather::~cpOmGather() {
    // Approximate from the ELF
}

__attribute__((weak)) void cpOmGather::kill() {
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

__attribute__((weak)) void cpOmGather::setTouch(uDDOModel* pUnit) {
    DDON_STUB("cpOmGather::setTouch")
    /* stub */
}

__attribute__((weak)) void cpOmGather::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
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

__attribute__((weak)) void cpOmGather::cancelTouch() {
    deleteGUISingleton();
    mpTouchUnit = nullptr;
}

__attribute__((weak)) u32 cpOmGather::getGatherStatus() {
    if (mpModel != nullptr) {
        if (mpModel->mOmComp.mpOmControl != nullptr) {
            return mpModel->mOmComp.mpOmControl->mLot.mListStat;
        }
    }
    return 0;
}

void cpOmGather::setGatherStatus(u32 status) {
    // Approximate from the ELF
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

__attribute__((weak)) void cpOmGather::setGatherEmpty() {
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

__attribute__((weak)) void cpOmGather::reqGatherEnd() {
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

inline cpOmGather::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmGather::MyDTI cpOmGather::DTI("cpOmGather", &::cpOmBase::DTI, 560ul, 0u, 0u);

__attribute__((weak)) MtObject* cpOmGather::MyDTI::newInstance() const {
    DDON_STUB("cpOmGather::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cpOmMine::getDTI() const {
    return cpOmMine::DTI;
}

void* cpOmMine::operator new(size_t sz, u32 align) {
    return cpOmMine::getAllocator()->memAlloc(sz, align, cpOmMine::DTI.getID());
}

cpOmMine::cpOmMine() {
    DDON_STUB("cpOmMine::cpOmMine")
    /* stub */
}

void cpOmMine::setup() {
    // Approximate from the ELF
    uOmModel* puom = mpModel;
    if (puom == nullptr) {
        return;
    }
    if (puom->mOmComp.mpOmControl == nullptr) {
        return;
    }
    if (getGatherStatus() != 255) {
        return;
    }
    mRno = 11;
    puom->mOmComp.eraseObjCollision(puom);
    mpModel->mPartsDisp[0] = mpModel->mPartsDisp[0] & 0xFFFFF7FFu;
    mpModel->mOmComp.mpOmControl->mbMapNone = true;
    setGatherEmpty();
}

__attribute__((weak)) void cpOmMine::move() {
    DDON_STUB("cpOmMine::move")
    /* stub */
}

__attribute__((weak)) void cpOmMine::setTouch(uDDOModel* pUnit) {
    DDON_STUB("cpOmMine::setTouch")
    /* stub */
}

void cpOmMine::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    // Approximate from the ELF
    reqGatherEnd();
    if (mpModel != nullptr) {
        if (mpModel->mOmComp.mpOmControl != nullptr) {
            if (getGatherStatus() == 255) {
                mpModel->mPartsDisp[0] = mpModel->mPartsDisp[0] & 0xFFFFF7FFu;
                mpModel->mOmComp.eraseObjCollision(mpModel);
                mpModel->mOmComp.mpOmControl->mbMapNone = true;
            }
        }
    }
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
    mpTouchUnit = nullptr;
}

void cpOmMine::cancelTouch() {
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
    mpTouchUnit = nullptr;
}

inline cpOmMine::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmMine::MyDTI cpOmMine::DTI("cpOmMine", &::cpOmGather::DTI, 560ul, 0u, 0u);

__attribute__((weak)) MtObject* cpOmMine::MyDTI::newInstance() const {
    DDON_STUB("cpOmMine::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cpOmOnDesk::getDTI() const {
    return cpOmOnDesk::DTI;
}

void* cpOmOnDesk::operator new(size_t sz, u32 align) {
    return cpOmOnDesk::getAllocator()->memAlloc(sz, align, cpOmOnDesk::DTI.getID());
}

cpOmOnDesk::cpOmOnDesk() {
    DDON_STUB("cpOmOnDesk::cpOmOnDesk")
    /* stub */
}

void cpOmOnDesk::setTouch(uDDOModel* pUnit) {
    if (pUnit == nullptr) {
        return;
    }
    if ((pUnit->mUnitId & 8u) == 0) {
        return;
    }
    mDetailBehavior = 4;
    this->cpOmGather::setTouch(pUnit);
}

void cpOmOnDesk::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    this->cpOmGather::finishTouch(nDDOModel::TOUCH_RELEASE_NOT_FOUND);
}

void cpOmOnDesk::cancelTouch() {
    this->cpOmGather::cancelTouch();
}

inline cpOmOnDesk::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmOnDesk::MyDTI cpOmOnDesk::DTI("cpOmOnDesk", &::cpOmGather::DTI, 560ul, 0u, 0u);

__attribute__((weak)) MtObject* cpOmOnDesk::MyDTI::newInstance() const {
    DDON_STUB("cpOmOnDesk::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cpOmPawnDrop::getDTI() const {
    return cpOmPawnDrop::DTI;
}

void* cpOmPawnDrop::operator new(size_t sz, u32 align) {
    return cpOmPawnDrop::getAllocator()->memAlloc(sz, align, cpOmPawnDrop::DTI.getID());
}

cpOmPawnDrop::cpOmPawnDrop() {
    DDON_STUB("cpOmPawnDrop::cpOmPawnDrop")
    /* stub */
}

cpOmPawnDrop::~cpOmPawnDrop() {
    // Approximate from the ELF
}

__attribute__((weak)) void cpOmPawnDrop::setup() {
    DDON_STUB("cpOmPawnDrop::setup")
    /* stub */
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

inline cpOmPawnDrop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmPawnDrop::MyDTI cpOmPawnDrop::DTI("cpOmPawnDrop", &::cpOmBase::DTI, 560ul, 0u, 0u);

__attribute__((weak)) MtObject* cpOmPawnDrop::MyDTI::newInstance() const {
    DDON_STUB("cpOmPawnDrop::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& cpOmTreasureBox::getDTI() const {
    return cpOmTreasureBox::DTI;
}

void* cpOmTreasureBox::operator new(size_t sz, u32 align) {
    return cpOmTreasureBox::getAllocator()->memAlloc(sz, align, cpOmTreasureBox::DTI.getID());
}

cpOmTreasureBox::cpOmTreasureBox() {
    DDON_STUB("cpOmTreasureBox::cpOmTreasureBox")
    /* stub */
}

void cpOmTreasureBox::kill() {
    this->cpOmGather::kill();
    if (mpuBaseModel == nullptr) {
        return;
    }
    mpuBaseModel->kill();
    mpuBaseModel = nullptr;
}

__attribute__((weak)) void cpOmTreasureBox::setup() {
    DDON_STUB("cpOmTreasureBox::setup")
    /* stub */
}

__attribute__((weak)) void cpOmTreasureBox::move() {
    DDON_STUB("cpOmTreasureBox::move")
    /* stub */
}

__attribute__((weak)) void cpOmTreasureBox::setTouch(uDDOModel* pUnit) {
    DDON_STUB("cpOmTreasureBox::setTouch")
    /* stub */
}

__attribute__((weak)) void cpOmTreasureBox::finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type) {
    DDON_STUB("cpOmTreasureBox::finishTouch")
    /* stub */
}

void cpOmTreasureBox::cancelTouch() {
    if (mpGUISingleton != nullptr) {
        if (mpGUISingleton == static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
    }
    mpGUISingleton = nullptr;
    mpTouchUnit = nullptr;
}

inline cpOmTreasureBox::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpOmTreasureBox::MyDTI cpOmTreasureBox::DTI("cpOmTreasureBox", &::cpOmGather::DTI, 576ul, 0u, 0u);

__attribute__((weak)) MtObject* cpOmTreasureBox::MyDTI::newInstance() const {
    DDON_STUB("cpOmTreasureBox::MyDTI::newInstance")
    return nullptr;
}


// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIPopItemSelect.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cControl.h"
#include "cEquipData.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cItemParam.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nCharacterData.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sItemManager.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIPopItemSelect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopItemSelect::MyDTI uGUIPopItemSelect::DTI("uGUIPopItemSelect", &::uGUIBase::DTI, 17936ul, 0u, 0u);

inline uGUIPopItemSelect::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopItemSelect::cListItem::MyDTI uGUIPopItemSelect::cListItem::DTI("uGUIPopItemSelect::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 480ul, 0u, 0u);

inline uGUIPopItemSelect::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopItemSelect::cListInfo::MyDTI uGUIPopItemSelect::cListInfo::DTI("uGUIPopItemSelect::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

MtObject* uGUIPopItemSelect::MyDTI::newInstance() const {
    return new (16u) uGUIPopItemSelect;
}

void* uGUIPopItemSelect::operator new(size_t sz, u32 align) {
    return uGUIPopItemSelect::getAllocator()->memAlloc(sz, align, uGUIPopItemSelect::DTI.getID());
}

MtObject* uGUIPopItemSelect::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIPopItemSelect::cListItem;
}

MtObject* uGUIPopItemSelect::cListInfo::MyDTI::newInstance() const {
    return new (16u) uGUIPopItemSelect::cListInfo;
}

uGUIPopItemSelect::uGUIPopItemSelect() : uGUIBase(1u, false), mpGUIRes(nullptr), mpGMDRes(nullptr), mFlowId(FLOW_NONE), mSelectResult(SELECT_NONE), mpEquipData(nullptr), mSlotNo(nCharacterData::EQUIP_SLOT_WEP_MAIN), mEquipSubCtgr(rItemList::rItemParam::EQUIP_SUB_CATEGORY_NONE), mType(TYPE_BAG), mBagType(nCharacterData::ITEM_BAG_TYPE_PL), mJobId(1u), mLv(0u), mSexType(1u), mIsEnableOff(false), mIsMirage(false), mpDecideCtrl(nullptr), mpCancelCtrl(nullptr), mpToggleCtrl(nullptr), mpMatrixCtrl(nullptr) {
    orBaseF(BASEF_AAM | BASEF_WINDOW);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIPopItemSelect"), 0, false);
    for (u32 i = 0; i < GUIDE_ITEM_DETAIL_BIT; i++) {
        memset(&mGuideTable[i], 0, sizeof(mGuideTable[i]));
    }
}

uGUIPopItemSelect::~uGUIPopItemSelect() {
    if (mpGMDRes != nullptr) {
        mpGMDRes->release();
        mpGMDRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIPopItemSelect::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIPopItemSelect::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_POP_EQ_GUI"), 129u, 1419389606l))) == nullptr)) {
        return false;
    }
    if ((mpGMDRes == nullptr) && ((mpGMDRes = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIPopItemSelect::kill() {
    this->uGUIBase::kill();
}

void uGUIPopItemSelect::move() {
    this->uGUIBase::move();
}

__attribute__((weak)) void uGUIPopItemSelect::setup() {
    DDON_STUB("uGUIPopItemSelect::setup")
    /* stub */
}

u32 uGUIPopItemSelect::evCtrlToggle(cControl::Message* msg) {
    if (mMain.mToggle.mValueForbid == 2) {
        if (msg != nullptr) {
            msg->changeSE = 3;
        }
    } else {
        if (msg != nullptr) {
            msg->changeSE = 20;
        }
    }
    setInputEvent(69u);
    return evCtrlcReferenceUIToggleBtnSwitch(msg);
}

u32 uGUIPopItemSelect::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
        u32 t0 = mFlowId;
        if (t0 == 1) {
            cControl* t1 = msg->pSender;
            cVerticalList* t2 = mList.mListCtrl.getCtrl();
            if (t1 != t2) {
                cControl* t3 = mMain.mToggle.mpCtrl;
                if (t1 != t3) {
                    return 0;
                } else {
                    cVerticalList* t11 = mpToggleCtrl;
                    if (t11 != nullptr) {
                        t11->setCurrentPos(0, false);
                        adjustListCursor();
                        u8 t14 = mMain.mToggle.mValueForbid;
                        if (t14 != 2) {
                            msg->changeSE = 20;
                        } else {
                            msg->changeSE = 3;
                        }
                        setInputEvent(69u);
                        return evCtrlcReferenceUIToggleBtnSwitch(msg);
                    } else {
                        adjustListCursor();
                        u8 t14 = mMain.mToggle.mValueForbid;
                        if (t14 != 2) {
                            msg->changeSE = 20;
                        } else {
                            msg->changeSE = 3;
                        }
                        setInputEvent(69u);
                        return evCtrlcReferenceUIToggleBtnSwitch(msg);
                    }
                }
            } else {
                cVerticalList* t4 = mpToggleCtrl;
                if (t4 != nullptr) {
                    t4->setCurrentPos(1, false);
                    cVerticalList* t6 = mList.mListCtrl.getCtrl();
                    if (t6 != nullptr) {
                        const s32 pos = mList.mListCtrl.getCtrl()->getCurrentPos();
                        cMatrix* t7 = mpMatrixCtrl;
                        if (t7 != nullptr) {
                            t7->setCurrentPos(pos, false);
                        }
                        mList.mListCtrl.setListPos(static_cast<u32>(pos), false);
                        adjustListCursor();
                        return evCtrlDecide(msg);
                    } else {
                        cMatrix* t7 = mpMatrixCtrl;
                        if (t7 != nullptr) {
                            t7->setCurrentPos(0, false);
                        }
                        mList.mListCtrl.setListPos(0u, false);
                        adjustListCursor();
                        return evCtrlDecide(msg);
                    }
                } else {
                    if (t2 != nullptr) {
                        const s32 pos = mList.mListCtrl.getCtrl()->getCurrentPos();
                        cMatrix* t7 = mpMatrixCtrl;
                        if (t7 != nullptr) {
                            t7->setCurrentPos(pos, false);
                        }
                        mList.mListCtrl.setListPos(static_cast<u32>(pos), false);
                        adjustListCursor();
                        return evCtrlDecide(msg);
                    } else {
                        cMatrix* t7 = mpMatrixCtrl;
                        if (t7 != nullptr) {
                            t7->setCurrentPos(0, false);
                        }
                        mList.mListCtrl.setListPos(0u, false);
                        adjustListCursor();
                        return evCtrlDecide(msg);
                    }
                }
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

u32 uGUIPopItemSelect::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(67u);
    return 1;
}

void uGUIPopItemSelect::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr || pInfoBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    cListInfo* pInfo = static_cast<cListInfo*>(pInfoBase);
    cGUIUtility::setPosX(pItem->mpInstBase, (index % stList::num_x) * mList.mOffset);
    cGUIUtility::setPosY(pItem->mpInstBase, (index / stList::num_x) * mList.mOffset);
    if (pInfo->mpParam != nullptr) {
        pItem->mIcon.setIconFromParam(pInfo->mpParam);
        if (!pInfo->mIsEnable) {
            cGUIUtility::setColorScale(pItem->mpInstNullIcon, nGUIExt::COLSCL_ITEMICON_GRAYOUT);
        }
    }
    const bool isFocus = mList.mListCtrl.getListPos() == index;
    pItem->mIcon.setFocus(isFocus);
}

void uGUIPopItemSelect::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    pItem->mIcon.uGUIBase::cReferenceUIIconItem::setEmpty();
    if (pItem->mpInstNullIcon == nullptr) {
        return;
    }
    pItem->mpInstNullIcon->setColorScale(MtVector4::One);
}

u32 uGUIPopItemSelect::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 0;
    }
    if (mFlowId != 1) {
        return 0;
    }
    const bool isSelectToggle = mpToggleCtrl != nullptr && mpToggleCtrl->mCurrentPos != 0;
    if (!isSelectToggle) {
        return 0;
    }
    bool isDecide = false;
    bool isEquipOff;
    uGUIPopItemSelect::cListInfo* pInfo = getListInfo();
    if (pInfo != nullptr) {
        if (pInfo->mIsEnable) {
            if (isStoragePossible(pInfo->mpParam)) {
                isDecide = true;
                if (msg != nullptr) {
                    msg->changeSE = 470;
                }
            } else {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGMDRes, mMain.mToggle.getValue() ? 49 : 51), 1, nullptr, nullptr, 0, 0, true);
            }
        } else if (pInfo->mpParam != nullptr) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 305), 1, nullptr, nullptr, 0, 0, true);
        }
        isEquipOff = pInfo->mpParam == nullptr && mIsEnableOff;
        if (isEquipOff) {
            if (static_cast<u32>(mSlotNo - 1) <= 14) {
                if (getStorageEmptyNum() == 0) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getMsg(mMain.mToggle.getValue() ? 49 : 51), 1, nullptr, nullptr, 0, 0, true);
                } else {
                    if (msg != nullptr) {
                        msg->changeSE = 471;
                    }
                    setInputEvent(66);
                    return 1;
                }
            } else {
                if (msg != nullptr) {
                    msg->changeSE = 471;
                }
                setInputEvent(66);
                return 1;
            }
        }
        if (isDecide) {
            setInputEvent(66);
            return 1;
        }
    }
    if (msg != nullptr) {
        msg->changeSE = 20;
    }
    setInputEvent(2);
    return 0;
}

u32 uGUIPopItemSelect::evCtrlAdjustCursor(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 2;
        if (mpMatrixCtrl != nullptr && mpToggleCtrl != nullptr) {
            const bool isUp = msg->reason == nGUIExt::TRG_UP;
            const bool isDown = msg->reason == nGUIExt::TRG_DOWN;
            if (msg->pSender == mpMatrixCtrl) {
                const bool isTop = mpMatrixCtrl->getCurrentRow() == 0;
                const bool isBottom = mpMatrixCtrl->getCurrentRow() == mpMatrixCtrl->getRow() - 1;
                if ((isTop && isDown) || (isBottom && isUp)) {
                    mpToggleCtrl->setCurrentPos(0, false);
                    mpMatrixCtrl->setCurrentPos(mpMatrixCtrl->getOldPos(), false);
                }
            }
            if (msg->pSender == mpToggleCtrl) {
                const s32 col = mpMatrixCtrl->getCurrentColumn();
                const s32 row = isDown ? 0 : mpMatrixCtrl->getRow() - 1;
                mpMatrixCtrl->setCurrentPos(col + row * mpMatrixCtrl->mColumn, false);
            }
        }
    }
    setInputEvent(68u);
    return 0;
}

void uGUIPopItemSelect::begin() {
    u16 t0 = mpEquipData->getEquip(*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(this) + 2280), static_cast<u8>(mIsMirage), false);
    mIsEnableOff = false;
    if (t0 != 0) {
        if (!mIsMirage) {
            if (static_cast<unsigned int>(mSlotNo - 1) > 1) {
                mIsEnableOff = true;
            }
        } else {
            mIsEnableOff = true;
        }
    }
    if (mpToggleCtrl != nullptr) {
        mpToggleCtrl->setCurrentPos(1, false);
    }
    if (mBagType == nCharacterData::ITEM_BAG_TYPE_PL) {
        mType = 0;
        mMain.mToggle.setValue(static_cast<u8>(0));
        mMain.mToggle.setValueForbid(static_cast<u8>(1), true);
        mMain.mToggle.mIsEnable = true;
    } else {
        if (mBagType == nCharacterData::ITEM_BAG_TYPE_STORAGE) {
            mType = 1;
            mMain.mToggle.setValue(static_cast<u8>(1));
            mMain.mToggle.mIsEnable = true;
        }
    }
    mList.mListCtrl.clear();
    mList.mListCtrl.clearInfo();
}

void uGUIPopItemSelect::setFlowId(u32 flow_id) {
    mFlowId = flow_id;
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF | 8u;
    }
    if (mpMatrixCtrl != nullptr) {
        mpMatrixCtrl->mCtrlF = mpMatrixCtrl->mCtrlF | 8u;
    }
    if (mpToggleCtrl != nullptr) {
        mpToggleCtrl->mCtrlF = mpToggleCtrl->mCtrlF | 8u;
    }
    mMain.mGuide.setDispBit(0u);
    if (mFlowId == 2) {
        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPopItemSelect::updateExit);
    } else {
        if (mFlowId == 1) {
            if (mpCancelCtrl != nullptr) {
                mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
            }
            setupList();
            adjustListCursor();
        }
    }
}

void uGUIPopItemSelect::updateMove() {
    if (mFlowId != 1) {
        return;
    }
    mMain.mClose.update();
    mMain.mToggle.update();
    mMain.mGuide.update();
    for (u32 i = 0; i < 30; i++) {
        mList.mList[i].mIcon.update();
    }
    mList.mListCtrl.update(getDeltaTime());
}

void uGUIPopItemSelect::updateExit() {
    end();
}

void uGUIPopItemSelect::setupList() {
    setPlayingFlow(getFlow(3), true);
    play(0.0f);
    setObjectMessage(mMain.mpObjMsgTitle, getMsg(39), 0, false);
    if (mMain.mToggle.getValue() == 0) {
        mBagType = nCharacterData::ITEM_BAG_TYPE_PL;
        mMain.mToggle.setTxt(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 83));
    } else if (mMain.mToggle.getValue() == 1) {
        mBagType = nCharacterData::ITEM_BAG_TYPE_STORAGE;
        mMain.mToggle.setTxt(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 82));
    }
    uGUIBase::cScrollList& list_ctrl = mList.mListCtrl;
    list_ctrl.clear();
    list_ctrl.clearInfo();
    if (mMain.mToggle.getValue() == 0) {
        addInfoFromBagType(nCharacterData::ITEM_BAG_TYPE_PL);
    } else {
        addInfoFromBagType(nCharacterData::ITEM_BAG_TYPE_STORAGE);
        addInfoFromBagType(nCharacterData::ITEM_BAG_TYPE_EX_STORAGE);
    }
    if (list_ctrl.length() < 20) {
        while (list_ctrl.length() < 20) {
            addBlank();
        }
    } else {
        addBlank();
        while (list_ctrl.length() % 5 != 0) {
            addBlank();
        }
    }
    list_ctrl.setupList(mList.mpInstAnimMask, 2, 3, 4, 0, 0.0f, true);
    cControl* pCtrl = list_ctrl.getCtrl();
    if (pCtrl) {
        pCtrl->setMessageEvent(&uGUIPopItemSelect::evCtrlMouseClick, static_cast<nGUIExt::MSG_REASON>(37), nullptr);
    }
    list_ctrl.setEnableKey(false);
    if (mpMatrixCtrl) {
        mpMatrixCtrl->resetItemNum(list_ctrl.length(), 5, nullptr, 0, 0);
    }
}

void uGUIPopItemSelect::adjustListCursor() {
    if (mpDecideCtrl != nullptr) { mpDecideCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
    if (mpToggleCtrl != nullptr) { mpToggleCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
    if (mpMatrixCtrl != nullptr) { mpMatrixCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
    mMain.mToggle.setFocus(false);
    for (u32 i = 0; i < 30; ++i) {
        mList.mList[i].mIcon.setFocus(false);
    }
    mList.mListCtrl.setAutoDispPointer(false);
    static_cast<sGUIExt*>(sGUI::getInstance())->clearPointerGuideMsg();
    const bool isSelectToggle = mpToggleCtrl == nullptr || mpToggleCtrl->getCurrentPos() == 0;
    if (isSelectToggle) {
        mMain.mToggle.setFocus(true);
        if (mpToggleCtrl != nullptr) { mpToggleCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
    } else {
        mList.mListCtrl.setListPos(mpMatrixCtrl != nullptr ? mpMatrixCtrl->getCurrentPos() : 0, false);
        cListInfo* pInfo = getListInfo();
        if (pInfo != nullptr) {
            cListItem* pItem = static_cast<cListItem*>(pInfo->mpItem);
            if (pItem != nullptr) {
                pItem->mIcon.setFocus(true);
                if (mIsEnableOff && !pItem->mIcon.mIsDispName) {
                    pItem->mIcon.setDispMsg(getMsg(10), false);
                }
            }
        }
        mList.mListCtrl.setAutoDispPointer(true);
        if (mpDecideCtrl != nullptr) { mpDecideCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
        if (mpMatrixCtrl != nullptr) { mpMatrixCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY); }
    }
}

void uGUIPopItemSelect::moveInput() {
    if (mFlowId != 1) {
        return;
    }
    mMain.mClose.execute();
    mList.mListCtrl.executeCtrl();
    if (mpDecideCtrl != nullptr) {
        mpDecideCtrl->execute();
    }
    if (mpCancelCtrl != nullptr) {
        mpCancelCtrl->execute();
    }
    if (mpToggleCtrl != nullptr) {
        mpToggleCtrl->execute();
    }
    if (mpMatrixCtrl != nullptr) {
        mpMatrixCtrl->execute();
    }
    mMain.mToggle.execute();
}

void uGUIPopItemSelect::moveEvent() {
    switch (getInputEvent() - 66u) {
        case 0:
        {
            if (mFlowId == 1) {
                setFlowId(2u);
                mSelectResult = 1;
            }
            break;
        }
        case 1:
        {
            if (mFlowId == 1) {
                mSelectResult = 2;
                setFlowId(2u);
            }
            break;
        }
        case 2:
        {
            if (mFlowId == 1) {
                adjustListCursor();
            }
            break;
        }
        case 3:
        {
            if (mMain.mToggle.isEnable()) {
                setFlowId(1u);
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

bool uGUIPopItemSelect::isStoragePossible(cItemParam* pParam) {
    if (!pParam) {
        return true;
    }
    static const nCharacterData::EQUIP_SLOT_TYPE armor_slot_type[7] = {
        nCharacterData::EQUIP_SLOT_ARMOR_HELM, nCharacterData::EQUIP_SLOT_ARMOR_BODY,
        nCharacterData::EQUIP_SLOT_WEAR_BODY, nCharacterData::EQUIP_SLOT_ARMOR_ARM,
        nCharacterData::EQUIP_SLOT_ARMOR_LEG, nCharacterData::EQUIP_SLOT_WEAR_LEG,
        nCharacterData::EQUIP_SLOT_ACCESSORY
    };
    const u32 armor_slot_type_num = 7;
    const u32 equip_type = mIsMirage;
    s32 need_empty_num = 0;
    if (mpEquipData) {
        rItemList::rItemParam* pItemParam = sItemManager::getInstance()->getItemParam(pParam->getItemNo());
        if (pItemParam && pItemParam->isCostume()) {
            for (u32 i = 0; i < armor_slot_type_num; i++) {
                const cItemParam* pEqParam = mpEquipData->getEquipParam(armor_slot_type[i], equip_type, false);
                if (pEqParam && pEqParam->getItemNo()) {
                    need_empty_num++;
                }
            }
        } else {
            const cItemParam* pEqParam = mpEquipData->getEquipParam(mSlotNo, equip_type, false);
            if (pEqParam && pEqParam->getItemNo()) {
                need_empty_num++;
            }
            if (mSlotNo != nCharacterData::EQUIP_SLOT_ARMOR_BODY) {
                for (u32 i = 0; i < armor_slot_type_num; i++) {
                    if (mSlotNo == armor_slot_type[i]) {
                        const u32 item_id = mpEquipData->getEquip(nCharacterData::EQUIP_SLOT_ARMOR_BODY, equip_type, false);
                        if (item_id) {
                            rItemList::rItemParam* pItemParam = sItemManager::getInstance()->getItemParam(item_id);
                            if (pItemParam && pItemParam->isCostume()) {
                                need_empty_num++;
                            }
                        }
                        break;
                    }
                }
            }
        }
    }
    need_empty_num--;
    return need_empty_num <= static_cast<s32>(getStorageEmptyNum());
}

nCharacterData::ITEM_BAG_TYPE uGUIPopItemSelect::getSelectBagType() {
    return static_cast<nCharacterData::ITEM_BAG_TYPE>(mMain.mToggle.mValue == 0);
}

u32 uGUIPopItemSelect::getStorageEmptyNum() {
    if (mMain.mToggle.mValue != 0) {
        sItemManager::cItemBag* pBox = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_STORAGE);
        if (pBox != nullptr) {
            u32 t0 = pBox->getEmptySlotNum(sItemManager::cItemBag::ITEM_CATEGORY_ALL_ITEM);
            if (sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_STRAGE_EXTEND)) {
                sItemManager::cItemBag* pExBox = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_EX_STORAGE);
                if (pExBox != nullptr) {
                    u32 ret = pExBox->getEmptySlotNum(sItemManager::cItemBag::ITEM_CATEGORY_ALL_ITEM);
                    return t0 + ret;
                } else {
                    return t0;
                }
            } else {
                return t0;
            }
        } else {
            if (sGame::getInstance()->isChargeEffect(nGpCourse::GP_COURSE_EFFECT_STRAGE_EXTEND)) {
                sItemManager::cItemBag* pExBox = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_EX_STORAGE);
                if (pExBox != nullptr) {
                    u32 ret = pExBox->getEmptySlotNum(sItemManager::cItemBag::ITEM_CATEGORY_ALL_ITEM);
                    return ret;
                } else {
                    return 0;
                }
            } else {
                return 0;
            }
        }
    } else {
        sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(nCharacterData::ITEM_BAG_TYPE_PL);
        if (pBag != nullptr) {
            return pBag->getEmptySlotNum(sItemManager::cItemBag::ITEM_CATEGORY_ARMS_ITEM);
        } else {
            return 0;
        }
    }
}

void uGUIPopItemSelect::setData(u32 bag_type, u32 job_id, u32 lv, u32 sex_type, cEquipData* pEqData, u32 slot_no, u32 sub_ctgr, bool is_mirage) {
    mpEquipData = pEqData;
    mBagType = static_cast<nCharacterData::ITEM_BAG_TYPE>(bag_type);
    mJobId = job_id;
    mLv = lv;
    mSexType = sex_type;
    mSlotNo = static_cast<nCharacterData::EQUIP_SLOT_TYPE>(slot_no);
    mEquipSubCtgr = static_cast<rItemList::rItemParam::EQUIP_SUB_CATEGORY>(sub_ctgr);
    mIsMirage = is_mirage;
}

cItemParam* uGUIPopItemSelect::getSelectedItem() {
    if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
        cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.mInfoArray.getBuffer()[static_cast<int>(mList.mListCtrl.mListPos)]);
        if (pInfo != nullptr) {
            return pInfo->mpParam;
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

cItemParam* uGUIPopItemSelect::getMouseOverItem() {
    cControl* pCtrl = mList.mListCtrl.getCtrl();
    if (pCtrl != nullptr && pCtrl->isMouseOver()) {
        cListInfo* pInfo = getListInfo(pCtrl->getMouseOverPos());
        if (pInfo != nullptr) {
            return pInfo->mpParam;
        }
    }
    return nullptr;
}

nCharacterData::ITEM_BAG_TYPE uGUIPopItemSelect::getBagType() {
    if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
        cListInfo* pInfo = static_cast<cListInfo*>(mList.mListCtrl.mInfoArray.getBuffer()[static_cast<int>(mList.mListCtrl.mListPos)]);
        if (pInfo != nullptr) {
            return pInfo->mBagType;
        } else {
            return nCharacterData::ITEM_BAG_TYPE_PL;
        }
    } else {
        return nCharacterData::ITEM_BAG_TYPE_PL;
    }
}

void uGUIPopItemSelect::setGuideItemDetail(bool isDisp) {
    mMain.mGuide.setDispBit(!isDisp ? (mMain.mGuide.getDispBit() & 0xFFFFFFFEu) : (mMain.mGuide.getDispBit() | 1u));
}

void uGUIPopItemSelect::addInfoFromBagType(nCharacterData::ITEM_BAG_TYPE bag_type) {
    sItemManager::cItemBag* pBag = sItemManager::getInstance()->setLinkItem(bag_type);
    if (pBag) {
        const bool isJobItem = mSlotNo >= nCharacterData::EQUIP_SLOT_JOB_START && mSlotNo < nCharacterData::EQUIP_SLOT_JOB_END;
        const bool isJewelry = mSlotNo >= nCharacterData::EQUIP_SLOT_JEWELRY1 && mSlotNo <= nCharacterData::EQUIP_SLOT_JEWELRY5;
        sItemManager::cItemBag::ITEM_CATEGORY category = isJobItem ? getJobItemCategory(bag_type) : getItemCategory(bag_type);
        const u32 list_num = pBag->getItemBagSlotMaxNum(category);
        for (u32 i = 0; i < list_num; i++) {
            cItemParam* pParam = pBag->getItemParamToSort(category, i);
            if (isJewelry) {
                if (!pParam || !pParam->getItemParam()) {
                    continue;
                }
                const rItemList::rItemParam::EQUIP_SUB_CATEGORY sub_category = pParam->getItemParam()->getEquipSubCategory();
                if (sub_category != mEquipSubCtgr && !(mEquipSubCtgr == rItemList::rItemParam::EQUIP_SUB_CATEGORY_JEWELRY_COMMON && sub_category == rItemList::rItemParam::EQUIP_SUB_CATEGORY_NONE)) {
                    continue;
                }
            }
            addInfo(pParam, bag_type, isJobItem);
        }
    }
}

void uGUIPopItemSelect::addInfo(cItemParam* pParam, nCharacterData::ITEM_BAG_TYPE bag_type, bool isJobItem) {
    if (pParam == nullptr || (pParam->getEquipCharID() != 0 && !isJobItem)) {
        return;
    }
    rItemList::rItemParam* pResParam = sItemManager::getInstance()->getItemParam(pParam->getItemNo());
    if (pResParam == nullptr || !pResParam->getUseJob(mJobId)) {
        return;
    }
    const bool isEnableCategory = isJobItem ? pResParam->mCategory == rItemList::CATEGORY_JOB_ITEM : pResParam->getEquipCategory() == cEquipData::convSlotTypeToEquipCate(mSlotNo);
    if (!isEnableCategory) {
        return;
    }
    if (!isJobItem && pResParam->getSex() != rItemList::SEX_TYPE_BOTH && pResParam->getSex() != mSexType) {
        return;
    }
    const bool isEnable = mIsMirage || mLv >= pResParam->getUseLv();
    addInfo(new (16u) cListInfo(pParam, bag_type, isEnable));
}

void uGUIPopItemSelect::addInfo(uGUIPopItemSelect::cListInfo* pInfo) {
    if (pInfo == nullptr) {
        return;
    }
    u32 t0 = mList.mListCtrl.mInfoArray.mLength;
    pInfo->mTopPos = static_cast<float>(mList.mOffset * (t0 / 5u));
    pInfo->mBottomPos = static_cast<float>(mList.mOffset) + static_cast<float>(mList.mOffset * (t0 / 5u));
    u32 t1 = mList.mListCtrl.mInfoArray.mBufsiz;
    if (t0 < t1) {
        mList.mListCtrl.mInfoArray.mLength = t0 + 1u;
        mList.mListCtrl.mInfoArray.mpArray[t0] = static_cast<MtObject*>(pInfo);
    } else {
        void* t2 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t1 + 32u) * 8, 16u);
        memset(t2, 0, static_cast<size_t>(t1 + 32u) * 8);
        memcpy(t2, static_cast<const void*>(mList.mListCtrl.mInfoArray.mpArray), static_cast<size_t>(mList.mListCtrl.mInfoArray.mLength) * 8);
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mList.mListCtrl.mInfoArray.mpArray));
        mList.mListCtrl.mInfoArray.mpArray = static_cast<MtObject* *>(t2);
        mList.mListCtrl.mInfoArray.mBufsiz = t1 + 32u;
        u32 t3 = mList.mListCtrl.mInfoArray.mLength;
        mList.mListCtrl.mInfoArray.mLength = t3 + 1u;
        mList.mListCtrl.mInfoArray.mpArray[t3] = static_cast<MtObject*>(pInfo);
    }
}

const MtDTI& uGUIPopItemSelect::getDTI() const {
    return uGUIPopItemSelect::DTI;
}

const MtDTI& uGUIPopItemSelect::cListInfo::getDTI() const {
    return uGUIPopItemSelect::cListInfo::DTI;
}

void uGUIPopItemSelect::cListInfo::addMouseTouchList(cControl* pCtrl, s32 pos) {
    if (mpItem != nullptr) {
        static_cast<cListItem*>(mpItem)->mIcon.addMouseTouchList(pCtrl, pos, -1);
    }
}

const MtDTI& uGUIPopItemSelect::cListItem::getDTI() const {
    return uGUIPopItemSelect::cListItem::DTI;
}


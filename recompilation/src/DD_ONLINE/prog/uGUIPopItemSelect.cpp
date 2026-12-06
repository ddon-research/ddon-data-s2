// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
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

const MtDTI& uGUIPopItemSelect::getDTI() const {
    return uGUIPopItemSelect::DTI;
}

void* uGUIPopItemSelect::operator new(size_t sz, u32 align) {
    return uGUIPopItemSelect::getAllocator()->memAlloc(sz, align, uGUIPopItemSelect::DTI.getID());
}

uGUIPopItemSelect::~uGUIPopItemSelect() {
    // Approximate from the ELF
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

__attribute__((weak)) void uGUIPopItemSelect::setup() {
    DDON_STUB("uGUIPopItemSelect::setup")
    /* stub */
}

void uGUIPopItemSelect::kill() {
    this->uGUIBase::kill();
}

void uGUIPopItemSelect::move() {
    this->uGUIBase::move();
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

__attribute__((weak)) cItemParam* uGUIPopItemSelect::getSelectedItem() {
    DDON_STUB("uGUIPopItemSelect::getSelectedItem")
    return nullptr;
}

__attribute__((weak)) cItemParam* uGUIPopItemSelect::getMouseOverItem() {
    DDON_STUB("uGUIPopItemSelect::getMouseOverItem")
    return nullptr;
}

nCharacterData::ITEM_BAG_TYPE uGUIPopItemSelect::getBagType() {
    // Approximate from the ELF
    if (mList.mListCtrl.mListPos < mList.mListCtrl.mInfoArray.mLength) {
        if (mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)] != nullptr) {
            return static_cast<nCharacterData::ITEM_BAG_TYPE>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mList.mListCtrl.mInfoArray.mpArray[static_cast<int>(mList.mListCtrl.mListPos)]) + 48));
        }
    }
    return nCharacterData::ITEM_BAG_TYPE_PL;
}

nCharacterData::ITEM_BAG_TYPE uGUIPopItemSelect::getSelectBagType() {
    return static_cast<nCharacterData::ITEM_BAG_TYPE>(mMain.mToggle.mValue == 0);
}

void uGUIPopItemSelect::setGuideItemDetail(bool isDisp) {
    mMain.mGuide.setDispBit(!isDisp ? (mMain.mGuide.getDispBit() & 0xFFFFFFFEu) : (mMain.mGuide.getDispBit() | 1u));
}

void uGUIPopItemSelect::begin() {
    // Approximate from the ELF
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

__attribute__((weak)) void uGUIPopItemSelect::setFlowId(u32 flow_id) {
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

__attribute__((weak)) void uGUIPopItemSelect::updateMove() {
    DDON_STUB("uGUIPopItemSelect::updateMove")
    /* stub */
}

void uGUIPopItemSelect::updateExit() {
    end();
}

__attribute__((weak)) void uGUIPopItemSelect::setupList() {
    DDON_STUB("uGUIPopItemSelect::setupList")
    /* stub */
}

__attribute__((weak)) void uGUIPopItemSelect::addInfoFromBagType(nCharacterData::ITEM_BAG_TYPE bag_type) {
    DDON_STUB("uGUIPopItemSelect::addInfoFromBagType")
    /* stub */
}

__attribute__((weak)) void uGUIPopItemSelect::addInfo(cItemParam* pParam, nCharacterData::ITEM_BAG_TYPE bag_type, bool isJobItem) {
    DDON_STUB("uGUIPopItemSelect::addInfo")
    /* stub */
}

__attribute__((weak)) void uGUIPopItemSelect::addInfo(uGUIPopItemSelect::cListInfo* pInfo) {
    DDON_STUB("uGUIPopItemSelect::addInfo")
    /* stub */
}

__attribute__((weak)) void uGUIPopItemSelect::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    DDON_STUB("uGUIPopItemSelect::setupListItem")
    /* stub */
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

__attribute__((weak)) bool uGUIPopItemSelect::isStoragePossible(cItemParam* pParam) {
    DDON_STUB("uGUIPopItemSelect::isStoragePossible")
    return {};
}

u32 uGUIPopItemSelect::getStorageEmptyNum() {
    // Approximate from the ELF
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

__attribute__((weak)) void uGUIPopItemSelect::adjustListCursor() {
    DDON_STUB("uGUIPopItemSelect::adjustListCursor")
    /* stub */
}

__attribute__((weak)) u32 uGUIPopItemSelect::evCtrlDecide(cControl::Message* msg) {
    DDON_STUB("uGUIPopItemSelect::evCtrlDecide")
    return {};
}

u32 uGUIPopItemSelect::evCtrlCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 5;
    }
    setInputEvent(67u);
    return 1;
}

u32 uGUIPopItemSelect::evCtrlAdjustCursor(cControl::Message* msg) {
    // Approximate from the ELF
    if (msg != nullptr) {
        msg->changeSE = 2;
        cMatrix* t0 = mpMatrixCtrl;
        if (t0 != nullptr) {
            cVerticalList* t1 = mpToggleCtrl;
            if (t1 != nullptr) {
                nGUIExt::MSG_REASON t2 = msg->reason;
                cControl* t3 = msg->pSender;
                if (t0 == t3) {
                    s32 t4 = t0->getCurrentRow();
                    if (t4 == 0) {
                        if (t2 != nGUIExt::TRG_DOWN) {
                            s32 t5 = t0->getRow();
                            if (t4 == (t5 - 1)) {
                                if (t2 == nGUIExt::BTN_START) {
                                    t1->setCurrentPos(0, false);
                                    cMatrix* t7 = mpMatrixCtrl;
                                    s32 t8 = t7->getOldPos();
                                    t7->setCurrentPos(t8, false);
                                    cControl* t10 = msg->pSender;
                                    cVerticalList* t11 = mpToggleCtrl;
                                    if (t10 == t11) {
                                        cMatrix* t12 = mpMatrixCtrl;
                                        const s32 col = t12->getCurrentColumn();
                                        if (t2 != nGUIExt::TRG_DOWN) {
                                            s32 t13 = t12->getRow();
                                            unsigned long t14 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t12) + 0);
                                            s32 t15 = t12->mColumn;
                                            t12->setCurrentPos(col + (t15 * (t13 - 1)), false);
                                            setInputEvent(68u);
                                            return 0;
                                        } else {
                                            unsigned long t14 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t12) + 0);
                                            s32 t15 = t12->mColumn;
                                            t12->setCurrentPos(col, false);
                                            setInputEvent(68u);
                                            return 0;
                                        }
                                    } else {
                                        setInputEvent(68u);
                                        return 0;
                                    }
                                } else {
                                    if (t1 == t3) {
                                        cMatrix* t12 = mpMatrixCtrl;
                                        const s32 col = t12->getCurrentColumn();
                                        if (t2 != nGUIExt::TRG_DOWN) {
                                            s32 t13 = t12->getRow();
                                            unsigned long t14 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t12) + 0);
                                            s32 t15 = t12->mColumn;
                                            t12->setCurrentPos(col + (t15 * (t13 - 1)), false);
                                            setInputEvent(68u);
                                            return 0;
                                        } else {
                                            unsigned long t14 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t12) + 0);
                                            s32 t15 = t12->mColumn;
                                            t12->setCurrentPos(col, false);
                                            setInputEvent(68u);
                                            return 0;
                                        }
                                    } else {
                                        setInputEvent(68u);
                                        return 0;
                                    }
                                }
                            } else {
                                if (t1 == t3) {
                                    cMatrix* t12 = mpMatrixCtrl;
                                    const s32 col = t12->getCurrentColumn();
                                    if (t2 != nGUIExt::TRG_DOWN) {
                                        s32 t13 = t12->getRow();
                                        unsigned long t14 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t12) + 0);
                                        s32 t15 = t12->mColumn;
                                        t12->setCurrentPos(col + (t15 * (t13 - 1)), false);
                                        setInputEvent(68u);
                                        return 0;
                                    } else {
                                        unsigned long t14 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t12) + 0);
                                        s32 t15 = t12->mColumn;
                                        t12->setCurrentPos(col, false);
                                        setInputEvent(68u);
                                        return 0;
                                    }
                                } else {
                                    setInputEvent(68u);
                                    return 0;
                                }
                            }
                        } else {
                            t1->setCurrentPos(0, false);
                            cMatrix* t7 = mpMatrixCtrl;
                            s32 t8 = t7->getOldPos();
                            t7->setCurrentPos(t8, false);
                            cControl* t10 = msg->pSender;
                            cVerticalList* t11 = mpToggleCtrl;
                            if (t10 == t11) {
                                cMatrix* t12 = mpMatrixCtrl;
                                const s32 col = t12->getCurrentColumn();
                                if (t2 != nGUIExt::TRG_DOWN) {
                                    s32 t13 = t12->getRow();
                                    unsigned long t14 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t12) + 0);
                                    s32 t15 = t12->mColumn;
                                    t12->setCurrentPos(col + (t15 * (t13 - 1)), false);
                                    setInputEvent(68u);
                                    return 0;
                                } else {
                                    unsigned long t14 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t12) + 0);
                                    s32 t15 = t12->mColumn;
                                    t12->setCurrentPos(col, false);
                                    setInputEvent(68u);
                                    return 0;
                                }
                            } else {
                                setInputEvent(68u);
                                return 0;
                            }
                        }
                    } else {
                        s32 t5 = t0->getRow();
                        if (t4 == (t5 - 1)) {
                            if (t2 == nGUIExt::BTN_START) {
                                t1->setCurrentPos(0, false);
                                cMatrix* t7 = mpMatrixCtrl;
                                s32 t8 = t7->getOldPos();
                                t7->setCurrentPos(t8, false);
                                cControl* t10 = msg->pSender;
                                cVerticalList* t11 = mpToggleCtrl;
                                if (t10 == t11) {
                                    cMatrix* t12 = mpMatrixCtrl;
                                    const s32 col = t12->getCurrentColumn();
                                    if (t2 != nGUIExt::TRG_DOWN) {
                                        s32 t13 = t12->getRow();
                                        unsigned long t14 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t12) + 0);
                                        s32 t15 = t12->mColumn;
                                        t12->setCurrentPos(col + (t15 * (t13 - 1)), false);
                                        setInputEvent(68u);
                                        return 0;
                                    } else {
                                        unsigned long t14 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t12) + 0);
                                        s32 t15 = t12->mColumn;
                                        t12->setCurrentPos(col, false);
                                        setInputEvent(68u);
                                        return 0;
                                    }
                                } else {
                                    setInputEvent(68u);
                                    return 0;
                                }
                            } else {
                                if (t1 == t3) {
                                    cMatrix* t12 = mpMatrixCtrl;
                                    const s32 col = t12->getCurrentColumn();
                                    if (t2 != nGUIExt::TRG_DOWN) {
                                        s32 t13 = t12->getRow();
                                        unsigned long t14 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t12) + 0);
                                        s32 t15 = t12->mColumn;
                                        t12->setCurrentPos(col + (t15 * (t13 - 1)), false);
                                        setInputEvent(68u);
                                        return 0;
                                    } else {
                                        unsigned long t14 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t12) + 0);
                                        s32 t15 = t12->mColumn;
                                        t12->setCurrentPos(col, false);
                                        setInputEvent(68u);
                                        return 0;
                                    }
                                } else {
                                    setInputEvent(68u);
                                    return 0;
                                }
                            }
                        } else {
                            if (t1 == t3) {
                                cMatrix* t12 = mpMatrixCtrl;
                                const s32 col = t12->getCurrentColumn();
                                if (t2 != nGUIExt::TRG_DOWN) {
                                    s32 t13 = t12->getRow();
                                    unsigned long t14 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t12) + 0);
                                    s32 t15 = t12->mColumn;
                                    t12->setCurrentPos(col + (t15 * (t13 - 1)), false);
                                    setInputEvent(68u);
                                    return 0;
                                } else {
                                    unsigned long t14 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t12) + 0);
                                    s32 t15 = t12->mColumn;
                                    t12->setCurrentPos(col, false);
                                    setInputEvent(68u);
                                    return 0;
                                }
                            } else {
                                setInputEvent(68u);
                                return 0;
                            }
                        }
                    }
                } else {
                    if (t1 == t3) {
                        cMatrix* t12 = mpMatrixCtrl;
                        const s32 col = t12->getCurrentColumn();
                        if (t2 != nGUIExt::TRG_DOWN) {
                            s32 t13 = t12->getRow();
                            unsigned long t14 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t12) + 0);
                            s32 t15 = t12->mColumn;
                            t12->setCurrentPos(col + (t15 * (t13 - 1)), false);
                            setInputEvent(68u);
                            return 0;
                        } else {
                            unsigned long t14 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t12) + 0);
                            s32 t15 = t12->mColumn;
                            t12->setCurrentPos(col, false);
                            setInputEvent(68u);
                            return 0;
                        }
                    } else {
                        setInputEvent(68u);
                        return 0;
                    }
                }
            } else {
                setInputEvent(68u);
                return 0;
            }
        } else {
            setInputEvent(68u);
            return 0;
        }
    } else {
        setInputEvent(68u);
        return 0;
    }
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
    // Approximate from the ELF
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

inline uGUIPopItemSelect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopItemSelect::MyDTI uGUIPopItemSelect::DTI("uGUIPopItemSelect", &::uGUIBase::DTI, 17936ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIPopItemSelect::MyDTI::newInstance() const {
    DDON_STUB("uGUIPopItemSelect::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUIPopItemSelect::cListItem::getDTI() const {
    return uGUIPopItemSelect::cListItem::DTI;
}

inline uGUIPopItemSelect::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopItemSelect::cListItem::MyDTI uGUIPopItemSelect::cListItem::DTI("uGUIPopItemSelect::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 480ul, 0u, 0u);

MtObject* uGUIPopItemSelect::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUIPopItemSelect::cListItem;
}

const MtDTI& uGUIPopItemSelect::cListInfo::getDTI() const {
    return uGUIPopItemSelect::cListInfo::DTI;
}

__attribute__((weak)) void uGUIPopItemSelect::cListInfo::addMouseTouchList(cControl* pCtrl, s32 pos) {
    if (mpItem != nullptr) {
        static_cast<cListItem*>(mpItem)->mIcon.addMouseTouchList(pCtrl, pos, -1);
    }
}

inline uGUIPopItemSelect::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPopItemSelect::cListInfo::MyDTI uGUIPopItemSelect::cListInfo::DTI("uGUIPopItemSelect::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 56ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIPopItemSelect::cListInfo::MyDTI::newInstance() const {
    DDON_STUB("uGUIPopItemSelect::cListInfo::MyDTI::newInstance")
    return nullptr;
}


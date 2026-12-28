// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIMailDetail.h"
#include "Protocol/PacketData/Mail.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "Protocol/UserSession/S2C.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cMenuSupport.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nMenu.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sItemManager.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUIMail.h"
#include "uGUIPopDetail01.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIMailDetail::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIMailDetail::MyDTI uGUIMailDetail::DTI("uGUIMailDetail", &::uGUIBase::DTI, 5104ul, 0u, 0u);

MtObject* uGUIMailDetail::MyDTI::newInstance() const {
    return new (16u) uGUIMailDetail;
}

uGUIMailDetail::uGUIMailDetail() : uGUIBase(1u, false) {
    mProc = PROC_MAIN;
    mpCtrl = nullptr;
    mpDetail = nullptr;
    mpGUIRes = nullptr;
    mpParent = nullptr;
    mpItemCtrl = nullptr;
    mpBtnCtrl = nullptr;
    mpVCtrl = nullptr;
    mpMailInfo = nullptr;
    
    mDispPosition = MtVector4::Zero;
    mIsSystemMail = false;
    mReqDispUpdate = false;
    
    memset(&mInst, 0, sizeof(mInst));
    memset(&mObj, 0, sizeof(mObj));
    
    orBaseF(BASEF_AAM | BASEF_WINDOW | BASEF_USE_ITEM_INFO);
    setEndType(ENDTYPE_EXIT);
    setBasePointerPriority(9, 1);
    
    setArcTag(rArchiveListArray::convTagId("uGUIMailDetail"), 0, false);
}

uGUIMailDetail::~uGUIMailDetail() {
    if (mpDetail != nullptr) {
        mpDetail->kill();
        mpDetail = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIMailDetail::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUIMailDetail::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_MAIL_DETAIL_GUI"), 129u, 1418991891l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_MAIL_BOX_GMD", 0u);
}

void uGUIMailDetail::updatePtr() {
    if (mpDetail == nullptr) {
        return;
    }
    if (mpDetail->isEnable()) {
        return;
    }
    mpDetail = nullptr;
}

__attribute__((weak)) void uGUIMailDetail::setup() {
    DDON_STUB("uGUIMailDetail::setup")
    /* stub */
}

u32 uGUIMailDetail::evCtrlAdjCursor(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

u32 uGUIMailDetail::evCtrlAdjCursorItem(cControl::Message* msg) {
    setInputEvent(69u);
    return 0;
}

u32 uGUIMailDetail::evCtrlItemOver(cControl::Message* msg) {
    mMouseOverId = msg->mouse_hit_id;
    setInputEvent(72u);
    return 0;
}

u32 uGUIMailDetail::evCtrlItemOut(cControl::Message* msg) {
    mMouseOverId = -1;
    setInputEvent(73u);
    return 0;
}

u32 uGUIMailDetail::evCtrlItemClick(cControl::Message* msg) {
    if (mpVCtrl != nullptr) {
        if (mpVCtrl->mCurrentPos != 0) {
            mpVCtrl->setCurrentPos(0, false);
            setInputEvent(71u);
        } else {
            if (mpItemCtrl != nullptr) {
                if (mpItemCtrl->getCurrentPos() == mpItemCtrl->mOldPos) {
                    msg->changeSE = 0;
                } else {
                    setInputEvent(69u);
                }
            } else {
                msg->changeSE = 0;
            }
        }
    } else {
        if (mpItemCtrl != nullptr) {
            if (mpItemCtrl->getCurrentPos() == mpItemCtrl->mOldPos) {
                msg->changeSE = 0;
            } else {
                setInputEvent(69u);
            }
        } else {
            msg->changeSE = 0;
        }
    }
    return 0;
}

u32 uGUIMailDetail::evCtrlAdjCursorBtn(cControl::Message* msg) {
    setInputEvent(70u);
    return 0;
}

u32 uGUIMailDetail::evCtrlBtnClick(cControl::Message* msg) {
    cVerticalList* v0_1 = mpVCtrl;
    if (v0_1 != nullptr) {
        if (v0_1->mCurrentPos != 1) {
            v0_1->setCurrentPos(1, false);
        } else {
            setInputEvent(4u);
            return 0;
        }
    }
    if (sMenu::getInstance()->mMenuMailDetail.mMenuRno[0] != 4) {
        return 0;
    }
    cVerticalList* v3_0 = mpVCtrl;
    if (v3_0 == nullptr) {
        return 0;
    }
    if (v3_0->mCurrentPos != 1) {
        return 0;
    }
    setInputEvent(4u);
    return 0;
}

u32 uGUIMailDetail::evCtrlDecide(cControl::Message* msg) {
    if (sMenu::getInstance()->mMenuMailDetail.mMenuRno[0] == 4) {
        if (mpVCtrl != nullptr) {
            if (mpVCtrl->mCurrentPos == 1) {
                setInputEvent(4u);
            }
        }
    }
    return 0;
}

u32 uGUIMailDetail::evCtrlCancel(cControl::Message* msg) {
    if (sMenu::getInstance()->mMenuMailDetail.mMenuRno[0] == 4) {
        setInputEvent(5u);
    }
    return 0;
}

void uGUIMailDetail::evAdjCursor() {
    static_cast<sGUIExt*>(sGUI::getInstance())->clearPointerGuideMsg();
    // workaround
    if (mpDetail != nullptr) {
        *(reinterpret_cast<u8*>(mpDetail) + 0x14b0) = 0;
    }
    mItemIcon[0].setFocus(false);
    mItemIcon[1].setFocus(false);
    mItemIcon[2].setFocus(false);
    mBtnAllGet.setFocus(false);
    mBtnReply.setFocus(false);
    mBtnDelete.setFocus(false);
    if (mpItemCtrl != nullptr) {
        mpItemCtrl->mCtrlF |= cControl::CTRLF_DISABLEKEY;
    }
    if (mpBtnCtrl != nullptr) {
        mpBtnCtrl->mCtrlF |= cControl::CTRLF_DISABLEKEY;
    }
    switch (mpVCtrl != nullptr ? mpVCtrl->getCurrentPos() : 0) {
    case 0:
        setItemCursor(mpItemCtrl != nullptr ? mpItemCtrl->getCurrentPos() : 0);
        if (mpItemCtrl != nullptr) {
            mpItemCtrl->mCtrlF &= ~static_cast<u32>(cControl::CTRLF_DISABLEKEY);
        }
        break;
    case 1:
        setBtnCursor(mpBtnCtrl != nullptr ? mpBtnCtrl->getCurrentPos() : 0);
        if (mpBtnCtrl != nullptr) {
            mpBtnCtrl->mCtrlF &= ~static_cast<u32>(cControl::CTRLF_DISABLEKEY);
        }
    default:
        if (mpDetail != nullptr) {
            *(reinterpret_cast<u8*>(mpDetail) + 0x14b0) = 0;
        }
        break;
    }
}

void uGUIMailDetail::updateInit() {
    if (sMenu::getInstance()->mMenuMailDetail.mMenuRno[0] != 4) {
        return;
    }
    setMailData();
    evAdjCursor();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMailDetail::updateWait);
}

void uGUIMailDetail::kill() {
    this->uGUIBase::kill();
    if (mpDetail != nullptr) {
        mpDetail->kill();
        mpDetail = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIMailDetail::setMailData() {
    if (mIsSystemMail) {
        setObjectMessage(mObj.msg_content, static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getSysMailText(), 0, false);
        u32 count = 0;
        const CMailAttachmentList& attach = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getSysMailAttachment();
        for (u32 i = 0; i < attach.m_ItemList.length(); i++) {
            mItemIcon[count].setIconFromId(attach.m_ItemList[i]->m_unItemId);
            mItemIcon[count].setNum(attach.m_ItemList[i]->m_usNum);
            if (attach.m_ItemList[i]->m_AttachmentInfo.m_bIsReceived) {
                mItemIcon[count].setCheck(true);
            }
            count++;
            if (count >= 3) {
                return;
            }
        }
        for (u32 i = 0; i < attach.m_GPList.length(); i++) {
            mItemIcon[count].setIconFromId(0x29a8);
            mItemIcon[count].setNum(attach.m_GPList[i]->m_unNum);
            if (attach.m_GPList[i]->m_AttachmentInfo.m_bIsReceived) {
                mItemIcon[count].setCheck(true);
            }
            count++;
            if (count >= 3) {
                return;
            }
        }
        for (u32 i = 0; i < attach.m_OptionCourseList.length(); i++) {
            mItemIcon[count].setIconFromId(0x29a9);
            if (attach.m_OptionCourseList[i]->m_AttachmentInfo.m_bIsReceived) {
                mItemIcon[count].setCheck(true);
            }
            count++;
            if (count >= 3) {
                return;
            }
        }
        for (u32 i = 0; i < attach.m_LegendPawnList.length(); i++) {
            mItemIcon[count].setIconFromId(0x29ad);
            if (attach.m_LegendPawnList[i]->m_AttachmentInfo.m_bIsReceived) {
                mItemIcon[count].setCheck(true);
            }
            count++;
            if (count >= 3) {
                return;
            }
        }
    } else {
        MtString replaceWord;
        cGUIUtility::replaceNGWord(replaceWord, static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getUserMailText(), 0);
        setObjectMessage(mObj.msg_content, replaceWord.ptr(), 0, false);
    }
}

void uGUIMailDetail::updateWait() {
    if (mInst.Null_all->isVisible()) {
        mCloseBtn.update();
        for (u32 i = 0; i < ITEM_ICON_NUM; i++) {
            mItemIcon[i].update();
        }
        for (u32 i = 0; i < sMenu::getInstance()->mMenuMailDetail.getMenuNum(); i++) {
            const nMenu::MENU_PARTS& parts = sMenu::getInstance()->mMenuMailDetail.getMenuParts(i);
            s32 menuId = sMenu::getInstance()->mMenuMailDetail.getMenuId(i);
            switch (menuId) {
            case 0:
                mBtnReply.setEnable(!sMenu::getInstance()->isMaskMenu(parts));
                mBtnReply.update();
                break;
            case 1:
                mBtnAllGet.setEnable(!sMenu::getInstance()->isMaskMenu(parts));
                mBtnAllGet.update();
                break;
            case 2:
                mBtnDelete.setEnable(!sMenu::getInstance()->isMaskMenu(parts));
                mBtnDelete.update();
                break;
            }
        }
    }
    u32 dispBit = 0;
    if (mpDetail != nullptr && mpDetail->isDraw()) {
        if (static_cast<s32>(mpDetail->mRefPageDot.getDispPageNum()) > 1) {
            dispBit |= GUIDE_CHANGE_INFO;
        }
    }
    mBtnGuide.setDispBit(dispBit);
    mBtnGuide.update();
    switch (mProc) {
    case PROC_MAIN:
        updatePointerGuide();
        if (sMenu::getInstance()->mMenuMailDetail.mMenuRno[0] == cMenuMailDetail::RNO_REPLY) {
            mProc = PROC_REPLY;
            cGUIUtility::setVisible(mInst.Null_all, false);
        }
        break;
    case PROC_REPLY:
        if (sMenu::getInstance()->mMenuMailDetail.mMenuRno[0] != cMenuMailDetail::RNO_REPLY) {
            mProc = PROC_MAIN;
            cGUIUtility::setVisible(mInst.Null_all, true);
        }
        break;
    }
}

void uGUIMailDetail::updateExit() {
    end();
}

void uGUIMailDetail::moveInput() {
    if (!mReqDispUpdate) {
        if (sMenu::getInstance()->mMenuMailDetail.mMenuRno[0] == 4) {
            mCloseBtn.execute();
            if (mpCtrl == nullptr) {
                if (mpVCtrl == nullptr) {
                    if (mpItemCtrl != nullptr) {
                        mpItemCtrl->execute();
                    }
                    if (mpBtnCtrl != nullptr) {
                        mpBtnCtrl->execute();
                    }
                } else {
                    mpVCtrl->execute();
                    if (mpVCtrl == nullptr) {
                        if (mpItemCtrl != nullptr) {
                            mpItemCtrl->execute();
                        }
                        if (mpBtnCtrl != nullptr) {
                            mpBtnCtrl->execute();
                        }
                    } else {
                        if (mpVCtrl->getCurrentPos() == mpVCtrl->mOldPos) {
                            if (mpItemCtrl != nullptr) {
                                mpItemCtrl->execute();
                            }
                            if (mpBtnCtrl != nullptr) {
                                mpBtnCtrl->execute();
                            }
                        }
                    }
                }
            } else {
                mpCtrl->execute();
                if (mpVCtrl != nullptr) {
                    mpVCtrl->execute();
                    if (mpVCtrl == nullptr) {
                        if (mpItemCtrl != nullptr) {
                            mpItemCtrl->execute();
                        }
                        if (mpBtnCtrl != nullptr) {
                            mpBtnCtrl->execute();
                        }
                    } else {
                        if (mpVCtrl->getCurrentPos() == mpVCtrl->mOldPos) {
                            if (mpItemCtrl != nullptr) {
                                mpItemCtrl->execute();
                            }
                            if (mpBtnCtrl != nullptr) {
                                mpBtnCtrl->execute();
                            }
                        }
                    }
                } else {
                    if (mpItemCtrl != nullptr) {
                        mpItemCtrl->execute();
                    }
                    if (mpBtnCtrl != nullptr) {
                        mpBtnCtrl->execute();
                    }
                }
            }
        }
    } else {
        f32 mailIconFrame = uGUIMail::getMailIconFrame(mpMailInfo);
        if (mInst.fix_icon != nullptr) {
            mInst.fix_icon->setCurrentFrame(mailIconFrame, true);
        }
        setMailData();
        mReqDispUpdate = false;
        if (sMenu::getInstance()->mMenuMailDetail.mMenuRno[0] == 4) {
            mCloseBtn.execute();
            if (mpCtrl != nullptr) {
                mpCtrl->execute();
            }
            if (mpVCtrl == nullptr) {
                if (mpItemCtrl != nullptr) {
                    mpItemCtrl->execute();
                }
                if (mpBtnCtrl != nullptr) {
                    mpBtnCtrl->execute();
                }
            } else {
                mpVCtrl->execute();
                if (mpVCtrl == nullptr) {
                    if (mpItemCtrl != nullptr) {
                        mpItemCtrl->execute();
                    }
                    if (mpBtnCtrl != nullptr) {
                        mpBtnCtrl->execute();
                    }
                } else {
                    if (mpVCtrl->getCurrentPos() == mpVCtrl->mOldPos) {
                        if (mpItemCtrl != nullptr) {
                            mpItemCtrl->execute();
                        }
                        if (mpBtnCtrl != nullptr) {
                            mpBtnCtrl->execute();
                        }
                    }
                }
            }
        }
    }
}

void uGUIMailDetail::moveEvent() {
    s32 v2_0;
    sItemManager* v2_2;
    s32 v6_1;
    if (static_cast<int>(getInputEvent()) <= 67) {
        if (getInputEvent() != 4) {
            if (getInputEvent() == 5) {
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIMailDetail::updateExit);
            }
            return;
        } else {
            goto region_b0a1ca;
        }
    } else {
        switch (getInputEvent() - 68u) {
            case 0:
            {
                evAdjCursor();
                return;
            }
            case 1:
            {
                if (mpItemCtrl == nullptr) {
                    v6_1 = 0;
                    goto region_b0a225;
                } else {
                    v6_1 = mpItemCtrl->getCurrentPos();
                    goto region_b0a225;
                }
                break;
            }
            case 2:
            {
                goto region_b0a1ef;
            }
            case 3:
            {
                goto region_b0a1ca;
            }
            case 4:
            {
                v2_0 = mMouseOverId;
                v2_2 = sItemManager::getInstance();
                goto region_b0a278;
            }
            case 5:
            {
                if (mpDetail != nullptr) {
                    mpDetail->mIsDraw = false;
                }
                break;
            }
            default:
            {
                return;
            }
        }
    }
    s32 v1_0;
    if (mpItemCtrl == nullptr) {
        v1_0 = 0;
    } else {
        v1_0 = mpItemCtrl->mCurrentPos;
    }
    v2_0 = v1_0;
    v2_2 = sItemManager::getInstance();
    region_b0a278:;
    rItemList::rItemParam* t0;
    t0 = v2_2->getItemParam(mItemIcon[v2_0].getItemId());
    if (t0 != nullptr) {
        if (mpDetail != nullptr) {
            mpDetail->setItemParam(static_cast<cItemParam*>(nullptr), t0, nCharacterData::EQUIP_SLOT_TYPE_START);
            mpDetail->mIsDraw = true;
            mpDetail->reqRefresh();
        }
    }
    return;
    region_b0a1ca:;
    evAdjCursor();
    if (mpVCtrl != nullptr) {
        if (mpVCtrl->mCurrentPos != 1) {
            return;
        }
    } else {
        return;
    }
    region_b0a1ef:;
    s32 v5_3;
    if (mpBtnCtrl == nullptr) {
        v5_3 = 0;
    } else {
        v5_3 = mpBtnCtrl->getCurrentPos();
    }
    setBtnCursor(v5_3);
    return;
    region_b0a225:;
    setItemCursor(v6_1);
}

void uGUIMailDetail::setItemCursor(s32 point) {
    static_cast<sGUIExt*>(sGUI::getInstance())->clearPointerGuideMsg();
    if (mpDetail != nullptr) {
        mpDetail->mIsDraw = false;
    }
    if (point != 0) {
        (&mItemIcon[0])->setFocus(false);
        if (point == 1) {
            (&mItemIcon[1])->setFocus(true);
            rItemList::rItemParam* t2 = sItemManager::getInstance()->getItemParam(mItemIcon[1].getItemId());
            if (t2 != nullptr) {
                if (mpDetail == nullptr) {
                    sGUI* t3 = sGUI::getInstance();
                    static_cast<sGUIExt*>(t3)->setPointerGuideMsg(t2->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                    if (point == 2) {
                        (&mItemIcon[2])->setFocus(true);
                        rItemList::rItemParam* t4 = sItemManager::getInstance()->getItemParam(mItemIcon[2].getItemId());
                        if (t4 != nullptr) {
                            if (mpDetail == nullptr) {
                                sGUI* t5 = sGUI::getInstance();
                                static_cast<sGUIExt*>(t5)->setPointerGuideMsg(t4->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                            } else {
                                mpDetail->setItemParam(static_cast<cItemParam*>(nullptr), t4, nCharacterData::EQUIP_SLOT_TYPE_START);
                                mpDetail->mIsDraw = true;
                                mpDetail->reqRefresh();
                                sGUI* t5 = sGUI::getInstance();
                                static_cast<sGUIExt*>(t5)->setPointerGuideMsg(t4->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                            }
                        }
                    } else {
                        (&mItemIcon[2])->setFocus(false);
                    }
                } else {
                    mpDetail->setItemParam(static_cast<cItemParam*>(nullptr), t2, nCharacterData::EQUIP_SLOT_TYPE_START);
                    mpDetail->mIsDraw = true;
                    mpDetail->reqRefresh();
                    sGUI* t3 = sGUI::getInstance();
                    static_cast<sGUIExt*>(t3)->setPointerGuideMsg(t2->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                    if (point == 2) {
                        (&mItemIcon[2])->setFocus(true);
                        rItemList::rItemParam* t4 = sItemManager::getInstance()->getItemParam(mItemIcon[2].getItemId());
                        if (t4 != nullptr) {
                            if (mpDetail == nullptr) {
                                sGUI* t5 = sGUI::getInstance();
                                static_cast<sGUIExt*>(t5)->setPointerGuideMsg(t4->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                            } else {
                                mpDetail->setItemParam(static_cast<cItemParam*>(nullptr), t4, nCharacterData::EQUIP_SLOT_TYPE_START);
                                mpDetail->mIsDraw = true;
                                mpDetail->reqRefresh();
                                sGUI* t5 = sGUI::getInstance();
                                static_cast<sGUIExt*>(t5)->setPointerGuideMsg(t4->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                            }
                        }
                    } else {
                        (&mItemIcon[2])->setFocus(false);
                    }
                }
            } else {
                (&mItemIcon[2])->setFocus(false);
            }
        } else {
            (&mItemIcon[1])->setFocus(false);
            if (point == 2) {
                (&mItemIcon[2])->setFocus(true);
                rItemList::rItemParam* t4 = sItemManager::getInstance()->getItemParam(mItemIcon[2].getItemId());
                if (t4 != nullptr) {
                    if (mpDetail == nullptr) {
                        sGUI* t5 = sGUI::getInstance();
                        static_cast<sGUIExt*>(t5)->setPointerGuideMsg(t4->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                    } else {
                        mpDetail->setItemParam(static_cast<cItemParam*>(nullptr), t4, nCharacterData::EQUIP_SLOT_TYPE_START);
                        mpDetail->mIsDraw = true;
                        mpDetail->reqRefresh();
                        sGUI* t5 = sGUI::getInstance();
                        static_cast<sGUIExt*>(t5)->setPointerGuideMsg(t4->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                    }
                }
            } else {
                (&mItemIcon[2])->setFocus(false);
            }
        }
    } else {
        (&mItemIcon[0])->setFocus(true);
        rItemList::rItemParam* t0 = sItemManager::getInstance()->getItemParam(mItemIcon[0].getItemId());
        if (t0 != nullptr) {
            if (mpDetail == nullptr) {
                sGUI* t1 = sGUI::getInstance();
                static_cast<sGUIExt*>(t1)->setPointerGuideMsg(t0->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                if (point != 1) {
                    (&mItemIcon[1])->setFocus(false);
                    if (point == 2) {
                        (&mItemIcon[2])->setFocus(true);
                        rItemList::rItemParam* t4 = sItemManager::getInstance()->getItemParam(mItemIcon[2].getItemId());
                        if (t4 != nullptr) {
                            if (mpDetail == nullptr) {
                                sGUI* t5 = sGUI::getInstance();
                                static_cast<sGUIExt*>(t5)->setPointerGuideMsg(t4->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                            } else {
                                mpDetail->setItemParam(static_cast<cItemParam*>(nullptr), t4, nCharacterData::EQUIP_SLOT_TYPE_START);
                                mpDetail->mIsDraw = true;
                                mpDetail->reqRefresh();
                                sGUI* t5 = sGUI::getInstance();
                                static_cast<sGUIExt*>(t5)->setPointerGuideMsg(t4->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                            }
                        }
                    } else {
                        (&mItemIcon[2])->setFocus(false);
                    }
                } else {
                    (&mItemIcon[1])->setFocus(true);
                    rItemList::rItemParam* t2 = sItemManager::getInstance()->getItemParam(mItemIcon[1].getItemId());
                    if (t2 != nullptr) {
                        if (mpDetail == nullptr) {
                            sGUI* t3 = sGUI::getInstance();
                            static_cast<sGUIExt*>(t3)->setPointerGuideMsg(t2->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                            if (point == 2) {
                                (&mItemIcon[2])->setFocus(true);
                                rItemList::rItemParam* t4 = sItemManager::getInstance()->getItemParam(mItemIcon[2].getItemId());
                                if (t4 != nullptr) {
                                    if (mpDetail == nullptr) {
                                        sGUI* t5 = sGUI::getInstance();
                                        static_cast<sGUIExt*>(t5)->setPointerGuideMsg(t4->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                                    } else {
                                        mpDetail->setItemParam(static_cast<cItemParam*>(nullptr), t4, nCharacterData::EQUIP_SLOT_TYPE_START);
                                        mpDetail->mIsDraw = true;
                                        mpDetail->reqRefresh();
                                        sGUI* t5 = sGUI::getInstance();
                                        static_cast<sGUIExt*>(t5)->setPointerGuideMsg(t4->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                                    }
                                }
                            } else {
                                (&mItemIcon[2])->setFocus(false);
                            }
                        } else {
                            mpDetail->setItemParam(static_cast<cItemParam*>(nullptr), t2, nCharacterData::EQUIP_SLOT_TYPE_START);
                            mpDetail->mIsDraw = true;
                            mpDetail->reqRefresh();
                            sGUI* t3 = sGUI::getInstance();
                            static_cast<sGUIExt*>(t3)->setPointerGuideMsg(t2->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                            if (point == 2) {
                                (&mItemIcon[2])->setFocus(true);
                                rItemList::rItemParam* t4 = sItemManager::getInstance()->getItemParam(mItemIcon[2].getItemId());
                                if (t4 != nullptr) {
                                    if (mpDetail == nullptr) {
                                        sGUI* t5 = sGUI::getInstance();
                                        static_cast<sGUIExt*>(t5)->setPointerGuideMsg(t4->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                                    } else {
                                        mpDetail->setItemParam(static_cast<cItemParam*>(nullptr), t4, nCharacterData::EQUIP_SLOT_TYPE_START);
                                        mpDetail->mIsDraw = true;
                                        mpDetail->reqRefresh();
                                        sGUI* t5 = sGUI::getInstance();
                                        static_cast<sGUIExt*>(t5)->setPointerGuideMsg(t4->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                                    }
                                }
                            } else {
                                (&mItemIcon[2])->setFocus(false);
                            }
                        }
                    } else {
                        (&mItemIcon[2])->setFocus(false);
                    }
                }
            } else {
                mpDetail->setItemParam(static_cast<cItemParam*>(nullptr), t0, nCharacterData::EQUIP_SLOT_TYPE_START);
                mpDetail->mIsDraw = true;
                mpDetail->reqRefresh();
                sGUI* t1 = sGUI::getInstance();
                static_cast<sGUIExt*>(t1)->setPointerGuideMsg(t0->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                if (point == 1) {
                    (&mItemIcon[1])->setFocus(true);
                    rItemList::rItemParam* t2 = sItemManager::getInstance()->getItemParam(mItemIcon[1].getItemId());
                    if (t2 != nullptr) {
                        if (mpDetail == nullptr) {
                            sGUI* t3 = sGUI::getInstance();
                            static_cast<sGUIExt*>(t3)->setPointerGuideMsg(t2->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                            if (point == 2) {
                                (&mItemIcon[2])->setFocus(true);
                                rItemList::rItemParam* t4 = sItemManager::getInstance()->getItemParam(mItemIcon[2].getItemId());
                                if (t4 != nullptr) {
                                    if (mpDetail == nullptr) {
                                        sGUI* t5 = sGUI::getInstance();
                                        static_cast<sGUIExt*>(t5)->setPointerGuideMsg(t4->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                                    } else {
                                        mpDetail->setItemParam(static_cast<cItemParam*>(nullptr), t4, nCharacterData::EQUIP_SLOT_TYPE_START);
                                        mpDetail->mIsDraw = true;
                                        mpDetail->reqRefresh();
                                        sGUI* t5 = sGUI::getInstance();
                                        static_cast<sGUIExt*>(t5)->setPointerGuideMsg(t4->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                                    }
                                }
                            } else {
                                (&mItemIcon[2])->setFocus(false);
                            }
                        } else {
                            mpDetail->setItemParam(static_cast<cItemParam*>(nullptr), t2, nCharacterData::EQUIP_SLOT_TYPE_START);
                            mpDetail->mIsDraw = true;
                            mpDetail->reqRefresh();
                            sGUI* t3 = sGUI::getInstance();
                            static_cast<sGUIExt*>(t3)->setPointerGuideMsg(t2->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                            if (point == 2) {
                                (&mItemIcon[2])->setFocus(true);
                                rItemList::rItemParam* t4 = sItemManager::getInstance()->getItemParam(mItemIcon[2].getItemId());
                                if (t4 != nullptr) {
                                    if (mpDetail == nullptr) {
                                        sGUI* t5 = sGUI::getInstance();
                                        static_cast<sGUIExt*>(t5)->setPointerGuideMsg(t4->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                                    } else {
                                        mpDetail->setItemParam(static_cast<cItemParam*>(nullptr), t4, nCharacterData::EQUIP_SLOT_TYPE_START);
                                        mpDetail->mIsDraw = true;
                                        mpDetail->reqRefresh();
                                        sGUI* t5 = sGUI::getInstance();
                                        static_cast<sGUIExt*>(t5)->setPointerGuideMsg(t4->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                                    }
                                }
                            } else {
                                (&mItemIcon[2])->setFocus(false);
                            }
                        }
                    } else {
                        (&mItemIcon[2])->setFocus(false);
                    }
                } else {
                    (&mItemIcon[1])->setFocus(false);
                    if (point == 2) {
                        (&mItemIcon[2])->setFocus(true);
                        rItemList::rItemParam* t4 = sItemManager::getInstance()->getItemParam(mItemIcon[2].getItemId());
                        if (t4 != nullptr) {
                            if (mpDetail == nullptr) {
                                sGUI* t5 = sGUI::getInstance();
                                static_cast<sGUIExt*>(t5)->setPointerGuideMsg(t4->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                            } else {
                                mpDetail->setItemParam(static_cast<cItemParam*>(nullptr), t4, nCharacterData::EQUIP_SLOT_TYPE_START);
                                mpDetail->mIsDraw = true;
                                mpDetail->reqRefresh();
                                sGUI* t5 = sGUI::getInstance();
                                static_cast<sGUIExt*>(t5)->setPointerGuideMsg(t4->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                            }
                        }
                    } else {
                        (&mItemIcon[2])->setFocus(false);
                    }
                }
            }
        } else {
            (&mItemIcon[1])->setFocus(false);
            if (point == 2) {
                (&mItemIcon[2])->setFocus(true);
                rItemList::rItemParam* t4 = sItemManager::getInstance()->getItemParam(mItemIcon[2].getItemId());
                if (t4 != nullptr) {
                    if (mpDetail == nullptr) {
                        sGUI* t5 = sGUI::getInstance();
                        static_cast<sGUIExt*>(t5)->setPointerGuideMsg(t4->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                    } else {
                        mpDetail->setItemParam(static_cast<cItemParam*>(nullptr), t4, nCharacterData::EQUIP_SLOT_TYPE_START);
                        mpDetail->mIsDraw = true;
                        mpDetail->reqRefresh();
                        sGUI* t5 = sGUI::getInstance();
                        static_cast<sGUIExt*>(t5)->setPointerGuideMsg(t4->getItemName(), 1u, false, nKeyCustom::KEY_CUSTOM_NOTHING);
                    }
                }
            } else {
                (&mItemIcon[2])->setFocus(false);
            }
        }
    }
}

void uGUIMailDetail::setBtnCursor(s32 point) {
    mBtnAllGet.setFocus(false);
    mBtnReply.setFocus(false);
    mBtnDelete.setFocus(false);
    if (point >= 0) {
        switch (getBtnType(point)) {
        case BTN_ITEM_GET:
            mBtnAllGet.setFocus(true);
            break;
        case BTN_REPLY:
            mBtnReply.setFocus(true);
            break;
        case BTN_DELETE:
            mBtnDelete.setFocus(true);
            break;
        }
    }
}

s32 uGUIMailDetail::getSMenuCursorY() {
    if (mpVCtrl != nullptr && mpVCtrl->getCurrentPos() == V_CURSOR_BTN) {
        switch (getBtnType(mpBtnCtrl != nullptr ? mpBtnCtrl->getCurrentPos() : 0)) {
        case BTN_ITEM_GET:
            return sMenu::getInstance()->mMenuMailDetail.getConvertCursorIdx(1);
        case BTN_REPLY:
            return sMenu::getInstance()->mMenuMailDetail.getConvertCursorIdx(0);
        case BTN_DELETE:
            return sMenu::getInstance()->mMenuMailDetail.getConvertCursorIdx(2);
        }
    }
    return DISABLE_IDX;
}

const MtDTI& uGUIMailDetail::getDTI() const {
    return uGUIMailDetail::DTI;
}


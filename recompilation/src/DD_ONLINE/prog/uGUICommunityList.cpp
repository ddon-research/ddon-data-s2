// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include "uGUICommunityList.h"
#include "Protocol/PacketData/Clan.h"
#include "Protocol/PacketData/Community.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cMenuBase.h"
#include "cMenuSupport.h"
#include "cNetGameServer.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nCharacterData.h"
#include "nMenu.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sMenu.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUICommunityList::getDTI() const {
    return uGUICommunityList::DTI;
}

void* uGUICommunityList::operator new(size_t sz, u32 align) {
    return uGUICommunityList::getAllocator()->memAlloc(sz, align, uGUICommunityList::DTI.getID());
}

__attribute__((noinline)) uGUICommunityList::~uGUICommunityList() {
    // Approximate from the ELF
    if (!mClearFlag) {
        static_cast<sGUIExt*>(sGUI::getInstance())->mpGUICommunityList = nullptr;
    }
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGMDComList != nullptr) {
        mpGMDComList->release();
        mpGMDComList = nullptr;
    }
    if (mTabData.mLength != 0) {
        u32 v0_0 = mTabData.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mTabData.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mTabData.mpArray[i0_3];
                v1_0 = mTabData.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mTabData.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mTabData.mpArray));
    }
    mTabData.mpArray = nullptr;
    mTabData.mBufsiz = 0;
    mTabData.mLength = 0;
}

bool uGUICommunityList::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_COMMUNITY_GUI"), 129u, 1432718118l))) == nullptr)) {
        return false;
    }
    if ((mpGMDComList == nullptr) && ((mpGMDComList = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_COMMUNITYLIST_RES_GMD"), 129u, 0l))) == nullptr)) {
        return false;
    }
    return true;
}

__attribute__((weak)) void uGUICommunityList::setup() {
    DDON_STUB("uGUICommunityList::setup")
    /* stub */
}

void uGUICommunityList::kill() {
    this->uGUIBase::kill();
    static_cast<sGUIExt*>(sGUI::getInstance())->mpGUICommunityList = nullptr;
    mClearFlag = true;
}

void uGUICommunityList::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

void uGUICommunityList::moveInput() {
    // Approximate from the ELF
    MtObject* t0 = mTabData.mpArray[static_cast<unsigned int>(mTabPos)];
    if (mRoNo == 1) {
        if (static_cast<cTabData*>(t0)->getMyMenu()->mBusyFlag) {
            return;
        } else {
            mCloseBtn.execute();
            static_cast<cTabData*>(t0)->mScrollList.executeCtrl();
        }
    } else {
        if (mRoNo == 0) {
            if (!static_cast<cTabData*>(t0)->getMyMenu()->mBusyFlag) {
                if (static_cast<cTabData*>(t0)->isMenuListCompListup()) {
                    setInputEvent(73u);
                    return;
                } else {
                    const MtDTI& t2 = t0->getDTI();
                    MT_CTSTR v0_1 = uGUICommunityList::cTabDataActiveList::DTI.mName;
                    for (const MtDTI* v0_0 = &t2;;) {
                        if (v0_1 != v0_0->mName) {
                            if (v0_0->mpParent == nullptr) {
                                return;
                            } else {
                                v0_0 = v0_0->mpParent;
                            }
                        } else {
                            break;
                        }
                    }
                }
            } else {
                return;
            }
        } else {
            return;
        }
    }
    if (mpTabCtrl != nullptr) {
        mpTabCtrl->execute();
    }
}

void uGUICommunityList::moveEvent() {
    // Approximate from the ELF
    s32 v5_0;
    if (!static_cast<cTabData*>(mTabData.mpArray[static_cast<unsigned int>(mTabPos)])->mScrollList.moveEvent()) {
        switch (getInputEvent() - 67u) {
            case 0:
            {
                s32 v2_0 = mTabPos;
                mOldTabPos = v2_0;
                if (mpTabCtrl == nullptr) {
                    if (v2_0 == v2_0) {
                        return;
                    } else {
                        mRoNo = 0;
                        mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(v2_0), true, true);
                        return;
                    }
                } else {
                    s32 v2_1 = mpTabCtrl->getCurrentPos();
                    u32 v2_2 = mModeBit;
                    unsigned int i2_3 = 0;
                    unsigned int i2_4 = 0;
                    unsigned int v3_0;
                    for (;;) {
                        if (((static_cast<unsigned long>(v2_2) >> static_cast<unsigned long>(i2_3 & 31u)) & 1ul) != 0) {
                            if (v2_1 == static_cast<int>(i2_4)) {
                                mTabPos = static_cast<s32>(i2_3);
                                if (v2_0 != static_cast<int>(i2_3)) {
                                    mRoNo = 0;
                                    mTab.uGUIBase::cReferenceUITab::setFocus(i2_3, true, true);
                                }
                                return;
                            } else {
                                v3_0 = i2_4 + 1u;
                            }
                        } else {
                            v3_0 = i2_4;
                        }
                        if ((i2_3 + 1u) <= 31u) {
                            i2_3 += 1u;
                            i2_4 = v3_0;
                        } else {
                            break;
                        }
                    }
                    v5_0 = v2_0;
                }
                break;
            }
            case 1:
            {
                s32 v0_0 = mTabPos;
                mOldTabPos = v0_0;
                if (mpTabCtrl == nullptr) {
                    if (v0_0 == v0_0) {
                        return;
                    } else {
                        mRoNo = 0;
                        mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(v0_0), true, true);
                        return;
                    }
                } else {
                    s32 v0_1 = mpTabCtrl->getCurrentPos();
                    u32 v0_2 = mModeBit;
                    unsigned int i0_3 = 0;
                    unsigned int i0_4 = 0;
                    unsigned int v1_0;
                    for (;;) {
                        if (((static_cast<unsigned long>(v0_2) >> static_cast<unsigned long>(i0_3 & 31u)) & 1ul) != 0) {
                            if (v0_1 == static_cast<int>(i0_4)) {
                                mTabPos = static_cast<s32>(i0_3);
                                if (v0_0 != static_cast<int>(i0_3)) {
                                    mRoNo = 0;
                                    mTab.uGUIBase::cReferenceUITab::setFocus(i0_3, true, true);
                                }
                                return;
                            } else {
                                v1_0 = i0_4 + 1u;
                            }
                        } else {
                            v1_0 = i0_4;
                        }
                        if ((i0_3 + 1u) <= 31u) {
                            i0_3 += 1u;
                            i0_4 = v1_0;
                        } else {
                            v5_0 = v0_0;
                            break;
                        }
                    }
                }
                break;
            }
            case 3:
            {
                setDispMode(!mDispMode);
                return;
            }
            case 6:
            {
                mRoNo = 1;
                evCtrlTabCommon();
                return;
            }
            default:
            {
                return;
            }
        }
    } else {
        return;
    }
    if (v5_0 != v5_0) {
        mRoNo = 0;
        mTab.uGUIBase::cReferenceUITab::setFocus(static_cast<u32>(v5_0), true, true);
    }
}

u32 uGUICommunityList::evCtrlTabLeft(cControl::Message* msg) {
    setInputEvent(67u);
    return 0;
}

u32 uGUICommunityList::evCtrlTabRight(cControl::Message* msg) {
    setInputEvent(68u);
    return 0;
}

__attribute__((weak)) void uGUICommunityList::evCtrlTabCommon() {
    DDON_STUB("uGUICommunityList::evCtrlTabCommon")
    /* stub */
}

u32 uGUICommunityList::evCtrlDispModeChange(cControl::Message* msg) {
    if (mRoNo == 1) {
        setInputEvent(70u);
    }
    return 0;
}

__attribute__((weak)) void uGUICommunityList::setDispMode(bool mode) {
    DDON_STUB("uGUICommunityList::setDispMode")
    /* stub */
}

u32 uGUICommunityList::evCtrlDecide(cControl::Message* msg) {
    if (mRoNo == 1) {
        setInputEvent(4u);
    }
    return 0;
}

u32 uGUICommunityList::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(5u);
    return 0;
}

void uGUICommunityList::createDisplay() {
    // Approximate from the ELF
    cGUIInstance* t0 = getInstance(221u, false);
    u32 t1 = mTabNum;
    mTab.setup(static_cast<uGUIBase*>(this), t0, t1, getTabWidth(2u, 3u), uGUIBase::cReferenceUITab::ALIGN_CENTER);
    mGuide.setup(static_cast<uGUIBase*>(this), getInstance(224u, false), 0.0f);
    mGuide.addGuide(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE_CHANGE_INFO_RU);
    cGUIInstance* v0_10 = getInstance(213u, false);
    cGUIInstance* pScrInstParent = v0_10->getParent();
    for (unsigned int i0_11 = 1; i0_11 != 15; i0_11 += 1u) {
        cGUIInstance* t2 = duplicateInstance(v0_10);
        pScrInstParent->addChild(t2);
        cGUIInstNull* pScrInst = static_cast<cGUIInstNull*>(v0_10);
        static_cast<cGUIInstNull*>(t2)->setPositionY(pScrInst->mPosition.y + (24.0f * static_cast<float>(i0_11)));
    }
    mCloseBtn.setup(static_cast<uGUIBase*>(this), getInstance(223u, false), static_cast<cReferenceUICloseBtn::CloseFunc>(&::uGUICommunityList::evCtrlCancel));
}

__attribute__((weak)) void uGUICommunityList::createTabData() {
    DDON_STUB("uGUICommunityList::createTabData")
    /* stub */
}

__attribute__((weak)) void uGUICommunityList::initScrollList(uGUICommunityList::cTabData* pTabData) {
    DDON_STUB("uGUICommunityList::initScrollList")
    /* stub */
}

__attribute__((weak)) void uGUICommunityList::updateScrollList(uGUICommunityList::cTabData* pTabData) {
    DDON_STUB("uGUICommunityList::updateScrollList")
    /* stub */
}

__attribute__((weak)) void uGUICommunityList::updateScrollListDisp(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    DDON_STUB("uGUICommunityList::updateScrollListDisp")
    /* stub */
}

void uGUICommunityList::updateScrollListHide(uGUIBase::cScrollListItemBase* pDispItem) {
    if (pDispItem == nullptr) {
        return;
    }
    cScrollDispList* pdisp = static_cast<cScrollDispList*>(pDispItem);
    if (pdisp->mpInstance == nullptr) {
        return;
    }
    pdisp->mpInstance->setVisible(false);
    pdisp->mpInstance->setExecute(false);
}

__attribute__((weak)) void uGUICommunityList::createCtrl() {
    DDON_STUB("uGUICommunityList::createCtrl")
    /* stub */
}

void uGUICommunityList::setFixedMessage() {
    // Approximate from the ELF
    MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(getMessageRes(), 11u);
    setWindowTitle(6u, 9u, 10u, t0, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(getMessageRes(), 12u));
    if ((mModeBit & 1u) != 0) {
        mTab.setTabMessage(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(getMessageRes(), 13u));
        if ((mModeBit & 2u) != 0) {
            mTab.setTabMessage(1u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(getMessageRes(), 14u));
            if ((mModeBit & 4u) != 0) {
                mTab.setTabMessage(2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(getMessageRes(), 15u));
                if ((mModeBit & 8u) != 0) {
                    mTab.setTabMessage(3u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(getMessageRes(), 0u));
                }
            } else {
                if ((mModeBit & 8u) != 0) {
                    mTab.setTabMessage(2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(getMessageRes(), 0u));
                }
            }
        } else {
            if ((mModeBit & 4u) != 0) {
                mTab.setTabMessage(1u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(getMessageRes(), 15u));
                if ((mModeBit & 8u) != 0) {
                    mTab.setTabMessage(2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(getMessageRes(), 0u));
                }
            } else {
                if ((mModeBit & 8u) != 0) {
                    mTab.setTabMessage(1u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(getMessageRes(), 0u));
                }
            }
        }
    } else {
        if ((mModeBit & 2u) != 0) {
            mTab.setTabMessage(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(getMessageRes(), 14u));
            if ((mModeBit & 4u) != 0) {
                mTab.setTabMessage(1u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(getMessageRes(), 15u));
                if ((mModeBit & 8u) != 0) {
                    mTab.setTabMessage(2u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(getMessageRes(), 0u));
                }
            } else {
                if ((mModeBit & 8u) != 0) {
                    mTab.setTabMessage(1u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(getMessageRes(), 0u));
                }
            }
        } else {
            if ((mModeBit & 4u) != 0) {
                mTab.setTabMessage(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(getMessageRes(), 15u));
                if ((mModeBit & 8u) != 0) {
                    mTab.setTabMessage(1u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(getMessageRes(), 0u));
                }
            } else {
                if ((mModeBit & 8u) != 0) {
                    mTab.setTabMessage(0u, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(getMessageRes(), 0u));
                }
            }
        }
    }
}

s32 uGUICommunityList::getSMenuCursorX() {
    return static_cast<cTabData*>(mTabData.mpArray[static_cast<unsigned int>(mTabPos)])->getSMenuCursorX();
}

s32 uGUICommunityList::getSMenuCursorY() {
    return static_cast<cTabData*>(mTabData.mpArray[static_cast<unsigned int>(mTabPos)])->getSMenuCursorY();
}

void uGUICommunityList::loop() {
    MtObject* t0 = mTabData.mpArray[static_cast<unsigned int>(mTabPos)];
    mCloseBtn.uGUIBase::cReferenceUICloseBtn::update();
    if (mRoNo <= 1u) {
        nMenu::MENU_RET t2 = static_cast<cTabData*>(t0)->move();
        if (t2 != nMenu::MENU_RET_SUCCESS) {
            if (t2 != nMenu::MENU_RET_EXIT) {
                if (t2 == nMenu::MENU_RET_CANCEL) {
                    mExEndType = 1;
                    end();
                    mRoNo = 2;
                } else {
                    if (mReqClose) {
                        end();
                        mRoNo = 2;
                    } else {
                        if (static_cast<cTabData*>(t0)->getRemakeListFlag()) {
                            mRoNo = 0;
                        }
                    }
                }
            } else {
                end();
                mRoNo = 2;
            }
        } else {
            mExEndType = 2;
            end();
            mRoNo = 2;
        }
    }
}

__attribute__((weak)) MtObject* uGUICommunityList::MyDTI::newInstance() const {
    DDON_STUB("uGUICommunityList::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUICommunityList::cTabData::getDTI() const {
    return uGUICommunityList::cTabData::DTI;
}

uGUICommunityList::cTabData::cTabData() {
    DDON_STUB("uGUICommunityList::cTabData::cTabData")
    /* stub */
}

__attribute__((noinline)) uGUICommunityList::cTabData::~cTabData() {
    // Approximate from the ELF
    if (mDataArray.mLength != 0) {
        u32 v0_0 = mDataArray.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mDataArray.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mDataArray.mpArray[i0_3];
                v1_0 = mDataArray.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mDataArray.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mDataArray.mpArray));
    }
    mDataArray.mpArray = nullptr;
    mDataArray.mBufsiz = 0;
    mDataArray.mLength = 0;
}

__attribute__((weak)) void uGUICommunityList::cTabData::init() {
}

nMenu::MENU_RET uGUICommunityList::cTabData::move() {
    mScrollList.uGUIBase::cScrollList::update(getOwner()->getDeltaTime());
    if (mScrollList.mInfoArray.mLength == 0) {
        static_cast<sGUIExt*>(sGUI::getInstance())->hidePointer(getOwner()->getBasePointerPriority());
    }
    return nMenu::MENU_RET_CONTINUE;
}

u32 uGUICommunityList::cTabData::getDispDataNum() {
    return 15;
}

u32 uGUICommunityList::cTabData::getMakeArrayDataNum() {
    return 15;
}

void uGUICommunityList::cTabData::updateScrollList() {
    mpOwner->updateScrollList(this);
}

void uGUICommunityList::cTabData::copyExecuteFlag() {
    // Approximate from the ELF
    if (mDataArray.mLength != 0) {
        unsigned int i0_3 = 0;
        MtObject* * v1_1;
        cGUIInstNull* v1_4;
        for (;;) {
            if (static_cast<cTabDataInData*>(mDataArray.mpArray[i0_3])->mpInst == nullptr) {
                v1_1 = mDataArray.mpArray;
                v1_4 = nullptr;
            } else {
                static_cast<cTabDataInData*>(mDataArray.mpArray[i0_3])->mpInst->setExecuteTree(true);
                v1_1 = mDataArray.mpArray;
                v1_4 = static_cast<cTabDataInData*>(mDataArray.mpArray[i0_3])->mpInst;
            }
            cGUIUtility::copyParameter(static_cast<cGUIInstance*>(v1_4), reinterpret_cast<cGUIInstance*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*v1_1) + 16)), 3);
            if ((i0_3 + 1u) < mDataArray.mLength) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

__attribute__((weak)) void uGUICommunityList::cTabData::createData(u32 tabIndex) {
    DDON_STUB("uGUICommunityList::cTabData::createData")
    /* stub */
}

void uGUICommunityList::cTabData::linkInstancePointer(u32 DataPos, cGUIInstNull* pInst) {
    static_cast<uGUICommunityList::cTabDataInData*>(mDataArray.mpArray[DataPos])->setInstancePointer(pInst);
}

void uGUICommunityList::cTabData::referenceSetup() {
    u32 i = 0;
    if (mDataArray.mLength != 0) {
        do {
            static_cast<cTabDataInData*>(mDataArray.mpArray[i])->mOnlineStatusIcon.setup(static_cast<uGUIBase*>(static_cast<cTabDataInData*>(mDataArray.mpArray[i])->mpOwner), static_cast<cTabDataInData*>(mDataArray.mpArray[i])->mpInstFixIcon);
            i += 1u;
        } while (i < mDataArray.mLength);
    }
}

bool uGUICommunityList::cTabData::isMenuListCompListup() {
    return false;
}

s32 uGUICommunityList::cTabData::getSMenuCursorX() {
    return 0;
}

s32 uGUICommunityList::cTabData::getSMenuCursorY() {
    if (mScrollList.mpVCtrl != nullptr) {
        return mScrollList.mpVCtrl->getCurrentPos();
    } else {
        return 0;
    }
}

bool uGUICommunityList::cTabData::getRemakeListFlag() {
    return false;
}

cMenuBase* uGUICommunityList::cTabData::getMyMenu() {
    return &(sMenu::mpInstance)->mMenuFriendList;
}

u32 uGUICommunityList::cTabData::getListCount() {
    return 0;
}

u32 uGUICommunityList::cTabData::getListIndex(u32 index) {
    return 0;
}

s32 uGUICommunityList::cTabData::getListType(u32 index) {
    return 0;
}

inline uGUICommunityList::cTabData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICommunityList::cTabData::MyDTI uGUICommunityList::cTabData::DTI("uGUICommunityList::cTabData", &::MtObject::DTI, 2320ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUICommunityList::cTabData::MyDTI::newInstance() const {
    DDON_STUB("uGUICommunityList::cTabData::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUICommunityList::cTabDataInData::getDTI() const {
    return uGUICommunityList::cTabDataInData::DTI;
}

__attribute__((weak)) void uGUICommunityList::cTabDataInData::setInstancePointer(cGUIInstNull* pInst) {
    // Approximate from the ELF
    mpInst = pInst;
    if (pInst->mDuplicateId != 0xFFFFFFFFu) {
        mpInstMesList00 = pInst->getDuplicateInstanceFromId(11u);
        mpInstFixIcon = pInst->getDuplicateInstanceFromId(294u);
        mpObjMouseOver = mpOwner->getObjectFromId(mpInstMesList00, 41u);
        cGUIObject* t0 = mpOwner->getObjectFromId(mpInstMesList00, 40u);
        if (t0 != nullptr) {
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 296) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 296)) & 247;
        }
    } else {
        mpInstMesList00 = pInst->getInstanceFromId(11u);
        mpInstFixIcon = pInst->getInstanceFromId(294u);
        mpObjMouseOver = mpOwner->getObjectFromId(mpInstMesList00, 41u);
        cGUIObject* t0 = mpOwner->getObjectFromId(mpInstMesList00, 40u);
        if (t0 != nullptr) {
            *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 296) = (*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 296)) & 247;
        }
    }
}

__attribute__((weak)) void uGUICommunityList::cTabDataInData::reflectMessage() {
    DDON_STUB("uGUICommunityList::cTabDataInData::reflectMessage")
    /* stub */
}

void uGUICommunityList::cTabDataInData::reflectIcon() {
    if (mpInst->mDuplicateId != 0xFFFFFFFFu) {
        cGUIInstance* t0 = mpInst->getDuplicateInstanceFromId(227u);
        if (t0 != nullptr) {
            t0->setVisible(mIsFavorite);
        }
        mOnlineStatusIcon.setOnlineStatus(mOnlineStatus);
    } else {
        cGUIInstance* t1 = mpInst->getInstanceFromId(227u);
        if (t1 != nullptr) {
            t1->setVisible(mIsFavorite);
        }
        mOnlineStatusIcon.setOnlineStatus(mOnlineStatus);
    }
}

void uGUICommunityList::cTabDataInData::switchCommentUnion(bool IsComment) {
    // Approximate from the ELF
    if (mpInstMesList00 == nullptr) {
        return;
    }
    if ((mDispPattern - 1u) <= 1u) {
        cGUIObject* t0 = mpOwner->getObjectFromId(mpInstMesList00, 40u);
        if (t0 != nullptr) {
            t0->setVisible(IsComment);
        }
    } else {
        if (mLv != 0) {
            cGUIObject* t1 = mpOwner->getObjectFromId(mpInstMesList00, 23u);
            if (t1 != nullptr) {
                t1->setVisible(!IsComment);
                cGUIObject* t2 = mpOwner->getObjectFromId(mpInstMesList00, 26u);
                if (t2 != nullptr) {
                    t2->setVisible(!IsComment);
                    cGUIObject* t3 = mpOwner->getObjectFromId(mpInstMesList00, 40u);
                    if (t3 != nullptr) {
                        t3->setVisible(IsComment);
                    }
                    if (static_cast<unsigned int>(mAddInfo - 1) <= 1) {
                        cGUIObject* t4 = mpOwner->getObjectFromId(mpInstMesList00, 38u);
                        if (t4 != nullptr) {
                            t4->setVisible(!IsComment);
                        }
                    }
                } else {
                    cGUIObject* t3 = mpOwner->getObjectFromId(mpInstMesList00, 40u);
                    if (t3 != nullptr) {
                        t3->setVisible(IsComment);
                    }
                    if (static_cast<unsigned int>(mAddInfo - 1) <= 1) {
                        cGUIObject* t4 = mpOwner->getObjectFromId(mpInstMesList00, 38u);
                        if (t4 != nullptr) {
                            t4->setVisible(!IsComment);
                        }
                    }
                }
            } else {
                cGUIObject* t2 = mpOwner->getObjectFromId(mpInstMesList00, 26u);
                if (t2 != nullptr) {
                    t2->setVisible(!IsComment);
                    cGUIObject* t3 = mpOwner->getObjectFromId(mpInstMesList00, 40u);
                    if (t3 != nullptr) {
                        t3->setVisible(IsComment);
                    }
                    if (static_cast<unsigned int>(mAddInfo - 1) <= 1) {
                        cGUIObject* t4 = mpOwner->getObjectFromId(mpInstMesList00, 38u);
                        if (t4 != nullptr) {
                            t4->setVisible(!IsComment);
                        }
                    }
                } else {
                    cGUIObject* t3 = mpOwner->getObjectFromId(mpInstMesList00, 40u);
                    if (t3 != nullptr) {
                        t3->setVisible(IsComment);
                    }
                    if (static_cast<unsigned int>(mAddInfo - 1) <= 1) {
                        cGUIObject* t4 = mpOwner->getObjectFromId(mpInstMesList00, 38u);
                        if (t4 != nullptr) {
                            t4->setVisible(!IsComment);
                        }
                    }
                }
            }
        } else {
            cGUIObject* t2 = mpOwner->getObjectFromId(mpInstMesList00, 26u);
            if (t2 != nullptr) {
                t2->setVisible(!IsComment);
                cGUIObject* t3 = mpOwner->getObjectFromId(mpInstMesList00, 40u);
                if (t3 != nullptr) {
                    t3->setVisible(IsComment);
                }
                if (static_cast<unsigned int>(mAddInfo - 1) <= 1) {
                    cGUIObject* t4 = mpOwner->getObjectFromId(mpInstMesList00, 38u);
                    if (t4 != nullptr) {
                        t4->setVisible(!IsComment);
                    }
                }
            } else {
                cGUIObject* t3 = mpOwner->getObjectFromId(mpInstMesList00, 40u);
                if (t3 != nullptr) {
                    t3->setVisible(IsComment);
                }
                if (static_cast<unsigned int>(mAddInfo - 1) <= 1) {
                    cGUIObject* t4 = mpOwner->getObjectFromId(mpInstMesList00, 38u);
                    if (t4 != nullptr) {
                        t4->setVisible(!IsComment);
                    }
                }
            }
        }
    }
}

inline uGUICommunityList::cTabDataInData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICommunityList::cTabDataInData::MyDTI uGUICommunityList::cTabDataInData::DTI("uGUICommunityList::cTabDataInData", &::MtObject::DTI, 936ul, 0u, 0u);

MtObject* uGUICommunityList::cTabDataInData::MyDTI::newInstance() const {
    return new (16u) uGUICommunityList::cTabDataInData;
}

const MtDTI& uGUICommunityList::cScrollDispList::getDTI() const {
    return uGUICommunityList::cScrollDispList::DTI;
}

inline uGUICommunityList::cScrollDispList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICommunityList::cScrollDispList::MyDTI uGUICommunityList::cScrollDispList::DTI("uGUICommunityList::cScrollDispList", &::uGUIBase::cScrollListItemBase::DTI, 104ul, 0u, 0u);

MtObject* uGUICommunityList::cScrollDispList::MyDTI::newInstance() const {
    return new (16u) uGUICommunityList::cScrollDispList;
}

const MtDTI& uGUICommunityList::cScrollItemList::getDTI() const {
    return uGUICommunityList::cScrollItemList::DTI;
}

inline uGUICommunityList::cScrollItemList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICommunityList::cScrollItemList::MyDTI uGUICommunityList::cScrollItemList::DTI("uGUICommunityList::cScrollItemList", &::uGUIBase::cScrollListInfoBase::DTI, 48ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUICommunityList::cScrollItemList::MyDTI::newInstance() const {
    uGUICommunityList::cScrollItemList* t1 = static_cast<uGUICommunityList::cScrollItemList*>(
        MtMemoryAllocator::getAllocator(uGUICommunityList::cScrollItemList::DTI)->memAlloc(
            sizeof(uGUICommunityList::cScrollItemList),
            16u,
            uGUICommunityList::cScrollItemList::DTI.getID()));
    // workaround
    t1->mIsMouseCheck = false;
    t1->mItemType = 0;
    t1->mIsVisible = false;
    t1->mMouseTopPos = 0.0f;
    t1->mMouseBottomPos = 0.0f;
    t1->mTopPos = 0.0f;
    t1->mBottomPos = 0.0f;
    t1->mpItem = nullptr;
    t1->mIsCheckScroll = true;
    t1->mIsDisable = false;
    new (t1) uGUICommunityList::cScrollItemList(*t1);
    t1->mIndex = 0;
    t1->mListType = 0;
    return t1;
}

const MtDTI& uGUICommunityList::cTabDataFriendList::getDTI() const {
    return uGUICommunityList::cTabDataFriendList::DTI;
}

void uGUICommunityList::cTabDataFriendList::init() {
    mpOwner->initScrollList(static_cast<cTabData*>(this));
}

__attribute__((weak)) nMenu::MENU_RET uGUICommunityList::cTabDataFriendList::move() {
    DDON_STUB("uGUICommunityList::cTabDataFriendList::move")
    return {};
}

u32 uGUICommunityList::cTabDataFriendList::getMakeArrayDataNum() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getFriendListMax();
}

bool uGUICommunityList::cTabDataFriendList::isMenuListCompListup() {
    return sMenu::getInstance()->mMenuFriendList.mMenuRno[0] == 3;
}

__attribute__((weak)) void uGUICommunityList::cTabDataFriendList::setInDataParam(uGUICommunityList::cTabDataInData* pInData, s32 listType, u32 listIndex) {
    DDON_STUB("uGUICommunityList::cTabDataFriendList::setInDataParam")
    /* stub */
}

void uGUICommunityList::cTabDataFriendList::setNoListMessage() {
    // Approximate from the ELF
    u32 t0 = mScrollList.mInfoArray.mLength;
    cGUIInstance* t1 = getOwner()->getInstance(295u, false);
    if (t0 != 0) {
        if (t1 != nullptr) {
            t1->setVisible(false);
        }
    } else {
        if (t1 != nullptr) {
            t1->setVisible(true);
            uGUICommunityList* t2 = getOwner();
            cGUIObject* t3 = t2->getObjectFromId(295u, 2u);
            t2->setObjectMessage(t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpOwner->getMessageRes(), 16u), 0u, false);
        } else {
            uGUICommunityList* t2 = getOwner();
            cGUIObject* t3 = t2->getObjectFromId(295u, 2u);
            t2->setObjectMessage(t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpOwner->getMessageRes(), 16u), 0u, false);
        }
    }
}

bool uGUICommunityList::cTabDataFriendList::getRemakeListFlag() {
    return sMenu::getInstance()->mMenuFriendList.getRemakeListFlag();
}

cMenuBase* uGUICommunityList::cTabDataFriendList::getMyMenu() {
    return &(sMenu::mpInstance)->mMenuFriendList;
}

u32 uGUICommunityList::cTabDataFriendList::getListCount() {
    return sMenu::getInstance()->mMenuFriendList.getSortCount();
}

u32 uGUICommunityList::cTabDataFriendList::getListIndex(u32 index) {
    if (sMenu::getInstance()->mMenuFriendList.mpSortList != nullptr) {
        return sMenu::getInstance()->mMenuFriendList.mpSortList[index];
    } else {
        return 0;
    }
}

__attribute__((weak)) s32 uGUICommunityList::cTabDataFriendList::getListType(u32 index) {
    DDON_STUB("uGUICommunityList::cTabDataFriendList::getListType")
    return {};
}

inline uGUICommunityList::cTabDataFriendList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICommunityList::cTabDataFriendList::MyDTI uGUICommunityList::cTabDataFriendList::DTI("uGUICommunityList::cTabDataFriendList", &::uGUICommunityList::cTabData::DTI, 2320ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUICommunityList::cTabDataFriendList::MyDTI::newInstance() const {
    DDON_STUB("uGUICommunityList::cTabDataFriendList::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUICommunityList::cTabDataActiveList::getDTI() const {
    return uGUICommunityList::cTabDataActiveList::DTI;
}

void uGUICommunityList::cTabDataActiveList::init() {
    mpOwner->initScrollList(static_cast<cTabData*>(this));
}

__attribute__((weak)) nMenu::MENU_RET uGUICommunityList::cTabDataActiveList::move() {
    DDON_STUB("uGUICommunityList::cTabDataActiveList::move")
    return {};
}

u32 uGUICommunityList::cTabDataActiveList::getMakeArrayDataNum() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getClanMemberMax() + static_cast<sNetworkExt*>(sNetwork::getInstance())->mFriendListMax;
}

bool uGUICommunityList::cTabDataActiveList::isMenuListCompListup() {
    return sMenu::getInstance()->mMenuActiveList.mMenuRno[0] == 2;
}

__attribute__((weak)) void uGUICommunityList::cTabDataActiveList::setInDataParam(uGUICommunityList::cTabDataInData* pInData, s32 listType, u32 listIndex) {
    DDON_STUB("uGUICommunityList::cTabDataActiveList::setInDataParam")
    /* stub */
}

void uGUICommunityList::cTabDataActiveList::setNoListMessage() {
    // Approximate from the ELF
    u32 t0 = mScrollList.mInfoArray.mLength;
    cGUIInstance* t1 = getOwner()->getInstance(295u, false);
    if (t0 != 0) {
        if (t1 != nullptr) {
            t1->setVisible(false);
        }
    } else {
        if (t1 != nullptr) {
            t1->setVisible(true);
            uGUICommunityList* t2 = getOwner();
            cGUIObject* t3 = t2->getObjectFromId(295u, 2u);
            t2->setObjectMessage(t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpOwner->getMessageRes(), 17u), 0u, false);
        } else {
            uGUICommunityList* t2 = getOwner();
            cGUIObject* t3 = t2->getObjectFromId(295u, 2u);
            t2->setObjectMessage(t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpOwner->getMessageRes(), 17u), 0u, false);
        }
    }
}

void uGUICommunityList::cTabDataActiveList::updateScrollList() {
    if (sMenu::getInstance()->checkMoveMenu(static_cast<cMenuBase*>(&sMenu::getInstance()->mMenuActiveList), false)) {
        sMenu::getInstance()->mMenuActiveList.createSortList(false);
    }
    mpOwner->updateScrollList(static_cast<cTabData*>(this));
}

bool uGUICommunityList::cTabDataActiveList::getRemakeListFlag() {
    return sMenu::getInstance()->mMenuActiveList.getRemakeListFlag();
}

cMenuBase* uGUICommunityList::cTabDataActiveList::getMyMenu() {
    return &(sMenu::mpInstance)->mMenuActiveList;
}

u32 uGUICommunityList::cTabDataActiveList::getListCount() {
    return sMenu::getInstance()->mMenuActiveList.getSortCount();
}

u32 uGUICommunityList::cTabDataActiveList::getListIndex(u32 index) {
    if (sMenu::getInstance()->mMenuActiveList.mpSortList != nullptr) {
        return sMenu::getInstance()->mMenuActiveList.mpSortList[index];
    } else {
        return 0;
    }
}

s32 uGUICommunityList::cTabDataActiveList::getListType(u32 index) {
    if (sMenu::getInstance()->mMenuActiveList.mpListType != nullptr) {
        return static_cast<s32>(sMenu::getInstance()->mMenuActiveList.mpListType[index]);
    } else {
        return 1;
    }
}

inline uGUICommunityList::cTabDataActiveList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICommunityList::cTabDataActiveList::MyDTI uGUICommunityList::cTabDataActiveList::DTI("uGUICommunityList::cTabDataActiveList", &::uGUICommunityList::cTabData::DTI, 2320ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUICommunityList::cTabDataActiveList::MyDTI::newInstance() const {
    DDON_STUB("uGUICommunityList::cTabDataActiveList::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUICommunityList::cTabDataNearPlayerList::getDTI() const {
    return uGUICommunityList::cTabDataNearPlayerList::DTI;
}

void uGUICommunityList::cTabDataNearPlayerList::init() {
    mpOwner->initScrollList(static_cast<cTabData*>(this));
}

__attribute__((weak)) nMenu::MENU_RET uGUICommunityList::cTabDataNearPlayerList::move() {
    DDON_STUB("uGUICommunityList::cTabDataNearPlayerList::move")
    return {};
}

u32 uGUICommunityList::cTabDataNearPlayerList::getMakeArrayDataNum() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getRecentListMax();
}

void uGUICommunityList::cTabDataNearPlayerList::linkInstancePointer(u32 DataPos, cGUIInstNull* pInst) {
    if (DataPos <= 15u) {
        static_cast<uGUICommunityList::cTabDataInData*>(mDataArray.mpArray[DataPos])->setInstancePointer(pInst);
    }
}

bool uGUICommunityList::cTabDataNearPlayerList::isMenuListCompListup() {
    return sMenu::getInstance()->mMenuRecentList.mMenuRno[0] == 1;
}

__attribute__((weak)) void uGUICommunityList::cTabDataNearPlayerList::setInDataParam(uGUICommunityList::cTabDataInData* pInData, s32 listType, u32 listIndex) {
    DDON_STUB("uGUICommunityList::cTabDataNearPlayerList::setInDataParam")
    /* stub */
}

void uGUICommunityList::cTabDataNearPlayerList::setNoListMessage() {
    // Approximate from the ELF
    u32 t0 = mScrollList.mInfoArray.mLength;
    cGUIInstance* t1 = getOwner()->getInstance(295u, false);
    if (t0 != 0) {
        if (t1 != nullptr) {
            t1->setVisible(false);
        }
    } else {
        if (t1 != nullptr) {
            t1->setVisible(true);
            uGUICommunityList* t2 = getOwner();
            cGUIObject* t3 = t2->getObjectFromId(295u, 2u);
            t2->setObjectMessage(t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpOwner->getMessageRes(), 18u), 0u, false);
        } else {
            uGUICommunityList* t2 = getOwner();
            cGUIObject* t3 = t2->getObjectFromId(295u, 2u);
            t2->setObjectMessage(t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpOwner->getMessageRes(), 18u), 0u, false);
        }
    }
}

bool uGUICommunityList::cTabDataNearPlayerList::getRemakeListFlag() {
    return sMenu::getInstance()->mMenuRecentList.getRemakeListFlag();
}

cMenuBase* uGUICommunityList::cTabDataNearPlayerList::getMyMenu() {
    return &(sMenu::mpInstance)->mMenuRecentList;
}

u32 uGUICommunityList::cTabDataNearPlayerList::getListCount() {
    return sMenu::getInstance()->mMenuRecentList.getSortCount();
}

u32 uGUICommunityList::cTabDataNearPlayerList::getListIndex(u32 index) {
    if (sMenu::getInstance()->mMenuRecentList.mpSortList != nullptr) {
        return sMenu::getInstance()->mMenuRecentList.mpSortList[index];
    } else {
        return 0;
    }
}

inline uGUICommunityList::cTabDataNearPlayerList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICommunityList::cTabDataNearPlayerList::MyDTI uGUICommunityList::cTabDataNearPlayerList::DTI("uGUICommunityList::cTabDataNearPlayerList", &::uGUICommunityList::cTabData::DTI, 2320ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUICommunityList::cTabDataNearPlayerList::MyDTI::newInstance() const {
    DDON_STUB("uGUICommunityList::cTabDataNearPlayerList::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& uGUICommunityList::cTabDataBlackList::getDTI() const {
    return uGUICommunityList::cTabDataBlackList::DTI;
}

void uGUICommunityList::cTabDataBlackList::init() {
    mpOwner->initScrollList(static_cast<cTabData*>(this));
}

__attribute__((weak)) nMenu::MENU_RET uGUICommunityList::cTabDataBlackList::move() {
    DDON_STUB("uGUICommunityList::cTabDataBlackList::move")
    return {};
}

u32 uGUICommunityList::cTabDataBlackList::getMakeArrayDataNum() {
    return static_cast<sNetworkExt*>(sNetwork::getInstance())->getBlackListMax();
}

void uGUICommunityList::cTabDataBlackList::linkInstancePointer(u32 DataPos, cGUIInstNull* pInst) {
    if (DataPos <= 15u) {
        static_cast<uGUICommunityList::cTabDataInData*>(mDataArray.mpArray[DataPos])->setInstancePointer(pInst);
    }
}

bool uGUICommunityList::cTabDataBlackList::isMenuListCompListup() {
    return sMenu::getInstance()->mMenuBlackList.mMenuRno[0] == 1;
}

__attribute__((weak)) void uGUICommunityList::cTabDataBlackList::setInDataParam(uGUICommunityList::cTabDataInData* pInData, s32 listType, u32 listIndex) {
    DDON_STUB("uGUICommunityList::cTabDataBlackList::setInDataParam")
    /* stub */
}

void uGUICommunityList::cTabDataBlackList::setNoListMessage() {
    // Approximate from the ELF
    u32 t0 = mScrollList.mInfoArray.mLength;
    cGUIInstance* t1 = getOwner()->getInstance(295u, false);
    if (t0 != 0) {
        if (t1 != nullptr) {
            t1->setVisible(false);
        }
    } else {
        if (t1 != nullptr) {
            t1->setVisible(true);
            uGUICommunityList* t2 = getOwner();
            cGUIObject* t3 = t2->getObjectFromId(295u, 2u);
            t2->setObjectMessage(t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpOwner->getMessageRes(), 19u), 0u, false);
        } else {
            uGUICommunityList* t2 = getOwner();
            cGUIObject* t3 = t2->getObjectFromId(295u, 2u);
            t2->setObjectMessage(t3, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpOwner->getMessageRes(), 19u), 0u, false);
        }
    }
}

bool uGUICommunityList::cTabDataBlackList::getRemakeListFlag() {
    if (sMenu::getInstance()->mMenuBlackList.mpList != nullptr) {
        return sMenu::getInstance()->mMenuBlackList.mpList->getRemakeListFlag();
    } else {
        return false;
    }
}

cMenuBase* uGUICommunityList::cTabDataBlackList::getMyMenu() {
    return &(sMenu::mpInstance)->mMenuBlackList;
}

u32 uGUICommunityList::cTabDataBlackList::getListCount() {
    if (sMenu::getInstance()->mMenuBlackList.mpList != nullptr) {
        return sMenu::getInstance()->mMenuBlackList.mpList->getSortListCount();
    } else {
        return 0;
    }
}

__attribute__((weak)) u32 uGUICommunityList::cTabDataBlackList::getListIndex(u32 index) {
    DDON_STUB("uGUICommunityList::cTabDataBlackList::getListIndex")
    return {};
}

inline uGUICommunityList::cTabDataBlackList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICommunityList::cTabDataBlackList::MyDTI uGUICommunityList::cTabDataBlackList::DTI("uGUICommunityList::cTabDataBlackList", &::uGUICommunityList::cTabData::DTI, 2320ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUICommunityList::cTabDataBlackList::MyDTI::newInstance() const {
    DDON_STUB("uGUICommunityList::cTabDataBlackList::MyDTI::newInstance")
    return nullptr;
}

template MtTypedArray<uGUICommunityList::cTabData>::~MtTypedArray();

template MtTypedArray<uGUICommunityList::cTabDataInData>::~MtTypedArray();


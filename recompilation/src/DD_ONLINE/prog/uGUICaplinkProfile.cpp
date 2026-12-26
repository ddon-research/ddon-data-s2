// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUICaplinkProfile.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cCaplinkContext.h"
#include "../../XFramework/cCaplinkDataDef.h"
#include "../../XFramework/cCaplinkUserProfileContentListGet.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIObjTextureRef.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "cUIObject.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "sCaplinkManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void cCaplinkProfIconLoader::setup(cGUIObject* pObjTex) {
    if (pObjTex == nullptr) {
        return;
    }
    mpObjTex = static_cast<cGUIObjTextureRef*>(pObjTex);
    pObjTex->setVisible(false);
}

void cCaplinkProfIconLoader::request(u32 icon_index) {
    if (mpObjTex != nullptr) {
        mpObjTex->setReferenceTexture(static_cast<rTexture*>(nullptr));
        if (mpObjTex != nullptr) {
            mpObjTex->setVisible(false);
            mIconIndex = 255;
            mIsUpdate = false;
            if (mpObjTex != nullptr) {
                if (icon_index != 255) {
                    mIconIndex = icon_index;
                    mIsUpdate = true;
                    const sCaplinkManager::cIconUrl* pUrl = sCaplinkManager::getInstance()->getIconUrlFromIndex(icon_index);
                    if (pUrl != nullptr) {
                        mId = pUrl->mId;
                    }
                    if (static_cast<sGUIExt*>(sGUI::getInstance())->getCaplinkIcon(mIconIndex) != nullptr) {
                        update();
                    }
                }
            }
        } else {
            mIconIndex = 255;
            mIsUpdate = false;
        }
    } else {
        mIconIndex = 255;
        mIsUpdate = false;
    }
}

void cCaplinkProfIconLoader::request(MT_CTSTR url) {
    if (url == nullptr) {
        return;
    }
    if ((*url) == 0) {
        return;
    }
    request(sCaplinkManager::getInstance()->getIconIndex(url));
}

void cCaplinkProfIconLoader::update() {
    if (!mIsUpdate) {
        return;
    }
    if (mpObjTex != nullptr) {
        mpObjTex->setVisible(false);
    }
    if (sCaplinkManager::getInstance()->isLoadingProfIcon(mId)) {
        return;
    }
    if (mpObjTex != nullptr) {
        rTexture* pTex = static_cast<sGUIExt*>(sGUI::getInstance())->getCaplinkIcon(mIconIndex);
        if (pTex != nullptr) {
            mpObjTex->setReferenceTexture(pTex);
            if (mpObjTex != nullptr) {
                mpObjTex->setVisible(true);
            }
        }
        mIsUpdate = false;
    } else {
        mIsUpdate = false;
    }
}

void cCaplinkProfIconLoader::clear() {
    if (mpObjTex != nullptr) {
        mpObjTex->setReferenceTexture(nullptr);
    }
    setVisible(false);
    mIconIndex = 0xff;
    mIsUpdate = false;
}

const MtDTI& uGUICaplinkProfile::getDTI() const {
    return uGUICaplinkProfile::DTI;
}

void* uGUICaplinkProfile::operator new(size_t sz, u32 align) {
    return uGUICaplinkProfile::getAllocator()->memAlloc(sz, align, uGUICaplinkProfile::DTI.getID());
}

uGUICaplinkProfile::~uGUICaplinkProfile() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
}

void uGUICaplinkProfile::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
}

bool uGUICaplinkProfile::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_CAP_PROFILE_GUI"), 129u, 1429754302l))) == nullptr)) {
        return false;
    }
    return loadGMDarc(getArcTag(0u), "RES_ID_CAPLINK_RES_GMD", 0u);
}

__attribute__((weak)) void uGUICaplinkProfile::setup() {
    DDON_STUB("uGUICaplinkProfile::setup")
    /* stub */
}

void uGUICaplinkProfile::kill() {
    this->uGUIBase::kill();
}

void uGUICaplinkProfile::move() {
    this->uGUIBase::move();
}

void uGUICaplinkProfile::updatePtr() {
}

void uGUICaplinkProfile::draw(cDraw* pDraw) {
    this->uGUIBase::draw(pDraw);
}

void uGUICaplinkProfile::setUniqueId(uGUIBase* pParent, MT_CTSTR unique_id) {
    mpParent = pParent;
    if (unique_id != nullptr) {
        if (unique_id != (&mUniqueId.mStr[0])) {
            size_t t0 = strlen(unique_id);
            mUniqueId.mLength = (static_cast<int>(t0) <= 32) ? static_cast<unsigned int>(t0) : 32u;
            if (((static_cast<int>(t0) <= 32) ? static_cast<unsigned int>(t0) : 32u) != 0) {
                memcpy(static_cast<void*>(&mUniqueId.mStr[0]), static_cast<const void*>(unique_id), (static_cast<int>(t0) <= 32) ? static_cast<unsigned int>(t0) : 32u);
                mUniqueId.mStr[(static_cast<int>(t0) <= 32) ? static_cast<unsigned int>(t0) : 32u] = 0;
            } else {
                mUniqueId.mStr[0] = 0;
            }
        }
    } else {
        mUniqueId.mStr[0] = 0;
        mUniqueId.mLength = 0;
    }
}

void uGUICaplinkProfile::setFlowId(u32 flow_id) {
    u32 v0_7 = flow_id;
    u32 v15_1;
    for (;;) {
        mFlowId = v0_7;
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF | 8u;
        }
        if (mpCancelCtrl != nullptr) {
            mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF | 8u;
        }
        if (mpPageCtrl != nullptr) {
            mpPageCtrl->mCtrlF = mpPageCtrl->mCtrlF | 8u;
        }
        mGame.mListCtrl.setEnableKey(false);
        unsigned int t0 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t0 & 0xFFFFF7FFu;
        if ((t0 & 18439u) == 18434) {
            callbackChangeVisibleTrueToFalse();
        }
        switch (mFlowId - 1u) {
            case 0:
            {
                if (sCaplinkManager::getInstance()->isMyUniqueId(&mUniqueId.mStr[0])) {
                    v15_1 = 2;
                    goto region_9cdf43;
                } else {
                    sCaplinkManager::getInstance()->userProfileGet(&mUniqueId.mStr[0]);
                    goto region_9cdf40;
                }
                break;
            }
            case 1:
            {
                sCaplinkManager::getInstance()->userProfileContentListGet(&mUniqueId.mStr[0], 0, 100);
                goto region_9cdf40;
            }
            case 2:
            {
                if (mpPageCtrl == nullptr) {
                    goto region_9cdd8c;
                } else {
                    mpPageCtrl->setFocus(true);
                    if (mpPageCtrl == nullptr) {
                        goto region_9cdd8c;
                    } else {
                        mpPageCtrl->mCtrlF = mpPageCtrl->mCtrlF & 0xFFFFFFF7u;
                        goto region_9cdd8c;
                    }
                }
                break;
            }
            case 3:
            {
                if (mpPageCtrl == nullptr) {
                    goto region_9cde0d;
                } else {
                    mpPageCtrl->mCtrlF = mpPageCtrl->mCtrlF & 0xFFFFFFF7u;
                    goto region_9cde0d;
                }
                break;
            }
            case 4:
            {
                if (mpDecideCtrl != nullptr) {
                    mpDecideCtrl->setFocus(true);
                }
                break;
            }
            case 5:
            {
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUICaplinkProfile::updateExit);
                goto region_9cdf40;
            }
            default:
            {
                goto region_9cdf40;
            }
        }
        if (mpCancelCtrl != nullptr) {
            mpCancelCtrl->setFocus(true);
        }
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->mCtrlF = mpDecideCtrl->mCtrlF & 0xFFFFFFF7u;
        }
        if (mpCancelCtrl != nullptr) {
            mpCancelCtrl->mCtrlF = mpCancelCtrl->mCtrlF & 0xFFFFFFF7u;
        }
        mGame.mListCtrl.setEnableKey(true);
        unsigned int t3;
        t3 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t3 | 2048u;
        if ((t3 & 18439u) == 18434) {
            if (((t3 | 2048u) & 18439u) != 18434) {
                callbackChangeVisibleTrueToFalse();
            }
        }
        setPlayingFlow(getFlow(21u), false);
        play(0.0f);
        setupInfo();
        mMain.mButton.uGUIBase::cReferenceUIButton::setFocus(true);
        goto region_9cdf40;
        region_9cde0d:;
        unsigned int t2;
        t2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t2 | 2048u;
        if ((t2 & 18439u) == 18434) {
            if (((t2 | 2048u) & 18439u) != 18434) {
                callbackChangeVisibleTrueToFalse();
            }
        }
        setupGame();
        goto region_9cdf40;
        region_9cdd8c:;
        unsigned int t1;
        t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16);
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = t1 | 2048u;
        if ((t1 & 18439u) == 18434) {
            if (((t1 | 2048u) & 18439u) != 18434) {
                callbackChangeVisibleTrueToFalse();
            }
        }
        setPlayingFlow(getFlow(3u), false);
        play(0.0f);
        setupInfo();
        region_9cdf40:;
        v15_1 = v0_7;
        region_9cdf43:;
        if (mFlowId != v15_1) {
            v0_7 = v15_1;
        } else {
            break;
        }
    }
}

void uGUICaplinkProfile::moveInput() {
    if (mFlowId != 5) {
        if ((mFlowId - 3u) <= 1u) {
            if (mpPageCtrl != nullptr) {
                mpPageCtrl->execute();
            }
        }
    } else {
        mGame.mListCtrl.executeCtrl();
        if (mpDecideCtrl != nullptr) {
            mpDecideCtrl->execute();
        }
        if (mpCancelCtrl != nullptr) {
            mpCancelCtrl->execute();
        }
        mMain.mClose.execute();
    }
}

void uGUICaplinkProfile::moveEvent() {
    if (static_cast<int>(getInputEvent()) <= 65) {
        if (getInputEvent() <= 15u) {
            if (((40448u >> (getInputEvent() & 31u)) & 1u) != 0) {
                if (mGame.mListCtrl.getCtrl() != nullptr) {
                    mGame.mListCtrl.setListPos(static_cast<u32>(mGame.mListCtrl.getCtrl()->getCurrentPos()), false);
                } else {
                    mGame.mListCtrl.setListPos(0u, false);
                }
            }
        }
    } else {
        if (getInputEvent() != 67) {
            if (getInputEvent() == 66) {
                setFlowId(6u);
            }
        } else {
            setFlowId(6u);
        }
    }
    if (mpParent == nullptr) {
        return;
    }
    if (mpParent->mInputEventId != 76) {
        return;
    }
    if (mpPageCtrl == nullptr) {
        return;
    }
    s32 t0 = mpPageCtrl->getCurrentPos();
    s32 t1 = mpPageCtrl->mItemNum;
    mpPageCtrl->setCurrentPos((t0 + 1) % t1, false);
    if (((t0 + 1) % t1) != 0) {
        setFlowId(4u);
    } else {
        setFlowId(3u);
    }
}

void uGUICaplinkProfile::updateMove() {
    // Approximate from the ELF
    switch (mFlowId - 1u) {
        case 0:
        {
            if (sCaplinkManager::getInstance()->mUserProfileGetAns.getStatus() != 0) {
                if (sCaplinkManager::getInstance()->mUserProfileGetAns.getStatus() != 3) {
                    if (sCaplinkManager::getInstance()->mUserProfileGetAns.getStatus() == 2) {
                        mFriendIndex = sCaplinkManager::getInstance()->getFriendIndex(&mUniqueId.mStr[0]);
                        setFlowId(2u);
                    }
                } else {
                    setFlowId(6u);
                }
            } else {
                setFlowId(6u);
            }
            break;
        }
        case 1:
        {
            if (sCaplinkManager::getInstance()->mUserProfileContentListGetAns.getStatus() != 0) {
                if (sCaplinkManager::getInstance()->mUserProfileContentListGetAns.getStatus() == 3) {
                    setFlowId(6u);
                } else {
                    if (sCaplinkManager::getInstance()->mUserProfileContentListGetAns.getStatus() == 2) {
                        setupList();
                        if (mMode != 0) {
                            setFlowId(5u);
                        } else {
                            setFlowId(3u);
                        }
                    }
                }
            } else {
                setFlowId(6u);
            }
            break;
        }
        case 2:
        {
            mMain.mGuide.uGUIBase::cReferenceUIBtnGuide::update();
            mGame.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
            mInfo.mProfIcon.update();
            break;
        }
        case 3:
        {
            mMain.mGuide.uGUIBase::cReferenceUIBtnGuide::update();
            mGame.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
            mInfo.mProfIcon.update();
            break;
        }
        case 4:
        {
            mMain.mClose.uGUIBase::cReferenceUICloseBtn::update();
            mMain.mGuide.uGUIBase::cReferenceUIBtnGuide::update();
            (&mMain.mButton)->update();
            mGame.mListCtrl.uGUIBase::cScrollList::update(getDeltaTime());
            mInfo.mProfIcon.update();
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUICaplinkProfile::updateExit() {
    end();
}

__attribute__((weak)) void uGUICaplinkProfile::setupList() {
    DDON_STUB("uGUICaplinkProfile::setupList")
    /* stub */
}

void uGUICaplinkProfile::setupInfo() {
    cGUIObjMessage* t0 = mInfo.mpObjMsgTitle;
    setObjectMessage(static_cast<cGUIObject*>(t0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 56u), 0u, false);
    cGUIObjMessage* t1 = mInfo.mpObjMsgNameTitle;
    setObjectMessage(static_cast<cGUIObject*>(t1), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 64u), 0u, false);
    cGUIObjMessage* t2 = mInfo.mpObjMsgIdTitle;
    setObjectMessage(static_cast<cGUIObject*>(t2), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 63u), 0u, false);
    cGUIObjMessage* t3 = mInfo.mpObjMsgCommentTitle;
    setObjectMessage(static_cast<cGUIObject*>(t3), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 62u), 0u, false);
    bool t4 = sCaplinkManager::getInstance()->isMyUniqueId(&mUniqueId.mStr[0]);
    sCaplinkManager* t5 = sCaplinkManager::getInstance();
    if (t4) {
        setObjectMessageFit(mInfo.mpObjMsgId, &t5->mMyProfile.mUniqueId.mStr[0], 33ul);
        setObjectMessageFit(mInfo.mpObjMsgComment, &t5->mMyProfile.mComment.mStr[0], 513ul);
        setObjectMessageFit(mInfo.mpObjMsgName, &t5->mMyProfile.mNickname.mStr[0], 81ul);
        mInfo.mProfIcon.request(t5->mMyProfile.mIconIndex);
    } else {
        setObjectMessageFit(mInfo.mpObjMsgId, &t5->mUserProfileGetAns.mUserProfile.mUniqueId[0], 33ul);
        setObjectMessageFit(mInfo.mpObjMsgComment, &t5->mUserProfileGetAns.mUserProfile.mComment[0], 513ul);
        setObjectMessageFit(mInfo.mpObjMsgName, &t5->mUserProfileGetAns.mUserProfile.mNickname[0], 81ul);
        if (t5->mUserProfileGetAns.mUserProfile.mIconNormalUrl[0] != 0) {
            mInfo.mProfIcon.request(sCaplinkManager::getInstance()->getIconIndex(&t5->mUserProfileGetAns.mUserProfile.mIconNormalUrl[0]));
        }
    }
    if (mpPageCtrl != nullptr) {
        mInfo.mDot.setCurrentPos(static_cast<u32>(mpPageCtrl->getCurrentPos()));
    } else {
        mInfo.mDot.setCurrentPos(0u);
    }
}

void uGUICaplinkProfile::setupGame() {
    setPlayingFlow(getFlow(20u), false);
    play(0.0f);
    if (mpPageCtrl != nullptr) {
        s32 t0 = mpPageCtrl->getCurrentPos();
        mGame.mListCtrl.clear();
        mGame.mListCtrl.setListPos(static_cast<u32>(t0 - 1), true);
        if (mGame.mListCtrl.mBar.mpInstance != nullptr) {
            mGame.mListCtrl.mBar.mpInstance->setVisible(false);
        }
        if (mpPageCtrl != nullptr) {
            mInfo.mDot.setCurrentPos(static_cast<u32>(mpPageCtrl->getCurrentPos()));
        } else {
            mInfo.mDot.setCurrentPos(0u);
        }
    } else {
        mGame.mListCtrl.clear();
        mGame.mListCtrl.setListPos(0xFFFFFFFFu, true);
        if (mGame.mListCtrl.mBar.mpInstance != nullptr) {
            mGame.mListCtrl.mBar.mpInstance->setVisible(false);
        }
        if (mpPageCtrl != nullptr) {
            mInfo.mDot.setCurrentPos(static_cast<u32>(mpPageCtrl->getCurrentPos()));
        } else {
            mInfo.mDot.setCurrentPos(0u);
        }
    }
}

void uGUICaplinkProfile::setupListItem(uGUIBase::cScrollListItemBase* pItemBase, uGUIBase::cScrollListInfoBase* pInfoBase, u32 index) {
    if (pItemBase == nullptr) {
        return;
    }
    if (pInfoBase == nullptr) {
        return;
    }
    if (pInfoBase->mItemType != 1) {
        return;
    }
    if (pItemBase->mpInstBase != nullptr) {
        pItemBase->mpInstBase->setPositionY(static_cast<float>(index * mVar.mParam_list_y));
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    cListInfo* pInfo = static_cast<cListInfo*>(pInfoBase);
    setObjectMessageFit(pItem->mpObjMsgTitle, &pInfo->mContentName.mStr[0], 257ul);
    setObjectMessageFit(pItem->mpObjMsgCharacter, &pInfo->mCharacterName.mStr[0], 513ul);
    if (pItem->mIcon.mpInstance == nullptr) {
        return;
    }
    pItem->mIcon.mpInstance->setCurrentFrame(static_cast<float>(static_cast<int>(pInfo->mIsOnline)), true);
}

void uGUICaplinkProfile::hideListItem(uGUIBase::cScrollListItemBase* pItemBase) {
    if (pItemBase == nullptr) {
        return;
    }
    cListItem* pItem = static_cast<cListItem*>(pItemBase);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgTitle), "", 0u, false);
    setObjectMessage(static_cast<cGUIObject*>(pItem->mpObjMsgCharacter), "", 0u, false);
}

u32 uGUICaplinkProfile::evCtrlDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    setInputEvent(66u);
    return 1;
}

u32 uGUICaplinkProfile::evCtrlCancel(cControl::Message* msg) {
    setInputEvent(67u);
    return 1;
}

u32 uGUICaplinkProfile::evCtrlClose(cControl::Message* msg) {
    setInputEvent(67u);
    return 1;
}

u32 uGUICaplinkProfile::evCtrlPage(cControl::Message* msg) {
    setInputEvent(76u);
    return 1;
}

u32 uGUICaplinkProfile::evCtrlMouseClick(cControl::Message* msg) {
    if (msg != nullptr) {
        msg->changeSE = 4;
    }
    setInputEvent(66u);
    return 1;
}

inline uGUICaplinkProfile::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkProfile::MyDTI uGUICaplinkProfile::DTI("uGUICaplinkProfile", &::uGUIBase::DTI, 7632ul, 0u, 0u);

MtObject* uGUICaplinkProfile::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkProfile(0u);
}

const MtDTI& uGUICaplinkProfile::cListItem::getDTI() const {
    return uGUICaplinkProfile::cListItem::DTI;
}

inline uGUICaplinkProfile::cListItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkProfile::cListItem::MyDTI uGUICaplinkProfile::cListItem::DTI("uGUICaplinkProfile::cListItem", &::uGUIBase::cScrollListItemBase::DTI, 184ul, 0u, 0u);

MtObject* uGUICaplinkProfile::cListItem::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkProfile::cListItem;
}

const MtDTI& uGUICaplinkProfile::cListInfo::getDTI() const {
    return uGUICaplinkProfile::cListInfo::DTI;
}

inline uGUICaplinkProfile::cListInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkProfile::cListInfo::MyDTI uGUICaplinkProfile::cListInfo::DTI("uGUICaplinkProfile::cListInfo", &::uGUIBase::cScrollListInfoBase::DTI, 832ul, 0u, 0u);

MtObject* uGUICaplinkProfile::cListInfo::MyDTI::newInstance() const {
    uGUICaplinkProfile::cListInfo* t1 = static_cast<uGUICaplinkProfile::cListInfo*>(MtMemoryAllocator::getAllocator(uGUICaplinkProfile::cListInfo::DTI)->memAlloc(sizeof(uGUICaplinkProfile::cListInfo), 16u, uGUICaplinkProfile::cListInfo::DTI.getID()));
    t1->mpItem = nullptr;
    t1->mTopPos = 0.0f;
    t1->mBottomPos = 0.0f;
    t1->mMouseTopPos = 0.0f;
    t1->mMouseBottomPos = 0.0f;
    t1->mItemType = 0;
    t1->mIsVisible = false;
    t1->mIsMouseCheck = false;
    t1->mIsCheckScroll = true;
    t1->mIsDisable = false;
    // workaround
    new (static_cast<void*>(t1)) uGUICaplinkProfile::cListInfo(*t1);
    t1->mContentName.mStr[0] = 0;
    t1->mContentName.mLength = 0;
    t1->mCharacterName.mStr[0] = 0;
    t1->mCharacterName.mLength = 0;
    t1->mIsOnline = false;
    t1->mItemType = 1;
    return t1;
}


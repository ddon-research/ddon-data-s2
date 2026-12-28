// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <algorithm>
#include <sce_atomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "uGUIBase.h"
#include "Protocol/PacketData/Clan.h"
#include "../../generated/shared/Error.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCharSet.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemory.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "cArcLoader.h"
#include "cContextInterface.h"
#include "cContextPlayerInfo.h"
#include "cControl.h"
#include "../../XFramework/cDraw.h"
#include "cGUIControlMgr.h"
#include "cGUIExtNetMgr.h"
#include "../../XFramework/cGUIInstance.h"
#include "cGUIObjTextureRef.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIPageList.h"
#include "cGUIUtility.h"
#include "../../XFramework/cGUIVariable.h"
#include "cInputTextKeyboardHook.h"
#include "cItemParam.h"
#include "cNetGameServer.h"
#include "cQuestSvRequestManager.h"
#include "../../XFramework/cResource.h"
#include "cUIObject.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../XFramework/nGUI.h"
#include "nGUIExt.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "nGUIItem.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "nHumanMsg.h"
#include "nJobParam.h"
#include "../../generated/shared/nKeyCustom.h"
#include "nNet.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "rEmblemColorTable.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIFont.h"
#include "../../XFramework/rGUIMessage.h"
#include "rItemList.h"
#include "../../XFramework/rTexture.h"
#include "../../XFramework/rTextureJpeg.h"
#include "sArchiveManager.h"
#include "../../XFramework/sCamera.h"
#include "sContextManager.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sHttpClient.h"
#include "sInputManager.h"
#include "sItemManager.h"
#include "../../XFramework/sKeyboard.h"
#include "sKeyboardInterface.h"
#include "../../XFramework/sMain.h"
#include "sMarker.h"
#include "../../XFramework/sMouse.h"
#include "sMouseExt.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sPad.h"
#include "sPadExt.h"
#include "sPlayerManager.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/sRender.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIMap.h"
#include "uHuman.h"
#include "uPlayer.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using f32 = float;
extern const f32 elf_icon_frames_1bf6590[26] __asm__("_ZZN8uGUIBase22cReferenceUIIconStatus21GetIconFrameFromOcdIdEjE11icon_frames") __attribute__((visibility("hidden")));
using f32 = float;
extern const f32 elf_icon_frames_1bf6600[31] __asm__("_ZZN8uGUIBase22cReferenceUIIconStatus21GetIconFrameFromOcdIdEjE11icon_frames_0") __attribute__((visibility("hidden")));

inline uGUIBase::cReferenceUITab::cTabWork::cTabWork() {
    memset(static_cast<void*>(&mpInst), 0, 332ul);
}

MtObject* uGUIBase::MyDTI::newInstance() const {
    return new (16u) uGUIBase(0u, false);
}

MtObject* uGUIBase::cVerticalList::MyDTI::newInstance() const {
    return nullptr;
}

void* uGUIBase::cVerticalList::operator new(size_t sz, u32 align) {
    return uGUIBase::cVerticalList::getAllocator()->memAlloc(sz, align, uGUIBase::cVerticalList::DTI.getID());
}

MtObject* uGUIBase::cHorizontalList::MyDTI::newInstance() const {
    return nullptr;
}

void* uGUIBase::cHorizontalList::operator new(size_t sz, u32 align) {
    return uGUIBase::cHorizontalList::getAllocator()->memAlloc(sz, align, uGUIBase::cHorizontalList::DTI.getID());
}

MtObject* uGUIBase::cMatrix::MyDTI::newInstance() const {
    return nullptr;
}

MtObject* uGUIBase::cSupportBase::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cSupportBase;
}

void uGUIBase::cSupportBase::operator delete(void* p_addr) {
    uGUIBase::cSupportBase::getAllocator()->memFree(p_addr);
}

MtObject* uGUIBase::cMaskScroll::MyDTI::newInstance() const {
    return nullptr;
}

void uGUIBase::cMaskScroll::operator delete(void* p_addr) {
    uGUIBase::cMaskScroll::getAllocator()->memFree(p_addr);
}

MtObject* uGUIBase::cKeepInScreen::MyDTI::newInstance() const {
    return nullptr;
}

MtObject* uGUIBase::cMsgAnalyzer::MyDTI::newInstance() const {
    return nullptr;
}

void uGUIBase::cMsgAnalyzer::operator delete(void* p_addr) {
    uGUIBase::cMsgAnalyzer::getAllocator()->memFree(p_addr);
}

uGUIBase::uGUIBase(u32 initFlags, bool isChatSubMenu) : mBtnGuideTouchInputBit(0u), mResult(RESULT_NONE), mIsCurrentFuncExecute(true), mSMENUdecide(false), mSMENUcancel(false), mSMENUchkout(false), mSMENUtopbtn(false), mIsChatSubMenu(isChatSubMenu), mRoutine(0u), mPrioIssueIdx(400u), mWaitAnimInstNum(0u), mpAnimEndCallBack(nullptr), mIsFlowEnd(true), mIsFlowWaitMode(false), mIsEndLoadResource(false), mIsAttachedResource(false), mEndType(ENDTYPE_KILL), mEndReason(END_REASON_DEFAULT), mBaseF(BASEF_NONE), mInitFlags(initFlags), mpActiveTextBox(nullptr), mpInstNullBase(nullptr), mpInstNullDesign(nullptr), mpInstWindow(nullptr), mOpenSeNo(0xffffffffu), mArcTicket(sArchiveManager::INVALID_TICKET), mArcTicketKeep(sArchiveManager::INVALID_TICKET), mSuspendFlag(false), mIsStopAllControl(false), mpPauseSe(nullptr), mDeltaTimeRate(1.0f), mIsInputActive(true), mIsReqInputActive(false), mWindowSizeIdx(0u), mIsWindowActive(true), mpActiveBar(nullptr), mpReactiveWindowFunc(nullptr), mIsActiveBarForceDispOff(false), mBasePointerPrio(10u), mPointerPrioRange(1u), mpCheckExitGUIFunc(nullptr), mpItemMgrRequest(nullptr), mGUIExtNetMgrUseId(0u), mMsgAnalyzeAutoClear(true), mpCurrentFunc(nullptr), mInputEventId(INPUTEVENT_NONE), mpServerRequestFunc(nullptr), mpServerRequestFuncRsv(nullptr), mpServerSuccessFunc(nullptr) {
    for (u32 i = 0; i < GUI_ARC_MAX; i++) {
        mArcKeep[i] = false;
        mArcTag[i] = 0u;
    }
    mDuplicates.clear(true);
    memset(mpWaitAnimInstSlot, 0, sizeof(mpWaitAnimInstSlot));
    mWindowActive.clear();
    clearMsgAnalyzerWork();
    mServerRno = SERVERRNO_INIT;
    mServerResult = SERVER_RESULT_NONE;
    mServerCommandStatus = 0u;
    mServerCommandStatusRsv = 0u;
    mpServerRequestFunc = nullptr;
    mpServerRequestFuncRsv = nullptr;
    mpServerSuccessFunc = nullptr;
    mpServerSuccessFuncRsv = nullptr;
    mpServerFailedFunc = nullptr;
    mpServerFailedFuncRsv = nullptr;
    mBtnGuideCtrl.setAutoDelete(false);
    mpGUIMsgs.fill(nullptr);
    mInitWindowActiveMode.clear();
    if ((initFlags & 3u) == 1u) {
        if (initFlags & 4u) {
            mInitWindowActiveMode.set(WINDOWACTIVE_INIT_NOACTIVE);
        }
        if (initFlags & 8u) {
            mInitWindowActiveMode.set(WINDOWACTIVE_INIT_FORCEON);
        }
        if (initFlags & 0x10u) {
            mWindowActive.setPrio(nGUIExt::WINDOWACTIVE_PRIO_ERRORDIALOG);
        } else if (isChatSubMenu) {
            orBaseF(BASEF_CTRL_EXECCHAT);
            mWindowActive.setPrio(nGUIExt::WINDOWACTIVE_PRIO_CHATSUBMENU);
        }
        initWindowActive();
    }
    setBasePointerPriority(10u, 1u);
    initInputTextKey();
    mpEmblemColorTable = nullptr;
    mpMsgOnlineStatus = nullptr;
    mpMsgPawnPersonality = nullptr;
    mpMsgPawnFeedbackComment = nullptr;
    mpMsgPawnShareRange = nullptr;
    mpMsgPawnStatus = nullptr;
    mpMsgPlayStyleItem = nullptr;
    mpMsgClanProfileItem = nullptr;
}

__attribute__((noinline)) uGUIBase::~uGUIBase() {
    DDON_STUB("uGUIBase::~uGUIBase")
    /* stub */
}

void uGUIBase::setPS4ShareNG(bool IsNG) {
    if (IsNG) {
        if ((mBaseF & 512u) == 0) {
            static_cast<sGUIExt*>(sGUI::getInstance())->setPS4ShareNG(true);
        }
        mBaseF = mBaseF | 512u;
    } else {
        if ((mBaseF & 512u) != 0) {
            static_cast<sGUIExt*>(sGUI::getInstance())->setPS4ShareNG(false);
        }
        mBaseF = mBaseF & 0xFFFFFDFFu;
    }
}

void uGUIBase::releaseGMD() {
    if (mpGUIMsgs.elems[0] != nullptr) {
        mpGUIMsgs.elems[0]->cResource::release();
        mpGUIMsgs.elems[0] = nullptr;
    }
    if (mpGUIMsgs.elems[1] != nullptr) {
        mpGUIMsgs.elems[1]->cResource::release();
        mpGUIMsgs.elems[1] = nullptr;
    }
    if (mpGUIMsgs.elems[2] != nullptr) {
        mpGUIMsgs.elems[2]->cResource::release();
        mpGUIMsgs.elems[2] = nullptr;
    }
    if (mpGUIMsgs.elems[3] == nullptr) {
        return;
    }
    mpGUIMsgs.elems[3]->cResource::release();
    mpGUIMsgs.elems[3] = nullptr;
}

bool uGUIBase::loadResource() {
    return false;
}

bool uGUIBase::loadResourceBase() {
    bool ret = true;
    if (isBaseF(BASEF_USE_MENU_CMN)) {
        if (mpEmblemColorTable == nullptr) {
            mpEmblemColorTable = static_cast<rEmblemColorTable*>(uiCreateResource(getArcTag(3), rArchiveListArray::convSearchId("RES_ID_EMBLEMCOLORTABLE_ECT"), 129, 0));
            if (mpEmblemColorTable == nullptr) {
                return false;
            }
        }
        if (mpMsgOnlineStatus == nullptr) {
            mpMsgOnlineStatus = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(3), rArchiveListArray::convSearchId("RES_ID_ONLINE_STATUS_GMD"), 129, 0));
            if (mpMsgOnlineStatus == nullptr) {
                return false;
            }
        }
        if (mpMsgPawnPersonality == nullptr) {
            mpMsgPawnPersonality = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(3), rArchiveListArray::convSearchId("RES_ID_PAWN_PERSONALITY_GMD"), 129, 0));
            if (mpMsgPawnPersonality == nullptr) {
                return false;
            }
        }
        if (mpMsgPawnFeedbackComment == nullptr) {
            mpMsgPawnFeedbackComment = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(3), rArchiveListArray::convSearchId("RES_ID_PAWN_FEEDBACK_COMMENT_GMD"), 129, 0));
            if (mpMsgPawnFeedbackComment == nullptr) {
                return false;
            }
        }
        if (mpMsgPawnShareRange == nullptr) {
            mpMsgPawnShareRange = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(3), rArchiveListArray::convSearchId("RES_ID_PAWN_SHARE_RANGE_RES_GMD"), 129, 0));
            if (mpMsgPawnShareRange == nullptr) {
                return false;
            }
        }
        if (mpMsgPawnStatus == nullptr) {
            mpMsgPawnStatus = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(3), rArchiveListArray::convSearchId("RES_ID_PAWN_STATUS_RES_GMD"), 129, 0));
            if (mpMsgPawnStatus == nullptr) {
                return false;
            }
        }
        if (mpMsgPlayStyleItem == nullptr) {
            mpMsgPlayStyleItem = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(3), rArchiveListArray::convSearchId("RES_ID_PLAY_STYLE_ITEM_GMD"), 129, 0));
            if (mpMsgPlayStyleItem == nullptr) {
                return false;
            }
        }
        if (mpMsgClanProfileItem == nullptr) {
            mpMsgClanProfileItem = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(3), rArchiveListArray::convSearchId("RES_ID_CLAN_PROFILE_ITEM_GMD"), 129, 0));
            if (mpMsgClanProfileItem == nullptr) {
                return false;
            }
        }
    }
    if (isBaseF(BASEF_USE_ITEM_INFO)) {
        if (mArcTicketKeep == sArchiveManager::INVALID_TICKET || !sArchiveManager::getInstance()->isTicketLoadFinish(mArcTicketKeep)) {
            ret = false;
        }
    }
    return ret;
}

cResource* uGUIBase::uiCreateResource(u32 arcTag, u32 searchId, u32 mode, t64 update_time) {
    cResource* pRes = sArchiveManager::getInstance()->createRes(arcTag, searchId, mode, false);
    cResource* v2_3;
    if (pRes == nullptr) {
        v2_3 = nullptr;
        return v2_3;
    } else {
        if ((pRes->mState & 1u) != 0) {
            if (update_time != 0) {
                const MtDTI& t0 = pRes->getDTI();
                MT_CTSTR v0_1 = rGUI::DTI.mName;
                for (const MtDTI* v0_0 = &t0;;) {
                    if (v0_1 != v0_0->mName) {
                        if (v0_0->mpParent != nullptr) {
                            v0_0 = v0_0->mpParent;
                        } else {
                            break;
                        }
                    } else {
                        setResourceWithCheck(static_cast<rGUI*>(pRes), update_time, true);
                        v2_3 = pRes;
                        return v2_3;
                    }
                }
            } else {
                v2_3 = pRes;
                return v2_3;
            }
        }
    }
    pRes->release();
    v2_3 = nullptr;
    return v2_3;
}

u32 uGUIBase::getArcTag(u32 index) {
    if (index <= 4u) {
        return mArcTag[index];
    } else {
        return 0;
    }
}

void uGUIBase::setup() {
    uGUI::setup();
    if (loadResourceBase()) {
        mIsEndLoadResource = loadResource();
    }
    if (!mIsEndLoadResource) {
        return;
    }
    sGUI::getInstance()->requestBufferCompaction();
    cGUIInstNull* pInstNull = static_cast<cGUIInstNull*>(getInstanceFromName("Null"));
    setInstNull(pInstNull, false);
    cGUIInstNull* pInstNullDesign = static_cast<cGUIInstNull*>(getInstanceFromName("Null_all"));
    setInstNullDesign(pInstNullDesign);
    cGUIInstAnimation* pInstAnimWindow = static_cast<cGUIInstAnimation*>(getInstanceFromName("window"));
    setInstWindow(pInstAnimWindow);
    cGUIInstAnimation* pInstAnim = static_cast<cGUIInstAnimation*>(getInstanceFromName("window_frame"));
    if (pInstAnim != nullptr) {
        setActiveBar(pInstAnim);
    }
    mDragBar.setup(this, getInstanceFromName("mouse_collision"), MtFloat2(-1.0f, -1.0f), nullptr);
    if (mIsChatSubMenu) {
        setBasePointerPriority(1, 1);
    }
    adjustScale();
    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, mOpenSeNo);
}

void uGUIBase::setInstNull(cGUIInstNull* pInstNull, bool bOptionData) {
    mpInstNullBase = pInstNull;
}

void uGUIBase::cReferenceUIWndwDrag::setup(uGUIBase* pParentGUI, cGUIInstance* pInst, MtFloat2 size, cGUIInstNull* pInstNull) {
    if (pParentGUI == nullptr || pInst == nullptr) {
        return;
    }
    if (pInst->getDTI() != cGUIInstAnimation::DTI) {
        return;
    }
    setParentUnit(pParentGUI);
    registerThis();
    kindCast(mpInstance, pInst);
    if (mpInstance == nullptr) {
        return;
    }
    pInst->setVisible(false);
    mpObjPolygon = static_cast<cGUIObjPolygon*>(getObjectFromId(mpInstance, 2));
    MtFloat2 sizeColision = size;
    if (size.x <= 0.0f) {
        s32 sW = pParentGUI->getVariableParamS32FromName("param_mouse_collision");
        if (sW > 0) {
            sizeColision.x = sW;
        }
    }
    setCollisionSize(sizeColision);
    if (pInstNull != nullptr) {
        mpInstNull = pInstNull;
    } else {
        mpInstNull = mpUnit->getInstNull();
    }
}

void uGUIBase::kill() {
    if (mpItemMgrRequest != nullptr) {
        if (!mpItemMgrRequest->isExit(static_cast<void*>(this))) {
            mpItemMgrRequest->mIsResultCancel = true;
        }
        mpItemMgrRequest = nullptr;
    }
    if ((sQuestManagerExt::mpInstance) != nullptr) {
        cQuestSvRequestManager::popRequest(static_cast<const MtObject*>(this));
    }
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) == 0) {
        if ((mBeFlag - 1u) <= 1u) {
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
        }
    }
    if (mpEmblemColorTable != nullptr) {
        mpEmblemColorTable->release();
        mpEmblemColorTable = nullptr;
    }
    if (mpMsgOnlineStatus != nullptr) {
        mpMsgOnlineStatus->release();
        mpMsgOnlineStatus = nullptr;
    }
    if (mpMsgPawnPersonality != nullptr) {
        mpMsgPawnPersonality->release();
        mpMsgPawnPersonality = nullptr;
    }
    if (mpMsgPawnFeedbackComment != nullptr) {
        mpMsgPawnFeedbackComment->release();
        mpMsgPawnFeedbackComment = nullptr;
    }
    if (mpMsgPawnShareRange != nullptr) {
        mpMsgPawnShareRange->release();
        mpMsgPawnShareRange = nullptr;
    }
    if (mpMsgPawnStatus != nullptr) {
        mpMsgPawnStatus->release();
        mpMsgPawnStatus = nullptr;
    }
    if (mpMsgPlayStyleItem != nullptr) {
        mpMsgPlayStyleItem->release();
        mpMsgPlayStyleItem = nullptr;
    }
    if (mpMsgClanProfileItem != nullptr) {
        mpMsgClanProfileItem->release();
        mpMsgClanProfileItem = nullptr;
    }
}

void uGUIBase::draw(cDraw* pDraw) {
    if (pDraw->getDrawMode() == nDraw::MODE_DEFAULT) {
        if (!fixCameraRelatedScreenPos()) {
            return;
        }
    }
    if (!isGUIMove()) {
        return;
    }
    if (mBaseF & static_cast<sGUIExt*>(sGUI::getInstance())->mNDispGUIFromBaseF) {
        return;
    }
    uGUI::draw(pDraw);
    for (u32 i = 0; i < mAryKeepInScreen.length(); i++) {
        mAryKeepInScreen[i]->mIsDrew = true;
    }
}

void uGUIBase::update() {
    if (!mIsCurrentFuncExecute) {
        return;
    }
    if (mpCurrentFunc == static_cast<void(uGUIBase::*)()>(0)) {
        return;
    }
    (this->*mpCurrentFunc)();
}

void uGUIBase::end() {
    if (!isNoRegistSystemCallBack()) {
        orBaseF(0x100);
        setGUIMove(false);
        return;
    }
    if (mEndReason == END_REASON_START_BTN) {
        orBaseF(8);
    } else if (mEndReason == END_REASON_CLOSE_BTN || mEndReason == END_REASON_CANCEL_BTN) {
        orBaseF(4);
    }
    if (mEndType == 1) {
        mResult = static_cast<GUI_RESULT>(1);
    } else {
        kill();
    }
}

bool uGUIBase::isNoRegistSystemCallBack() {
    if ((mGUIExtNetMgrUseId == 0) && (mpItemMgrRequest == nullptr)) {
        return !cQuestSvRequestManager::hasRequest(static_cast<const MtObject*>(this));
    }
    return false;
}

void uGUIBase::setGUIMove(bool IsMove) {
    if (IsMove) {
        clrBaseF(0x80);
        setInputActive(true);
        setWindowActive(true);
    } else {
        orBaseF(0x80);
        setInputActive(false);
        setWindowActive(false);
    }
}

void uGUIBase::setPriority(u32 uIssueIdx, bool bSetScreenLayer) {
    if (mIsChatSubMenu && uIssueIdx < sGUIExt::PRIO_POINTER_TOP) {
        static_cast<sGUIExt*>(sGUI::getInstance())->returnPriority(uIssueIdx);
        uIssueIdx = static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(sGUIExt::PRIOGRP_ONFADE);
    }
    if (uIssueIdx < sGUIExt::PRIOHANDLE_MAX) {
        mPrioIssueIdx = uIssueIdx;
        u32 uPrio = static_cast<sGUIExt*>(sGUI::getInstance())->getIssuePriority(uIssueIdx);
        uGUI::setPriority(uPrio * 32);
        if (bSetScreenLayer) {
            s32 sPrioGrp = static_cast<sGUIExt*>(sGUI::getInstance())->getPrioGrpFromIssueIdx(uPrio);
            if (0 <= sPrioGrp && sPrioGrp < sGUIExt::PRIOGRP_MAX) {
                static const u32 uTblScrl[20] = {
                    0, 3, 6, 9, 12, 15, 18, 21, 24, 27,
                    30, 33, 36, 39, 46, 49, 52, 55, 58, 61,
                };
                setScreenLayer(uTblScrl[sPrioGrp]);
            }
        }
    }
}

void uGUIBase::replacePriority(u32 uPrioGrp) {
    static_cast<sGUIExt*>(sGUI::getInstance())->returnPriority(mPrioIssueIdx);
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(uPrioGrp), true);
}

bool uGUIBase::fixCameraRelatedScreenPos() {
    return true;
}

bool uGUIBase::loadArchive() {
    bool bLoading = false;
    if (!mIsEndLoadResource) {
        if (mArcTicket == sArchiveManager::INVALID_TICKET && mArcTicketKeep == sArchiveManager::INVALID_TICKET) {
            if (isBaseF(BASEF_USE_MENU_CMN)) {
                setArcTag(rArchiveListArray::convTagId("menu_cmn"), 3, true);
            }
            if (isBaseF(BASEF_USE_ITEM_INFO)) {
                setArcTag(rArchiveListArray::convTagId("item_info"), 4, true);
            }
            bool normalTicket = false;
            bool keepTicket = false;
            for (u32 i = 0; i < GUI_ARC_MAX; i++) {
                if (mArcTag[i] != 0) {
                    if (mArcKeep[i]) {
                        keepTicket = true;
                    } else {
                        normalTicket = true;
                    }
                }
            }
            if (normalTicket || keepTicket) {
                if (normalTicket) {
                    mArcTicket = sArchiveManager::getInstance()->IssueTicket();
                }
                if (keepTicket) {
                    mArcTicketKeep = sArchiveManager::getInstance()->IssueTicket();
                }
                if (mArcTicket != sArchiveManager::INVALID_TICKET) {
                    mArcTicket->setPrio(5);
                    for (u32 i = 0; i < GUI_ARC_MAX; i++) {
                        if (mArcTag[i] != 0) {
                            if (!mArcKeep[i]) {
                                sArchiveManager::getInstance()->addTagEx(mArcTicket, mArcTag[i]);
                            }
                        }
                    }
                    sArchiveManager::getInstance()->attestationTicket(mArcTicket);
                }
                if (mArcTicketKeep != sArchiveManager::INVALID_TICKET) {
                    mArcTicketKeep->setPrio(5);
                    for (u32 i = 0; i < GUI_ARC_MAX; i++) {
                        if (mArcTag[i] != 0) {
                            if (mArcKeep[i]) {
                                sArchiveManager::getInstance()->addTagEx(mArcTicketKeep, mArcTag[i]);
                            }
                        }
                    }
                    sArchiveManager::getInstance()->attestationTicket(mArcTicketKeep);
                }
                bLoading = true;
            } else {
                end();
            }
        } else {
            if (sArchiveManager::getInstance()->isTicketLoadFinish(mArcTicket) && sArchiveManager::getInstance()->isTicketLoadFinish(mArcTicketKeep)) {
                setup();
                if (mArcTicket != sArchiveManager::INVALID_TICKET) {
                    sArchiveManager::getInstance()->returnTicket(mArcTicket);
                    mArcTicket = sArchiveManager::INVALID_TICKET;
                }
                if (!mIsEndLoadResource) {
                    bLoading = true;
                }
            } else {
                bLoading = true;
            }
        }
    }
    return bLoading;
}

void uGUIBase::setArcTag(u32 tagId, u32 index, bool isKeep) {
    if (index <= 4u) {
        mArcTag[index] = tagId;
        mArcKeep[index] = isKeep;
    }
}

__attribute__((weak)) void uGUIBase::move() {
    DDON_STUB("uGUIBase::move")
    /* stub */
}

void uGUIBase::managerWindowActive() {
    if (mWindowActive.isInvalid()) {
        return;
    }
    if (mIsWindowActive) {
        if (!static_cast<sGUIExt*>(sGUI::getInstance())->isWindowActiveEx(mWindowActive)) {
            mIsWindowActive = false;
            setFocusForActiveBar(false);
            static_cast<sGUIExt*>(sGUI::getInstance())->offWindowActive(mWindowActive);
        }
    } else if (static_cast<sGUIExt*>(sGUI::getInstance())->isWindowActive(mWindowActive)) {
        mIsWindowActive = true;
        setFocusForActiveBar(true);
        if (mpReactiveWindowFunc != nullptr) {
            (this->*mpReactiveWindowFunc)();
        }
    }
}

void uGUIBase::moveTextBox() {
    cReferenceUITextBox* const text_box = mpActiveTextBox;
    if (text_box == nullptr) {
        return;
    }
    const u32 event_id = getInputEvent();
    if (event_id == 55) {
        if (text_box->mState != uGUIBase::cReferenceUITextBox::STATE_NONE) {
            if (text_box->mpUnit != nullptr) {
                if (text_box == text_box->mpUnit->mpActiveTextBox) {
                    sKeyboardInterface::getInstance()->requestClose(true);
                    text_box->mpUnit->mpActiveTextBox = nullptr;
                }
            }
            text_box->mState = uGUIBase::cReferenceUITextBox::STATE_NONE;
            text_box->setFocus(text_box->mFocus);
        }
    } else {
        if (event_id == 54) {
            if (text_box->mState != uGUIBase::cReferenceUITextBox::STATE_NONE) {
                if (text_box->mpUnit != nullptr) {
                    if (text_box == text_box->mpUnit->mpActiveTextBox) {
                        sKeyboardInterface::getInstance()->requestClose(false);
                        text_box->mpUnit->mpActiveTextBox = nullptr;
                    }
                }
                text_box->mState = uGUIBase::cReferenceUITextBox::STATE_NONE;
                text_box->setFocus(text_box->mFocus);
            }
        }
    }
}

void uGUIBase::manageCommunicateServer() {
    if (!isRequestServerMove()) {
        return;
    }
    mServerResult = 0;
    switch (mServerRno) {
    case 0:
        if (!(this->*mpServerRequestFunc)()) {
            mServerRno = 2;
        } else {
            mServerRno = 1;
        }
        break;
    case 1:
        switch (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(mServerCommandStatus)) {
        case sNetworkExt::NET_STAT_SUCCESS:
            {
                mServerResult = 1;
                ServerSuccessCallBack func = mpServerSuccessFunc;
                setNextRequestStartServer();
                if (func != nullptr) {
                    (this->*func)();
                }
            }
            break;
        case sNetworkExt::NET_STAT_ERROR:
            mServerResult = 2;
            if (mpServerFailedFunc != nullptr) {
                stopRequestServerMove();
                (this->*mpServerFailedFunc)(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getErrorCode(mServerCommandStatus));
            } else {
                mServerRno = 2;
            }
            break;
        default:
            break;
        }
        break;
    case 2:
        mServerResult = 2;
        if (!static_cast<sNetworkExt*>(sNetwork::getInstance())->isDispErrorDialog()) {
            stopRequestServerMove();
            setServerErrorEnd(static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getErrorCode(mServerCommandStatus));
        }
        break;
    default:
        break;
    }
}

void uGUIBase::moveAutoAlpharingMenu() {
    if (!isBaseF(BASEF_AAM)) {
        return;
    }
    f32 fAddAlpha = 0.1f;
    cGUIInstNull* pInstNull = getInstNull();
    if (pInstNull == nullptr) {
        return;
    }
    MtVector4 v4ColorScale = pInstNull->getColorScale();
    if (sGame::getInstance()->getCharData()->mCharData.mOption.mIsMenuWindowOffAuto) {
        if (sPlayerManager::getInstance() != nullptr) {
            uPlayer* pPlayer = sPlayerManager::getInstance()->getMyPlayer();
            if (pPlayer != nullptr && !pPlayer->isFootWork()) {
                bool bInputOk = false;
                if (sPad::getInstance() != nullptr) {
                    MtVector2 v2Move(static_cast<sPadExt*>(sPad::getInstance())->getGamePad(0)->getAnlgInfoLx(), static_cast<sPadExt*>(sPad::getInstance())->getGamePad(0)->getAnlgInfoLy());
                    if (v2Move.length() > 0.3f) {
                        bInputOk = true;
                    }
                }
                if (sInputManager::getInstance() != nullptr) {
                    if (sInputManager::getInstance()->getCustomKeyOn(nKeyCustom::KEY_CUSTOM_MOVE_LEFT, 0) ||
                        sInputManager::getInstance()->getCustomKeyOn(nKeyCustom::KEY_CUSTOM_MOVE_RIGHT, 0) ||
                        sInputManager::getInstance()->getCustomKeyOn(nKeyCustom::KEY_CUSTOM_MOVE_FORWARD, 0) ||
                        sInputManager::getInstance()->getCustomKeyOn(nKeyCustom::KEY_CUSTOM_MOVE_BACKWARD, 0)) {
                        bInputOk = true;
                    }
                }
                if (bInputOk) {
                    if (!sFlag::getInstance()->chkFlag_SystemFix(5) && !sFlag::getInstance()->chkFlag_SystemFix(6)) {
                        fAddAlpha = -0.1f;
                    }
                }
            }
        }
    }
    v4ColorScale.w += fAddAlpha;
    if (v4ColorScale.w < 0.5f) {
        v4ColorScale.w = 0.5f;
    } else if (v4ColorScale.w > 1.0f) {
        v4ColorScale.w = 1.0f;
    }
    pInstNull->setColorScale(v4ColorScale);
}

void uGUIBase::cKeepInScreen::update() {
    if (!mEnable) {
        return;
    }
    if (mpParentGUI == nullptr) {
        return;
    }
    if (mpInst == nullptr) {
        return;
    }
    if (!mpInst->isExecute()) {
        return;
    }
    if (!mIsDrew) {
        return;
    }
    mIsDrew = false;
    mWaitFrm += mpParentGUI->getDeltaTime();
    if (mWaitFrm < 3.0f) {
        return;
    }
    MtRect rect;
    rect = mpInst->getBoundingBox2D() * mRate;
    rect.l += mpParentGUI->mPos.x;
    rect.t += mpParentGUI->mPos.y;
    rect.r += mpParentGUI->mPos.x;
    rect.b += mpParentGUI->mPos.y;
    MtRect rectScreen(sRender::getInstance()->getScreenSize());
    f32 fWidthSafe = rectScreen.r * 0.9f;
    f32 fHeightSafe = rectScreen.b * 0.9f;
    rectScreen.l = (rectScreen.r - fWidthSafe) * 0.5f;
    rectScreen.t = (rectScreen.b - fHeightSafe) * 0.5f;
    rectScreen.r = rectScreen.l + fWidthSafe;
    rectScreen.b = rectScreen.t + fHeightSafe;
    MtVector3 vPosAdd(0.0f, 0.0f, 0.0f);
    if (rect.l < rectScreen.l) {
        vPosAdd.x = rectScreen.l - rect.l;
    } else if (rect.r > rectScreen.r) {
        vPosAdd.x = rectScreen.r - rect.r;
    }
    if (rect.t < rectScreen.t) {
        vPosAdd.y = rectScreen.t - rect.t;
    } else if (rect.b > rectScreen.b) {
        vPosAdd.y = rectScreen.b - rect.b;
    }
    cGUIInstNull* pInstNull = mpParentGUI->getInstNull();
    if (pInstNull != nullptr) {
        pInstNull->setPositionX(pInstNull->getPositionX() + vPosAdd.x);
        pInstNull->setPositionY(pInstNull->getPositionY() + vPosAdd.y);
    }
}

void uGUIBase::moveInput() {
}

void uGUIBase::moveEvent() {
}

void uGUIBase::setInputEvent(u32 EventId) {
    mInputEventId = EventId;
    switch (EventId - 4u) {
        case 0:
        {
            mSMENUdecide = true;
            break;
        }
        case 1:
        {
            mSMENUcancel = true;
            break;
        }
        case 2:
        {
            mSMENUchkout = true;
            break;
        }
        case 3:
        {
            mSMENUtopbtn = true;
            break;
        }
        case 4:
        {
            mSMENUdecide = true;
            mSMENUcancel = true;
            break;
        }
        default:
        {
            break;
        }
    }
}

void uGUIBase::setWindowActive(bool IsActive) {
    if (mWindowActive.isInvalid()) {
        return;
    }
    if (IsActive) {
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(mWindowActive);
    } else {
        mIsWindowActive = false;
        setFocusForActiveBar(false);
        static_cast<sGUIExt*>(sGUI::getInstance())->offWindowActive(mWindowActive);
    }
}

bool uGUIBase::isEnableControlExecution() const {
    if (mResult == RESULT_EXIT) {
        return false;
    }
    if (!isInputActive()) {
        return false;
    }
    if (mIsStopAllControl) {
        return false;
    }
    if (mSuspendFlag) {
        return false;
    }
    if ((static_cast<sGUIExt*>(sGUI::getInstance())->mMenuUIF & sGUIExt::MENUIF_ERRDIALOG) != 0 || static_cast<sGUIExt*>(sGUI::getInstance())->isSpUIF(sGUIExt::SPUIF_KEYCONFIG_INPUT)) {
        if (!isBaseF(BASEF_CTRL_EXECERROR)) {
            return false;
        }
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isChatMenuUI()) {
        if (!isBaseF(BASEF_CTRL_EXECCHAT)) {
            return false;
        }
    }
    return true;
}

void uGUIBase::setFocusForActiveBar(bool IsActive) {
    if (mpActiveBar != nullptr) {
        mpActiveBar->setVisible(!mIsActiveBarForceDispOff && IsActive);
    }
}

void uGUIBase::takeOverEndFlag(uGUIBase* pBaseGUI) {
    if (pBaseGUI == nullptr) {
        return;
    }
    if ((pBaseGUI->mBaseF & 4u) != 0) {
        mBaseF = mBaseF | 4u;
    } else {
        if ((pBaseGUI->mBaseF & 8u) != 0) {
            mBaseF = mBaseF | 8u;
        }
    }
}

void uGUIBase::executedMsgEventNtc(s32 reason) {
    if (reason == 8) {
        mEndReason = END_REASON_START_BTN;
    } else {
        if (reason == 5) {
            mEndReason = END_REASON_CANCEL_BTN;
        } else {
            mEndReason = END_REASON_DEFAULT;
        }
    }
}

void uGUIBase::moveAfter() {
    this->uGUI::moveAfter();
}

bool uGUIBase::isStartEnd() const {
    return ((mBaseF & 8u) != 0) || (mEndReason == END_REASON_START_BTN);
}

bool uGUIBase::errorResourceCheck(rGUI* pResource) {
    return pResource != nullptr;
}

void uGUIBase::cVerticalList::setCurrentPos(s32 sPos, bool bDisableLoop) {
    const s32 sPosInit = mCurrentPos;
    cControl::setCurrentPos(sPos, bDisableLoop);
    if (sPosInit == mCurrentPos && mLocate < mItemNum && mLocate < mVisibleSize) {
        return;
    }
    
    mOldLocate = mLocate;
    mLocate += mCurrentPos - mOldPos;
    if (mEnableLoop || mEnableTrgLoop) {
        if (mLocate < 0) {
            if (mCurrentPos >= mItemNum - 1) {
                mLocate = mVisibleSize - 1;
            } else {
                mLocate = 0;
            }
        } else if (mLocate > mVisibleSize - 1) {
            if (mCurrentPos > 0) {
                mLocate = mVisibleSize - 1;
            } else {
                mLocate = 0;
            }
        }
    } else {
        const s32 t1 = mLocate < 0 ? 0 : mLocate;
        mLocate = t1 > mVisibleSize - 1 ? mVisibleSize - 1 : t1;
    }
    
    if (mLocate < 0) {
        mLocate = 0;
    } else if (mLocate > mItemNum - 1) {
        mLocate = mItemNum - 1;
    }
}

bool uGUIBase::cVerticalList::execute() {
    return this->cControl::execute();
}

void uGUIBase::cVerticalList::checkLoop(u32 uKeyOnF, s32 sMoveDir, nGUIExt::MSG_REASON Reason, s32& sAddPos) {
    cControl::checkLoop(uKeyOnF, sMoveDir, Reason, sAddPos);
    if (mIsScrollList && sMoveDir != 0 && (Reason == nGUIExt::TRG_LEFT || Reason == nGUIExt::TRG_RIGHT)) {
        s32 current_pos = mCurrentPos;
        s32 item_num = mItemNum;
        if (sAddPos + current_pos >= item_num) {
            sAddPos = item_num - current_pos - 1;
        } else if (sAddPos + current_pos < 0) {
            sAddPos = -current_pos;
        }
    }
}

s32 uGUIBase::cVerticalList::getInputDirection(nGUIExt::MSG_REASON Reason) const {
    if (Reason != nGUIExt::BTN_START) {
        if (Reason == nGUIExt::TRG_DOWN) {
            return 1;
        } else {
            if (isScrollList()) {
                return static_cast<s32>((Reason == nGUIExt::TRG_LEFT) ? static_cast<unsigned int>(-getVisibleSize()) : getVisibleSize());
            } else {
                return 0;
            }
        }
    } else {
        return -1;
    }
}

void uGUIBase::cHorizontalList::setCurrentPos(s32 sPos, bool bDisableLoop) {
    s32 sPosInit = mCurrentPos;
    cControl::setCurrentPos(sPos, bDisableLoop);
    
    if (sPosInit == mCurrentPos && mLocate < mItemNum && mLocate < mVisibleSize) {
        return;
    }
    
    mOldLocate = mLocate;
    mLocate += mCurrentPos - mOldPos;
    if (mEnableLoop || mEnableTrgLoop) {
        if (mLocate < 0) {
            if (mCurrentPos >= mItemNum - 1) {
                mLocate = mVisibleSize - 1;
            } else {
                mLocate = 0;
            }
        } else if (mLocate > mVisibleSize - 1) {
            if (mCurrentPos > 0) {
                mLocate = mVisibleSize - 1;
            } else {
                mLocate = 0;
            }
        }
    } else {
        s32 t1 = mLocate < 0 ? 0 : mLocate;
        mLocate = t1 > mVisibleSize - 1 ? mVisibleSize - 1 : t1;
    }
    
    if (mLocate < 0) {
        mLocate = 0;
    } else if (mLocate > mItemNum - 1) {
        mLocate = mItemNum - 1;
    }
}

bool uGUIBase::cHorizontalList::execute() {
    return this->cControl::execute();
}

s32 uGUIBase::cHorizontalList::getInputDirection(nGUIExt::MSG_REASON Reason) const {
    if (isTabType()) {
        if (Reason != nGUIExt::TRG_LB) {
            return Reason == nGUIExt::TRG_RB;
        }
    } else {
        if (Reason != nGUIExt::TRG_LEFT) {
            return Reason == nGUIExt::TRG_RIGHT;
        }
    }
    return -1;
}

u32 uGUIBase::cMatrix::resetItemNum(s32 num, s32 col, const u32* tags, s32 pos, u32 flag) {
    mColumn = col;
    mRow = (num / col) + ((num % col) > 0);
    return this->cControl::resetItemNum(num, tags, pos);
}

bool uGUIBase::cMatrix::execute() {
    return this->cControl::execute();
}

bool uGUIBase::cMatrix::isUpperRow() {
    return mCurrentRow <= 0;
}

bool uGUIBase::cMatrix::isLastRow() {
    return mCurrentRow >= (mRow - 1);
}

void uGUIBase::cMatrix::setCurrentPos(s32 sPos, bool bDisableLoop) {
    if (mColumn <= 0 || mRow <= 0 || mVisibleW <= 0 || mVisibleH <= 0) {
        return;
    }
    s32 sOldColumn = mCurrentColumn;
    s32 sOldRow = mCurrentRow;
    cControl::setCurrentPos(sPos, bDisableLoop);
    mCurrentColumn = mCurrentPos % mColumn;
    mCurrentRow = mCurrentPos / mColumn;
    mLocateX += mCurrentColumn - sOldColumn;
    if (mLocateX < 0) {
        mLocateX = 0;
    } else {
        mLocateX = mLocateX > mVisibleW - 1 ? mVisibleW - 1 : mLocateX;
    }
    mLocateY += mCurrentRow - sOldRow;
    if (mLocateY < 0) {
        mLocateY = 0;
    } else {
        mLocateY = mLocateY > mVisibleH - 1 ? mVisibleH - 1 : mLocateY;
    }
}

void uGUIBase::cMatrix::setCurrentColumn(s32 sCol) {
    setCurrentPos(sCol + (mColumn * mCurrentRow), false);
}

void uGUIBase::cMatrix::setCurrentRow(s32 sRow) {
    setCurrentPos(mCurrentColumn + (sRow * mColumn), false);
}

s32 uGUIBase::cMatrix::getVisibleTopPosX() const {
    return mCurrentColumn - mLocateX;
}

s32 uGUIBase::cMatrix::getVisibleTopPosY() const {
    return mCurrentRow - mLocateY;
}

void uGUIBase::cMatrix::addVisibleTopPos(s32 add) {
    s32 t0 = mLocateY;
    mLocateY = add + t0;
    if (((((mCurrentRow - add) - t0) + mVisibleH) - mRow) > 0) {
        mLocateY = (mCurrentRow + mVisibleH) - mRow;
    }
    if (((mCurrentRow - add) - t0) <= -1) {
        mLocateY = mCurrentRow;
    }
}

__attribute__((weak)) void uGUIBase::cMatrix::checkLoop(u32 uKeyOnF, s32 sMoveDir, nGUIExt::MSG_REASON Reason, s32& sAddPos) {
    DDON_STUB("uGUIBase::cMatrix::checkLoop")
    /* stub */
}

s32 uGUIBase::cMatrix::getInputDirection(nGUIExt::MSG_REASON Reason) const {
    if ((Reason & -3) != 0) {
        return (Reason & -3) == 1;
    } else {
        return -1;
    }
}

void uGUIBase::cVerticalList::setUsePresetSE(bool bUse) {
    this->cControl::setUsePresetSE(bUse);
}

void uGUIBase::cHorizontalList::setUsePresetSE(bool bUse) {
    this->cControl::setUsePresetSE(bUse);
}

void uGUIBase::cMatrix::setUsePresetSE(bool bUse) {
    this->cControl::setUsePresetSE(bUse);
}

void uGUIBase::cMaskScroll::setup(cGUIObject* pObj, f32 fMaskWidth, f32 fStartFrame, f32 fEndWaitFrame, f32 fMoveX, bool bLoop) {
    if (pObj == nullptr) {
        return;
    }
    if (mpObj != nullptr) {
        switch (mDTIType) {
        case 1:
            static_cast<cGUIObjPolygon*>(mpObj)->setPositionX(mPosXInit);
            break;
        case 2:
            static_cast<cGUIObjMessage*>(mpObj)->setPositionX(mPosXInit);
            break;
        }
    }
    mDTIType = 0;
    if (pObj->isKindOf(cGUIObjPolygon::DTI)) {
        mDTIType = 1;
    } else if (pObj->isKindOf(cGUIObjMessage::DTI)) {
        mDTIType = 2;
    }
    if (mDTIType == 0) {
        return;
    }
    mpObj = pObj;
    mCurrentFrame = 0.0f;
    mStartFrame = fStartFrame;
    mEndWaitFrame = fEndWaitFrame;
    mMaskWidth = fMaskWidth;
    mMoveX = fMoveX;
    mPosXInit = static_cast<cGUIObj2D*>(pObj)->getPositionX();
    mScrX = 0.0f;
    mScrXTarget = 0.0f;
    mRno = 0;
    mIsLoop = bLoop;
}

uGUIBase::cKeepInScreen::~cKeepInScreen() {
    if (mpParentGUI != nullptr) {
        mpParentGUI->mAryKeepInScreen.erase(this);
    }
}

void uGUIBase::cKeepInScreen::setup(uGUIBase* pGUI, cGUIInstance* pInst, bool bEnable) {
    if (pGUI != nullptr) {
        mEnable = bEnable;
        mpParentGUI = pGUI;
        mpInst = pInst;
        if (pGUI->mAryKeepInScreen.MtArray::find(this) < 0) {
            pGUI->mAryKeepInScreen.add(this);
        }
    }
}

void uGUIBase::cMsgAnalyzer::setMsgAnalyzerWork(u32 uIdx, MT_CTSTR pAnalyzeMsg) {
    if (uIdx <= 9u) {
        mMAW[uIdx].mEnable = true;
        if (pAnalyzeMsg != mMAW[uIdx].mAnalyzeMsg.ptr()) {
            if (mMAW[uIdx].mAnalyzeMsg.value != nullptr) {
                if (sceAtomicAdd32Relaxed(&mMAW[uIdx].mAnalyzeMsg.value->ref, -1) == 1) {
                    (MtString::mpAllocator)->memFree(static_cast<void*>(mMAW[uIdx].mAnalyzeMsg.value));
                }
                mMAW[uIdx].mAnalyzeMsg.value = nullptr;
            }
            if (pAnalyzeMsg != nullptr) {
                size_t t0 = strlen(pAnalyzeMsg);
                if (static_cast<unsigned int>(t0) != 0) {
                    void* t1 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t0)) + 12, 16u);
                    mMAW[uIdx].mAnalyzeMsg.value = static_cast<MtString::STRING*>(t1);
                    mMAW[uIdx].mAnalyzeMsg.value->ref = 1;
                    mMAW[uIdx].mAnalyzeMsg.value->length = static_cast<unsigned int>(t0);
                    strcpy(reinterpret_cast<char*>(mMAW[uIdx].mAnalyzeMsg.value->str), pAnalyzeMsg);
                } else {
                    mMAW[uIdx].mAnalyzeMsg.value = nullptr;
                }
            } else {
                mMAW[uIdx].mAnalyzeMsg.value = nullptr;
            }
        }
    }
}

void uGUIBase::cMsgAnalyzer::setMsgAnalyzerWork(u32 uIdx, s32 sAnalyzeNum) {
    if (uIdx <= 9u) {
        mMAW[uIdx].mEnable = true;
        mMAW[uIdx].mAnalyzeNum = sAnalyzeNum;
    }
}

void uGUIBase::cMsgAnalyzer::setObjectMessage(uGUIBase* pUnit, cGUIObject* pObj, MT_CTSTR msg, u32 uGenderType, bool bAutoWrap) {
    if (pUnit != nullptr) {
        for (u32 i = 0; i < 10; ++i) {
            if (mMAW[i].mEnable) {
                pUnit->setMsgAnalyzerWork(i, mMAW[i].mAnalyzeNum);
                pUnit->setMsgAnalyzerWork(i, mMAW[i].mAnalyzeMsg);
            }
        }
        pUnit->setObjectMessage(pObj, msg, uGenderType, bAutoWrap);
    }
}

void uGUIBase::setMsgAnalyzerWork(u32 uIdx, s32 sAnalyzeNum) {
    if (uIdx <= 9u) {
        mMsgAnalyzerWork[uIdx].mEnable = true;
        mMsgAnalyzerWork[uIdx].mAnalyzeNum = sAnalyzeNum;
    }
}

void uGUIBase::setMsgAnalyzerWork(u32 uIdx, MT_CTSTR pAnalyzeMsg) {
    if (uIdx <= 9u) {
        mMsgAnalyzerWork[uIdx].mEnable = true;
        if (pAnalyzeMsg != mMsgAnalyzerWork[uIdx].mAnalyzeMsg.ptr()) {
            if (mMsgAnalyzerWork[uIdx].mAnalyzeMsg.value != nullptr) {
                if (sceAtomicAdd32Relaxed(&mMsgAnalyzerWork[uIdx].mAnalyzeMsg.value->ref, -1) == 1) {
                    (MtString::mpAllocator)->memFree(static_cast<void*>(mMsgAnalyzerWork[uIdx].mAnalyzeMsg.value));
                }
                mMsgAnalyzerWork[uIdx].mAnalyzeMsg.value = nullptr;
            }
            if (pAnalyzeMsg != nullptr) {
                size_t t0 = strlen(pAnalyzeMsg);
                if (static_cast<unsigned int>(t0) != 0) {
                    void* t1 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t0)) + 12, 16u);
                    mMsgAnalyzerWork[uIdx].mAnalyzeMsg.value = static_cast<MtString::STRING*>(t1);
                    mMsgAnalyzerWork[uIdx].mAnalyzeMsg.value->ref = 1;
                    mMsgAnalyzerWork[uIdx].mAnalyzeMsg.value->length = static_cast<unsigned int>(t0);
                    strcpy(reinterpret_cast<char*>(mMsgAnalyzerWork[uIdx].mAnalyzeMsg.value->str), pAnalyzeMsg);
                } else {
                    mMsgAnalyzerWork[uIdx].mAnalyzeMsg.value = nullptr;
                }
            } else {
                mMsgAnalyzerWork[uIdx].mAnalyzeMsg.value = nullptr;
            }
        }
    }
}

void uGUIBase::setObjectMessage(cGUIObject* pObj, MT_CTSTR msg, u32 uGenderType, bool bAutoWrap) {
    if (pObj == nullptr) {
        return;
    }
    if (pObj->getDTI() != cGUIObjMessage::DTI) {
        return;
    }
    if (msg == nullptr) {
        static_cast<cGUIObjMessage*>(pObj)->setMessage(nullptr);
        return;
    }
    u32 uSrcLength = static_cast<u32>(strlen(msg));
    MT_STR msgAlloc = static_cast<MT_STR>(MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memAlloc(uSrcLength * 4 + 4, 16));
    if (msgAlloc == nullptr) {
        return;
    }
    strcpy(msgAlloc, msg);
    bool bConvertToUTF8 = true;
    MtCharset::eEncodingType type = MtCharset::estimateCharEncoding(msgAlloc, uSrcLength);
    switch (type) {
    case MtCharset::ET_ASCII:
    case MtCharset::ET_UTF8:
    case MtCharset::ET_UTF8N:
        bConvertToUTF8 = false;
        break;
    default:
        break;
    }
    if (bConvertToUTF8) {
        MT_STR msgAlloc2 = static_cast<MT_STR>(MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memAlloc(uSrcLength * 4 + 4, 16));
        if (msgAlloc2 != nullptr) {
            convertToUTF8(msgAlloc2, msgAlloc, type, uSrcLength);
            strcpy(msgAlloc, msgAlloc2);
            uSrcLength = static_cast<u32>(strlen(msgAlloc));
            MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(msgAlloc2);
        }
    }
    if (bAutoWrap) {
        MT_STR msgAlloc2 = static_cast<MT_STR>(MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memAlloc(uSrcLength * 2 + 2, 16));
        if (msgAlloc2 != nullptr) {
            autoWrapMessage(
                msgAlloc2,
                msgAlloc,
                uSrcLength,
                static_cast<cGUIObjMessage*>(pObj)->getFontSize(),
                static_cast<cGUIObjMessage*>(pObj)->getSize(),
                static_cast<cGUIObjMessage*>(pObj)->getLetterSpace(),
                static_cast<cGUIObjMessage*>(pObj)->getFont(static_cast<cGUIObjMessage*>(pObj)->getFontSlot())
            );
            strcpy(msgAlloc, msgAlloc2);
            uSrcLength = static_cast<u32>(strlen(msgAlloc));
            MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(msgAlloc2);
        }
    }
    nGUI::GENDER SGender = nGUI::GENDER_MALE;
    nGUI::GENDER LGender = nGUI::GENDER_MALE;
    nGUI::GENDER PGender = nGUI::GENDER_MALE;
    uPlayer* pPlayer = sPlayerManager::getInstance()->getMyPlayer();
    if (pPlayer != nullptr) {
        PGender = (pPlayer->getSex() == 0) ? nGUI::GENDER_MALE : nGUI::GENDER_FEMALE;
    }
    switch (uGenderType) {
    case GENDERTYPE_MTOM:
        SGender = nGUI::GENDER_MALE;
        LGender = nGUI::GENDER_MALE;
        break;
    case GENDERTYPE_MTOF:
        SGender = nGUI::GENDER_MALE;
        LGender = nGUI::GENDER_FEMALE;
        break;
    case GENDERTYPE_FTOM:
        SGender = nGUI::GENDER_FEMALE;
        LGender = nGUI::GENDER_MALE;
        break;
    case GENDERTYPE_FTOF:
        SGender = nGUI::GENDER_FEMALE;
        LGender = nGUI::GENDER_FEMALE;
        break;
    case GENDERTYPE_PTOM:
        SGender = PGender;
        LGender = nGUI::GENDER_MALE;
        break;
    case GENDERTYPE_PTOF:
        SGender = PGender;
        LGender = nGUI::GENDER_FEMALE;
        break;
    case GENDERTYPE_MTOP:
        SGender = nGUI::GENDER_MALE;
        LGender = PGender;
        break;
    case GENDERTYPE_FTOP:
        SGender = nGUI::GENDER_FEMALE;
        LGender = PGender;
        break;
    default:
        break;
    }
    static_cast<cGUIObjMessage*>(pObj)->setGenderMessage(msgAlloc, SGender, LGender, uSrcLength);
    MtMemory::getAllocator(MtMemoryAllocator::TEMPORARY)->memFree(msgAlloc);
    if (mMsgAnalyzeAutoClear) {
        clearMsgAnalyzerWork();
    } else {
        clearMsgAnalyzerCount();
    }
}

void uGUIBase::adjustScale() {
    cGUIInstNull* t0 = mpInstNullBase;
    f32 t1 = getScaleForDefaultResolution(1.0f);
    if (t0 == nullptr) {
        return;
    }
    t0->setScaleX(t1);
    t0->setScaleY(t1);
    t0->setScaleZ(t1);
}

void uGUIBase::updateScaleForWindow(f32& fScaleRate) {
}

f32 uGUIBase::getScaleForDefaultResolution(f32 fScaleRate) {
    return cGUIUtility::getScaleForDefaultResolution(fScaleRate);
}

bool uGUIBase::isHitInstanceChild(cGUIInstance* pInstance, const MtVector3& pt, f32 ratio) const {
    if (pInstance == nullptr) {
        return false;
    }
    bool bHit = isHitInstance(pInstance, pt, ratio);
    if (bHit) {
        return true;
    }
    for (cGUIInstance* pInstChild = pInstance->getChild(); pInstChild != nullptr; pInstChild = pInstChild->getNext()) {
        if (isHitInstanceChild(pInstChild, pt, ratio)) {
            return true;
        }
    }
    return false;
}

__attribute__((weak)) void uGUIBase::deleteDuplicateAll() {
    DDON_STUB("uGUIBase::deleteDuplicateAll")
    /* stub */
}

__attribute__((weak)) void uGUIBase::deleteDuplicateInstance(cGUIInstance* pInst) {
    DDON_STUB("uGUIBase::deleteDuplicateInstance")
    /* stub */
}

void uGUIBase::deleteDuplicateInstanceAll() {
    if (mDuplicates.mLength == 0) {
        deleteDuplicateAll();
        return;
    }
    u32 i = 0;
    do {
        deleteInstance(mDuplicates.mpArray[i]->mpInst);
        i += 1u;
    } while (i < mDuplicates.mLength);
    deleteDuplicateAll();
}

void uGUIBase::setInstanceVisible(cGUIInstance* pInst, bool bVisible) {
    if (pInst == nullptr) {
        return;
    }
    pInst->setVisible(bVisible);
}

void uGUIBase::setInstanceVisible(u32 instId, bool bVisible) {
    cGUIInstance* pInst = getInstance(instId, false);
    if (pInst == nullptr) {
        return;
    }
    pInst->setVisible(bVisible);
}

void uGUIBase::setInstanceVisibleTree(cGUIInstance* pInst, bool bVisible) {
    if (pInst != nullptr) {
        pInst->setVisible(bVisible);
        for (cGUIInstance* v0_3 = pInst->mpChild;;) {
            if (v0_3 == nullptr) {
                break;
            } else {
                setInstanceVisibleTree(v0_3, bVisible);
                v0_3 = v0_3->mpNext;
            }
        }
    }
}

void uGUIBase::setInstanceExecute(cGUIInstance* pInst, bool bExecute) {
    if (pInst == nullptr) {
        return;
    }
    pInst->setExecute(bExecute);
}

void uGUIBase::setInstanceExecuteTree(cGUIInstance* pInst, bool bExecute) {
    if (pInst != nullptr) {
        pInst->setExecute(bExecute);
        for (cGUIInstance* v0_3 = pInst->mpChild;;) {
            if (v0_3 == nullptr) {
                break;
            } else {
                setInstanceExecuteTree(v0_3, bExecute);
                v0_3 = v0_3->mpNext;
            }
        }
    }
}

void uGUIBase::copyInstanceExecuteTree(cGUIInstance* pTreeOrg, cGUIInstance* pTreeDup) {
    if (pTreeOrg != nullptr) {
        if (pTreeDup != nullptr) {
            pTreeDup->setExecute(static_cast<bool>((pTreeOrg->mAttr & 8u) >> 3));
            if (pTreeOrg->mpChild != nullptr) {
                cGUIInstance* v0_3 = pTreeDup->mpChild;
                for (cGUIInstance* v0_10 = pTreeOrg->mpChild;;) {
                    if (v0_3 == nullptr) {
                        break;
                    } else {
                        copyInstanceExecuteTree(v0_10, v0_3);
                        if (v0_10->mpNext == nullptr) {
                            break;
                        } else {
                            v0_3 = v0_3->mpNext;
                            v0_10 = v0_10->mpNext;
                        }
                    }
                }
            }
        }
    }
}

MtVector4 uGUIBase::getInstancePositionRoot(cGUIInstance* pInst, MtVector3* pScaleRoot) {
    if (pInst == nullptr || !pInst->isKindOf(cGUIInstNull::DTI)) {
        return MtVector4::Zero;
    }
    cGUIInstance* pInstParent = pInst->getParent();
    MtVector3 v3ScaleRoot(1.0f, 1.0f, 1.0f);
    if (pScaleRoot == nullptr) {
        pScaleRoot = &v3ScaleRoot;
    }
    MtVector4 v4PosParent = getInstancePositionRoot(pInstParent, pScaleRoot);
    cGUIInstNull* pInstNullCurrent = static_cast<cGUIInstNull*>(pInst);
    MtVector4 v4PosCurrent = pInstNullCurrent->getPosition();
    pScaleRoot->x *= pInstNullCurrent->getScaleX();
    pScaleRoot->y *= pInstNullCurrent->getScaleY();
    pScaleRoot->z *= pInstNullCurrent->getScaleZ();
    v4PosCurrent.x *= pScaleRoot->x;
    v4PosCurrent.y *= pScaleRoot->y;
    v4PosCurrent.z *= pScaleRoot->z;
    v4PosCurrent += v4PosParent;
    return v4PosCurrent;
}

void uGUIBase::setMessageColor(cGUIObject* pObj, const MtColor& color) {
    if (pObj != nullptr) {
        const MtDTI& t0 = pObj->getDTI();
        MT_CTSTR v0_1 = cGUIObjMessage::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                static_cast<cGUIObjMessage*>(pObj)->setColor(color);
                return;
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
}

bool uGUIBase::autoWrapMessage(MT_STR pDst, MT_CTSTR pSrc, u32 srcLength, MtSize size, MtFloat2 region, s32 letterSpace, const rGUIFont* pFont) {
    if (pFont == nullptr) {
        return false;
    }
    
    f32 ratio = (size.w > 0) ? (static_cast<f32>(size.w) / static_cast<f32>(pFont->getFontSize())) : 1.0f;
    u32 bytes = 0;
    f32 lineWidth = 0.0f;
    MT_CTSTR srcPos = pSrc;
    MT_STR dstPos = pDst;
    
    do {
        MT_CHAR code[8];
        bytes = MtCharset::getCharUTF8(code, srcPos, 0);
        code[bytes] = '\0';
        u32 unicode = MtCharset::getUnicodeUTF8(code);
        if (unicode == '\n') {
            lineWidth = 0.0f;
        } else if (unicode == '\r') {
            lineWidth = 0.0f;
            bytes = 2;
        } else if (unicode == '\0') {
            break;
        } else {
            const rGUIFont::CHAR* pChar = pFont->getChar(unicode);
            if (pChar == nullptr) {
                pChar = pFont->getChar(' ');
            }
            f32 charWidth = (pChar != nullptr) ? (ratio * static_cast<f32>(pChar->w)) : 0.0f;
            f32 dstLength = lineWidth + charWidth + static_cast<f32>(letterSpace);
            if (dstLength > region.x) {
                *dstPos = '\n';
                ++dstPos;
                lineWidth = 0.0f;
                continue;
            }
            lineWidth = dstLength;
        }
    
        for (u32 i = 0; i < bytes; ++i) {
            *dstPos = *srcPos;
            ++srcPos;
            ++dstPos;
        }
    } while (bytes != 0 && static_cast<u64>(srcPos - pSrc) < srcLength);
    
    *dstPos = '\0';
    return true;
}

void uGUIBase::setObjectMessageFromId(u32 instId, u32 objId, MT_CTSTR msg, u32 uGenderType, bool bAutoWrap) {
    cGUIInstance* pInst = getInstance(instId, false);
    setObjectMessageFromId(pInst, objId, msg, uGenderType, bAutoWrap);
}

void uGUIBase::setObjectMessageFromId(cGUIInstance* pInst, u32 objId, MT_CTSTR msg, u32 uGenderType, bool bAutoWrap) {
    if (pInst != nullptr) {
        this->setObjectMessage(static_cast<cGUIInstAnimation*>(pInst)->getObjectFromId(objId), msg, uGenderType, bAutoWrap);
    }
}

void uGUIBase::setObjectMessageAdjustSize(cGUIObject* pObj, MT_CTSTR msg, u32 uGenderType, bool bAutoWrap) {
    cGUIObjMessage* pObjMsg = static_cast<cGUIObjMessage*>(pObj);
    cGUIUtility::setSizeX(pObjMsg, 1024.0f);
    setObjectMessage(pObj, msg, uGenderType, bAutoWrap);
    cGUIUtility::setSizeX(pObjMsg, cGUIUtility::getMsgWidth(pObjMsg));
}

void uGUIBase::setObjectMessageFit(cGUIObjMessage* pObjMsg, MT_CTSTR msg, size_t size) {
    MT_CHAR* buf = static_cast<MT_CHAR*>(__builtin_alloca(size));
    const bool isCut = cGUIUtility::SetFitString(buf, size, msg, pObjMsg, cGUIUtility::DefaultEllipsis);
    if (isCut) {
        setObjectMessage(pObjMsg, buf, 0, false);
    } else {
        setObjectMessage(pObjMsg, msg, 0, false);
    }
}

cGUIObject* uGUIBase::getObjectFromId(cGUIInstance* pInst, u32 uId) {
    if (pInst != nullptr) {
        return static_cast<cGUIInstAnimation*>(pInst)->getObjectFromId(uId);
    }
    return nullptr;
}

cGUIObject* uGUIBase::getObjectFromId(u32 uInstId, u32 uId) {
    cGUIInstAnimation* pInst = static_cast<cGUIInstAnimation*>(getInstance(uInstId, false));
    if (pInst != nullptr) {
        if (pInst->mpObjRoot != nullptr) {
            return pInst->mpObjRoot->getObjectFromId(uId);
        }
    }
    return nullptr;
}

MtVector2 uGUIBase::getObjectScreenPos(cGUIObject* pObj, const MtVector3& offset) {
    MtVector2 obj_pos;
    if (pObj != nullptr) {
        const f32 t0 = offset.y;
        f32 t1 = pObj->mMat.m[3].y;
        obj_pos.x = offset.x + pObj->mMat.m[3].x;
        obj_pos.y = t0 + t1;
        return obj_pos;
    } else {
        obj_pos.x = MtVector2::Zero.x;
        obj_pos.y = MtVector2::Zero.y;
        return obj_pos;
    }
}

MtVector2 uGUIBase::getInstanceScreenPos(cGUIInstance* pInst, const MtVector3& offset) {
    MtVector2 inst_pos;
    if (pInst != nullptr) {
        const f32 t0 = offset.y;
        f32 t1 = pInst->mMat.m[3].y;
        inst_pos.x = offset.x + pInst->mMat.m[3].x;
        inst_pos.y = t0 + t1;
        return inst_pos;
    } else {
        inst_pos.x = MtVector2::Zero.x;
        inst_pos.y = MtVector2::Zero.y;
        return inst_pos;
    }
}

void uGUIBase::setSequenceId(cGUIInstAnimation* pInstAnim, u32 uSeqId, bool bReset) {
    if (pInstAnim != nullptr) {
        const MtDTI& t0 = pInstAnim->getDTI();
        MT_CTSTR v0_1 = cGUIInstAnimation::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                pInstAnim->setSequenceId(uSeqId);
                if (bReset) {
                    pInstAnim->resetCurrentFrame();
                }
                return;
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
}

void uGUIBase::setStatusGauge(cGUIObject* pObjGauge, cGUIObject* pObjMsgValue, f32 value, f32 max_value, bool isInverce) {
    if (pObjGauge != nullptr) {
        const f32 temp_rate = max_value != 0.0f ? value / max_value : 0.0f;
        const f32 t0 = temp_rate < 1.0f ? temp_rate : 1.0f;
        const f32 rate = t0 > 0.0f ? t0 : 0.0f;
        const f32 frame_max = 99.0f;
        const f32 frame = (isInverce ? 1.0f - rate : rate) * frame_max;
        pObjGauge->setCurrentFrame(frame, true);
    }
    if (pObjMsgValue != nullptr) {
        MT_CHAR temp_text[32];
        snprintf(temp_text, sizeof(temp_text), "%d", static_cast<s32>(value));
        setObjectMessage(pObjMsgValue, temp_text, 0, false);
    }
}

void uGUIBase::setExpGauge(cGUIObject* pObjTexGauge, cGUIObject* pObjMsgValue, const nJobParam::cJobInfo* pJobInfo, bool isInverce) {
    if (pJobInfo == nullptr) {
        const uPlayer* pPlayer = sPlayerManager::getInstance()->getMyPlayer();
        const cContextPlayerInfo* pContext = pPlayer != nullptr ? pPlayer->getContextPlayerInfo() : nullptr;
        if (pContext == nullptr) {
            return;
        }
        const u8 t0 = cContextInterface::getJob(sContextManager::getInstance()->getContextMyPlayer());
        const u8 job_id = t0 < 10 ? t0 : 10;
        pJobInfo = &pContext->getJobInfo(job_id);
    }
    const f32 frame_max = 99.0f;
    if (pJobInfo->getLv() < sGame::getInstance()->getPlayerLvMax()) {
        const u32 exp_base = pJobInfo->getLv() < 2 ? 0 : cContextPlayerInfo::getNeedExp(pJobInfo->getLv() - 1);
        const u32 exp_need = cContextPlayerInfo::getNeedExp(pJobInfo->getLv()) - exp_base;
        const u32 exp_now_temp = pJobInfo->getExp() > exp_base ? pJobInfo->getExp() - exp_base : 0;
        const u32 exp_now = exp_need < exp_now_temp ? exp_need : exp_now_temp;
        const f32 rate = exp_need == 0 ? 1.0f : static_cast<f32>(exp_now) / static_cast<f32>(exp_need);
        const f32 frame = (isInverce ? 1.0f - rate : rate) * frame_max;
        cGUIUtility::setCurrentFrame(pObjTexGauge, frame, true);
        if (pObjMsgValue != nullptr) {
            MtStringEx<128> str;
            str.format("%d / %d", exp_now, exp_need);
            setObjectMessage(pObjMsgValue, str, 0, false);
        }
    } else {
        cGUIUtility::setCurrentFrame(pObjTexGauge, frame_max, true);
        if (pObjMsgValue != nullptr) {
            setObjectMessage(pObjMsgValue, "MAX", 0, false);
        }
    }
}

void uGUIBase::setMessageHorizontalInterval(cGUIObj2D* pObjLeft, cGUIObj2D* pObjRight, f32 interval, bool isLeftBase) {
    if (pObjLeft != nullptr && pObjRight != nullptr) {
        if (isLeftBase) {
            const f32 offset = interval + static_cast<cGUIObjMessage*>(pObjLeft)->mMsgWidth;
            const f32 base_pos = pObjLeft->getPositionX();
            pObjRight->setPositionX(offset + base_pos);
        } else {
            const f32 base_pos = pObjRight->getPositionX();
            const f32 offset = interval + static_cast<cGUIObjMessage*>(pObjRight)->mMsgWidth;
            pObjLeft->setPositionX(base_pos - offset);
        }
    }
}

s32 uGUIBase::convertJobID2ResJobFrame(nHuman::JOB_ENUM val) {
    return val - 1;
}

bool uGUIBase::loadGMD(MT_CTSTR str, u32 aryIdx) {
    if (mpGUIMsgs.elems[(aryIdx <= 3u) ? aryIdx : 0u] == nullptr) {
        unsigned int t0 = mArcTag[0];
        sArchiveManager* t1 = sArchiveManager::getInstance();
        cResource* t2 = t1->createRes(t0, rArchiveListArray::convSearchId(str), 129u, false);
        if (t2 != nullptr) {
            if ((t2->mState & 1u) != 0) {
                mpGUIMsgs.elems[(aryIdx <= 3u) ? aryIdx : 0u] = static_cast<rGUIMessage*>(t2);
                return true;
            }
            t2->release();
        }
        return false;
    } else {
        return true;
    }
}

bool uGUIBase::loadGMDarc(u32 arcTag, MT_CTSTR resTag, u32 aryIdx) {
    if (mpGUIMsgs.elems[(aryIdx <= 3u) ? aryIdx : 0u] == nullptr) {
        sArchiveManager* t0 = sArchiveManager::getInstance();
        cResource* t1 = t0->createRes(arcTag, rArchiveListArray::convSearchId(resTag), 129u, false);
        if (t1 != nullptr) {
            if ((t1->mState & 1u) != 0) {
                mpGUIMsgs.elems[(aryIdx <= 3u) ? aryIdx : 0u] = static_cast<rGUIMessage*>(t1);
                return true;
            }
            t1->release();
        }
        return false;
    } else {
        return true;
    }
}

MT_CTSTR uGUIBase::getGMDMsgValNum(u32 gmdIdx, u32 aryIdx, s32 val1, s32 val2, s32 val3) {
    MtStringEx<32> tmp;
    setMsgAnalyzerWork(0, cGUIUtility::getNumberString(tmp, val1));
    if (val2 != -1) {
        setMsgAnalyzerWork(1, cGUIUtility::getNumberString(tmp, val2));
    }
    if (val3 != -1) {
        setMsgAnalyzerWork(2, cGUIUtility::getNumberString(tmp, val3));
    }
    return static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs[aryIdx], gmdIdx);
}

u32 uGUIBase::getVariableParamU32FromId(u32 varId) {
    cGUIVariable* pVar = getVariable(varId);
    if (pVar != nullptr) {
        return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pVar) + 24);
    } else {
        return 0;
    }
}

s32 uGUIBase::getVariableParamS32FromId(u32 varId) {
    cGUIVariable* pVar = getVariable(varId);
    if (pVar != nullptr) {
        return static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pVar) + 24));
    } else {
        return 0;
    }
}

s32 uGUIBase::getVariableParamS32FromName(MT_CTSTR varName) {
    cGUIVariable* pVar = getVariableFromName(varName);
    if (pVar != nullptr) {
        return static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pVar) + 24));
    } else {
        return 0;
    }
}

u32 uGUIBase::getVariableInitParamU32FromId(u32 varId) {
    cGUIVariable* pVar = getVariable(varId);
    if (pVar != nullptr) {
        return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pVar) + 32);
    } else {
        return 0;
    }
}

s32 uGUIBase::getVariableInitParamS32FromId(u32 varId) {
    cGUIVariable* pVar = getVariable(varId);
    if (pVar != nullptr) {
        return static_cast<s32>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pVar) + 32));
    } else {
        return 0;
    }
}

f32 uGUIBase::getVariableInitParamF32FromId(u32 varId) {
    cGUIVariable* pVar = getVariable(varId);
    return pVar != nullptr ? static_cast<cGUIVarFloat*>(pVar)->getInit() : 0.0f;
}

void uGUIBase::setVariableParamFromId(u32 varId, s32 prm, bool reset) {
    cGUIVariable* pVar = getVariable(varId);
    if (pVar == nullptr) {
        return;
    }
    static_cast<cGUIVarInt*>(pVar)->set(prm, reset);
}

void uGUIBase::setVariableParamFromId(u32 varId, u32 prm, bool reset) {
    cGUIVariable* t0 = getVariable(varId);
    if (t0 == nullptr) {
        return;
    }
    static_cast<cGUIVarInt*>(t0)->set(static_cast<s32>(prm), reset);
}

void uGUIBase::evChangeFlow(const nGUI::FLOW* pNewFlow, const nGUI::FLOW* pNowFlow) {
    mIsFlowEnd = true;
    for (u32 i = 0; i < mAryKeepInScreen.length(); i++) {
        mAryKeepInScreen[i]->mIsDrew = false;
        mAryKeepInScreen[i]->mWaitFrm = 0.0f;
    }
}

void uGUIBase::setFlowAndInit(const u32 flowId, bool isEndWait) {
    setPlayingFlow(getFlow(flowId), true);
    mIsFlowEnd = getProcessEndCondition(flowId) == 2;
    play(0.0f);
    mIsFlowWaitMode = isEndWait;
}

void uGUIBase::setChangeFlowVariable(const u32 varId, bool bChange) {
    cGUIVariable* t0 = getVariable(varId);
    if (t0 != nullptr) {
        static_cast<cGUIVarInt*>(t0)->set(bChange, true);
    }
    play(0.0f);
    mIsFlowEnd = false;
    mIsFlowWaitMode = false;
}

void uGUIBase::changeFlow(u32 uVarIdSW, u32 uFlowSwitch, u32 uVarIdCF) {
    cGUIVariable* t0 = getVariable(uVarIdSW);
    if (t0 != nullptr) {
        static_cast<cGUIVarInt*>(t0)->set(static_cast<s32>(uFlowSwitch), true);
        cGUIVariable* t1 = getVariable(uVarIdCF);
        if (t1 != nullptr) {
            static_cast<cGUIVarInt*>(t1)->set(1, true);
        }
        play(0.0f);
    } else {
        cGUIVariable* t1 = getVariable(uVarIdCF);
        if (t1 != nullptr) {
            static_cast<cGUIVarInt*>(t1)->set(1, true);
        }
        play(0.0f);
    }
    mIsFlowEnd = false;
    mIsFlowWaitMode = false;
}

cGUIInstance* uGUIBase::ManageDuplicate(cGUIInstance* pOrgInst, cGUIInstance* pParentInst) {
    cGUIInstance* pInst = duplicateInstance(pOrgInst);
    if (pInst == nullptr) {
        return nullptr;
    }
    if (pParentInst != nullptr) {
        pParentInst->addChild(pInst);
    }
    cDuplicateData* pDuplicate = new cDuplicateData;
    pDuplicate->mpInst = pInst;
    pDuplicate->mVarDatas.clear(true);
    subVariableRegister(pDuplicate, pInst);
    mDuplicates.add(pDuplicate);
    return pInst;
}

void uGUIBase::subVariableRegister(uGUIBase::cDuplicateData* pDuplicate, cGUIInstance* pInst) {
    if (pInst->isKindOf(cGUIInstAnimVariable::DTI)) {
        cGUIInstAnimVariable* pAnmVar = static_cast<cGUIInstAnimVariable*>(pInst);
        u32 id = pAnmVar->getVariableId();
        if (id != 0xffffffff) {
            cGUIVariable* pVariable = getVariable(id);
            if (pVariable != nullptr) {
                cVarData* pVarData = nullptr;
                for (u32 i = 0; i < pDuplicate->mVarDatas.length(); i++) {
                    if (pDuplicate->mVarDatas[i]->mVariableOrgId == id) {
                        pVarData = pDuplicate->mVarDatas[i];
                        break;
                    }
                }
                if (pVarData == nullptr) {
                    pVarData = new cVarData;
                    if (pVarData == nullptr) {
                        return;
                    }
                    pVarData->mVariableOrgId = id;
                    pVarData->mpVariable = createVariable(pVariable->getDTI());
                    pVarData->mAnmInsts.clear(true);
                    pDuplicate->mVarDatas.add(pVarData);
                }
                pVarData->mAnmInsts.add(pAnmVar);
                pAnmVar->setVariableId(pVarData->mpVariable->getId());
            }
        }
    }
    cGUIInstance* pChild = pInst->getChild();
    while (pChild != nullptr) {
        subVariableRegister(pDuplicate, pChild);
        pChild = pChild->getNext();
    }
}

MtVector2 uGUIBase::getDistanceBetweenInstances(cGUIInstance* pInstFrom, cGUIInstance* pInstTo) {
    cGUIInstNull* pInstNullFrom = nullptr;
    cGUIInstNull* pInstNullTo = nullptr;
    kindCast(pInstNullFrom, pInstFrom);
    kindCast(pInstNullTo, pInstTo);
    if (pInstNullFrom != nullptr && pInstNullTo != nullptr) {
        return MtVector2(pInstNullTo->getPosition() - pInstNullFrom->getPosition());
    }
    return MtVector2::Zero;
}

void uGUIBase::setSequenceId(cGUIObjChildAnimationRoot* pInst, u32 uSeqId, bool bReset) {
    if (pInst != nullptr) {
        const MtDTI& t0 = pInst->getDTI();
        MT_CTSTR v0_1 = cGUIObjChildAnimationRoot::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                pInst->setChildSequenceId(uSeqId);
                if (bReset) {
                    pInst->setChildAnimationCurrentFrame(0.0f);
                }
                return;
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
}

u32 uGUIBase::getSequenceId(cGUIInstAnimation* pInst) {
    if (pInst != nullptr) {
        return pInst->getSequenceId();
    } else {
        return 0;
    }
}

MtObject* uGUIBase::cValueList::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cValueList(static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr));
}

uGUIBase::cValueList::cValueList(MT_CTSTR v0, MT_CTSTR v1, MT_CTSTR v2, MT_CTSTR v3, MT_CTSTR v4, MT_CTSTR v5, MT_CTSTR v6, MT_CTSTR v7, MT_CTSTR v8, MT_CTSTR v9, MT_CTSTR v10, MT_CTSTR v11, MT_CTSTR v12, MT_CTSTR v13, MT_CTSTR v14, MT_CTSTR v15, MT_CTSTR v16, MT_CTSTR v17, MT_CTSTR v18, MT_CTSTR v19) {
    mValues.elems[0] = v0;
    mValues.elems[1] = v1;
    mValues.elems[2] = v2;
    mValues.elems[3] = v3;
    mValues.elems[4] = v4;
    mValues.elems[5] = v5;
    mValues.elems[6] = v6;
    mValues.elems[7] = v7;
    mValues.elems[8] = v8;
    mValues.elems[9] = v9;
    mValues.elems[10] = v10;
    mValues.elems[11] = v11;
    mValues.elems[12] = v12;
    mValues.elems[13] = v13;
    mValues.elems[14] = v14;
    mValues.elems[15] = v15;
    mValues.elems[16] = v16;
    mValues.elems[17] = v17;
    mValues.elems[18] = v18;
    mValues.elems[19] = v19;
    mNum = 0u;
    for (u32 i = 0; i < LIST_MAX; i++) {
        if (mValues.elems[i].length() != 0) {
            mNum++;
        }
    }
}

void uGUIBase::cValueList::clearStr() {
    mValues.elems[0].mStr[0] = 0;
    mValues.elems[0].mLength = 0;
    mValues.elems[1].mStr[0] = 0;
    mValues.elems[1].mLength = 0;
    mValues.elems[2].mStr[0] = 0;
    mValues.elems[2].mLength = 0;
    mValues.elems[3].mStr[0] = 0;
    mValues.elems[3].mLength = 0;
    mValues.elems[4].mStr[0] = 0;
    mValues.elems[4].mLength = 0;
    mValues.elems[5].mStr[0] = 0;
    mValues.elems[5].mLength = 0;
    mValues.elems[6].mStr[0] = 0;
    mValues.elems[6].mLength = 0;
    mValues.elems[7].mStr[0] = 0;
    mValues.elems[7].mLength = 0;
    mValues.elems[8].mStr[0] = 0;
    mValues.elems[8].mLength = 0;
    mValues.elems[9].mStr[0] = 0;
    mValues.elems[9].mLength = 0;
    mValues.elems[10].mStr[0] = 0;
    mValues.elems[10].mLength = 0;
    mValues.elems[11].mStr[0] = 0;
    mValues.elems[11].mLength = 0;
    mValues.elems[12].mStr[0] = 0;
    mValues.elems[12].mLength = 0;
    mValues.elems[13].mStr[0] = 0;
    mValues.elems[13].mLength = 0;
    mValues.elems[14].mStr[0] = 0;
    mValues.elems[14].mLength = 0;
    mValues.elems[15].mStr[0] = 0;
    mValues.elems[15].mLength = 0;
    mValues.elems[16].mStr[0] = 0;
    mValues.elems[16].mLength = 0;
    mValues.elems[17].mStr[0] = 0;
    mValues.elems[17].mLength = 0;
    mValues.elems[18].mStr[0] = 0;
    mValues.elems[18].mLength = 0;
    mValues.elems[19].mStr[0] = 0;
    mValues.elems[19].mLength = 0;
    mNum = 0;
}

MtObject* uGUIBase::cInterpolationValue::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cInterpolationValue;
}

uGUIBase::cInterpolationValue::cInterpolationValue() {
    mValue = 0.0f;
    mSpeed = 0.25f;
    mMaxSpeed = 0.0f;
    mPow = 0.0f;
    mMax = 0.0f;
    mMinPower = 0.0f;
    mDifference = 0.0f;
    mInverse = false;
    mIsFixDelta = false;
}

void uGUIBase::cInterpolationValue::set(f32 val, f32 speed) {
    mMax = val;
    mSpeed = speed;
    mPow = 0.0f;
    mDifference = __builtin_fabsf(val - mValue);
}

f32 uGUIBase::cInterpolationValue::execute() {
    f32 delta = sMain::getInstance()->getDeltaTime();
    if (mIsFixDelta && delta > 1.0f) {
        delta = 1.0f;
    }
    for (u32 i = 0; i < static_cast<u32>(delta) + 1; i++) {
        const f32 pow = delta > 1.0f ? 1.0f : delta;
        const f32 old = mValue;
        f32 spd = mSpeed * pow;
        if (spd > 1.0f) {
            spd = 1.0f;
        }
        const f32 max = mInverse ? 0.0f : mMax;
        f32 nowVal = (max - mValue) * spd;
        f32 moveDir = nowVal >= 0.0f ? 1.0f : -1.0f;
        if (mMinPower != 0.0f && fabsf(nowVal) < mMinPower) {
            nowVal = moveDir * mMinPower;
        }
        if (mMaxSpeed > 0.0f && fabsf(nowVal) > mMaxSpeed) {
            if (nowVal >= 0.0f) {
                nowVal = mMaxSpeed;
            } else {
                nowVal = -mMaxSpeed;
            }
        }
        mValue += nowVal;
        if (moveDir > 0.0f && mValue > max) {
            mValue = max;
        } else if (moveDir < 0.0f && mValue < max) {
            mValue = max;
        }
        mPow = mValue - old;
        delta -= 1.0f;
    }
    return mValue;
}

MtObject* uGUIBase::cUnitWatcher::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cUnitWatcher;
}

uGUIBase::cUnitWatcher::cUnitWatcher() {
    mpUnit = nullptr;
    mForceEnd = false;
    clear();
}

void uGUIBase::cUnitWatcher::clear() {
    if (mKillReq) {
        if (mpUnit != nullptr) {
            const MtDTI& t0 = mpUnit->getDTI();
            MT_CTSTR v0_1 = uGUIMap::DTI.mName;
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_1 != v0_0->mName) {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    static_cast<sGUIExt*>(sGUI::getInstance())->setFocusMap(static_cast<uGUIMap*>(nullptr));
                    break;
                }
            }
            if (mpUnit != nullptr) {
                mpUnit->kill();
                mpUnit = nullptr;
            }
        }
    }
    mpUnit = nullptr;
    mpOldUnit = nullptr;
    mKillReq = false;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 48) = 0;
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 40) = 0;
    mEndFunc.mpUnit = nullptr;
}

void uGUIBase::cUnitWatcher::update() {
    mpOldUnit = mpUnit;
    if (mpOldUnit == nullptr) {
        return;
    }
    if (mpUnit->isEnable()) {
        return;
    }
    mpUnit = nullptr;
}

void uGUIBase::cUnitWatcher::addUnit(uGUIBase* pUnit, u32 line, u64 groupbit) {
    mpUnit = pUnit;
    if (pUnit != nullptr) {
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(line), static_cast<cUnit*>(pUnit), groupbit);
    }
    mKillReq = true;
}

bool uGUIBase::cUnitWatcher::isEnd() {
    if (mpUnit != nullptr) {
        return mpUnit->mResult == RESULT_EXIT;
    }
    if (mpOldUnit == nullptr && mEndFunc.mpUnit != nullptr && mEndFunc.mpFunc != nullptr) {
        return (mEndFunc.mpUnit->*mEndFunc.mpFunc)();
    }
    return true;
}

void uGUIBase::cTextSlider::setup(uGUIBase* pUnit, cGUIInstance* pInstNull, cGUIObject* pObjMsg, cGUIObject* pObjMaskCenter, f32 speed, f32 begin_frame, f32 end_frame) {
    mpUnit = pUnit;
    mpInstNull = static_cast<cGUIInstNull*>(pInstNull);
    mpObjMsg = static_cast<cGUIObjMessage*>(pObjMsg);
    mpObjMask = static_cast<cGUIObjPolygon*>(pObjMaskCenter);
    mBeginFrame = begin_frame;
    mEndFrame = end_frame;
    mSpeed = speed;
    f32 t0 = 0.0f;
    if (mpInstNull != nullptr) {
        t0 = mpInstNull->mPosition.x;
    } else if (mpObjMsg != nullptr) {
        t0 = mpObjMsg->mPosition.x;
    }
    mDefaultPos = t0;
    mRno = 0;
}

void uGUIBase::cTextSlider::start(MT_CTSTR pMsg) {
    if (mpUnit != nullptr && mpObjMsg != nullptr) {
        mpUnit->setObjectMessage(mpObjMsg, pMsg, 0, false);
        const f32 msg_width = mpObjMsg->getMessageWidth();
        const f32 window_width = cGUIUtility::getSize(mpObjMask).x;
        mScrollWidth = msg_width > window_width ? msg_width - window_width : 0.0f;
        setPos(mDefaultPos + mScrollWidth);
    }
    mTimer = mBeginFrame;
    mRno = 1;
}

bool uGUIBase::cTextSlider::update(f32 delta_time) {
    u32 t0 = mRno;
    if (t0 == 2) {
        f32 t1 = mSpeed;
        f32 t2 = mScrollWidth;
        mScrollWidth = t2 - (t1 * delta_time);
        f32 t3 = mDefaultPos;
        if (mScrollWidth > 0.0f) {
            cGUIInstNull* t4 = mpInstNull;
            if (t4 != nullptr) {
                t4->setPositionX(t3 + (t2 - (t1 * delta_time)));
            } else {
                cGUIObjMessage* t11 = mpObjMsg;
                if (t11 != nullptr) {
                    t11->setPositionX(t3 + (t2 - (t1 * delta_time)));
                }
            }
        } else {
            cGUIInstNull* t9 = mpInstNull;
            if (t9 != nullptr) {
                t9->setPositionX(t3);
            } else {
                cGUIObjMessage* t14 = mpObjMsg;
                if (t14 != nullptr) {
                    t14->setPositionX(t3);
                }
            }
            mScrollWidth = 0.0f;
            f32 t16 = mEndFrame;
            mTimer = t16;
            mRno = 1;
        }
        return true;
    } else {
        if (t0 == 1) {
            f32 t7 = mTimer;
            mTimer = t7 - delta_time;
            if (0.0f >= mTimer) {
                f32 t8 = mScrollWidth;
                if (t8 != 0.0f) {
                    mRno = 2;
                } else {
                    mRno = 3;
                }
            }
            return true;
        } else {
            return false;
        }
    }
}

uGUIBase::cArcLoader::~cArcLoader() {
    cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
    if (mTicket == t0) {
        return;
    }
    sArchiveManager::getInstance()->returnTicket(mTicket);
    mTicket = t0;
}

void uGUIBase::cArcLoader::load() {
    TICKET t0 = mTicket;
    cArcLoaderBase* const t1 = sArchiveManager::INVALID_TICKET;
    if (t0 != t1) {
        sArchiveManager::getInstance()->returnTicket(t0);
        mTicket = t1;
        mArcTagId = 1;
        mIsLoading = false;
        mIsComplete = false;
        if (mArcTagIdReq != 1) {
            TICKET t2 = sArchiveManager::getInstance()->IssueTicket();
            if (t1 != (mTicket = t2)) {
                ARC_TAGID t3 = mArcTagIdReq;
                mArcTagId = t3;
                mArcTagIdReq = 1;
                t2->mPri = 5;
                sArchiveManager::getInstance()->addTagEx(t2, t3);
                sArchiveManager::getInstance()->attestationTicket(mTicket);
                mIsLoading = true;
            }
        }
    } else {
        mArcTagId = 1;
        mIsLoading = false;
        mIsComplete = false;
        if (mArcTagIdReq != 1) {
            TICKET t2 = sArchiveManager::getInstance()->IssueTicket();
            if (t0 != (mTicket = t2)) {
                ARC_TAGID t3 = mArcTagIdReq;
                mArcTagId = t3;
                mArcTagIdReq = 1;
                t2->mPri = 5;
                sArchiveManager::getInstance()->addTagEx(t2, t3);
                sArchiveManager::getInstance()->attestationTicket(mTicket);
                mIsLoading = true;
            }
        }
    }
}

cResource* uGUIBase::cArcLoader::createRes(MT_CTSTR search_id) {
    ARC_SEARCHID t0 = rArchiveListArray::convSearchId(search_id);
    return sArchiveManager::getInstance()->createRes(mArcTagId, t0, 1u, false);
}

uGUIBase::cTexArcLoader::cTexArcLoader() {
    mTexIndex = 0;
    mIsAutoAttach = false;
    mSearchId.mStr[0] = 0;
    mSearchId.mLength = 0;
    mpObjTex = nullptr;
    mpParent = nullptr;
}

uGUIBase::cTexArcLoader::~cTexArcLoader() {
}

void uGUIBase::cTexArcLoader::setup(uGUIBase* pGUI, cGUIObject* pObjTex, u32 tex_index) {
    mpParent = pGUI;
    mpObjTex = static_cast<cGUIObjTexture*>(pObjTex);
    mTexIndex = tex_index;
    mIsAutoAttach = true;
}

void uGUIBase::cTexArcLoader::request(MT_CTSTR arc_name, MT_CTSTR search_id, f32 wait_frame) {
    mSearchId = search_id;
    cGUIUtility::setVisible(mpObjTex, false);
    cArcLoader::request(rArchiveListArray::convTagId(arc_name), wait_frame);
    update(0.0f);
}

void uGUIBase::cTexArcLoader::update(f32 delta_time) {
    if (isLoading()) {
        mTimer = mTimer - delta_time;
        cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
        if (mTicket != t0) {
            if (sArchiveManager::getInstance()->isTicketLoadFinish(mTicket)) {
                if (mArcTagIdReq != 1) {
                    if (0.0f >= mTimer) {
                        load();
                    }
                } else {
                    mIsLoading = false;
                    mIsComplete = true;
                }
            }
        } else {
            if (0.0f >= mTimer) {
                load();
            }
        }
        if (isComplete()) {
            if (mIsAutoAttach) {
                ARC_SEARCHID t1 = rArchiveListArray::convSearchId(&mSearchId.mStr[0]);
                cResource* t2 = sArchiveManager::getInstance()->createRes(mArcTagId, t1, 1u, false);
                if (t2 == nullptr) {
                    if (t0 != mTicket) {
                        sArchiveManager::getInstance()->returnTicket(mTicket);
                        mTicket = t0;
                    }
                    mArcTagId = 1;
                    mArcTagIdReq = 1;
                    mIsLoading = false;
                    mIsComplete = false;
                } else {
                    if (mpParent == nullptr) {
                        if (t0 != mTicket) {
                            sArchiveManager::getInstance()->returnTicket(mTicket);
                            mTicket = t0;
                        }
                        mArcTagId = 1;
                        mArcTagIdReq = 1;
                        mIsLoading = false;
                        mIsComplete = false;
                    } else {
                        if (mpParent->mpResource == nullptr) {
                            if (t0 != mTicket) {
                                sArchiveManager::getInstance()->returnTicket(mTicket);
                                mTicket = t0;
                            }
                            mArcTagId = 1;
                            mArcTagIdReq = 1;
                            mIsLoading = false;
                            mIsComplete = false;
                        } else {
                            rTexture* t3 = mpParent->mpResource->replaceTexture(mTexIndex, static_cast<rTexture*>(t2));
                            if (mpObjTex != nullptr) {
                                mpObjTex->setVisible(true);
                            }
                            if (t3 != nullptr) {
                                t3->release();
                            }
                            if (t0 != mTicket) {
                                sArchiveManager::getInstance()->returnTicket(mTicket);
                                mTicket = t0;
                            }
                            mArcTagId = 1;
                            mArcTagIdReq = 1;
                            mIsLoading = false;
                            mIsComplete = false;
                        }
                    }
                }
            }
        }
    }
}

rTexture* uGUIBase::cTexArcLoader::replaceTex(rTexture* pTex, bool IsReleaseOldTex) {
    if (pTex != nullptr) {
        if (mpParent != nullptr) {
            rGUI* pres = mpParent->mpResource;
            if (pres != nullptr) {
                rTexture* pold = pres->replaceTexture(mTexIndex, pTex);
                if (mpObjTex != nullptr) {
                    mpObjTex->setVisible(true);
                }
                if (pold != nullptr) {
                    if (IsReleaseOldTex) {
                        pold->release();
                        return nullptr;
                    }
                }
                return pold;
            } else {
                return nullptr;
            }
        } else {
            return nullptr;
        }
    } else {
        return nullptr;
    }
}

void uGUIBase::cTexArcLoader::resizeTex(s32 SizeW, s32 SizeH) {
    rGUI* pres = mpParent->getResource();
    if (pres != nullptr) {
        nGUI::TEXTURE* pguitex = pres->getTextureFromId(mTexIndex);
        if (pguitex != nullptr) {
            pguitex->l = 0;
            pguitex->t = 0;
            pguitex->r = SizeW;
            pguitex->b = SizeH;
        }
    }
}

void uGUIBase::cTexArcLoader::setBlendState(u32 BlendState) {
    if (mpObjTex == nullptr) {
        return;
    }
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpObjTex) + 248) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(mpObjTex) + 248)) & 0xFFFFF00Fu) | ((BlendState * 16u) & 0xFF0u);
}

uGUIBase::cQuestTexLoader::cQuestTexLoader() {
    mQuestId = 0;
}

uGUIBase::cQuestTexLoader::~cQuestTexLoader() {
}

void uGUIBase::cQuestTexLoader::request(u32 quest_id, bool isImmediate) {
    if (mQuestId != quest_id) {
        mQuestId = quest_id;
        MtStringEx<64> arc_name;
        arc_name.format("mq%04d_ID", quest_id);
        const f32 wait_frame = isImmediate ? 0.0f : 5.0f;
        cTexArcLoader::request(arc_name, "RES_ID_TEX", wait_frame);
    }
}

uGUIBase::cTexRefArcLoader::cTexRefArcLoader() {
    mpObjTexRef = nullptr;
}

uGUIBase::cTexRefArcLoader::~cTexRefArcLoader() {
}

void uGUIBase::cTexRefArcLoader::setup(cGUIObject* objTexRef) {
    mpObjTexRef = static_cast<cGUIObjTextureRef*>(objTexRef);
    if (objTexRef == nullptr) {
        return;
    }
    objTexRef->setVisible(false);
}

void uGUIBase::cTexRefArcLoader::request(MT_CTSTR arcName, MT_CTSTR searchId, f32 waitFrame) {
    if (searchId != nullptr) {
        if (searchId != (&mSearchId.mStr[0])) {
            size_t t0 = strlen(searchId);
            mSearchId.mLength = (static_cast<int>(t0) <= 63) ? static_cast<unsigned int>(t0) : 63u;
            if (((static_cast<int>(t0) <= 63) ? static_cast<unsigned int>(t0) : 63u) != 0) {
                memcpy(static_cast<void*>(&mSearchId.mStr[0]), static_cast<const void*>(searchId), (static_cast<int>(t0) <= 63) ? static_cast<unsigned int>(t0) : 63u);
                mSearchId.mStr[(static_cast<int>(t0) <= 63) ? static_cast<unsigned int>(t0) : 63u] = 0;
                ARC_TAGID t1 = rArchiveListArray::convTagId(arcName);
                if (mArcTagIdReq != t1) {
                    if (mArcTagId != t1) {
                        if (t1 != 1) {
                            mArcTagIdReq = t1;
                            mTimer = waitFrame;
                            mIsLoading = true;
                        } else {
                            mArcTagIdReq = 1;
                        }
                    } else {
                        mArcTagIdReq = 1;
                    }
                }
                if (mpObjTexRef != nullptr) {
                    mpObjTexRef->setVisible(false);
                }
            } else {
                mSearchId.mStr[0] = 0;
                ARC_TAGID t1 = rArchiveListArray::convTagId(arcName);
                if (mArcTagIdReq != t1) {
                    if (mArcTagId != t1) {
                        if (t1 != 1) {
                            mArcTagIdReq = t1;
                            mTimer = waitFrame;
                            mIsLoading = true;
                        } else {
                            mArcTagIdReq = 1;
                        }
                    } else {
                        mArcTagIdReq = 1;
                    }
                }
                if (mpObjTexRef != nullptr) {
                    mpObjTexRef->setVisible(false);
                }
            }
        } else {
            ARC_TAGID t1 = rArchiveListArray::convTagId(arcName);
            if (mArcTagIdReq != t1) {
                if (mArcTagId != t1) {
                    if (t1 != 1) {
                        mArcTagIdReq = t1;
                        mTimer = waitFrame;
                        mIsLoading = true;
                    } else {
                        mArcTagIdReq = 1;
                    }
                } else {
                    mArcTagIdReq = 1;
                }
            }
            if (mpObjTexRef != nullptr) {
                mpObjTexRef->setVisible(false);
            }
        }
    } else {
        mSearchId.mStr[0] = 0;
        mSearchId.mLength = 0;
        ARC_TAGID t1 = rArchiveListArray::convTagId(arcName);
        if (mArcTagIdReq != t1) {
            if (mArcTagId != t1) {
                if (t1 != 1) {
                    mArcTagIdReq = t1;
                    mTimer = waitFrame;
                    mIsLoading = true;
                } else {
                    mArcTagIdReq = 1;
                }
            } else {
                mArcTagIdReq = 1;
            }
        }
        if (mpObjTexRef != nullptr) {
            mpObjTexRef->setVisible(false);
        }
    }
}

void uGUIBase::cTexRefArcLoader::update(f32 deltaTime) {
    if (!isLoading()) {
        return;
    }
    mTimer = mTimer - deltaTime;
    if (mTicket != (sArchiveManager::INVALID_TICKET)) {
        if (sArchiveManager::getInstance()->isTicketLoadFinish(mTicket)) {
            if (mArcTagIdReq == 1) {
                mIsLoading = false;
                mIsComplete = true;
            } else {
                if (0.0f >= mTimer) {
                    load();
                }
            }
        }
    } else {
        if (0.0f >= mTimer) {
            load();
        }
    }
    if (!isComplete()) {
        return;
    }
    if (mpObjTexRef == nullptr) {
        return;
    }
    ARC_SEARCHID t0 = rArchiveListArray::convSearchId(&mSearchId.mStr[0]);
    rTexture* const tex = static_cast<rTexture*>(sArchiveManager::getInstance()->createRes(mArcTagId, t0, 1u, false));
    if (tex == nullptr) {
        return;
    }
    mpObjTexRef->setReferenceTexture(tex);
    tex->release();
    if (mpObjTexRef == nullptr) {
        return;
    }
    mpObjTexRef->setVisible(true);
}

void uGUIBase::cTexRefArcLoader::release() {
    if ("" != (&mSearchId.mStr[0])) {
        mSearchId.mLength = 0;
        mSearchId.mStr[0] = 0;
    }
    if (mpObjTexRef != nullptr) {
        mpObjTexRef->setVisible(false);
        cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
        if (mTicket != t0) {
            sArchiveManager::getInstance()->returnTicket(mTicket);
            mTicket = t0;
        }
        mArcTagId = 1;
        mArcTagIdReq = 1;
        mIsLoading = false;
        mIsComplete = false;
    } else {
        cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
        if (mTicket != t0) {
            sArchiveManager::getInstance()->returnTicket(mTicket);
            mTicket = t0;
        }
        mArcTagId = 1;
        mArcTagIdReq = 1;
        mIsLoading = false;
        mIsComplete = false;
    }
}

uGUIBase::cImageDownloader::~cImageDownloader() {
    if ((mHandle - 1u) <= 7u) {
        if (sHttpClient::getInstance()->mClientList[mHandle].getClient() != nullptr) {
            sHttpClient::getInstance()->mClientList[mHandle].getClient()->abort();
        }
    }
    if (mpImage != nullptr) {
        MtMemoryAllocator::getAllocator(cResource::DTI)->memFree(mpImage);
    }
    mURL.format("");
    mpImage = nullptr;
    mImageSize = 0;
    mHandle = 0;
    mIsFail = false;
    mIsLoading = false;
    mIsComplete = false;
    mJobHandle = 0;
}

void uGUIBase::cImageDownloader::request(MT_CTSTR url) {
    if (!mIsLoading) {
        release();
        mURL = url;
        mHandle = sHttpClient::getInstance()->reqDownloadPic(mURL, &mpImage, &mImageSize);
        mIsLoading = true;
    }
}

uGUIBase::cTexRefJpegDownloader::cTexRefJpegDownloader() {
    mURL_Jpeg.mStr[0] = 0;
    mURL_Jpeg.mLength = 0;
    mpTex = nullptr;
    mpObjTexRef = nullptr;
    mIsCrateTex = false;
    mIsReplaceTex = false;
    mIsRequest = false;
    mIsRequestBuf = false;
    mDlTicket = 0x1869F;
    mWaitTime = 0.0f;
}

uGUIBase::cTexRefJpegDownloader::~cTexRefJpegDownloader() {
    static_cast<sGUIExt*>(sGUI::getInstance())->dlTicketReturn(mDlTicket);
    if (mpTex == nullptr) {
        return;
    }
    mpTex->release();
    mpTex = nullptr;
}

void uGUIBase::cTexRefJpegDownloader::setup(cGUIObject* objTexRef) {
    mpObjTexRef = static_cast<cGUIObjTextureRef*>(objTexRef);
    if (objTexRef == nullptr) {
        return;
    }
    objTexRef->setVisible(false);
}

void uGUIBase::cTexRefJpegDownloader::request(MT_CTSTR url) {
    // workaround
    MT_STR t1 = reinterpret_cast<MT_STR>(&mURL_Jpeg) + sizeof(u32);
    if (url[0] != '\0' && (t1 == url || (url != nullptr ? strcmp(t1, url) : static_cast<s32>(reinterpret_cast<u32&>(mURL_Jpeg))) == 0)) {
        return;
    }
    
    if (url == nullptr) {
        t1[0] = '\0';
        reinterpret_cast<u32&>(mURL_Jpeg) = 0;
    } else if (t1 != url) {
        s32 t2 = static_cast<s32>(strlen(url));
        t2 = t2 <= static_cast<s32>(sizeof(mURL_Jpeg) - sizeof(u32) - 1)
            ? t2 : static_cast<s32>(sizeof(mURL_Jpeg) - sizeof(u32) - 1);
        reinterpret_cast<u32&>(mURL_Jpeg) = static_cast<u32>(t2);
        if (t2 != 0) {
            memcpy(t1, url, static_cast<u32>(t2));
            t1[static_cast<u32>(t2)] = '\0';
        } else {
            t1[0] = '\0';
        }
    }
    
    if (mDlTicket == sGUIExt::BLANK_TICKET_NO) {
        mIsRequest = true;
        mDlTicket = static_cast<sGUIExt*>(sGUI::getInstance())->dlTicketRequest();
    } else {
        mIsRequestBuf = true;
    }
    mIsRequest = true;
    mWaitTime = 0.0f;
    if (mpObjTexRef != nullptr) {
        mpObjTexRef->setVisible(false);
    }
}

__attribute__((weak)) void uGUIBase::cTexRefJpegDownloader::update(f32 delta_time) {
    DDON_STUB("uGUIBase::cTexRefJpegDownloader::update")
    /* stub */
}

bool uGUIBase::cTexRefJpegDownloader::isHaveTicket() {
    return mDlTicket != 0x1869F;
}

void uGUIBase::cTexRefJpegDownloader::abort() {
    if (mIsReplaceTex) {
        if (mDlTicket != 0x1869F) {
            static_cast<sGUIExt*>(sGUI::getInstance())->dlTicketReturn(mDlTicket);
            mURL_Jpeg.format("");
            mDlTicket = 0x1869F;
            if (mpTex != nullptr) {
                if (mpObjTexRef != nullptr) {
                    if (mIsReplaceTex) {
                        mpObjTexRef->setReferenceTexture(static_cast<rTexture*>(nullptr));
                        if (mpTex != nullptr) {
                            mpTex->release();
                            mpTex = nullptr;
                        }
                    } else {
                        mpTex->release();
                        mpTex = nullptr;
                    }
                } else {
                    mpTex->release();
                    mpTex = nullptr;
                }
                mpTex = nullptr;
            }
            mIsCrateTex = false;
            mIsReplaceTex = false;
            mIsRequest = false;
            mIsRequestBuf = false;
            if ((mHandle - 1u) <= 7u) {
                if (sHttpClient::getInstance()->mClientList[mHandle].getClient() != nullptr) {
                    sHttpClient::getInstance()->mClientList[mHandle].getClient()->abort();
                }
            }
            if (mpImage != nullptr) {
                MtMemoryAllocator::getAllocator(cResource::DTI)->memFree(mpImage);
            }
            mURL.format("");
            mpImage = nullptr;
            mImageSize = 0;
            mHandle = 0;
            mIsFail = false;
            mIsLoading = false;
            mIsComplete = false;
            mJobHandle = 0;
        }
    } else {
        if (mDlTicket != 0x1869F) {
            static_cast<sGUIExt*>(sGUI::getInstance())->dlTicketReturn(mDlTicket);
        }
        mURL_Jpeg.format("");
        mDlTicket = 0x1869F;
        if (mpTex != nullptr) {
            if (mpObjTexRef != nullptr) {
                if (mIsReplaceTex) {
                    mpObjTexRef->setReferenceTexture(static_cast<rTexture*>(nullptr));
                    if (mpTex != nullptr) {
                        mpTex->release();
                        mpTex = nullptr;
                    }
                } else {
                    mpTex->release();
                    mpTex = nullptr;
                }
            } else {
                mpTex->release();
                mpTex = nullptr;
            }
            mpTex = nullptr;
        }
        mIsCrateTex = false;
        mIsReplaceTex = false;
        mIsRequest = false;
        mIsRequestBuf = false;
        if ((mHandle - 1u) <= 7u) {
            if (sHttpClient::getInstance()->mClientList[mHandle].getClient() != nullptr) {
                sHttpClient::getInstance()->mClientList[mHandle].getClient()->abort();
            }
        }
        if (mpImage != nullptr) {
            MtMemoryAllocator::getAllocator(cResource::DTI)->memFree(mpImage);
        }
        mURL.format("");
        mpImage = nullptr;
        mImageSize = 0;
        mHandle = 0;
        mIsFail = false;
        mIsLoading = false;
        mIsComplete = false;
        mJobHandle = 0;
    }
}

MtObject* uGUIBase::cSupportInstAnim::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cSupportInstAnim;
}

bool uGUIBase::cSupportInstAnim::setupPointerPos() {
    if (mpUnit != nullptr && mpObjNullPointer != nullptr) {
        MtVector2 obj_pos;
        obj_pos.x = mpObjNullPointer->mMat.m[3].x;
        obj_pos.y = mpObjNullPointer->mMat.m[3].y;
        if (obj_pos.x != MtVector2::Zero.x || obj_pos.y != MtVector2::Zero.y) {
            const f32 pos_x = obj_pos.x + mpUnit->mPos.x;
            const f32 pos_y = obj_pos.y + mpUnit->mPos.y;
            mPosPointer.x = pos_x;
            mPosPointer.y = pos_y;
            if (mPosPointer.x != MtVector2::Zero.x || mPosPointer.y != MtVector2::Zero.y) {
                return true;
            }
        }
    }
    mPosPointer = MtVector2::Zero;
    return false;
}

MtObject* uGUIBase::cReferenceUIBase::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIBase;
}

void uGUIBase::cReferenceUIBase::setFocus(bool b) {
}

bool uGUIBase::cReferenceUIBase::isFocus() {
    return false;
}

void uGUIBase::cReferenceUIBase::registerThis() {
    if (mIsRegister) {
        return;
    }
    uGUIBase* t0 = mpUnit;
    if (t0 == nullptr) {
        return;
    }
    u32 t1 = t0->mRefrenceUIArray.mLength;
    u32 t2 = t0->mRefrenceUIArray.mBufsiz;
    if (t1 < t2) {
        t0->mRefrenceUIArray.mLength = t1 + 1u;
        t0->mRefrenceUIArray.mpArray[t1] = static_cast<MtObject*>(this);
        mIsRegister = true;
    } else {
        void* t3 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t2 + 32u) * 8, 16u);
        memset(t3, 0, static_cast<size_t>(t2 + 32u) * 8);
        memcpy(t3, static_cast<const void*>(t0->mRefrenceUIArray.mpArray), static_cast<size_t>(t0->mRefrenceUIArray.mLength) * 8);
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(t0->mRefrenceUIArray.mpArray));
        t0->mRefrenceUIArray.mpArray = static_cast<MtObject* *>(t3);
        t0->mRefrenceUIArray.mBufsiz = t2 + 32u;
        u32 t4 = t0->mRefrenceUIArray.mLength;
        t0->mRefrenceUIArray.mLength = t4 + 1u;
        t0->mRefrenceUIArray.mpArray[t4] = static_cast<MtObject*>(this);
        mIsRegister = true;
    }
}

cGUIObjPolygon* uGUIBase::cReferenceUIBase::getMouseOverObject() {
    if (mpObjMouseOver == nullptr) {
        if (getInstance() != nullptr) {
            if (getInstance()->mpObjRoot != nullptr) {
                return static_cast<cGUIObjPolygon*>(getInstance()->mpObjRoot->getObjectFromName("mouseover"));
            }
        }
        return nullptr;
    } else {
        return mpObjMouseOver;
    }
}

MtObject* uGUIBase::cReferenceUISlider::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUISlider;
}

MtObject* uGUIBase::cReferenceUIScrollBar::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIScrollBar;
}

uGUIBase::cReferenceUIScrollBar::cReferenceUIScrollBar() {
    mDragOld = false;
    mDragEnable = false;
    mMoveLength = 0.0f;
    mDispRange = 0.0f;
    mScrollPos = 0.0f;
    mScrollBarLength = 0.0f;
    mListRange = 0.0f;
    mpInstPolWheel = nullptr;
    mpObjPolWheel = nullptr;
    mpObjTexWakuBottom = nullptr;
    mpObjTexWakuCenter = nullptr;
    mpObjTexWakuTop = nullptr;
    mpObjTexSliderBottom = nullptr;
    mpObjTexSliderCenter = nullptr;
    mpObjTexSliderTop = nullptr;
}

void uGUIBase::cReferenceUIScrollBar::setup(uGUIBase* pUnit, cGUIInstance* pInstance, cGUIObject* pObjWheel) {
    mpUnit = pUnit;
    registerThis();
    if (pInstance != nullptr && mpInstance == nullptr) {
        mpInstance = static_cast<cGUIInstAnimation*>(pInstance);
        mpObjTexSliderTop = static_cast<cGUIObjTexture*>(mpInstance->mpObjRoot != nullptr ? mpInstance->mpObjRoot->getObjectFromId(17) : nullptr);
        mpObjTexSliderCenter = static_cast<cGUIObjTexture*>(mpInstance->mpObjRoot != nullptr ? mpInstance->mpObjRoot->getObjectFromId(9) : nullptr);
        mpObjTexSliderBottom = static_cast<cGUIObjTexture*>(mpInstance->mpObjRoot != nullptr ? mpInstance->mpObjRoot->getObjectFromId(18) : nullptr);
        mpObjTexWakuTop = static_cast<cGUIObjTexture*>(mpInstance->mpObjRoot != nullptr ? mpInstance->mpObjRoot->getObjectFromId(15) : nullptr);
        mpObjTexWakuCenter = static_cast<cGUIObjTexture*>(mpInstance->mpObjRoot != nullptr ? mpInstance->mpObjRoot->getObjectFromId(11) : nullptr);
        mpObjTexWakuBottom = static_cast<cGUIObjTexture*>(mpInstance->mpObjRoot != nullptr ? mpInstance->mpObjRoot->getObjectFromId(16) : nullptr);
    }
    if (pObjWheel != nullptr && pObjWheel->isKindOf(::cGUIObjPolygon::DTI)) {
        mpObjPolWheel = static_cast<cGUIObjPolygon*>(pObjWheel);
    }
}

void uGUIBase::cReferenceUIScrollBar::execute(bool isCheckWheel) {
    if (mpUnit == nullptr || !mpUnit->isEnableControlExecution()) {
        mDragOld = false;
        mDragEnable = false;
        return;
    }
    if (!static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.isMouseMode()) {
        return;
    }
    if (mpObjTexSliderTop == nullptr || !mpObjTexSliderTop->isVisible()) {
        return;
    }
    if (mpObjTexSliderCenter == nullptr || !mpObjTexSliderCenter->isVisible()) {
        return;
    }
    if (mpObjTexSliderBottom == nullptr || !mpObjTexSliderBottom->isVisible()) {
        return;
    }
    if (!isVisible()) {
        return;
    }
    bool bMouseOver = false;
    cGUIObjTexture* const pTbl[] = {mpObjTexSliderTop, mpObjTexSliderCenter, mpObjTexSliderBottom};
    MtVector3 pos = static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.getPosDrag();
    if (mpUnit != nullptr) {
        pos -= mpUnit->mPos;
    }
    for (u32 i = 0; i < sizeof(pTbl) / sizeof(pTbl[0]); i++) {
        cGUIObjTexture* const obj = pTbl[i];
        if (obj != nullptr && obj->msgCheckHit(pos, 1.0f, nullptr) != 0xffffffff) {
            bMouseOver = true;
            break;
        }
    }
    const sMouse::TYPE MouseType = sMouse::TYPE_DEFAULT;
    const bool bDrag = static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.getMsg() == sGUIExt::cMousePointer::MSG_LDRAG;
    if (bDrag) {
        if (!mDragOld) {
            mDragEnable = bMouseOver;
        }
        if (mDragEnable) {
            moveSliderPosByScreenDist(static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.getMove().y);
            static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.setAnmTypeReq(sGUIExt::cMousePointer::ANMTYPE_GRAB, sGUIExt::cMousePointer::ANMTYPEREQPRIO_SCRBAR);
        }
    } else {
        mDragEnable = false;
        if (bMouseOver && (static_cast<sMouseExt*>(sMouse::getInstance())->getOn(MouseType) & sMouse::BUTTON_0) != 0) {
            static_cast<sGUIExt*>(sGUI::getInstance())->mMouse.setAnmTypeReq(sGUIExt::cMousePointer::ANMTYPE_GRAB, sGUIExt::cMousePointer::ANMTYPEREQPRIO_SCRBAR);
        }
    }
    mDragOld = bDrag;
    if (!mDragEnable && isCheckWheel) {
        const s32 dir = getWheelMoveDir();
        if (dir != 0) {
            moveSliderPosByListDist(static_cast<f32>(dir * 64));
        }
    }
}

void uGUIBase::cReferenceUIScrollBar::moveSliderPosByScreenDist(f32 move_dist) {
    const f32 rate = mScrollBarLength > 0.0f ? mListRange / mScrollBarLength : 1.0f;
    const f32 scroll_dist = rate * move_dist / cGUIUtility::getScaleForDefaultResolution(1.0f);
    setSliderPos(mScrollPos + scroll_dist);
}

s32 uGUIBase::cReferenceUIScrollBar::getWheelMoveDir() {
    s32 dir = 0;
    if (mpInstance != nullptr && (mpInstance->mAttr & cGUIInstance::ATTR_VISIBLE)) {
        sGUIExt::cMousePointer& mouse_pointer = static_cast<sGUIExt*>(sGUI::getInstance())->mMouse;
        if (mouse_pointer.isMouseMode()) {
            const s32 sWheelMove = mouse_pointer.getAxisZ();
            // workaround
            if (sWheelMove != 0 && *reinterpret_cast<const f32*>(reinterpret_cast<const char*>(sMouse::getInstance()) + 0x94) != 0.0f &&
                (mpObjPolWheel != nullptr || mpInstPolWheel != nullptr)) {
                bool isHit = false;
                // workaround
                MtVector3 pos(*reinterpret_cast<const MtVector3*>(reinterpret_cast<const char*>(&mouse_pointer) + 0x20));
                if (mpUnit != nullptr) {
                    pos.x -= mpUnit->mPos.x;
                    pos.y -= mpUnit->mPos.y;
                    pos.z -= mpUnit->mPos.z;
                }
                if (mpObjPolWheel != nullptr) {
                    isHit = mpObjPolWheel->msgCheckHit(pos, 1.0f, nullptr) != static_cast<u32>(-1);
                } else if (mpInstPolWheel != nullptr) {
                    isHit = mpInstPolWheel->msgCheckHit(pos, false, 1.0f, nullptr, nullptr) != static_cast<u32>(-1);
                }
                if (isHit) {
                    dir = sWheelMove > 0 ? -1 : 1;
                }
            }
        }
    }
    return dir;
}

void uGUIBase::cReferenceUIScrollBar::moveSliderPosByListDist(f32 move_dist) {
    setSliderPos(mScrollPos + move_dist);
}

void uGUIBase::cReferenceUIScrollBar::setSliderPos(f32 scroll_pos) {
    const f32 move_range = mListRange - mDispRange;
    mScrollPos = std::max(0.0f, std::min(move_range, scroll_pos));
    const f32 pos_rate = mListRange > 0.0f ? mScrollPos / mListRange : 1.0f;
    const f32 pos = mScrollBarLength * pos_rate;
    mMoveLength = pos;
    cGUIUtility::setPosY(mpObjTexSliderCenter, pos);
    cGUIUtility::setPosY(mpObjTexSliderTop, pos - cGUIUtility::getSize(mpObjTexSliderTop).y);
    cGUIUtility::setPosY(mpObjTexSliderBottom, pos + cGUIUtility::getSize(mpObjTexSliderCenter).y);
}

void uGUIBase::cReferenceUIScrollBar::setSize(f32 length, f32 list_range, f32 disp_range, bool execVisible) {
        MtFloat2 size;
        const f32 sub_size = cGUIUtility::getSize(mpObjTexWakuTop).y + cGUIUtility::getSize(mpObjTexWakuBottom).y + 8.0f;
    mScrollBarLength = std::max(0.0f, length - sub_size);
        mListRange = std::max(0.0f, list_range);
        mDispRange = std::max(0.0f, std::min(mListRange, disp_range));
        if (mpObjTexWakuCenter != nullptr && mpObjTexWakuBottom != nullptr) {
            size = mpObjTexWakuCenter->getSize();
            size.y = mScrollBarLength;
            mpObjTexWakuCenter->setSize(size);
            mpObjTexWakuBottom->setPositionY(mpObjTexWakuCenter->getPositionY() + size.y);
        }
        if (mpObjTexSliderCenter != nullptr && mpObjTexSliderBottom != nullptr) {
            const f32 rate = mListRange > 0.0f ? mDispRange / mListRange : 1.0f;
            size = mpObjTexSliderCenter->getSize();
            size.y = mScrollBarLength * rate;
            mpObjTexSliderCenter->setSize(size);
            mpObjTexSliderBottom->setPositionY(mpObjTexSliderCenter->getPositionY() + size.y);
        }
        if (execVisible) {
            setVisible(mListRange > mDispRange);
        }
}

MtObject* uGUIBase::cReferenceUIDropIcon::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIDropIcon;
}

MtObject* uGUIBase::cReferenceUICursor::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUICursor;
}

MtObject* uGUIBase::cReferenceUISelector::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUISelector;
}

void uGUIBase::cReferenceUISelector::setup(uGUIBase* pUnit, cGUIInstance* pInst) {
    mpUnit = pUnit;
    registerThis();
    applyCast(mpInstance, pInst);
    applyCast(mpObjMsg, getObjectFromId(mpInstance, 20));
    applyCast(mpObjNullPointer, getObjectFromId(mpInstance, 22));
    applyCast(mpObjPolyMouseCollisionCenter, getObjectFromId(mpInstance, 26));
    applyCast(mpObjPolyMouseCollisionLeft, getObjectFromId(mpInstance, 31));
    applyCast(mpObjPolyMouseCollisionRight, getObjectFromId(mpInstance, 32));
}

void uGUIBase::cReferenceUISelector::setMessage(u32 index, MT_CTSTR msg) {
    if (msg != nullptr && index < cValueList::LIST_MAX) {
        mMsgList.setStr(index, msg);
    }
}

void uGUIBase::cReferenceUISelector::setIndex(u32 index) {
    if (index < mMsgList.mNum) {
        if (mpUnit != nullptr) {
            mpUnit->setObjectMessage(static_cast<cGUIObject*>(mpObjMsg), &mMsgList.mValues.elems[(index <= 19u) ? index : 0u].mStr[0], 0u, false);
        }
        mIndex = index;
    }
}

void uGUIBase::cReferenceUISelector::setFocus(bool isFocus) {
    if (mpUnit != nullptr) {
        cGUIInstAnimation* v0_3 = mpInstance;
        if (v0_3 != nullptr) {
            const MtDTI& t0 = v0_3->getDTI();
            MT_CTSTR v0_1 = cGUIInstAnimation::DTI.mName;
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_1 != v0_0->mName) {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    v0_3->setSequenceId(1u);
                    break;
                }
            }
            const MtDTI& t2 = v0_3->getDTI();
            MT_CTSTR v2_1 = cGUIInstAnimation::DTI.mName;
            for (const MtDTI* v2_0 = &t2;;) {
                if (v2_1 == v2_0->mName) {
                    v0_3->setSequenceId(!isFocus ? 7u : 1u);
                    return;
                } else {
                    if (v2_0->mpParent != nullptr) {
                        v2_0 = v2_0->mpParent;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

__attribute__((weak)) void uGUIBase::cSupportInstAnim::setSequence(u32 id, bool reset) {
    if (mpUnit != nullptr) {
        cGUIInstAnimation* v0_3 = mpInstance;
        if (v0_3 != nullptr) {
            const MtDTI& t0 = v0_3->getDTI();
            MT_CTSTR v0_1 = cGUIInstAnimation::DTI.mName;
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_1 != v0_0->mName) {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    v0_3->setSequenceId(1u);
                    if (reset) {
                        v0_3->resetCurrentFrame();
                    }
                    break;
                }
            }
            const MtDTI& t3 = v0_3->getDTI();
            MT_CTSTR v2_1 = cGUIInstAnimation::DTI.mName;
            for (const MtDTI* v2_0 = &t3;;) {
                if (v2_1 == v2_0->mName) {
                    v0_3->setSequenceId(id);
                    if (reset) {
                        v0_3->resetCurrentFrame();
                    }
                    return;
                } else {
                    if (v2_0->mpParent != nullptr) {
                        v2_0 = v2_0->mpParent;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

MtVector2 uGUIBase::cReferenceUISelector::getPointerPos() {
    MtVector2 result;
    if (mpUnit != nullptr) {
        if (mpObjNullPointer != nullptr) {
            const f32 t0 = MtVector3::Zero.y;
            f32 t1 = mpObjNullPointer->mMat.m[3].y;
            result.x = MtVector3::Zero.x + mpObjNullPointer->mMat.m[3].x;
            result.y = t0 + t1;
            return result;
        }
    }
    result.x = MtVector2::Zero.x;
    result.y = MtVector2::Zero.y;
    return result;
}

void uGUIBase::cReferenceUISelector::addMouseTouchList(cControl* pCtrl, s32 pos) {
    if (pCtrl == nullptr) {
        return;
    }
    pCtrl->addMouseTouchListLight(static_cast<cGUIInstance*>(mpInstance), static_cast<cGUIObject*>(mpObjPolyMouseCollisionCenter), pos, 0);
    pCtrl->addMouseTouchListLight(static_cast<cGUIInstance*>(mpInstance), static_cast<cGUIObject*>(mpObjPolyMouseCollisionLeft), pos, 1);
    pCtrl->addMouseTouchListLight(static_cast<cGUIInstance*>(mpInstance), static_cast<cGUIObject*>(mpObjPolyMouseCollisionRight), pos, 2);
}

MtObject* uGUIBase::cReferenceUIGoldRim::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIGoldRim;
}

MtObject* uGUIBase::cReferenceUIChargesInfo::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIChargesInfo;
}

void* uGUIBase::cReferenceUIChargesInfo::operator new(size_t sz, u32 align) {
    return uGUIBase::cReferenceUIChargesInfo::getAllocator()->memAlloc(sz, align, uGUIBase::cReferenceUIChargesInfo::DTI.getID());
}

MtObject* uGUIBase::cReferenceUIChargesInfo::cData::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIChargesInfo::cData;
}

uGUIBase::cReferenceUIChargesInfo::cReferenceUIChargesInfo() {
    memset(static_cast<void*>(&mpObjNull), 0, 226ul);
    mList.mAutoDelete = true;
}

uGUIBase::cReferenceUIChargesInfo::~cReferenceUIChargesInfo() {
}

void uGUIBase::cReferenceUIChargesInfo::setup(uGUIBase* pParentGUI, cGUIInstance* pInst, u32 uAttr) {
    if (pParentGUI == nullptr) {
        return;
    }
    setParentUnit(pParentGUI);
    
    registerThis();
    
    if (pInst == nullptr || pInst->getDTI() != cGUIInstAnimation::DTI) {
        return;
    }
    kindCast(mpInstance, pInst);
    if (mpInstance == nullptr) {
        return;
    }
    pInst->setVisible(false);
    
    applyCast(mpObjNull, getObjectFromId(mpInstance, 4));
    applyCast(mpObjNullCourseNum, getObjectFromId(mpInstance, 52));
    applyCast(mpObjNullText, getObjectFromId(mpInstance, 2));
    applyCast(mpObjNullMask, getObjectFromId(mpInstance, 35));
    applyCast(mpObjNullEffect, getObjectFromId(mpInstance, 39));
    applyCast(mpObjNullBase00, getObjectFromId(mpInstance, 33));
    applyCast(mpObjNullBase01, getObjectFromId(mpInstance, 40));
    applyCast(mpObjNullLimit, getObjectFromId(mpInstance, 26));
    applyCast(mpObjTexCenterBase00, getObjectFromId(mpInstance, 10));
    applyCast(mpObjTexCenterFrame00, getObjectFromId(mpInstance, 11));
    applyCast(mpObjTexLeftBase00, getObjectFromId(mpInstance, 6));
    applyCast(mpObjTexRightBase00, getObjectFromId(mpInstance, 14));
    applyCast(mpObjTexCenterBase01, getObjectFromId(mpInstance, 45));
    applyCast(mpObjTexCenterFrame01, getObjectFromId(mpInstance, 46));
    applyCast(mpObjTexRightBase01, getObjectFromId(mpInstance, 41));
    applyCast(mpObjPolyMaskCenter, getObjectFromId(mpInstance, 37));
    applyCast(mpObjPolyMaskRight, getObjectFromId(mpInstance, 38));
    applyCast(mpObjMsgCourse, getObjectFromId(mpInstance, 5));
    applyCast(mpObjMsgCourseNum, getObjectFromId(mpInstance, 55));
    applyCast(mpObjMsgEffect, getObjectFromId(mpInstance, 34));
    applyCast(mpObjMsgLimit, getObjectFromId(mpInstance, 20));
    
    mDefaultCenterSize = cGUIUtility::getSize(mpObjTexCenterBase00).x;
    mBaseLRSize = cGUIUtility::getSize(mpObjTexLeftBase00).x + cGUIUtility::getSize(mpObjTexRightBase00).x;
    mDefaultSize = mDefaultCenterSize + 22.0f + mBaseLRSize + 63.0f;
    
    setAttribute(uAttr, 8);
    
    mpContext = nullptr;
}

void uGUIBase::cReferenceUIChargesInfo::setAttribute(u32 uAttr, u32 uDispF) {
    mRno = 0;
    mCurrentIdxData = 0;
    mCourseTimer = 0.0f;
    mDispTimer = 0.0f;
    if (mList.mLength != 0) {
        u32 v0_0 = mList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mList.mpArray[i0_3];
                v1_0 = mList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mList.mpArray));
    }
    mList.mpArray = nullptr;
    mList.mBufsiz = 0;
    mList.mLength = 0;
    mpContext = nullptr;
    if (uAttr != 0) {
        for (unsigned int i3_3 = 0; i3_3 != 51; i3_3 += 1u) {
            if (sGame::getInstance()->isChargeEffectAttr(static_cast<nGpCourse::E_GP_COURSE_EFFECT>(i3_3), uAttr)) {
                addData(i3_3, uDispF, static_cast<MT_CTSTR>(nullptr));
            }
        }
    }
}

void uGUIBase::cReferenceUIChargesInfo::addAttribute(u32 uAttr, u32 uDispF) {
    u32 i = 0;
    if (uAttr != 0) {
        do {
            if (sGame::getInstance()->isChargeEffectAttr(static_cast<nGpCourse::E_GP_COURSE_EFFECT>(i), uAttr)) {
                addData(i, uDispF, static_cast<MT_CTSTR>(nullptr));
            }
            i += 1u;
        } while (i != 51);
    }
}

void uGUIBase::cReferenceUIChargesInfo::addData(u32 uCharges, u32 uDispF, MT_CTSTR pMsgEdit) {
    uGUIBase::cReferenceUIChargesInfo::cData* t0 = new (16u) uGUIBase::cReferenceUIChargesInfo::cData;
    if (t0 == nullptr) {
        return;
    }
    if (addDataCore(t0, uCharges, uDispF, pMsgEdit)) {
        t0->mEndTime = 0;
        u32 t2 = mList.mLength;
        u32 t3 = mList.mBufsiz;
        if (t2 < t3) {
            mList.mLength = t2 + 1u;
            mList.mpArray[t2] = static_cast<MtObject*>(t0);
        } else {
            void* t4 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t3 + 32u) * 8, 16u);
            memset(t4, 0, static_cast<size_t>(t3 + 32u) * 8);
            memcpy(t4, static_cast<const void*>(mList.mpArray), static_cast<size_t>(mList.mLength) * 8);
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mList.mpArray));
            mList.mpArray = static_cast<MtObject* *>(t4);
            mList.mBufsiz = t3 + 32u;
            u32 t5 = mList.mLength;
            mList.mLength = t5 + 1u;
            mList.mpArray[t5] = static_cast<MtObject*>(t0);
        }
    } else {
        delete t0;
    }
}

__attribute__((weak)) void uGUIBase::cReferenceUIChargesInfo::update() {
    DDON_STUB("uGUIBase::cReferenceUIChargesInfo::update")
    /* stub */
}

void uGUIBase::cSupportInstAnim::update() {
    updatePointerPos();
}

u32 uGUIBase::cReferenceUIChargesInfo::getNextIndex() {
    const u32 num = mList.length();
    u32 i = 0;
    for (; i < num; ++i) {
        const u32 index = (i + mCurrentIdxData + 1) % num;
        if (isDispEnable(mList[index])) {
            return index;
        }
    }
    return mCurrentIdxData;
}

void uGUIBase::cReferenceUIChargesInfo::setSizeW() {
    if (mCurrentIdxData < mList.length()) {
        cData* pData = mList[mCurrentIdxData];
        f32 fWidth = getWidth();
        if (pData->mDispF & DISPF_ICON) {
            fWidth = 22.0f;
        } else {
            const bool isLimit = (pData->mDispF & DISPF_LIMIT) != 0;
            const f32 center_size = fWidth - ((isLimit ? 63.0f : 0.0f) + (mBaseLRSize + 22.0f));
            cGUIUtility::setSizeX(mpObjTexCenterBase00, center_size + 1.0f);
            cGUIUtility::setSizeX(mpObjTexCenterFrame00, center_size + 1.0f);
            cGUIUtility::setSizeX(mpObjTexCenterBase01, center_size + 1.0f);
            cGUIUtility::setSizeX(mpObjTexCenterFrame01, center_size + 1.0f);
            cGUIUtility::setSizeX(mpObjPolyMaskCenter, center_size + 1.0f);
            const f32 right_pos = center_size + cGUIUtility::getPosX(mpObjTexCenterBase00);
            cGUIUtility::setPosX(mpObjTexRightBase00, right_pos);
            cGUIUtility::setPosX(mpObjTexRightBase01, right_pos);
            cGUIUtility::setPosX(mpObjPolyMaskRight, center_size);
            cGUIUtility::setPosX(mpObjNullEffect, -center_size);
            if (isLimit) {
                cGUIUtility::setPosX(mpObjNullLimit, fWidth - 63.0f - 1.0f);
            }
        }
        const f32 pos = (pData->mDispF & DISPF_CENTER) ? fWidth * -0.5f : 0.0f;
        cGUIUtility::setPosX(mpObjNull, pos);
    }
}

bool uGUIBase::cReferenceUIChargesInfo::addDataCore(uGUIBase::cReferenceUIChargesInfo::cData* pData, u32 uCharges, u32 uDispF, MT_CTSTR pMsgEdit) {
    if (pData == nullptr) {
        return false;
    }
    if (uDispF & DISPF_HUD) {
        if (mIsHUDMode) {
            return false;
        }
        uCharges = getFirstPrioCourse();
        mEnableCourseNum = getCourseNum();
        mSizeWFix = mDefaultSize;
        mIsHUDMode = true;
        uDispF = DISPF_HUD | DISPF_NO_FADE | DISPF_CHKCHARGES | DISPF_LIMIT | DISPF_COURSE;
    }
    pData->mChargesEft = uCharges;
    pData->mDispF = uDispF;
    if (pMsgEdit != nullptr && *pMsgEdit != '\0') {
        pData->mMsg = pMsgEdit;
    }
    if (uDispF & DISPF_COURSE) {
        if (pData->mMsg.length() == 0 && !(uDispF & DISPF_ICON)) {
            pData->mMsg = cGUIUtility::GetChargeCourseName(uCharges);
        }
    } else {
        if (uCharges < 1 || uCharges > 50) {
            return false;
        }
        if (pData->mMsg.length() == 0 && !(uDispF & DISPF_ICON)) {
            cGUIUtility::GetChargeEffectMessage(pData->mMsg, uCharges, false);
        }
    }
    if (uDispF & DISPF_ICON) {
        pData->mMsg = "";
    } else {
        if (!mIsHUDMode) {
            if (pData->mMsg.length() == 0) {
                return false;
            }
        }
    }
    return true;
}

void uGUIBase::cReferenceUIChargesInfo::addDataToCharaSel(u32 uCharges, u64 uEndTime, u32 uDispF, MT_CTSTR pMsgEdit) {
    uGUIBase::cReferenceUIChargesInfo::cData* t0 = new (16u) uGUIBase::cReferenceUIChargesInfo::cData;
    if (t0 == nullptr) {
        return;
    }
    if (addDataCore(t0, uCharges, uDispF, pMsgEdit)) {
        mIsCharaSelMode = true;
        t0->mEndTime = uEndTime;
        u32 t2 = mList.mLength;
        u32 t3 = mList.mBufsiz;
        if (t2 < t3) {
            mList.mLength = t2 + 1u;
            mList.mpArray[t2] = static_cast<MtObject*>(t0);
        } else {
            void* t4 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t3 + 32u) * 8, 16u);
            memset(t4, 0, static_cast<size_t>(t3 + 32u) * 8);
            memcpy(t4, static_cast<const void*>(mList.mpArray), static_cast<size_t>(mList.mLength) * 8);
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mList.mpArray));
            mList.mpArray = static_cast<MtObject* *>(t4);
            mList.mBufsiz = t3 + 32u;
            u32 t5 = mList.mLength;
            mList.mLength = t5 + 1u;
            mList.mpArray[t5] = static_cast<MtObject*>(t0);
        }
    } else {
        delete t0;
    }
}

void uGUIBase::cReferenceUIChargesInfo::resetState() {
    mRno = 0;
    mCurrentIdxData = 0;
    mCourseTimer = 0.0f;
    mDispTimer = 0.0f;
}

void uGUIBase::cReferenceUIChargesInfo::deleteData() {
    mRno = 0;
    mCurrentIdxData = 0;
    mCourseTimer = 0.0f;
    mDispTimer = 0.0f;
    if (mList.mLength != 0) {
        u32 v0_0 = mList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mList.mpArray[i0_3];
                v1_0 = mList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mList.mpArray));
    }
    mList.mpArray = nullptr;
    mList.mBufsiz = 0;
    mList.mLength = 0;
    mpContext = nullptr;
}

MtObject* uGUIBase::cReferenceUIIconItem::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIIconItem;
}

uGUIBase::cReferenceUIIconItem::cReferenceUIIconItem() : mpInstNullParent(nullptr), mpTex(nullptr), mpFrame(nullptr), mpFocus(nullptr), mpBase00(nullptr), mpBase01(nullptr), mpBase02(nullptr), mpBase03(nullptr), mpBase04(nullptr), mpBase05(nullptr), mpCheck(nullptr), mpColor(nullptr), mpNullGrade(nullptr), mpNums(nullptr), mpQuality(nullptr), mGradeBasePos(MtFloat2::Zero), mGradeSmallPos(MtFloat2::Zero), mColorBasePos(MtFloat2::Zero), mColorSmallPos(MtFloat2::Zero), mTexIdx(INVALID_TEXIDX), mImgId(0), mSize(SIZE_MIDDLE), mEquipColor(EQUIP_COLOR_DEFAULT), mItemId(0), mLocalNum(0), mMaxNum(99), mQuality(0), mIsArms(false), mIsEmpty(true), mIsCheck(false), mIsFocus(false), mIsDispNumZero(false), mIsAutoDispName(false), mIsDispName(false), mIsVisibleItemDetail(false), mIsLoading(false), mDiameter(1), mPosPointerOfs(MtVector2::Zero), mPosItemDetail(MtVector3::Zero), mpItemParam(nullptr), mprItemParam(nullptr), mIsIssuePriority(false) {
    for (u32 i = 0; i < grade_icon_num; i++) {
        mpGradeIcon[i] = nullptr;
    }
    for (u32 i = 0; i < TYPE_MAX; i++) {
        mpInstances.elems[i] = nullptr;
    }
}

uGUIBase::cReferenceUIIconItem::~cReferenceUIIconItem() {
    static_cast<sGUIExt*>(sGUI::getInstance())->releaseDivItemIconTex(mImgId, mTexIdx);
}

void uGUIBase::cReferenceUIIconItem::setup(uGUIBase* pParentGUI, cGUIInstance* pInstItemIcon, cGUIInstance* pInstFixIconBase, cGUIInstance* pInstFixIconInfo) {
    setParentUnit(pParentGUI);
    registerThis();
    applyCast(mpInstance, pInstFixIconBase);
    if (mpInstance != nullptr && mpInstance->getParent() != nullptr && mpInstance->getParent()->isKindOf(cGUIInstNull::DTI)) {
        mpInstNullParent = static_cast<cGUIInstNull*>(mpInstance->getParent());
    }
    cGUIInstAnimation* pInst;
    kindCast(pInst, pInstItemIcon);
    if (pInst != nullptr) {
        mpInstances.elems[0] = pInst;
        applyCast(mpTex, pInst->getObjectFromId(4));
    }
    kindCast(pInst, pInstFixIconBase);
    if (pInst != nullptr) {
        mpInstances.elems[1] = pInst;
        applyCast(mpFrame, pInst->getObjectFromId(5));
        applyCast(mpFocus, pInst->getObjectFromId(19));
        applyCast(mpBase00, pInst->getObjectFromId(2));
        applyCast(mpBase01, pInst->getObjectFromId(18));
        applyCast(mpBase02, pInst->getObjectFromId(42));
        applyCast(mpBase03, pInst->getObjectFromId(43));
        applyCast(mpBase04, pInst->getObjectFromId(44));
        applyCast(mpBase05, pInst->getObjectFromId(48));
        applyCast(mpObjMouseOver, pInst->getObjectFromId(17));
    }
    kindCast(pInst, pInstFixIconInfo);
    if (pInst != nullptr) {
        mpInstances.elems[2] = pInst;
        applyCast(mpNums, pInst->getObjectFromId(8));
        applyCast(mpQuality, pInst->getObjectFromId(20));
        applyCast(mpCheck, pInst->getObjectFromId(18));
        applyCast(mpColor, pInst->getObjectFromId(28));
        applyCast(mpNullGrade, pInst->getObjectFromId(14));
        applyCast(mpGradeIcon[0], pInst->getObjectFromId(15));
        applyCast(mpGradeIcon[1], pInst->getObjectFromId(11));
        applyCast(mpGradeIcon[2], pInst->getObjectFromId(12));
        applyCast(mpGradeIcon[3], pInst->getObjectFromId(13));
        mGradeBasePos = cGUIUtility::getPos(mpNullGrade);
        mGradeSmallPos.x = mGradeBasePos.x + 6.0f;
        mGradeSmallPos.y = mGradeBasePos.y - 6.0f;
        mColorBasePos = cGUIUtility::getPos(mpColor);
        mColorSmallPos.x = mColorBasePos.x - 6.0f;
        mColorSmallPos.y = mColorBasePos.y + 6.0f;
    }
    applyCast(mpObjNullPointer, mpTex);
    setEmpty();
}

void uGUIBase::cReferenceUIIconItem::update() {
    updatePointerPos();
    if (mIsLoading && mpTex != nullptr) {
        sGUIExt* t1 = static_cast<sGUIExt*>(sGUI::getInstance());
        u32 t2 = mImgId;
        u32& t3 = mTexIdx;
        rTexture* pTexture = t1->mDivItemIcon.getItemIconTex(t2, t3);
        if (pTexture != nullptr) {
            mpTex->setReferenceTexture(pTexture);
            if (mpTex != nullptr) {
                mpTex->setVisible(true);
            }
            mIsLoading = false;
        }
    }
    if (mIsDispName &&
        !(static_cast<sGUIExt*>(sGUI::getInstance())->mMenuUIF & sGUIExt::MENUIF_ERRDIALOG) &&
        !static_cast<sGUIExt*>(sGUI::getInstance())->isChatMenuUI()) {
        static_cast<sGUIExt*>(sGUI::getInstance())->updatePointerGuide(
            mPrioPointer < 11 ? mPrioPointer : *(mpUnit ? &mpUnit->mBasePointerPrio : &mPrioPointer));
    }
}

void uGUIBase::cReferenceUIIconItem::setEmpty() {
    if (mpInstances.elems[0] != nullptr) {
        mpInstances.elems[0]->cGUIInstance::setVisible(false);
    }
    setColor(0u);
    cGUIObjMessage* v1_3 = mpNums;
    if (v1_3 != nullptr) {
        uGUIBase* v1_4 = mpUnit;
        if (v1_4 != nullptr) {
            const char* v1_2;
            if (mIsDispNumZero) {
                v1_2 = "0";
            } else {
                v1_2 = "";
            }
            v1_4->setObjectMessage(static_cast<cGUIObject*>(v1_3), v1_2, 0u, false);
        }
    }
    mLocalNum = 0;
    if (mpQuality != nullptr) {
        if (mpUnit != nullptr) {
            mpUnit->setObjectMessage(static_cast<cGUIObject*>(mpQuality), "", 0u, false);
        }
    }
    mQuality = 0;
    if (mpGradeIcon[0] != nullptr) {
        mpGradeIcon[0]->cGUIObject::setCurrentFrame(0.0f, true);
    }
    if (mpGradeIcon[1] != nullptr) {
        mpGradeIcon[1]->cGUIObject::setCurrentFrame(0.0f, true);
    }
    if (mpGradeIcon[2] != nullptr) {
        mpGradeIcon[2]->cGUIObject::setCurrentFrame(0.0f, true);
    }
    if (mpGradeIcon[3] != nullptr) {
        mpGradeIcon[3]->cGUIObject::setCurrentFrame(0.0f, true);
    }
    mEquipColor = EQUIP_COLOR_DEFAULT;
    if (mpColor != nullptr) {
        mpColor->setCurrentFrame(0.0f, true);
    }
    mIsCheck = false;
    if (mpCheck != nullptr) {
        mpCheck->setVisible(false);
    }
    mItemId = 0;
    mIsArms = false;
    mIsEmpty = true;
    setupIconFrame();
    mIsDispName = false;
}

void uGUIBase::cReferenceUIIconItem::setColor(u32 color) {
    if (mpBase00 != nullptr) {
        mpBase00->setCurrentFrame(static_cast<float>(color), true);
    }
    if (mpBase01 != nullptr) {
        mpBase01->setCurrentFrame(static_cast<float>(color), true);
    }
    if (mpBase02 != nullptr) {
        mpBase02->setCurrentFrame(static_cast<float>(color), true);
    }
    if (mpBase03 != nullptr) {
        mpBase03->setCurrentFrame(static_cast<float>(color), true);
    }
    if (mpBase04 != nullptr) {
        mpBase04->setCurrentFrame(static_cast<float>(color), true);
    }
    if (mpBase05 == nullptr) {
        return;
    }
    mpBase05->setCurrentFrame(static_cast<float>(color), true);
}

void uGUIBase::cReferenceUIIconItem::setGrade(u32 grade) {
    if (mpGradeIcon[0] != nullptr) {
        if (grade == 0) {
            mpGradeIcon[0]->cGUIObject::setCurrentFrame(0.0f, true);
        } else {
            mpGradeIcon[0]->cGUIObject::setCurrentFrame(1.0f, true);
        }
    }
    if (mpGradeIcon[1] != nullptr) {
        if (grade <= 1u) {
            mpGradeIcon[1]->cGUIObject::setCurrentFrame(0.0f, true);
        } else {
            mpGradeIcon[1]->cGUIObject::setCurrentFrame(1.0f, true);
        }
    }
    if (mpGradeIcon[2] != nullptr) {
        if (grade <= 2u) {
            mpGradeIcon[2]->cGUIObject::setCurrentFrame(0.0f, true);
        } else {
            mpGradeIcon[2]->cGUIObject::setCurrentFrame(1.0f, true);
        }
    }
    if (mpGradeIcon[3] == nullptr) {
        return;
    }
    if (grade <= 3u) {
        mpGradeIcon[3]->cGUIObject::setCurrentFrame(0.0f, true);
    } else {
        mpGradeIcon[3]->cGUIObject::setCurrentFrame(1.0f, true);
    }
}

void uGUIBase::cReferenceUIIconItem::setCheck(bool b) {
    mIsCheck = b;
    if (mpCheck == nullptr) {
        return;
    }
    mpCheck->setVisible(b);
}

void uGUIBase::cReferenceUIIconItem::setupIconFrame() {
    cGUIUtility::setCurrentFrame(mpFrame, 0.0f, true);
    cGUIUtility::setCurrentFrame(mpQuality, 0.0f, true);
    if (!mIsEmpty) {
        const s32 base_frame = mSize == SIZE_MIDDLE ? 10 : 20;
        if (mIsArms) {
            switch (mQuality) {
                default:
                    cGUIUtility::setCurrentFrame(mpFrame, base_frame, true);
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                    cGUIUtility::setCurrentFrame(mpFrame, base_frame + 1, true);
                    break;
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                    cGUIUtility::setCurrentFrame(mpFrame, base_frame + 2, true);
                    cGUIUtility::setCurrentFrame(mpQuality, 1.0f, true);
                    break;
                case 10:
                    cGUIUtility::setCurrentFrame(mpFrame, base_frame + 3, true);
                    cGUIUtility::setCurrentFrame(mpQuality, 2.0f, true);
                    break;
            }
        } else {
            cGUIUtility::setCurrentFrame(mpFrame, base_frame, true);
        }
    }
}

void uGUIBase::cReferenceUIIconItem::setDispName(bool b) {
    if (b) {
        MtString str;
        cGUIUtility::makeItemName(str, mItemId, mQuality);
        MT_CTSTR t1 = str.ptr();
        if (*t1) {
            static_cast<sGUIExt*>(sGUI::getInstance())->setPointerGuideMsg(
                t1, 1u, true, nKeyCustom::KEY_CUSTOM_NOTHING);
            mIsDispName = true;
            if (!(static_cast<sGUIExt*>(sGUI::getInstance())->mMenuUIF & sGUIExt::MENUIF_ERRDIALOG) &&
                !static_cast<sGUIExt*>(sGUI::getInstance())->isChatMenuUI()) {
                static_cast<sGUIExt*>(sGUI::getInstance())->updatePointerGuide(
                    mPrioPointer < 11 ? mPrioPointer : *(mpUnit ? &mpUnit->mBasePointerPrio : &mPrioPointer));
            }
        } else {
            mIsDispName = false;
        }
    } else {
        mIsDispName = false;
    }
}

void uGUIBase::cReferenceUIIconItem::setUnknown(bool isRare) {
    setEmpty();
    mIsEmpty = false;
    setImage(0u);
    setColor(static_cast<u32>(static_cast<unsigned long>(isRare) | 300));
    setupIconFrame();
}

void uGUIBase::cReferenceUIIconItem::setImage(u32 img) {
    if (mpInstances.elems[TYPE_ICON] != nullptr) {
        mpInstances.elems[TYPE_ICON]->cGUIInstance::setVisible(true);
        if (mpTex != nullptr) {
            mpTex->setVisible(false);
            u32 tempId = mImgId;
            u32 tempIdx = mTexIdx;
            mImgId = img;
            mTexIdx = sGUIExt::DIVITEMICON_NUM;
            mIsLoading = true;
            rTexture* pTexture = static_cast<sGUIExt*>(sGUI::getInstance())->mDivItemIcon.getItemIconTex(img, mTexIdx);
            if (pTexture != nullptr) {
                mpTex->setReferenceTexture(pTexture);
                if (mpTex != nullptr) {
                    mpTex->setVisible(true);
                }
                mIsLoading = false;
            }
            static_cast<sGUIExt*>(sGUI::getInstance())->mDivItemIcon.releaseItemIconTex(tempId, tempIdx);
        }
    }
    mIsEmpty = false;
    setupIconFrame();
}

void uGUIBase::cReferenceUIIconItem::setUnknown(rItemList::rItemParam* pParam) {
    if (pParam != nullptr) {
        u8 t0 = pParam->mRank;
        setEmpty();
        mIsEmpty = false;
        setImage(0u);
        if (t0 <= 4) {
            setColor(300u);
        } else {
            setColor(301u);
        }
        setupIconFrame();
    } else {
        setEmpty();
        mIsEmpty = false;
        setImage(0u);
        setColor(300u);
        setupIconFrame();
    }
}

void uGUIBase::cReferenceUIIconItem::setItem(nGUIItem::cItem* pItem) {
    if (pItem == nullptr) {
        return;
    }
    cItemParam* t0 = pItem->getItemParam();
    if (t0 != nullptr) {
        setIconFromParam(sItemManager::getInstance()->getItemParam(t0->getItemNo()));
        if (mIsArms) {
            setQuality(t0->mCraftParam.mCraftPlusParam);
            setEquipColorFromColorNo(t0->mColorNo);
        } else {
            setNum(t0->mItemParam.mItemNum_Guard);
        }
        mpItemParam = t0;
    } else {
        if (pItem->getResourceParam() != nullptr) {
            setIconFromParam(pItem->getResourceParam());
        } else {
            setIconFromParam(sItemManager::getInstance()->getItemParam(pItem->getItemNo()));
        }
    }
}

void uGUIBase::cReferenceUIIconItem::setIconFromParam(cItemParam* pParam) {
    if (pParam == nullptr) {
        return;
    }
    setIconFromParam(sItemManager::getInstance()->getItemParam(pParam->getItemNo()));
    if (mIsArms) {
        setQuality(pParam->mCraftParam.mCraftPlusParam);
        setEquipColorFromColorNo(pParam->mColorNo);
    } else {
        setNum(pParam->mItemParam.mItemNum_Guard);
    }
    mpItemParam = pParam;
}

void uGUIBase::cReferenceUIIconItem::setIconFromId(u32 item_id) {
    setIconFromParam(sItemManager::getInstance()->getItemParam(item_id));
}

__attribute__((weak)) void uGUIBase::cReferenceUIIconItem::setIconFromParam(rItemList::rItemParam* pItemParam) {
    DDON_STUB("uGUIBase::cReferenceUIIconItem::setIconFromParam")
    /* stub */
}

void uGUIBase::cReferenceUIIconItem::setQuality(u32 quality) {
    mQuality = static_cast<unsigned char>(quality);
    cGUIObjMessage* v0_9 = mpQuality;
    if (v0_9 != nullptr) {
        if (static_cast<unsigned char>(quality) != 0) {
            MtStringEx<16> temp;
            temp.format("+%d", quality);
            if (mpUnit != nullptr) {
                mpUnit->setObjectMessage(static_cast<cGUIObject*>(mpQuality), &temp.mStr[0], 0u, false);
            }
        } else {
            if (mpUnit != nullptr) {
                const MtDTI& t0 = v0_9->getDTI();
                MT_CTSTR v0_1 = cGUIObjMessage::DTI.mName;
                for (const MtDTI* v0_0 = &t0;;) {
                    if (v0_1 != v0_0->mName) {
                        if (v0_0->mpParent != nullptr) {
                            v0_0 = v0_0->mpParent;
                        } else {
                            break;
                        }
                    } else {
                        v0_9->clearMessage();
                        break;
                    }
                }
            }
        }
    }
    setupIconFrame();
}

void uGUIBase::cReferenceUIIconItem::setEquipColorFromColorNo(u32 color_no) {
    switch (color_no - 3u) {
        case 0:
        {
            mEquipColor = EQUIP_COLOR_RED;
            if (mpColor != nullptr) {
                mpColor->setCurrentFrame(1.0f, true);
            }
            break;
        }
        case 1:
        {
            mEquipColor = EQUIP_COLOR_GREEN;
            if (mpColor != nullptr) {
                mpColor->setCurrentFrame(3.0f, true);
            }
            break;
        }
        case 2:
        {
            mEquipColor = EQUIP_COLOR_BLUE;
            if (mpColor != nullptr) {
                mpColor->setCurrentFrame(5.0f, true);
            }
            break;
        }
        case 3:
        {
            mEquipColor = EQUIP_COLOR_YELLOW;
            if (mpColor != nullptr) {
                mpColor->setCurrentFrame(2.0f, true);
            }
            break;
        }
        case 4:
        {
            mEquipColor = EQUIP_COLOR_PURPLE;
            if (mpColor != nullptr) {
                mpColor->setCurrentFrame(4.0f, true);
            }
            break;
        }
        case 5:
        {
            mEquipColor = EQUIP_COLOR_BLACK;
            if (mpColor != nullptr) {
                mpColor->setCurrentFrame(6.0f, true);
            }
            break;
        }
        default:
        {
            mEquipColor = EQUIP_COLOR_DEFAULT;
            if (mpColor != nullptr) {
                mpColor->setCurrentFrame(0.0f, true);
            }
            break;
        }
    }
}

void uGUIBase::cReferenceUIIconItem::setNum(u32 n) {
    if (mLocalNum == (n * mDiameter)) {
        return;
    }
    mLocalNum = static_cast<unsigned short>(n * mDiameter);
    if ((n * mDiameter) != 0) {
        MtStringEx<16> tmp;
        tmp.format("%d", n * mDiameter);
        if (mpNums != nullptr) {
            if (mpUnit != nullptr) {
                mpUnit->setObjectMessage(static_cast<cGUIObject*>(mpNums), &tmp.mStr[0], 0u, false);
            }
        }
    } else {
        if (mpNums != nullptr) {
            if (mpUnit != nullptr) {
                if (mIsDispNumZero) {
                    mpUnit->setObjectMessage(static_cast<cGUIObject*>(mpNums), "0", 0u, false);
                } else {
                    mpUnit->setObjectMessage(static_cast<cGUIObject*>(mpNums), "", 0u, false);
                }
            }
        }
        mLocalNum = 0;
    }
}

void uGUIBase::cReferenceUIIconItem::setSize(uGUIBase::cReferenceUIIconItem::SIZE size) {
    mSize = size;
    const f32 fSize = static_cast<f32>(size);
    const MtFloat2 icon_size(fSize, fSize);
    f32 fPosPointerOfsRate = fSize / static_cast<f32>(SIZE_SMALL);
    mPosPointerOfs = MtVector2(-fPosPointerOfsRate, fPosPointerOfsRate);
    cGUIUtility::setSize(mpTex, icon_size);
    cGUIUtility::setSize(mpFrame, icon_size);
    cGUIUtility::setSize(mpFocus, icon_size);
    cGUIUtility::setSize(mpBase00, icon_size);
    cGUIUtility::setSize(mpBase01, icon_size);
    cGUIUtility::setSize(mpBase02, icon_size);
    cGUIUtility::setSize(mpBase03, icon_size);
    cGUIUtility::setSize(mpBase04, icon_size);
    cGUIUtility::setSize(mpBase05, icon_size);
    cGUIUtility::setSize(mpCheck, icon_size);
    const bool isMiddle = size == SIZE_MIDDLE;
    cGUIUtility::setVisible(mpNums, isMiddle);
    cGUIUtility::setVisible(mpQuality, isMiddle);
    setEquipColor(mEquipColor);
    MtVector4 pos(MtVector4::Zero);
    if (isMiddle) {
        pos.x = mGradeBasePos.x;
        pos.y = mGradeBasePos.y;
        cGUIUtility::setPos(mpNullGrade, pos);
        pos.x = mColorBasePos.x;
        pos.y = mColorBasePos.y;
    } else {
        pos.x = mGradeSmallPos.x;
        pos.y = mGradeSmallPos.y;
        cGUIUtility::setPos(mpNullGrade, pos);
        pos.x = mColorSmallPos.x;
        pos.y = mColorSmallPos.y;
    }
    cGUIUtility::setPos(mpColor, pos);
    setupIconFrame();
}

void uGUIBase::cReferenceUIIconItem::setScale(f32 scale) {
    cGUIInstAnimation* pInst = mpInstances.elems[0];
    if (pInst != nullptr) {
        pInst->setScaleX(scale);
        pInst->setScaleY(scale);
        cGUIInstAnimation* t0 = mpInstances.elems[1];
        if (t0 != nullptr) {
            t0->setScaleX(scale);
            t0->setScaleY(scale);
            cGUIInstAnimation* t1 = mpInstances.elems[2];
            if (t1 != nullptr) {
                t1->setScaleX(scale);
                t1->setScaleY(scale);
            }
        } else {
            cGUIInstAnimation* t1 = mpInstances.elems[2];
            if (t1 != nullptr) {
                t1->setScaleX(scale);
                t1->setScaleY(scale);
            }
        }
    } else {
        cGUIInstAnimation* t0 = mpInstances.elems[1];
        if (t0 != nullptr) {
            t0->setScaleX(scale);
            t0->setScaleY(scale);
            cGUIInstAnimation* t1 = mpInstances.elems[2];
            if (t1 != nullptr) {
                t1->setScaleX(scale);
                t1->setScaleY(scale);
            }
        } else {
            cGUIInstAnimation* t1 = mpInstances.elems[2];
            if (t1 != nullptr) {
                t1->setScaleX(scale);
                t1->setScaleY(scale);
            }
        }
    }
}

void uGUIBase::cReferenceUIIconItem::setFocus(bool b) {
    mIsFocus = b;
    if (mpFocus != nullptr) {
        mpFocus->setVisible(b);
        if (!mIsAutoDispName) {
            if (!mIsFocus) {
                setDispName(b);
            }
        } else {
            setDispName(b);
        }
    } else {
        if (!mIsAutoDispName) {
            if (!b) {
                setDispName(b);
            }
        } else {
            setDispName(b);
        }
    }
}

void uGUIBase::cReferenceUIIconItem::setAutoDispName(bool b, bool apply) {
    if (mIsAutoDispName == b) {
        return;
    }
    mIsAutoDispName = b;
    if (!apply) {
        return;
    }
    if (mIsDispName == b) {
        return;
    }
    if (b) {
        if (mIsFocus) {
            setDispName(true);
        }
    } else {
        mIsDispName = false;
    }
}

void uGUIBase::cReferenceUIIconItem::setDispMsg(MT_CTSTR msg, bool isForceDraw) {
    if (msg && *msg) {
        static_cast<sGUIExt*>(sGUI::getInstance())->setPointerGuideMsg(msg, 1, isForceDraw, nKeyCustom::KEY_CUSTOM_NOTHING);
        mIsDispName = true;
        if ((static_cast<sGUIExt*>(sGUI::getInstance())->mMenuUIF & 16u) == 0 && !static_cast<sGUIExt*>(sGUI::getInstance())->isChatMenuUI()) {
            u32 t0 = mPrioPointer;
            if (t0 >= 11) {
                uGUIBase* t1 = mpUnit;
                t0 = *(t1 ? &t1->mBasePointerPrio : &mPrioPointer);
            }
            static_cast<sGUIExt*>(sGUI::getInstance())->updatePointerGuide(t0);
        }
    } else {
        mIsDispName = false;
    }
}

void uGUIBase::cReferenceUIIconItem::addMouseTouchList(cControl* pOwner, s32 pos, s32 vol) {
    if (pOwner == nullptr) {
        return;
    }
    cGUIInstAnimation* t0 = mpInstance;
    pOwner->addMouseTouchList(static_cast<cGUIInstance*>(t0), static_cast<cGUIObject*>(getMouseOverObject()), pos, static_cast<cGUIObject*>(nullptr), 1u, 1u, vol);
}

MtVector2 uGUIBase::cReferenceUIIconItem::getPointerPos() {
    if (mpUnit != nullptr) {
        return mpUnit->getObjectScreenPos(mpObjNullPointer, mpUnit->getPos()) + mPosPointerOfs;
    }
    return MtVector2::Zero;
}

void uGUIBase::cReferenceUIIconItem::setExecuteTree(bool b, u32 uIdx) {
    if (uIdx > 2u) {
        cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(mpInstances.elems[0]), b);
        cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(mpInstances.elems[1]), b);
        cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(mpInstances.elems[2]), b);
    } else {
        cGUIUtility::setExecuteTree(static_cast<cGUIInstance*>(mpInstances.elems[uIdx]), b);
    }
}

MtObject* uGUIBase::cReferenceUIIconEquip::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIIconEquip;
}

uGUIBase::cReferenceUIIconEquip::cReferenceUIIconEquip() {
    mpInstAnimCategoryIcon = nullptr;
    mSlotNo = 1;
}

uGUIBase::cReferenceUIIconEquip::~cReferenceUIIconEquip() {
}

void uGUIBase::cReferenceUIIconEquip::setup(uGUIBase* pParentGUI, cGUIInstance* pInstItemIcon, cGUIInstance* pInstFixIconBase, cGUIInstance* pInstFixIconInfo) {
    this->uGUIBase::cReferenceUIIconItem::setup(pParentGUI, pInstItemIcon, pInstFixIconBase, pInstFixIconInfo);
}

void uGUIBase::cReferenceUIIconEquip::setup(uGUIBase* pParentGUI, cGUIInstance* pInstItemIcon, cGUIInstance* pInstFixIconBase, cGUIInstance* pInstFixIconInfo, cGUIInstance* pInstCategoryIcon, u32 slot_no) {
    mpInstAnimCategoryIcon = static_cast<cGUIInstAnimation*>(pInstCategoryIcon);
    mSlotNo = slot_no;
    this->uGUIBase::cReferenceUIIconItem::setup(pParentGUI, pInstItemIcon, pInstFixIconBase, pInstFixIconInfo);
}

__attribute__((weak)) void uGUIBase::cReferenceUIIconEquip::setEmpty() {
    DDON_STUB("uGUIBase::cReferenceUIIconEquip::setEmpty")
    /* stub */
}

void uGUIBase::cReferenceUIIconEquip::setIconFromParam(rItemList::rItemParam* pItemParam) {
    this->uGUIBase::cReferenceUIIconItem::setIconFromParam(pItemParam);
    if (mItemId == 0) {
        return;
    }
    if (mpInstAnimCategoryIcon == nullptr) {
        return;
    }
    mpInstAnimCategoryIcon->setVisible(false);
}

void uGUIBase::cReferenceUIIconEquip::setIconFromParam(cItemParam* pParam) {
    if (pParam != nullptr) {
        setIconFromParam(sItemManager::getInstance()->getItemParam(pParam->getItemNo()));
        if (mIsArms) {
            setQuality(pParam->mCraftParam.mCraftPlusParam);
            setEquipColorFromColorNo(pParam->mColorNo);
        } else {
            setNum(pParam->mItemParam.mItemNum_Guard);
        }
        mpItemParam = pParam;
    }
    if (mItemId == 0) {
        return;
    }
    if (mpInstAnimCategoryIcon == nullptr) {
        return;
    }
    mpInstAnimCategoryIcon->setVisible(false);
}

void uGUIBase::cReferenceUIIconEquip::setLock() {
    setColor(310u);
}

MtObject* uGUIBase::cReferenceUIIconItemCharges::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIIconItemCharges;
}

uGUIBase::cReferenceUIIconItemCharges::cReferenceUIIconItemCharges() {
}

uGUIBase::cReferenceUIIconItemCharges::~cReferenceUIIconItemCharges() {
}

void uGUIBase::cReferenceUIIconItemCharges::setup(uGUIBase* pParentGUI, cGUIInstance* pInstItemIcon, cGUIInstance* pInstFixIconBase, cGUIInstance* pInstFixIconInfo) {
    this->uGUIBase::cReferenceUIIconItem::setup(pParentGUI, pInstItemIcon, pInstFixIconBase, pInstFixIconInfo);
}

void uGUIBase::cReferenceUIIconItemCharges::setup(uGUIBase* pParentGUI, cGUIInstance* pInstItemIcon, cGUIInstance* pInstFixIconBase, cGUIInstance* pInstFixIconInfo, cGUIInstance* pInstChargesInfo) {
    this->uGUIBase::cReferenceUIIconItem::setup(pParentGUI, pInstItemIcon, pInstFixIconBase, pInstFixIconInfo);
    mChargesInfo.setup(pParentGUI, pInstChargesInfo, 0u);
}

void uGUIBase::cReferenceUIIconItemCharges::update() {
    this->uGUIBase::cReferenceUIIconItem::update();
    mChargesInfo.uGUIBase::cReferenceUIChargesInfo::update();
}

MtObject* uGUIBase::cReferenceUIIconJob::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIIconJob;
}

uGUIBase::cReferenceUIIconJob::cReferenceUIIconJob() {
    mJobId = 0;
    mIsFocus = false;
}

void uGUIBase::cReferenceUIIconJob::setup(uGUIBase* pBase, cGUIInstance* pInst) {
    mpUnit = pBase;
    registerThis();
    kindCast<cGUIInstAnimation>(mpInstance, pInst);
    kindCast<cGUIObject>(mpObjNullPointer, getObjectFromId(mpInstance, 4));
}

void uGUIBase::cReferenceUIIconJob::set(u32 jobId) {
    if (jobId < nHuman::JOB_ID_TOP || jobId > nHuman::JOB_ID_10) {
        jobId = nHuman::JOB_ID_TOP;
    }
    cGUIUtility::setCurrentFrame(mpInstance, uGUIBase::convertJobID2ResJobFrame(static_cast<nHuman::JOB_ENUM>(jobId)), true);
    mJobId = jobId;
}

void uGUIBase::cReferenceUIIconJob::noBaseSequence() {
    if (mpInstance == nullptr) {
        return;
    }
    mpInstance->setSequenceId(0xF4240u);
}

void uGUIBase::cReferenceUIIconJob::setWithSecret(u32 jobId) {
    if (jobId == 0) {
        cGUIUtility::setCurrentFrame(mpInstance, 50.0f, true);
        mJobId = 0;
    } else {
        set(jobId);
    }
}

void uGUIBase::cReferenceUIIconJob::setRole(u32 roleId) {
    if (roleId == 0) {
        return;
    }
    if (roleId == 255) {
        return;
    }
    if (mpInstance != nullptr) {
        mpInstance->setCurrentFrame(static_cast<float>(static_cast<int>(roleId + 29u)), true);
    }
    mJobId = roleId;
}

void uGUIBase::cReferenceUIIconJob::setEntryCustom() {
    if (mpInstance != nullptr) {
        mpInstance->setCurrentFrame(51.0f, true);
    }
    mJobId = 51;
}

void uGUIBase::setupEquipEnableJobIcon(uGUIBase::cReferenceUIIconJob(&icons)[10], u32 item_id) {
    for (u32 i = 0; i < nHuman::JOB_ID_NUM; i++) {
        icons[i].setVisible(false);
    }
    rItemList::rItemParam* pParam = sItemManager::getInstance()->getItemParam(item_id);
    if (pParam != nullptr) {
        const u32 job_bit = pParam->getUseJob();
        for (u32 i = 0; i < static_cast<u32>(cGUIUtility::GetJobParamNum()) && i < nHuman::JOB_ID_NUM; i++) {
            const nGUIExt::JobParam* pJobParam = cGUIUtility::GetJobParam(i);
            if (pJobParam != nullptr) {
                cReferenceUIIconJob& icon = icons[i];
                const bool isEquipEnableJob = (job_bit & (1u << pJobParam->mJobId)) != 0;
                if (isEquipEnableJob) {
                    icon.noBaseSelectSeauence();
                } else {
                    icon.noBaseDisableSequence();
                }
                icon.set(pJobParam->mJobId);
                icon.setVisible(true);
            }
        }
    }
}

MtObject* uGUIBase::cReferenceUIIconSkill::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIIconSkill;
}

uGUIBase::cReferenceUIIconSkill::cReferenceUIIconSkill() {
    mType = TYPE_SKILL;
    mId = 0xFFFF;
    mLevel = 0;
    mTicket = sArchiveManager::INVALID_TICKET;
    mpObjTexSetIcon = nullptr;
    mpObjMsgLv = nullptr;
    mpObjNullLv = nullptr;
    mpObjTexFocus = nullptr;
    mpObjTexBase = nullptr;
    mpObjTexFrame = nullptr;
    mpObjTexHighlight = nullptr;
    mpObjTexIcon = nullptr;
    mpInstAnimInfo = nullptr;
    mpInstAnimBase = nullptr;
    mpInstAnimIcon = nullptr;
    mIsLevelVisible = true;
    mIsEnable = true;
    mIsFocus = false;
}

uGUIBase::cReferenceUIIconSkill::~cReferenceUIIconSkill() {
    cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
    if (mTicket == t0) {
        return;
    }
    sArchiveManager::getInstance()->returnTicket(mTicket);
    mTicket = t0;
}

void uGUIBase::cReferenceUIIconSkill::setup(uGUIBase* pUnit, cGUIInstance* pInstIcon, cGUIInstance* pInstBase, cGUIInstance* pInstInfo) {
    mpUnit = pUnit;
    registerThis();
    applyCast(mpInstance, pInstBase);
    if (pInstIcon != nullptr) {
        applyCast(mpInstAnimIcon, pInstIcon);
        applyCast(mpObjTexIcon, mpInstAnimIcon->getObjectFromId(10));
    }
    if (pInstBase != nullptr) {
        applyCast(mpInstAnimBase, pInstBase);
        applyCast(mpObjTexHighlight, mpInstAnimBase->getObjectFromId(21));
        applyCast(mpObjTexFrame, mpInstAnimBase->getObjectFromId(5));
        applyCast(mpObjTexBase, mpInstAnimBase->getObjectFromId(2));
        applyCast(mpObjTexFocus, mpInstAnimBase->getObjectFromId(26));
        applyCast(mpObjNullPointer, mpInstAnimBase->getObjectFromId(27));
    }
    if (pInstInfo != nullptr) {
        applyCast(mpInstAnimInfo, pInstInfo);
        applyCast(mpObjMsgLv, mpInstAnimInfo->getObjectFromId(8));
        applyCast(mpObjNullLv, mpInstAnimInfo->getObjectFromId(6));
        applyCast(mpObjTexSetIcon, mpInstAnimInfo->getObjectFromId(19));
    }
    setEmpty();
    setFocus(false);
}

void uGUIBase::cReferenceUIIconSkill::setEmpty() {
    mId = 0xFFFF;
    if (mpObjTexIcon != nullptr) {
        mpObjTexIcon->setVisible(false);
        if (mpObjTexIcon != nullptr) {
            mpObjTexIcon->setReferenceTexture(static_cast<rTexture*>(nullptr));
        }
    }
    cArcLoaderBase* const t0 = sArchiveManager::INVALID_TICKET;
    if (mTicket != t0) {
        sArchiveManager::getInstance()->returnTicket(mTicket);
        mTicket = t0;
    }
    mIsEnable = true;
    if (mpUnit != nullptr) {
        if (mpObjMsgLv != nullptr) {
            mpUnit->setObjectMessage(static_cast<cGUIObject*>(mpObjMsgLv), "", 0u, false);
            if (mpObjNullLv != nullptr) {
                mpObjNullLv->setVisible(false);
            }
        }
    }
    mLevel = 0;
    u16 v3_0 = mId;
    float v3_8;
    if (mType == TYPE_SKILL) {
        v3_8 = 0.0f;
    } else {
        v3_8 = 100.0f;
    }
    float v4_9;
    if (v3_0 == 0xFFFF) {
        v4_9 = 0.0f;
    } else {
        if (mIsEnable) {
            v4_9 = 1.0f;
        } else {
            v4_9 = 10.0f;
        }
    }
    if (mpInstAnimBase != nullptr) {
        mpInstAnimBase->setCurrentFrame(v3_8 + v4_9, true);
    }
    if (mpObjTexSetIcon != nullptr) {
        mpObjTexSetIcon->setVisible(false);
        return;
    }
}

void uGUIBase::cReferenceUIIconSkill::update() {
    cSupportInstAnim::update();
    if (mTicket != sArchiveManager::INVALID_TICKET && sArchiveManager::getInstance()->isTicketLoadFinish(mTicket)) {
        if (mpObjTexIcon != nullptr) {
            rTexture* pTex = getTexture(mId);
            if (pTex != nullptr) {
                if (pTex->isUsage()) {
                    mpObjTexIcon->setReferenceTexture(pTex);
                    cGUIUtility::setVisible(mpObjTexIcon, true);
                }
                pTex->release();
            }
        }
        if (mTicket != sArchiveManager::INVALID_TICKET) {
            sArchiveManager::getInstance()->returnTicket(mTicket);
            mTicket = sArchiveManager::INVALID_TICKET;
        }
    }
}

void uGUIBase::cReferenceUIIconSkill::setLevel(u32 lv) {
    if (mpUnit != nullptr && mpObjMsgLv != nullptr) {
        if (lv != 0 && mIsLevelVisible) {
            MtStringEx<16> str;
            str.format("%d", lv);
            mpUnit->setObjectMessage(mpObjMsgLv, str, 0, false);
            cGUIUtility::setVisible(mpObjNullLv, true);
        } else {
            mpUnit->setObjectMessage(mpObjMsgLv, "", 0, false);
            cGUIUtility::setVisible(mpObjNullLv, false);
        }
    }
    mLevel = lv;
    setupBase();
}

void uGUIBase::cReferenceUIIconSkill::setSetIcon(bool isSet) {
    if (mpObjTexSetIcon == nullptr) {
        return;
    }
    mpObjTexSetIcon->setVisible(isSet);
}

void uGUIBase::cReferenceUIIconSkill::setImage(u32 id) {
    if (id != INVALID_ID) {
        if (mId != id) {
            mId = id;
            rTexture* pTex = getTexture(id);
            if (mTicket != sArchiveManager::INVALID_TICKET) {
                sArchiveManager::getInstance()->returnTicket(mTicket);
                mTicket = sArchiveManager::INVALID_TICKET;
            }
            cGUIUtility::setVisible(mpObjTexIcon, false);
            if (pTex != nullptr && pTex->isUsage()) {
                if (mpObjTexIcon != nullptr) {
                    mpObjTexIcon->setReferenceTexture(pTex);
                    cGUIUtility::setVisible(mpObjTexIcon, true);
                }
            } else {
                mTicket = sArchiveManager::getInstance()->IssueTicket();
                if (mTicket != sArchiveManager::INVALID_TICKET) {
                    mTicket->setPrio(5);
                    sArchiveManager::getInstance()->addTagEx(mTicket, getArcTag(id));
                    sArchiveManager::getInstance()->attestationTicket(mTicket);
                } else {
                    mId = INVALID_ID;
                }
            }
            if (pTex != nullptr) {
                pTex->release();
            }
            setupBase();
        }
    } else {
        setEmpty();
    }
}

void uGUIBase::cReferenceUIIconSkill::setVisible(bool isVisible) {
    if (mpInstAnimIcon != nullptr) {
        mpInstAnimIcon->setVisible(isVisible);
    }
    if (mpInstAnimBase != nullptr) {
        mpInstAnimBase->setVisible(isVisible);
    }
    if (mpInstAnimInfo == nullptr) {
        return;
    }
    mpInstAnimInfo->setVisible(isVisible);
}

void uGUIBase::cReferenceUIIconSkill::setLevelVisible(bool isVisible) {
    mIsLevelVisible = isVisible;
    setLevel(mLevel);
}

void uGUIBase::cReferenceUIIconSkill::setFocus(bool isFocus) {
    mIsFocus = isFocus;
    if (mpObjTexFocus == nullptr) {
        return;
    }
    mpObjTexFocus->setVisible(isFocus);
}

void uGUIBase::cReferenceUIIconSkill::setEnable(bool isEnable) {
    mIsEnable = isEnable;
    if (mpInstAnimIcon != nullptr) {
        const f32 scale = isEnable ? 1.0f : 0.5882353186607361f;
        const f32 alpha = isEnable ? 1.0f : 0.5f;
        const MtVector4 color_scale(scale, scale, scale, alpha);
        mpInstAnimIcon->setColorControl(0);
        mpInstAnimIcon->setColorScale(color_scale);
    }
    u32 t0 = mLevel;
    bool t1 = t0 < 6;
    f32 t2 = 0.0f;
    if (mType != 0) {
        t1 = t0 < 5;
        t2 = 100.0f;
    }
    f32 t3 = 0.0f;
    if (mId != 0xffff) {
        if (!mIsEnable) {
            t3 = 10.0f;
        } else if (t1) {
            t3 = 1.0f;
        } else {
            t3 = 2.0f;
        }
    }
    cGUIUtility::setCurrentFrame(mpInstAnimBase, t2 + t3, true);
}

MtObject* uGUIBase::cReferenceUIIconStatus::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIIconStatus;
}

uGUIBase::cReferenceUIIconStatus::cReferenceUIIconStatus() {
    mpNull_gauge_up = nullptr;
    mOcdId = 0;
}

void uGUIBase::cReferenceUIIconStatus::setup(cGUIInstance* pInst) {
    kindCast<cGUIInstAnimation>(mpInstance, pInst);
    if (mpInstance == nullptr) {
        return;
    }
    mpNull_gauge_up = static_cast<cGUIObjNull*>(mpInstance->getObjectFromId(25));
}

void uGUIBase::cReferenceUIIconStatus::set(u32 ocdId) {
    u32 ocd_id = 0;
    if (mpInstance != nullptr) {
        mpInstance->setSequenceId(1);
        const f32 icon_frame = GetIconFrameFromOcdId(ocdId);
        if (icon_frame > 0.0f) {
            mpInstance->setCurrentFrame(icon_frame, true);
            ocd_id = ocdId;
        }
    }
    mOcdId = ocd_id;
}

f32 uGUIBase::cReferenceUIIconStatus::GetIconFrameFromOcdId(u32 ocdId) {
    float v2_2;
    if (ocdId != 0) {
        if (ocdId <= 27u) {
            if ((ocdId - 1u) <= 25u) {
                return elf_icon_frames_1bf6590[ocdId - 1u];
            } else {
                v2_2 = 0.0f;
                return v2_2;
            }
        }
    }
    if ((ocdId - 4097u) <= 30u) {
        return elf_icon_frames_1bf6600[ocdId - 4097u];
    }
    if ((ocdId - 12289u) <= 8u) {
        if (ocdId != 12295) {
            if (ocdId == 12294) {
                return 26.0f;
            } else {
                v2_2 = 0.0f;
            }
        } else {
            v2_2 = 71.0f;
        }
    } else {
        v2_2 = 0.0f;
    }
    return v2_2;
}

void uGUIBase::cReferenceUIIconStatus::set(u32 ocdId, f32 ocdAccumulation, f32 ocdEnduranceMax) {
    u32 ocd_id = 0;
    if (mpInstance != nullptr) {
        mpInstance->setSequenceId(1000000);
        const f32 icon_frame = GetIconFrameFromOcdId(ocdId);
        if (icon_frame > 0.0f) {
            mpInstance->setCurrentFrame(icon_frame, true);
            f32 rate = 0.0f;
            if (ocdEnduranceMax > 0.0f) {
                rate = ocdAccumulation / ocdEnduranceMax;
            }
            f32 frame = rate * 99.0f;
            cGUIUtility::setCurrentFrameTree(mpNull_gauge_up, frame, true);
            ocd_id = ocdId;
        }
    }
    mOcdId = ocd_id;
}

void uGUIBase::cReferenceUIIconStatus::setOccurred(u32 ocdId, f32 animFrame) {
    u32 ocd_id = 0;
    if (mpInstance != nullptr) {
        mpInstance->setSequenceId(1000001);
        const f32 icon_frame = GetIconFrameFromOcdId(ocdId);
        if (icon_frame > 0.0f) {
            mpInstance->setCurrentFrame(icon_frame, true);
            mpInstance->setCurrentFrame(animFrame, false);
            ocd_id = ocdId;
        }
    }
    mOcdId = ocd_id;
}

MtObject* uGUIBase::cReferenceUIIconCraftLv::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIIconCraftLv;
}

void uGUIBase::cReferenceUIIconCraftLv::setup(uGUIBase* pUnit, cGUIInstance* pInst) {
    mpUnit = pUnit;
    registerThis();
    applyCast(mpInstance, pInst);
    applyCast(mpObjIcon, getObjectFromId(mpInstance, 4));
}

void uGUIBase::cReferenceUIIconCraftLv::setLevel(u32 level) {
    cGUIObject* t0 = mpObjIcon;
    if (t0 == nullptr) {
        return;
    }
    if (level != 0) {
        t0->mAttr = t0->mAttr | 8u;
        if (((level / 10u) + 1u) > 2u) {
            t0->setCurrentFrame(3.0f, false);
        } else {
            t0->setCurrentFrame(static_cast<float>((level / 10u) + 1u), false);
        }
        mpObjIcon->setVisible(true);
    } else {
        t0->setVisible(false);
    }
}

MtObject* uGUIBase::cReferenceUIIconStorage::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIIconStorage;
}

void uGUIBase::cReferenceUIIconStorage::setup(uGUIBase* pUnit, cGUIInstance* pInst) {
    mpUnit = pUnit;
    registerThis();
    mpInstance = static_cast<cGUIInstAnimation*>(pInst);
}

void uGUIBase::cReferenceUIIconStorage::setImage(u32 bag_type, cItemParam* pParam) {
    if (pParam != nullptr) {
        if (pParam->isPlayerEquip()) {
            setImage(TYPE_EQUIP);
            return;
        }
        if (pParam->isPawnEquip()) {
            setImage(TYPE_PAWN_EQUIP);
            return;
        }
    }
    setImage(bag_type);
}

MtObject* uGUIBase::cReferenceUIIconShake::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIIconShake;
}

void uGUIBase::cReferenceUIIconShake::setup(uGUIBase* pUnit, cGUIInstance* pInstShake00, cGUIInstance* pInstShake01) {
    mpUnit = pUnit;
    registerThis();
    mpInstance = static_cast<cGUIInstAnimation*>(pInstShake00);
    mpInstShake00 = static_cast<cGUIInstAnimation*>(pInstShake00);
    mpInstShake01 = static_cast<cGUIInstAnimation*>(pInstShake01);
    mModeRequest = MODE_INVISIBLE;
    if (0.0f >= mFrame) {
        if (pInstShake00 != nullptr) {
            pInstShake00->setVisible(false);
            if (mpInstShake01 != nullptr) {
                mpInstShake01->setVisible(false);
            }
        } else {
            if (pInstShake01 != nullptr) {
                pInstShake01->setVisible(false);
            }
        }
        mMode = MODE_INVISIBLE;
    }
}

void uGUIBase::cReferenceUIIconShake::setMode(uGUIBase::cReferenceUIIconShake::MODE mode) {
    mModeRequest = mode;
    
    switch (mode) {
    case MODE_INVISIBLE:
        if (mFrame <= 0.0f) {
            mpUnit->setInstanceVisible(mpInstShake00, false);
            mpUnit->setInstanceVisible(mpInstShake01, false);
            mMode = MODE_INVISIBLE;
        }
        break;
    
    case MODE_SHAKE00:
        if (mMode != MODE_SHAKE00 && mpUnit != nullptr) {
            mpUnit->setInstanceVisible(mpInstShake00, true);
            mpUnit->setInstanceVisible(mpInstShake01, false);
            mpUnit->setSequenceId(mpInstShake00, 2, true);
            mFrame = static_cast<f32>(disp_frame);
            mMode = MODE_SHAKE00;
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 0x1fe);
        }
        break;
    
    case MODE_SHAKE01:
        if (mMode != MODE_SHAKE01 && mpUnit != nullptr) {
            mpUnit->setInstanceVisible(mpInstShake00, false);
            mpUnit->setInstanceVisible(mpInstShake01, true);
            mpUnit->setSequenceId(mpInstShake01, 2, true);
            mFrame = static_cast<f32>(disp_frame);
            mMode = MODE_SHAKE01;
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 0x1ff);
        }
        break;
    }
}

void uGUIBase::cReferenceUIIconShake::updateTimer(f32 delta_time) {
    if (mFrame > 0.0f) {
        mFrame = mFrame - delta_time;
        if (0.0f >= mFrame) {
            mFrame = 0.0f;
            setMode(mModeRequest);
        }
    }
}

MtObject* uGUIBase::cReferenceUIIconQuest::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIIconQuest;
}

uGUIBase::cReferenceUIIconQuest::cReferenceUIIconQuest() {
    mQuestPrio = 0;
    mSize = SIZE_NORMAL;
    mIconType = 0;
    memset(static_cast<void*>(&mpObjNullNormal), 0, 129ul);
}

void uGUIBase::cReferenceUIIconQuest::setup(uGUIBase* pBase, cGUIInstance* pInst) {
    mpUnit = pBase;
    applyCast(mpInstance, pInst);
    if (pInst != nullptr) {
        static_cast<cGUIInstNull*>(pInst)->setColorControl(0);
        applyCast(mpObjNullNormal, getInstance()->getObjectFromId(4));
        applyCast(mpObjBaseL, getInstance()->getObjectFromId(2));
        applyCast(mpObjBaseR, getInstance()->getObjectFromId(5));
        applyCast(mpObjIcon, getInstance()->getObjectFromId(6));
        applyCast(mpObjIconSp, getInstance()->getObjectFromId(53));
        applyCast(mpObjNullActive, getInstance()->getObjectFromId(8));
        applyCast(mpObjNullIconSp, getInstance()->getObjectFromId(51));
        applyCast(mpObjColorAdjust, getInstance()->getObjectFromId(14));
        applyCast(mpObjActiveHL, getInstance()->getObjectFromId(16));
        applyCast(mpObjActiveHR, getInstance()->getObjectFromId(17));
        applyCast(mpObjActiveML, getInstance()->getObjectFromId(11));
        applyCast(mpObjActiveMR, getInstance()->getObjectFromId(12));
        applyCast(mpObjActiveLL, getInstance()->getObjectFromId(3));
        applyCast(mpObjActiveLR, getInstance()->getObjectFromId(10));
        applyCast(mpObjNullChip, getInstance()->getObjectFromId(54));
        applyCast(mpObjChip, getInstance()->getObjectFromId(55));
    }
}

void uGUIBase::cReferenceUIIconQuest::setDisp(uGUIBase::cReferenceUIIconQuest::TYPE type, uGUIBase::cReferenceUIIconQuest::STATE state) {
    f32 base_fix_frame = static_cast<f32>(type) + static_cast<f32>(FIXF_M_NA);
    if (state == STATE_CURRENT) {
        base_fix_frame += static_cast<f32>(FIXF_M_AQ - FIXF_M_NA);
    }
    f32 state_fix_frame = FIXF_NONE;
    switch (state) {
    case STATE_AVAILABLE:
        state_fix_frame = FIXF_AQ_OK;
        break;
    case STATE_CURRENT:
        state_fix_frame = FIXF_AQ;
        break;
    case STATE_NOT_AVAILABLE:
        state_fix_frame = FIXF_AQ_NG;
        break;
    case STATE_CLEARED:
        state_fix_frame = FIXF_AQ_CLEARED;
        break;
    case STATE_HINT:
        if (type == TYPE_SET) {
            state_fix_frame = FIXF_AQ_HINT;
        }
        break;
    case STATE_CURRENT_SUB:
        state_fix_frame = FIXF_AQ_SUB;
        break;
    default:
        break;
    }
    if (mSize == SIZE_SMALL) {
        base_fix_frame += 20.0f;
        state_fix_frame += 20.0f;
    }
    cGUIUtility::setVisible(mpObjNullNormal, true);
    cGUIUtility::setVisible(mpObjNullActive, false);
    cGUIUtility::setCurrentFrame(mpObjBaseL, base_fix_frame, true);
    cGUIUtility::setCurrentFrame(mpObjBaseR, base_fix_frame, true);
    cGUIUtility::setCurrentFrame(mpObjIcon, state_fix_frame, true);
    cGUIUtility::setCurrentFrame(mpObjIconSp, state_fix_frame, true);
}

void uGUIBase::cReferenceUIIconQuest::setDispFromQuestType(nQuest::QUEST_TYPE quest_type, uGUIBase::cReferenceUIIconQuest::STATE state) {
    TYPE type = TYPE_MAIN;
    switch (quest_type) {
    case nQuest::QUEST_TYPE_MAIN:
        type = TYPE_MAIN;
        break;
    case nQuest::QUEST_TYPE_SET:
        type = TYPE_SET;
        break;
    case nQuest::QUEST_TYPE_LIGHT:
    case nQuest::QUEST_TYPE_TUTORIAL:
    case nQuest::QUEST_TYPE_PAWN:
        type = TYPE_LIGHT;
        break;
    case nQuest::QUEST_TYPE_TIME_LIMITED:
        type = TYPE_CLAN_DUNGEON;
        break;
    case nQuest::QUEST_TYPE_CYCLE_01:
    case nQuest::QUEST_TYPE_CYCLE_04:
        type = TYPE_CYCLE_CONTENTS;
        break;
    case nQuest::QUEST_TYPE_END_CONTENTS:
        type = TYPE_END_CONTENTS;
        break;
    default:
        break;
    }
    setDisp(type, state);
}

__attribute__((weak)) void uGUIBase::cReferenceUIIconQuest::setSdlId(u32 uSdlId, u32 uDispMode, nQuest::cQuestMarker* pMarker) {
    DDON_STUB("uGUIBase::cReferenceUIIconQuest::setSdlId")
    /* stub */
}

bool uGUIBase::cReferenceUIIconQuest::IsActiveQuest(u32 scheduleId, u32 ActiveQuestDispType, u32* activeQuestIndex) {
    bool is_active_quest = false;
    if (nQuest::INVALID_SCHEDULE_ID != nQuest::SCHEDULE_ID(scheduleId)) {
        for (u32 i = 0; i < 3; i++) {
            const u32 active_quest_schedule_id = sQuestManagerExt::getInstance()->getActiveQuest(ActiveQuestDispType, i);
            const bool isTutoQuest = sQuestManagerExt::getInstance()->getQuestType(sQuestManagerExt::getInstance()->getQuestId(nQuest::SCHEDULE_ID(active_quest_schedule_id))) == nQuest::QUEST_TYPE_TUTORIAL;
            if (active_quest_schedule_id == scheduleId && (ActiveQuestDispType != 1 || !isTutoQuest || static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader())) {
                is_active_quest = true;
                if (activeQuestIndex != nullptr) {
                    *activeQuestIndex = i;
                    break;
                }
            }
        }
    }
    return is_active_quest;
}

bool uGUIBase::cReferenceUIIconQuest::isEnableSyncChip(u32 uSdlId) {
    nQuest::QUEST_TYPE questType = sQuestManagerExt::getInstance()->getQuestType(nQuest::SCHEDULE_ID(uSdlId));
    bool isEnableQuest = questType == nQuest::QUEST_TYPE_MAIN || questType == nQuest::QUEST_TYPE_SET;
    if (!isEnableQuest) {
        return false;
    }
    bool isHelper = sQuestManagerExt::getInstance()->isHelper(nQuest::SCHEDULE_ID(uSdlId));
    if (isHelper) {
        return false;
    }
    bool isParty = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getPartyOnPlayerMemberNum() >= 2;
    if (!isParty) {
        return false;
    }
    bool isLeader = static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->isLeader();
    if (isLeader) {
        return false;
    }
    bool isHint = mIconType == ICONTYPE_S_HINT_UD;
    if (isHint) {
        return false;
    }
    return true;
}

void uGUIBase::cReferenceUIIconQuest::setSize(uGUIBase::cReferenceUIIconQuest::SIZE size) {
    mSize = size;
}

MtObject* uGUIBase::cReferenceUIIconSCM::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIIconSCM;
}

uGUIBase::cReferenceUIIconSCM::cReferenceUIIconSCM() {
}

void uGUIBase::cReferenceUIIconSCM::setup(uGUIBase* pBase, cGUIInstance* pInst) {
    mpUnit = pBase;
    mpInstance = static_cast<cGUIInstAnimation*>(pInst);
    if (pInst == nullptr) {
        return;
    }
    pInst->setVisible(false);
}

MtObject* uGUIBase::cReferenceUIIconGameMenu::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIIconGameMenu;
}

uGUIBase::cReferenceUIIconGameMenu::cReferenceUIIconGameMenu() {
}

void uGUIBase::cReferenceUIIconGameMenu::setup(uGUIBase* pBase, cGUIInstance* pInst) {
    mpUnit = pBase;
    mpInstance = static_cast<cGUIInstAnimation*>(pInst);
}

MtObject* uGUIBase::cReferenceUIIconComm::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIIconComm;
}

uGUIBase::cReferenceUIIconComm::cReferenceUIIconComm() {
}

void uGUIBase::cReferenceUIIconComm::setup(uGUIBase* pBase, cGUIInstance* pInst) {
    mpUnit = pBase;
    mpInstance = static_cast<cGUIInstAnimation*>(pInst);
}

MtObject* uGUIBase::cReferenceUIIconOnlineStatus::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIIconOnlineStatus;
}

uGUIBase::cReferenceUIIconOnlineStatus::cReferenceUIIconOnlineStatus() {
}

void uGUIBase::cReferenceUIIconOnlineStatus::setup(uGUIBase* pBase, cGUIInstance* pInst) {
    mpUnit = pBase;
    registerThis();
    mpInstance = static_cast<cGUIInstAnimation*>(pInst);
}

void uGUIBase::cReferenceUIIconOnlineStatus::setOnlineStatus(u32 onlineStatus) {
    static const s32 fixfs[13] = {
        -1,
        FIXF_ONLINE,
        FIXF_OFFLINE,
        FIXF_LEAVING,
        FIXF_BUSY,
        FIXF_ENTRY_BOARD,
        FIXF_QUICK_MATCH,
        FIXF_EVENT,
        FIXF_CONTENTS,
        FIXF_PT_LEADER,
        FIXF_PT_MEMBER,
        FIXF_OFFLINE,
        FIXF_OFFLINE,
    };
    bool is_visible = false;
    if (onlineStatus != 0 && onlineStatus < sizeof(fixfs) / sizeof(fixfs[0])) {
        is_visible = true;
        if (mpInstance != nullptr) {
            mpInstance->gotoAndStop(fixfs[onlineStatus], true);
        }
    }
    setVisible(is_visible);
}

MtObject* uGUIBase::cReferenceUIIconClanTitle::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIIconClanTitle;
}

MtObject* uGUIBase::cReferenceUIGammaBoard::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIGammaBoard;
}

uGUIBase::cReferenceUIGammaBoard::cReferenceUIGammaBoard() {
    mpObjMsgB = nullptr;
    mpObjMsgA = nullptr;
    mpObjTexB = nullptr;
    mpObjTexA = nullptr;
    mpInstB = nullptr;
    mpInstA = nullptr;
}

void uGUIBase::cReferenceUIGammaBoard::setup(uGUIBase* pBase, cGUIInstance* pInstA, cGUIInstance* pInstB) {
    mpUnit = pBase;
    if (pInstA == nullptr || pInstB == nullptr) {
        return;
    }
    applyCast(mpInstA, pInstA);
    applyCast(mpInstB, pInstB);
    mpObjTexA = static_cast<cGUIObjTexture*>(getObjectFromId(mpInstA, 2));
    mpObjMsgA = static_cast<cGUIObjMessage*>(getObjectFromId(mpInstA, 3));
    cSupportBase::setObjectMessage(mpObjMsgA, "A", 0, false);
    mpObjTexB = static_cast<cGUIObjTexture*>(getObjectFromId(mpInstB, 2));
    if (mpObjTexB != nullptr) {
        mpObjTexB->setColor(MtColor::Gray, 0);
        mpObjTexB->setColor(MtColor::Gray, 1);
        mpObjTexB->setColor(MtColor::Gray, 2);
        mpObjTexB->setColor(MtColor::Gray, 3);
    }
    mpObjMsgB = static_cast<cGUIObjMessage*>(getObjectFromId(mpInstB, 3));
    cSupportBase::setObjectMessage(mpObjMsgB, "B", 0, false);
    applyCast(mpInstance, mpInstA);
}

MtObject* uGUIBase::cReferenceUIVlCursor::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIVlCursor;
}

uGUIBase::cReferenceUIVlCursor::cReferenceUIVlCursor() {
    mIsNoUpdatePointerPos = false;
    mDefaultWidthR = 0.0f;
    mFrmMove = 0.0f;
    mDefaultWidthL = 0.0f;
    mDistY = 0.0f;
    mCtrlPos = 0;
    mpObjUR = nullptr;
    mpObjUC = nullptr;
    mpObjUL = nullptr;
    mpObjR = nullptr;
    mpObjC = nullptr;
    mpObjL = nullptr;
    mPosPointerOfs.x = 0.0f;
    mPosPointerOfs.y = 0.0f;
    mPosTarget.z = 0.0f;
    mPosTarget.w = 0.0f;
    mPosTarget.x = 0.0f;
    mPosTarget.y = 0.0f;
    mPosInit.z = 0.0f;
    mPosInit.w = 0.0f;
    mPosInit.x = 0.0f;
    mPosInit.y = 0.0f;
}

void uGUIBase::cReferenceUIVlCursor::setup(uGUIBase* pParentGUI, cGUIInstance* pInst, const MtFloat2& size, f32 fDistY) {
    if (pParentGUI == nullptr) {
        return;
    }
    setParentUnit(pParentGUI);
    if (pInst == nullptr || pInst->getDTI() != cGUIInstAnimation::DTI) {
        return;
    }
    kindCast(mpInstance, pInst);
    if (mpInstance == nullptr) {
        return;
    }
    applyObjectFromId(mpObjL, pInst, 2);
    applyObjectFromId(mpObjC, pInst, 4);
    applyObjectFromId(mpObjR, pInst, 3);
    applyObjectFromId(mpObjUL, pInst, 5);
    applyObjectFromId(mpObjUC, pInst, 7);
    applyObjectFromId(mpObjUR, pInst, 6);
    if (mpObjL == nullptr || mpObjC == nullptr || mpObjR == nullptr || mpObjUL == nullptr || mpObjUC == nullptr || mpObjUR == nullptr) {
        return;
    }
    mDefaultWidthL = mpObjL->getSize().x;
    mDefaultWidthR = mpObjR->getSize().x;
    applyObjectFromId(mpObjNullPointer, pInst, 9);
    MtFloat2 sizeSet(mpObjL->getSize().x + mpObjC->getSize().x + mpObjR->getSize().x, mpObjL->getSize().y);
    if (size.x > 0.0f) {
        sizeSet.x = size.x;
    }
    if (size.y > 0.0f) {
        sizeSet.y = size.y;
    }
    mDistY = fDistY == 0.0f ? sizeSet.y : fDistY;
    setSize(sizeSet, 0.0f);
    mPosInit = mPosTarget = getPosition();
}

void uGUIBase::cReferenceUIVlCursor::setSize(MtFloat2 size, f32 dist) {
    if (!mpObjL || !mpObjC || !mpObjR || !mpObjUL || !mpObjUC || !mpObjUR) {
        return;
    }
    const f32 obj_l_size_x = mDefaultWidthL;
    const f32 obj_r_size_x = mDefaultWidthR;
    const f32 obj_lr_size_x = obj_l_size_x + obj_r_size_x;
    const f32 obj_c_size_x = size.x - obj_lr_size_x;
    if (obj_c_size_x < 0.0f) {
        const f32 obj_l_size_x_new = obj_l_size_x * size.x / obj_lr_size_x;
        const f32 obj_r_size_x_new = obj_r_size_x * size.x / obj_lr_size_x;
        mpObjL->setSize(MtFloat2(obj_l_size_x_new, mpObjL->getSize().y));
        mpObjC->setSize(MtFloat2(0.0f, mpObjC->getSize().y));
        mpObjR->setSize(MtFloat2(obj_r_size_x_new, mpObjR->getSize().y));
        mpObjUL->setSize(MtFloat2(obj_l_size_x_new, mpObjUL->getSize().y));
        mpObjUC->setSize(MtFloat2(0.0f, mpObjUC->getSize().y));
        mpObjUR->setSize(MtFloat2(obj_r_size_x_new, mpObjUR->getSize().y));
        mpObjR->setPositionX(obj_l_size_x_new);
        mpObjUR->setPositionX(obj_l_size_x_new);
    } else {
        mpObjL->setSize(MtFloat2(obj_l_size_x, mpObjL->getSize().y));
        mpObjC->setSize(MtFloat2(obj_c_size_x, mpObjC->getSize().y));
        mpObjR->setSize(MtFloat2(obj_r_size_x, mpObjR->getSize().y));
        mpObjUC->setSize(MtFloat2(obj_c_size_x, mpObjUC->getSize().y));
        mpObjR->setPositionX(obj_l_size_x + obj_c_size_x);
        mpObjUR->setPositionX(obj_l_size_x + obj_c_size_x);
    }
    if (dist != 0.0f) {
        mDistY = dist;
    }
    mpObjL->setPositionY(mDistY);
    mpObjC->setPositionY(mDistY);
    mpObjR->setPositionY(mDistY);
    mpObjUL->setPositionY(mDistY);
    mpObjUC->setPositionY(mDistY);
    mpObjUR->setPositionY(mDistY);
}

void uGUIBase::cReferenceUIVlCursor::setType(uGUIBase::cReferenceUIVlCursor::TYPE type) {
    switch (type) {
        case TYPE_01:
            setSequenceId(mpInstance, 1, true);
            break;
        case TYPE_02:
            setSequenceId(mpInstance, 1000000, true);
            break;
    }
}

void uGUIBase::cReferenceUIVlCursor::update() {
    uGUIBase::cSupportInstAnim::update();
    if (mpInstance != nullptr && getParentUnit() != nullptr) {
        mFrmMove -= getParentUnit()->getDeltaTime();
        if (mFrmMove <= 0.0f) {
            mFrmMove = 0.0f;
            setPosition(mPosTarget);
        } else {
            MtVector4 v4Dist = mPosTarget - mpInstance->mPosition;
            if (!(v4Dist.length() <= 0.0f)) {
                v4Dist *= getParentUnit()->getDeltaTime() * 0.5f;
                setPosition(mpInstance->mPosition + v4Dist);
            }
        }
    }
}

void uGUIBase::cReferenceUIVlCursor::setPointerPosOfs(const MtVector2& v2Ofs) {
    if (mpUnit != nullptr) {
        f32 t0 = cGUIUtility::getScaleForDefaultResolution(1.0f);
        const f32 t1 = v2Ofs.y;
        mPosPointerOfs.x = v2Ofs.x * t0;
        mPosPointerOfs.y = t1 * t0;
    } else {
        mPosPointerOfs.x = v2Ofs.x;
        mPosPointerOfs.y = v2Ofs.y;
    }
}

MtVector2 uGUIBase::cReferenceUIVlCursor::getPointerPos() {
    MtVector2 result;
    f32 t0 = mPosPointer.y;
    f32 t1 = mPosPointerOfs.y;
    result.x = mPosPointer.x + mPosPointerOfs.x;
    result.y = t0 + t1;
    return result;
}

void uGUIBase::cReferenceUIVlCursor::setCtrlPos(s32 sPos, bool isImmediate) {
    mCtrlPos = sPos;
    setPosTargetY(mPosInit.y + mDistY * sPos, isImmediate);
}

void uGUIBase::cReferenceUIVlCursor::setCtrlPos(s32 sPos, f32 dPos, bool isImmediate) {
    mCtrlPos = sPos;
    setPosTargetY(dPos + mPosInit.y, isImmediate);
}

MtFloat2 uGUIBase::cReferenceUIVlCursor::getSize() {
    const f32 fX = mpObjL->getSize().x + mpObjC->getSize().x + mpObjR->getSize().x;
    const f32 fY = mpObjL->getSize().y;
    return MtFloat2(fX, fY);
}

MtObject* uGUIBase::cReferenceUITab::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUITab;
}

MtObject* uGUIBase::cReferenceUITab::cTabWork::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUITab::cTabWork;
}

uGUIBase::cReferenceUITab::cReferenceUITab() {
    mWork.setAutoDelete(true);
    m4PosBase = MtVector4(0.0f, 0.0f, 0.0f, 0.0f);
    m4PosInstInit = MtVector4(0.0f, 0.0f, 0.0f, 0.0f);
    mFocusIdx = -1;
    mVisibleNum = 0;
    mSpace = -8;
    mSizeW = 0.0f;
    mAlign = 0;
    mIsCtrlable = true;
    mIsAnalyzeTag = true;
}

void uGUIBase::cReferenceUITab::setup(uGUIBase* pParentGUI, cGUIInstance* pInst, u32 uNum, f32 fDist, uGUIBase::cReferenceUITab::ALIGN align) {
    if (pParentGUI != nullptr) {
        setParentUnit(pParentGUI);
        registerThis();
        if (pInst == nullptr || pInst->getDTI() != cGUIInstAnimation::DTI) {
            return;
        }
        kindCast(mpInstance, pInst);
        if (mpInstance == nullptr) {
            return;
        }
        mpInstance->setVisible(false);
        m4PosInstInit = mpInstance->mPosition;
        m4PosBase = MtVector4(0.0f, 0.0f, 0.0f, 0.0f);
        mSizeW = fDist;
        mAlign = align;
        createArrayTabWork(uNum);
    }
}

void uGUIBase::cReferenceUITab::createArrayTabWork(u32 uNum) {
    mWork.deleteAll(true);
    mVisibleNum = uNum;
    if (uNum == 0) {
        return;
    }
    for (u32 i = 0; i < uNum; i++) {
        if (mpUnit == nullptr || mpInstance == nullptr) {
            continue;
        }
        cGUIInstance* pInstDupli = ManageDuplicateAuto(mpInstance);
        if (pInstDupli == nullptr || pInstDupli->getDTI() != cGUIInstAnimation::DTI) {
            continue;
        }
        cTabWork* pWork = new (16u) cTabWork;
        if (pWork == nullptr) {
            continue;
        }
        mWork.add(pWork);
        kindCast(pWork->mpInst, pInstDupli);
        if (pWork->mpInst == nullptr) {
            continue;
        }
        applyObjectFromId(pWork->mpMouseOver, pWork->mpInst, 17);
        applyObjectFromId(pWork->mpNullPointer, pWork->mpInst, 24);
        applyObjectFromId(pWork->mpObjL, pWork->mpInst, 3);
        applyObjectFromId(pWork->mpObjC, pWork->mpInst, 5);
        applyObjectFromId(pWork->mpObjR, pWork->mpInst, 4);
        applyObjectFromId(pWork->mpObjMsg, pWork->mpInst, 6);
        applyObjectFromId(pWork->mpObjNullL, pWork->mpInst, 21);
        applyObjectFromId(pWork->mpObjNullR, pWork->mpInst, 18);
        _setVisibleLRGuide(pWork, i);
        pWork->mpInst->setVisible(true);
        pWork->mpInst->setExecuteTree(true);
    }
    updateButtonGuide();
    resizeForVisible();
}

void uGUIBase::cReferenceUITab::updateButtonGuide() {
    if (mpUnit == nullptr) {
        return;
    }
    const u8 act_plt_type = static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mActPltType;
    if (!mInputGuideMonitor.checkUpdate()) {
        return;
    }
    for (u32 i = 0; i < mWork.length(); i++) {
        cTabWork* pWork = mWork[i];
        if (pWork != nullptr) {
            if (act_plt_type == 0) {
                setObjectMessageFromId(pWork->mpInst, 22, cGUIUtility::getIconRCFromBtn(sPadExt::UI_LB, false), 0, false);
                setObjectMessageFromId(pWork->mpInst, 2, cGUIUtility::getIconRCFromBtn(sPadExt::UI_RB, false), 0, false);
            } else {
                setObjectMessageFromId(pWork->mpInst, 22, cGUIUtility::getIconRCFromKB(sKeyboard::KB_PRIOR), 0, false);
                setObjectMessageFromId(pWork->mpInst, 2, cGUIUtility::getIconRCFromKB(sKeyboard::KB_NEXT), 0, false);
            }
        }
    }
}

__attribute__((weak)) void uGUIBase::cReferenceUITab::resizeForVisible() {
    DDON_STUB("uGUIBase::cReferenceUITab::resizeForVisible")
    /* stub */
}

void uGUIBase::cReferenceUITab::setAutoPos() {
    const f32 width = getInstanceWidth(true) * -0.5f;
    switch (mAlign) {
    case ALIGN_LEFT:
        setPosBase(MtVector4(0.0f, 0.0f, 0.0f, 0.0f));
        break;
    case ALIGN_CENTER:
        setPosBase(MtVector4(width, 0.0f, 0.0f, 0.0f));
        break;
    default:
        break;
    }
}

MtFloat2 uGUIBase::cReferenceUITab::getTabSize() {
    if (mWork.length() != 0) {
        cTabWork* pWork = mWork.at(0);
        if (pWork != nullptr) {
            return MtFloat2(pWork->mpObjC->getSize().x + static_cast<f32>(getLRWidth()) + static_cast<f32>(mSpace), pWork->mpObjC->getSize().y);
        }
    }
    return MtFloat2(0.0f, 0.0f);
}

void uGUIBase::cReferenceUITab::setTabMessage(u32 uIdx, MT_CTSTR pMsg) {
    if (mWork.mLength == 0) {
        return;
    }
    if (uIdx < mWork.mLength) {
        MtObject* t0 = mWork.mpArray[uIdx];
        if (t0 != nullptr) {
            cTabWork* pWork = static_cast<cTabWork*>(t0);
            if (pWork->mpObjMsg != nullptr) {
                if (mIsAnalyzeTag) {
                    pWork->mpObjMsg->mMsgAttr = pWork->mpObjMsg->mMsgAttr | 8u;
                } else {
                    pWork->mpObjMsg->mMsgAttr = pWork->mpObjMsg->mMsgAttr & 0xFFFFFFF7u;
                }
            }
            snprintf(&pWork->mMsg[0], 255ul, "%s", pMsg);
            if (mpUnit != nullptr) {
                mpUnit->setObjectMessage(static_cast<cGUIObject*>(pWork->mpObjMsg), &pWork->mMsg[0], 0u, false);
            }
        }
    }
}

void uGUIBase::cReferenceUITab::setFocus(u32 uIdx, bool bFocus, bool bAutoFocus) {
    if (mWork.mLength == 0) {
        return;
    }
    if (uIdx >= mWork.mLength) {
        return;
    }
    u32 i = 0;
    do {
        if (mWork.mpArray[i] != nullptr) {
            if (static_cast<cTabWork*>(mWork.mpArray[i])->mpInst != nullptr) {
                if (uIdx == i) {
                    _setSequenceIdPrivate(static_cast<cTabWork*>(mWork.mpArray[i]), static_cast<u32>((bFocus * 3) + 1), uIdx);
                    mFocusIdx = static_cast<s32>(uIdx);
                } else {
                    if (bFocus && bAutoFocus) {
                        _setSequenceIdPrivate(static_cast<cTabWork*>(mWork.mpArray[i]), 1u, i);
                    }
                }
            }
        }
        i += 1u;
    } while (i < mWork.mLength);
}

void uGUIBase::cReferenceUITab::_setSequenceIdPrivate(uGUIBase::cReferenceUITab::cTabWork* pWork, u32 seqId, u32 uIdx) {
    if (pWork->mpInst == nullptr) {
        return;
    }
    if (pWork->mpInst->getSequenceId() != seqId) {
        if (pWork->mpObjL == nullptr || pWork->mpObjC == nullptr || pWork->mpObjR == nullptr || pWork->mpObjMsg == nullptr) {
            return;
        }
        MtVector4 objLPos;
        objLPos = pWork->mpObjL->mPosition;
        MtFloat2 objCSize = pWork->mpObjC->getSize();
        MtVector4 objRPos;
        objRPos = pWork->mpObjR->mPosition;
        MtFloat2 objMsgSize = pWork->mpObjMsg->getSize();
        pWork->mpInst->setSequenceId(seqId);
        pWork->mpObjL->setPosition(objLPos);
        pWork->mpObjR->setPosition(objRPos);
        pWork->mpObjMsg->setSize(objMsgSize);
        pWork->mpMouseOver->setSize(objMsgSize);
        pWork->mpObjC->setSize(objCSize);
        cGUIObject* pObjCChild = pWork->mpObjC->getChild();
        while (pObjCChild != nullptr) {
            if (pObjCChild->isKindOf(cGUIObjPolygon::DTI)) {
                static_cast<cGUIObjPolygon*>(pObjCChild)->setSize(MtFloat2(objCSize.x, static_cast<cGUIObjPolygon*>(pObjCChild)->getSize().y));
            }
            cGUIObject* pObjCChildNext = pObjCChild->getNext();
            if (pObjCChildNext == nullptr) {
                pObjCChildNext = pObjCChild->getChild();
            }
            pObjCChild = pObjCChildNext;
        }
        _setVisibleLRGuide(pWork, uIdx);
    }
    cGUIUtility::setCurrentFrameTree(pWork->mpInst, static_cast<f32>(pWork->mShape), true);
}

void uGUIBase::cReferenceUITab::setVisible(bool bVisible) {
    u32 i = 0;
    if (mWork.mLength != 0) {
        do {
            if (mWork.mpArray[i] != nullptr) {
                if (static_cast<cTabWork*>(mWork.mpArray[i])->mpInst != nullptr) {
                    if (mpUnit != nullptr) {
                        static_cast<cTabWork*>(mWork.mpArray[i])->mpInst->setVisible(bVisible);
                    }
                }
            }
            i += 1u;
        } while (i < mWork.mLength);
    }
}

void uGUIBase::cReferenceUITab::setVisibleTabMax(u32 max) {
    if (mWork.mLength == 0) {
        mVisibleNum = max;
        setupLRGuide();
        return;
    }
    u32 i = 0;
    do {
        if (mWork.mpArray[i] != nullptr) {
            if (static_cast<cTabWork*>(mWork.mpArray[i])->mpInst != nullptr) {
                static_cast<cTabWork*>(mWork.mpArray[i])->mpInst->setVisible(i < max);
            }
        }
        i += 1u;
    } while (i < mWork.mLength);
    mVisibleNum = max;
    setupLRGuide();
}

void uGUIBase::cReferenceUITab::setupLRGuide() {
    if (mWork.mLength != 0) {
        for (unsigned int i0_3 = 0;;) {
            MtObject* t0 = mWork.mpArray[i0_3];
            if (t0 != nullptr) {
                if (static_cast<cTabWork*>(t0)->mpObjNullL != nullptr) {
                    static_cast<cTabWork*>(t0)->mpObjNullL->setVisible(false);
                }
                if (static_cast<cTabWork*>(t0)->mpObjNullR != nullptr) {
                    static_cast<cTabWork*>(t0)->mpObjNullR->setVisible(false);
                }
                if (mIsCtrlable) {
                    if (mVisibleNum > 1u) {
                        if (i0_3 != 0) {
                            if (mVisibleNum == (i0_3 + 1u)) {
                                if (static_cast<cTabWork*>(t0)->mpObjNullR != nullptr) {
                                    static_cast<cTabWork*>(t0)->mpObjNullR->setVisible(true);
                                }
                            }
                        } else {
                            if (static_cast<cTabWork*>(t0)->mpObjNullL != nullptr) {
                                static_cast<cTabWork*>(t0)->mpObjNullL->setVisible(true);
                            }
                        }
                    }
                }
            }
            if ((i0_3 + 1u) < mWork.mLength) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

s32 uGUIBase::cReferenceUITab::getLRWidth() {
    unsigned int v2_0;
    if (mWork.mLength == 0) {
        v2_0 = 0;
    } else {
        MtObject* v0_0 = *mWork.getBuffer();
        const MtFloat2* v0_2;
        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_0) + 32)) == 0) {
            v0_2 = &MtFloat2::Zero;
        } else {
            v0_2 = reinterpret_cast<const MtFloat2*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_0) + 32)) + 212ul);
        }
        f32 v1_4 = v0_2->x;
        const MtFloat2* v1_0;
        if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_0) + 48)) == 0) {
            v1_0 = &MtFloat2::Zero;
        } else {
            v1_0 = reinterpret_cast<const MtFloat2*>((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(v0_0) + 48)) + 212ul);
        }
        v2_0 = static_cast<int>(v1_0->x + v1_4);
    }
    return static_cast<s32>(v2_0);
}

f32 uGUIBase::cReferenceUITab::getConvertWindowCenterX(f32 center_center_x) {
    return -4.0f + center_center_x;
}

f32 uGUIBase::getTabWidth(u32 InstId, u32 ObjCenterCenterId) {
    cGUIInstance* t0 = getInstance(InstId, false);
    if (t0 != nullptr) {
        cGUIObject* t1 = static_cast<cGUIInstAnimation*>(t0)->mpObjRoot;
        cGUIObjTexture* pobj = nullptr;
        if (t1 != nullptr) {
            pobj = static_cast<cGUIObjTexture*>(t1->getObjectFromId(ObjCenterCenterId));
        }
        if (pobj != nullptr) {
            return pobj->mSize.x + -4.0f;
        }
    }
    return 100.0f;
}

cGUIObjPolygon* uGUIBase::cReferenceUITab::getMouseOverObj(u32 uIdx) {
    if (mWork.mLength != 0) {
        if (uIdx < mWork.mLength) {
            if (mWork.mpArray[uIdx] != nullptr) {
                return static_cast<cTabWork*>(mWork.mpArray[uIdx])->mpMouseOver;
            }
        }
    }
    return nullptr;
}

cGUIInstAnimation* uGUIBase::cReferenceUITab::getInstance(u32 uIdx) {
    if (mWork.mLength != 0) {
        if (uIdx < mWork.mLength) {
            if (mWork.mpArray[uIdx] != nullptr) {
                return static_cast<cTabWork*>(mWork.mpArray[uIdx])->mpInst;
            }
        }
    }
    return nullptr;
}

cGUIObjNull* uGUIBase::cReferenceUITab::getNullPointerObj(u32 uIdx) {
    if (mWork.mLength != 0) {
        if (uIdx < mWork.mLength) {
            if (mWork.mpArray[uIdx] != nullptr) {
                return static_cast<cTabWork*>(mWork.mpArray[uIdx])->mpNullPointer;
            }
        }
    }
    return nullptr;
}

void uGUIBase::cReferenceUITab::setCtrlable(bool bEnable) {
    if (mWork.mLength == 0) {
        return;
    }
    mIsCtrlable = bEnable;
    setupLRGuide();
}

bool uGUIBase::cInputGuideMonitor::checkUpdate() {
    const u32 update_button_guide_frame = static_cast<sGUIExt*>(sGUI::getInstance())->getUpdateButtonGuideFrame();
    u8 t0 = static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageData().mOptionSys.mActPltType;
    if (t0 == mLastActPltType) {
        if (mLastUpdateButtonGuideFrame < update_button_guide_frame) {
            mLastUpdateButtonGuideFrame = update_button_guide_frame;
            mLastActPltType = t0;
            return true;
        } else {
            return false;
        }
    } else {
        mLastUpdateButtonGuideFrame = update_button_guide_frame;
        mLastActPltType = t0;
        return true;
    }
}

void uGUIBase::cReferenceUITab::setShape(u32 index, uGUIBase::cReferenceUITab::SHAPE shape) {
    if (index < mWork.mLength) {
        if (mWork.getBuffer()[static_cast<int>(index)] != nullptr) {
            static_cast<cTabWork*>(mWork.getBuffer()[static_cast<int>(index)])->mShape = shape;
        }
    }
}

void uGUIBase::cReferenceUITab::setAnalyzeTag(bool isAnalyzeTag) {
    mIsAnalyzeTag = isAnalyzeTag;
    if (mWork.size() != 0) {
        u32 v0_0 = mWork.size();
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mWork.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                if (static_cast<cTabWork*>(mWork.mpArray[i0_3])->mpObjMsg == nullptr) {
                    v1_0 = v0_0;
                } else {
                    static_cast<cTabWork*>(mWork.mpArray[i0_3])->mpObjMsg->mMsgAttr = !isAnalyzeTag ? (static_cast<cTabWork*>(mWork.mpArray[i0_3])->mpObjMsg->mMsgAttr & 0xFFFFFFF7u) : (static_cast<cTabWork*>(mWork.mpArray[i0_3])->mpObjMsg->mMsgAttr | 8u);
                    if (mpUnit == nullptr) {
                        v1_0 = v0_0;
                    } else {
                        mpUnit->setObjectMessage(static_cast<cGUIObject*>(static_cast<cTabWork*>(mWork.mpArray[i0_3])->mpObjMsg), &static_cast<cTabWork*>(mWork.mpArray[i0_3])->mMsg[0], 0u, false);
                        v1_0 = mWork.size();
                    }
                }
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void uGUIBase::cReferenceUITab::setupMouseTouchList(cControl* pCtrl, s32 vol) {
    if (pCtrl != nullptr) {
        pCtrl->clearMouseTouchList();
        for (u32 i = 0; i < mWork.length(); i++) {
            pCtrl->addMouseTouchListLight(getInstance(i), getMouseOverObj(i), i, vol);
        }
    }
}

MtObject* uGUIBase::cReferenceUIBtnGuide::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIBtnGuide;
}

MtObject* uGUIBase::cReferenceUIBtnGuide::cWork::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIBtnGuide::cWork;
}

uGUIBase::cReferenceUIBtnGuide::cReferenceUIBtnGuide() {
    mWork.setAutoDelete(true);
    mpCtrl = nullptr;
    mWidth = 0.0f;
    mIsAutoVisible = true;
    mIsBaseVisible = true;
    mIsRightAlignment = false;
    mDispBit = 0;
    mLeftMargin = 0.0f;
    mpGuideDataPtr = nullptr;
}

void uGUIBase::cReferenceUIBtnGuide::setup(uGUIBase* pParentGUI, cGUIInstance* pInst, f32 fWidth) {
    if (pParentGUI == nullptr) { return; }
    setParentUnit(pParentGUI);
    registerThis();
    if (pInst == nullptr || pInst->getDTI() != cGUIInstAnimation::DTI) { return; }
    kindCast(mpInstance, pInst);
    if (mpInstance == nullptr) { return; }
    pInst->setVisible(false);
    mWidth = fWidth;
    createArrayBtnGuideWork();
    if (mpCtrl == nullptr) {
        mpCtrl = pParentGUI->createControl<cControl>(21, nullptr, 21);
        if (mpCtrl != nullptr) {
            mpCtrl->setMessageEvent(&uGUIBase::evCtrlBtnGuideMouseLClick, nGUIExt::MOUSE_LCLICK, nullptr);
            mpCtrl->setPresetSE(nGUIExt::CLICK_NOT_SELECT, 0);
            if (mpCtrl != nullptr) {
                mpCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY | cControl::CTRLF_DISABLEMOUSE);
                mpCtrl->setFocus(true);
            }
            pParentGUI->addBtnGuideCtrl(mpCtrl);
        }
    }
    cGUIObjNull* obj_null_guide;
    pParentGUI->getCastObject(obj_null_guide, pInst, 11);
    const f32 obj_null_guide_x = cGUIUtility::getPosX(obj_null_guide);
    cGUIObjTexture* obj_left;
    pParentGUI->getCastObject(obj_left, pInst, 8);
    const f32 obj_left_width = cGUIUtility::getSize(obj_left).x;
    mLeftMargin = obj_left_width - obj_null_guide_x;
}

void uGUIBase::cReferenceUIBtnGuide::createArrayBtnGuideWork() {
    mWork.deleteAll(-1);
    for (u32 i = 0; i < 9; i++) {
        cGUIInstance* pInstDupli = ManageDuplicateAuto(mpInstance);
        if (pInstDupli == nullptr || pInstDupli->getDTI() != cGUIInstAnimation::DTI) {
            continue;
        }
        cWork* pWork = new (16u) cWork();
        if (pWork == nullptr) {
            continue;
        }
        mWork.add(pWork);
        kindCast(pWork->mpInst, pInstDupli);
        applyObjectFromId(pWork->mpObjL, pWork->mpInst, 8);
        applyObjectFromId(pWork->mpObjC, pWork->mpInst, 7);
        applyObjectFromId(pWork->mpObjR, pWork->mpInst, 9);
        applyObjectFromId(pWork->mpObjMouseOver, pWork->mpInst, 12);
        applyObjectFromId(pWork->mpObjIcon, pWork->mpInst, 3);
        applyObjectFromId(pWork->mpObjMsg, pWork->mpInst, 2);
        if (pWork->mpInst != nullptr
            && pWork->mpObjL != nullptr
            && pWork->mpObjC != nullptr
            && pWork->mpObjR != nullptr
            && pWork->mpObjMouseOver != nullptr
            && pWork->mpObjIcon != nullptr
            && pWork->mpObjMsg != nullptr) {
            pWork->mpInst->setVisible(false);
            pWork->mpInst->setExecuteTree(false);
        }
    }
}

u32 uGUIBase::evCtrlBtnGuideMouseLClick(cControl::Message* msg) {
    if (msg != nullptr && msg->mouse_hit_id >= 0 && static_cast<u32>(msg->mouse_hit_id) < 21) {
        mBtnGuideTouchInputBit |= 1 << msg->mouse_hit_id;
    }
    return 0;
}

void uGUIBase::cReferenceUIBtnGuide::addGuide(uGUIBase::cReferenceUIBtnGuide::GUIDE_TYPE type) {
    static const GuideTypeParam guide_type_params[15] = {
        {static_cast<nKeyCustom::KB_CUSTOM>(0), 48, static_cast<nGUIExt::ICONTAGKB>(0)},
        {static_cast<nKeyCustom::KB_CUSTOM>(62), 49, static_cast<nGUIExt::ICONTAGKB>(0)},
        {static_cast<nKeyCustom::KB_CUSTOM>(63), 49, static_cast<nGUIExt::ICONTAGKB>(0)},
        {static_cast<nKeyCustom::KB_CUSTOM>(59), 50, static_cast<nGUIExt::ICONTAGKB>(0)},
        {static_cast<nKeyCustom::KB_CUSTOM>(62), 51, static_cast<nGUIExt::ICONTAGKB>(0)},
        {static_cast<nKeyCustom::KB_CUSTOM>(63), 51, static_cast<nGUIExt::ICONTAGKB>(0)},
        {static_cast<nKeyCustom::KB_CUSTOM>(59), 56, static_cast<nGUIExt::ICONTAGKB>(0)},
        {static_cast<nKeyCustom::KB_CUSTOM>(60), 52, static_cast<nGUIExt::ICONTAGKB>(0)},
        {static_cast<nKeyCustom::KB_CUSTOM>(60), 53, static_cast<nGUIExt::ICONTAGKB>(0)},
        {static_cast<nKeyCustom::KB_CUSTOM>(59), 54, static_cast<nGUIExt::ICONTAGKB>(0)},
        {static_cast<nKeyCustom::KB_CUSTOM>(63), 55, static_cast<nGUIExt::ICONTAGKB>(0)},
        {static_cast<nKeyCustom::KB_CUSTOM>(55), 84, static_cast<nGUIExt::ICONTAGKB>(0)},
        {static_cast<nKeyCustom::KB_CUSTOM>(56), 84, static_cast<nGUIExt::ICONTAGKB>(0)},
        {static_cast<nKeyCustom::KB_CUSTOM>(60), 55, static_cast<nGUIExt::ICONTAGKB>(0)},
        {static_cast<nKeyCustom::KB_CUSTOM>(61), 81, static_cast<nGUIExt::ICONTAGKB>(0)},
    };
    if (static_cast<unsigned int>(type) <= 14) {
        MT_CTSTR t0 = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), guide_type_params[static_cast<int>(type)].msgId);
        addGuide(guide_type_params[static_cast<int>(type)].kbCustom, t0, guide_type_params[static_cast<int>(type)].wayType, static_cast<MT_CTSTR>(nullptr), false);
    }
}

void uGUIBase::cReferenceUIBtnGuide::addGuide(nKeyCustom::KB_CUSTOM kbCustom, MT_CTSTR pMsg, nGUIExt::ICONTAGKB wayType, MT_CTSTR pKbdMsg, bool isIgnoreModifier) {
    if (mpUnit == nullptr || kbCustom == nKeyCustom::KEY_CUSTOM_NOTHING || pMsg == nullptr) {
        return;
    }
    if (*pMsg == '\0') {
        return;
    }
    for (u32 i = 0; i < mWork.length(); i++) {
        cWork* pWork = mWork.at(i);
        if (pWork == nullptr || pWork->mpInst == nullptr) {
            continue;
        }
        if (!pWork->mEnable) {
            pWork->mEnable = true;
            pWork->mpInst->setVisible(true);
            pWork->mpInst->setExecute(true);
            pWork->mKeyCustom = kbCustom;
            pWork->mWayType = wayType;
            pWork->mMsg = pMsg;
            pWork->mKbdMsg = pKbdMsg;
            pWork->mIsIgnoreModifier = isIgnoreModifier;
            setMsg(pWork);
            return;
        }
    }
}

__attribute__((weak)) void uGUIBase::cReferenceUIBtnGuide::setMsg(uGUIBase::cReferenceUIBtnGuide::cWork* pWork) {
    DDON_STUB("uGUIBase::cReferenceUIBtnGuide::setMsg")
    /* stub */
}

void uGUIBase::cReferenceUIBtnGuide::adjustDisp() {
    if (mpUnit == nullptr) {
        return;
    }
    const MtVector4 v4BasePos = cGUIUtility::getPos(mpInstance);
    f32 fPosXOfs = 0.0f;
    f32 fPosYOfs = 0.0f;
    for (u32 i = 0; i < mWork.length(); i++) {
        cWork* pWork = mWork.at(i);
        if (pWork != nullptr && pWork->mpInst != nullptr && pWork->mpObjIcon != nullptr && pWork->mpObjMsg != nullptr && pWork->mpObjL != nullptr
            && pWork->mpObjC != nullptr && pWork->mpObjR != nullptr && pWork->mpObjMouseOver != nullptr) {
            if (pWork->mEnable) {
                pWork->mpObjMsg->setPositionX(pWork->mpObjIcon->getMessageWidth());
                const f32 fWidthMsg = pWork->mpObjIcon->getMessageWidth() + pWork->mpObjMsg->getMessageWidth();
                pWork->mpObjC->setSize(MtFloat2(fWidthMsg, pWork->mpObjC->getSize().y));
                pWork->mpObjR->setPositionX(fWidthMsg);
                const f32 fWidthSum = pWork->mpObjL->getSize().x + pWork->mpObjC->getSize().x + pWork->mpObjR->getSize().x;
                if (mIsRightAlignment) {
                    fPosXOfs -= fWidthSum;
                    if (fPosXOfs > 0.0f && mWidth < 0.0f && fPosXOfs - fWidthSum < mWidth) {
                        fPosXOfs = -fWidthSum;
                        fPosYOfs += pWork->mpObjL->getSize().y;
                    }
                } else {
                    if (fPosXOfs > 0.0f && mWidth > 0.0f && fPosXOfs + fWidthSum > mWidth) {
                        fPosXOfs = 0.0f;
                        fPosYOfs += pWork->mpObjL->getSize().y;
                    }
                }
                const MtVector4 v4Pos = v4BasePos + MtVector4(fPosXOfs, fPosYOfs, 0.0f, 0.0f);
                pWork->mpInst->setPosition(v4Pos);
                MtFloat2 f2Size = pWork->mpObjMouseOver->getSize();
                f2Size.x = fWidthSum;
                pWork->mpObjMouseOver->setSize(f2Size);
                if (!mIsRightAlignment) {
                    fPosXOfs += fWidthSum;
                }
            }
        }
    }
}

void uGUIBase::cReferenceUIBtnGuide::clearGuide() {
    for (u32 i = 0; i < mWork.size(); i++) {
        cWork* pWork = mWork.at(i);
        if (pWork != nullptr && pWork->mpInst != nullptr) {
            pWork->mEnable = false;
            pWork->mpInst->setVisible(false);
            pWork->mpInst->setExecute(false);
            if (mpUnit != nullptr) {
                cGUIObjMessage* pObj = pWork->mpObjIcon;
                if (pObj != nullptr && pObj->getDTI() == cGUIObjMessage::DTI) {
                    pObj->clearMessage();
                }
            }
            if (mpUnit != nullptr) {
                cGUIObjMessage* pObj = pWork->mpObjMsg;
                if (pObj != nullptr && pObj->getDTI() == cGUIObjMessage::DTI) {
                    pObj->clearMessage();
                }
            }
            pWork->clear();
        }
    }
    if (mpCtrl != nullptr) {
        mpCtrl->clearMouseTouchList();
    }
    if (mpCtrl != nullptr) {
        mpCtrl->mCtrlF |= cControl::CTRLF_DISABLEMOUSE;
    }
    mDispBit = 0;
}

u32 uGUIBase::cReferenceUIBtnGuide::getGuideNum() {
    u32 uNum = 0;
    for (u32 i = 0; i < mWork.length(); i++) {
        cWork* pWork = mWork.at(i);
        if (pWork != nullptr) {
            if (pWork->mpInst != nullptr) {
                uNum += pWork->mEnable;
            }
        }
    }
    return uNum;
}

void uGUIBase::cReferenceUIBtnGuide::setVisible(bool bVisible) {
    mIsBaseVisible = bVisible;
    unsigned int i3 = 0;
    if (mWork.mLength != 0) {
        do {
            if (mWork.mpArray[i3] != nullptr) {
                if (static_cast<cWork*>(mWork.mpArray[i3])->mpInst != nullptr) {
                    if (mpUnit != nullptr) {
                        static_cast<cWork*>(mWork.mpArray[i3])->mpInst->setVisible(bVisible);
                    }
                }
            }
            i3 += 1u;
        } while (i3 < mWork.mLength);
    }
}

f32 uGUIBase::cReferenceUIBtnGuide::getCenterX() const {
    const f32 total_width = getTotalWidth();
    return total_width * 0.5f - mLeftMargin;
}

void uGUIBase::cReferenceUIBtnGuide::addBtnIcon(u32 uIdx, nKeyCustom::KB_CUSTOM kbCustom) {
    if (uIdx < mWork.mLength) {
        cWork* pWork = mWork.at(uIdx);
        if (pWork != nullptr) {
            if (pWork->mEnable) {
                pWork->addKeyCustom(kbCustom);
                setMsg(pWork);
            }
        }
    }
}

void uGUIBase::cReferenceUIBtnGuide::update() {
    uGUIBase* punit = getParentUnit();
    if (punit != nullptr) {
        if (mIsAutoVisible && mIsBaseVisible) {
            setVisibleCore(punit->isWindowActive());
        }
        if (mInputGuideMonitor.checkUpdate()) {
            for (u32 i = 0; i < mWork.length(); i++) {
                cWork* pWork = mWork.at(i);
                if (pWork != nullptr && pWork->mpInst != nullptr) {
                    if (pWork->mEnable) {
                        setMsg(pWork);
                    }
                }
            }
        }
    }
}

void uGUIBase::cReferenceUIBtnGuide::setDispBit(u32 bit) {
    if (mpGuideDataPtr != nullptr) {
        if (mDispBit != bit) {
            clearGuide();
            for (u32 i = 0; i < GUIDE_TBL_MAX; i++) {
                if (bit & (1u << i)) {
                    if (mpGuideDataPtr[i].mType != GUIDE_TYPE_ERROR) {
                        addGuide(mpGuideDataPtr[i].mType);
                    } else if (mpGuideDataPtr[i].mKeyCustom != nKeyCustom::KEY_CUSTOM_NOTHING) {
                        addGuide(mpGuideDataPtr[i].mKeyCustom, mpGuideDataPtr[i].mpMsg, mpGuideDataPtr[i].mWayType, mpGuideDataPtr[i].mpKbdMsg, mpGuideDataPtr[i].mIsIgnoreModifier);
                    }
                }
            }
            mDispBit = bit;
        }
    }
}

MtObject* uGUIBase::cReferenceUICheckbox::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUICheckbox;
}

void* uGUIBase::cReferenceUICheckbox::operator new(size_t sz, u32 align) {
    return uGUIBase::cReferenceUICheckbox::getAllocator()->memAlloc(sz, align, uGUIBase::cReferenceUICheckbox::DTI.getID());
}

uGUIBase::cReferenceUICheckbox::cReferenceUICheckbox() {
    mFocus = false;
    mCheck = false;
    mIsForbid = false;
}

void uGUIBase::cReferenceUICheckbox::setup(uGUIBase* pBase, u32 instID) {
    mpUnit = pBase;
    if (pBase == nullptr) {
        return;
    }
    registerThis();
    applyInstance(mpInstance, instID);
    applyObjectFromId(mpObjNullPointer, mpInstance, 14);
    _update();
}

__attribute__((weak)) void uGUIBase::cReferenceUICheckbox::_update() {
    DDON_STUB("uGUIBase::cReferenceUICheckbox::_update")
    /* stub */
}

void uGUIBase::cReferenceUICheckbox::setup(uGUIBase* pBase, cGUIInstAnimation* pInst) {
    mpUnit = pBase;
    if (pBase == nullptr) {
        return;
    }
    registerThis();
    kindCast(mpInstance, pInst);
    applyObjectFromId(mpObjNullPointer, mpInstance, 14);
    _update();
}

void uGUIBase::cReferenceUICheckbox::update() {
    updatePointerPos();
    _update();
}

MtObject* uGUIBase::cReferenceUITextBox::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUITextBox;
}

uGUIBase::cReferenceUITextBox::cReferenceUITextBox() {
    mpObjNull = nullptr;
    mpObjMsgText = nullptr;
    mpObjMsgPage = nullptr;
    mpObjMouseOver = nullptr;
    mLenMaxText = 1;
    mSizeTextBox = MtFloat2(0.0f, 0.0f);
    mMesObjPos = MtFloat2::Zero;
    mSize = MtFloat2::Zero;
    mFocus = false;
    mIsDispCharNum = false;
    mWindowBaseSizeY = 0.0f;
    mAutoWrap = 1;
    mDefaultFontSize = MtSize(16, 16);
    mFontSize = MtSize(16, 16);
    mLayout = 0;
    mState = STATE_NONE;
    mKeyboardType = 2;
    mCtrlMouse = nullptr;
}

uGUIBase::cReferenceUITextBox::~cReferenceUITextBox() {
    if (mpUnit == nullptr) {
        return;
    }
    if (this != mpUnit->mpActiveTextBox) {
        return;
    }
    sKeyboardInterface::getInstance()->requestClose(true);
}

void uGUIBase::cReferenceUITextBox::setup(uGUIBase* pParentGUI, cGUIInstance* pInst, const MtFloat2& size, MT_CTSTR pMsgInit, u32 uLenMaxText, bool bDispCharNum) {
    if (pParentGUI == nullptr) {
        return;
    }
    setParentUnit(pParentGUI);
    registerThis();
    if (pInst == nullptr || pInst->getDTI() != cGUIInstAnimation::DTI) {
        return;
    }
    kindCast<cGUIInstAnimation>(mpInstance, pInst);
    if (mpInstance == nullptr) {
        return;
    }
    applyObjectFromId(mpObjNullPointer, pInst, 27);
    applyObjectFromId(mpObjNull, pInst, 11);
    applyObjectFromId(mpObjMsgText, pInst, 20);
    applyObjectFromId(mpObjMsgPage, pInst, 24);
    applyObjectFromId(mpObjMouseOver, pInst, 30);
    if (mpObjMsgText == nullptr || mpObjMsgPage == nullptr || mpObjMouseOver == nullptr) {
        return;
    }
    mpObjMsgText->setAnalyzeTag(false);
    mpObjMsgPage->setAnalyzeTag(false);
    mpObjMsgText->setAutoWrap(mAutoWrap);
    mDefaultFontSize = mpObjMsgText->getFontSize();
    mFontSize = mDefaultFontSize;
    mLayout = mpObjMsgText->getLayout();
    mLenMaxText = uLenMaxText;
    mIsDispCharNum = bDispCharNum;
    mSize = size;
    mMsg = pMsgInit;
    mForm.setup(pParentGUI, mpInstance, 2, 4, 5, 6, 3, 7, 8, 9, 10);
    resetTextSize();
    setMessage(pMsgInit);
    cControl* const control_mouse = mpUnit->createControl<cControl>(1, nullptr, 1);
    if (control_mouse != nullptr) {
        mCtrlMouse = control_mouse;
        control_mouse->setMessageEvent(&uGUIBase::evCtrlTextBoxDecide, nGUIExt::TRG_DECIDE, this);
        control_mouse->setMessageEvent(&uGUIBase::evCtrlTextBoxCancel, nGUIExt::TRG_CANCEL, this);
        control_mouse->setMessageEventOOMT(&uGUIBase::evCtrlTextBoxCancel, nGUIExt::MOUSE_LCLICK, this);
        control_mouse->orCtrlF(cControl::CTRLF_EXECKBINPUT);
        control_mouse->setFocus(true);
        addMouseTouchList(control_mouse, 0, -1, true);
    }
}

void uGUIBase::cAdjustableWindow::setup(uGUIBase* pUnit, cGUIInstance* pInst, u32 LT, u32 LC, u32 LB, u32 CT, u32 CC, u32 CB, u32 RT, u32 RC, u32 RB) {
    mpUnit = pUnit;
    mpInstance = pInst;
    mpObjWindows.fill(nullptr);
    if (LT != INVALID_ID) {
        applyObjectFromId(mpObjWindows[CELL_LT], pInst, LT);
    }
    if (CT != INVALID_ID) {
        applyObjectFromId(mpObjWindows[CELL_CT], pInst, CT);
    }
    if (RT != INVALID_ID) {
        applyObjectFromId(mpObjWindows[CELL_RT], pInst, RT);
    }
    if (LB != INVALID_ID) {
        applyObjectFromId(mpObjWindows[CELL_LB], pInst, LB);
    }
    if (CB != INVALID_ID) {
        applyObjectFromId(mpObjWindows[CELL_CB], pInst, CB);
    }
    if (RB != INVALID_ID) {
        applyObjectFromId(mpObjWindows[CELL_RB], pInst, RB);
    }
    if (LC != INVALID_ID) {
        applyObjectFromId(mpObjWindows[CELL_LC], pInst, LC);
    }
    if (CC != INVALID_ID) {
        applyObjectFromId(mpObjWindows[CELL_CC], pInst, CC);
    }
    if (RC != INVALID_ID) {
        applyObjectFromId(mpObjWindows[CELL_RC], pInst, RC);
    }
    mDefaultSize = getWindowSize();
    mDefaultCenterSize = getSize(CELL_CC);
}

void uGUIBase::cReferenceUITextBox::resetTextSize() {
    if (mIsDispCharNum) {
        mSizeTextBox.x = mSize.x + cGUIUtility::getSize(mpObjMsgPage).x;
        mSizeTextBox.y = mSize.y;
        cGUIUtility::setVisible(mpObjMsgPage, true);
    } else {
        mSizeTextBox.x = mSize.x;
        mSizeTextBox.y = mSize.y;
        cGUIUtility::setVisible(mpObjMsgPage, false);
    }
    mWindowBaseSizeY = cGUIUtility::getSize(mpObjMsgText).y - mForm.getSize(cAdjustableWindow::CELL_CC).h;
    mForm.setWindowSize(cAdjustableWindow::CELL_CC, MtSize(static_cast<s32>(mSizeTextBox.x), static_cast<s32>(mSizeTextBox.y - mWindowBaseSizeY)), MtFloat2::Zero, cAdjustableWindow::CELL_LT);
    cGUIUtility::setSize(mpObjMsgText, MtFloat2(mSize.x, mSizeTextBox.y));
    const f32 margin_x = -cGUIUtility::getPosX(mpObjNull);
    const f32 margin_y = -cGUIUtility::getPosY(mpObjNull);
    MtSizeF mouse_over_size = mForm.getWindowSize();
    mouse_over_size.w -= margin_x * 2.0f;
    mouse_over_size.h -= margin_y * 2.0f;
    cGUIUtility::setSize(mpObjMouseOver, MtFloat2(mouse_over_size.w, mouse_over_size.h));
    cGUIUtility::setPosX(mpObjMouseOver, margin_x);
    cGUIUtility::setPosY(mpObjMouseOver, margin_y);
}

void uGUIBase::cReferenceUITextBox::setMessage(MT_CTSTR pMsg) {
    if (pMsg != mMsg.ptr()) {
        if (mMsg.value != nullptr) {
            if (sceAtomicAdd32Relaxed(&mMsg.value->ref, -1) == 1) {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mMsg.value));
            }
            mMsg.value = nullptr;
        }
        if (pMsg != nullptr) {
            size_t t0 = strlen(pMsg);
            if (static_cast<unsigned int>(t0) != 0) {
                void* t1 = (MtString::mpAllocator)->memAlloc(static_cast<size_t>(static_cast<unsigned int>(t0)) + 12, 16u);
                mMsg.value = static_cast<MtString::STRING*>(t1);
                mMsg.value->ref = 1;
                mMsg.value->length = static_cast<unsigned int>(t0);
                strcpy(reinterpret_cast<char*>(mMsg.value->str), pMsg);
                cGUIUtility::TruncateStr(mMsg, pMsg, mLenMaxText, 0u, static_cast<MT_CHAR>(0));
                resetMsgLength();
            } else {
                mMsg.value = nullptr;
                cGUIUtility::TruncateStr(mMsg, pMsg, mLenMaxText, 0u, static_cast<MT_CHAR>(0));
                resetMsgLength();
            }
        } else {
            mMsg.value = nullptr;
            cGUIUtility::TruncateStr(mMsg, pMsg, mLenMaxText, 0u, static_cast<MT_CHAR>(0));
            resetMsgLength();
        }
    } else {
        cGUIUtility::TruncateStr(mMsg, pMsg, mLenMaxText, 0u, static_cast<MT_CHAR>(0));
        resetMsgLength();
    }
}

u32 uGUIBase::evCtrlTextBoxDecide(cControl::Message* msg) {
    mInputEventId = 54;
    return 0;
}

u32 uGUIBase::evCtrlTextBoxCancel(cControl::Message* msg) {
    mInputEventId = 55;
    return 0;
}

void uGUIBase::cReferenceUITextBox::addMouseTouchList(cControl* pOwner, s32 pos, s32 vol, bool autoErase) {
    if (pOwner == nullptr) {
        return;
    }
    if (mpObjMouseOver == nullptr) {
        return;
    }
    if (autoErase) {
        if (vol > -1) {
            pOwner->eraseMouseTouchListPosVol(pos, vol);
        } else {
            pOwner->eraseMouseTouchList(pos);
        }
    }
    pOwner->addMouseTouchList(static_cast<cGUIInstance*>(mpInstance), static_cast<cGUIObject*>(mpObjMouseOver), pos, static_cast<cGUIObject*>(nullptr), 1u, 5u, vol);
}

void uGUIBase::cReferenceUITextBox::execute() {
    if (mState == STATE_NONE) {
        return;
    }
    if (mCtrlMouse == nullptr) {
        return;
    }
    mCtrlMouse->execute();
}

bool uGUIBase::cReferenceUITextBox::isWakeupKeyboard() const {
    return mState != STATE_NONE;
}

void uGUIBase::cReferenceUITextBox::update() {
    updatePointerPos();
    if (updateKeyboard()) {
        if (mpUnit != nullptr) {
            if (this == mpUnit->mpActiveTextBox) {
                mpUnit->mpActiveTextBox = nullptr;
            }
        }
    } else {
        if (mpUnit != nullptr) {
            if (!mpUnit->mIsWindowActive) {
                if (mState != STATE_NONE) {
                    if (this == mpUnit->mpActiveTextBox) {
                        sKeyboardInterface::getInstance()->requestClose(true);
                        mpUnit->mpActiveTextBox = nullptr;
                    }
                    mState = STATE_NONE;
                    setFocus(mFocus);
                }
            }
        } else {
            if (mState != STATE_NONE) {
                mState = STATE_NONE;
                setFocus(mFocus);
            }
        }
    }
}

bool uGUIBase::cReferenceUITextBox::updateKeyboard() {
    bool is_end = false;
    switch (mState) {
        case STATE_NONE:
            return true;
        case STATE_WAIT:
            if (tryWakeupKeyboard()) {
                mState = STATE_OPEN;
            }
            break;
        case STATE_OPEN:
            if (sKeyboardInterface::getInstance()->isRunning()) {
                mState = STATE_IDLE;
            } else if (!sKeyboardInterface::getInstance()->isBusy()) {
                mState = STATE_CLOSE;
            }
            break;
        case STATE_IDLE:
            if (sKeyboardInterface::getInstance()->isClosing()) {
                mState = STATE_CLOSE;
            }
        case STATE_CLOSE:
            if (!sKeyboardInterface::getInstance()->isBusy()) {
                const MT_CTSTR result_text = sKeyboardInterface::getInstance()->getResultText();
                setMessage(result_text);
                mState = STATE_NONE;
                setFocus(mFocus);
                is_end = true;
            }
            break;
        default:
            break;
    }
    if (mpUnit != nullptr && mState != STATE_WAIT) {
        static_cast<sGUIExt*>(sGUI::getInstance())->setInputTextPosScale(mpObjMsgText, mpUnit->getPos(), mpUnit->getScaleForDefaultResolution(1.0f));
    }
    return is_end;
}

void uGUIBase::cReferenceUITextBox::closeKeyboard(bool isCancel) {
    if (mState == STATE_NONE) {
        return;
    }
    if (mpUnit != nullptr) {
        if (this == mpUnit->mpActiveTextBox) {
            sKeyboardInterface::getInstance()->requestClose(isCancel);
            mpUnit->mpActiveTextBox = nullptr;
        }
    }
    mState = STATE_NONE;
    setFocus(mFocus);
}

void uGUIBase::cReferenceUITextBox::resetMsgLength() {
    resetTextSize();
    
    MtString str;
    str.format("%d/%d", cGUIUtility::getCharNum(mMsg.ptr()), mLenMaxText);
    
    if (mpObjMsgText != nullptr) {
        mpObjMsgText->setMessage(mMsg.ptr(), mMsg.length());
    }
    if (mpObjMsgPage != nullptr) {
        mpObjMsgPage->setMessage(str.ptr(), static_cast<u32>(strlen(str.ptr())));
    }
}

void uGUIBase::cReferenceUITextBox::setFocus(bool b) {
    mFocus = b;
    if (mState == STATE_NONE) {
        setSequence(static_cast<u32>((b * 3) + 1), true);
    } else {
        setSequence(5u, true);
    }
}

bool uGUIBase::cReferenceUITextBox::isFocus() {
    return mFocus;
}

void uGUIBase::cReferenceUITextBox::setFontSize(s32 fontSize) {
    if (mpObjMsgText == nullptr) {
        return;
    }
    MtSize frame40;
    frame40.w = fontSize;
    frame40.h = fontSize;
    mpObjMsgText->setFontSize(frame40);
    mFontSize.w = static_cast<s32>(static_cast<unsigned int>(frame40.wh));
    mFontSize.h = static_cast<s32>(frame40.wh >> 32);
}

void uGUIBase::cReferenceUITextBox::setLayout(u32 layout) {
    if (mpObjMsgText == nullptr) {
        return;
    }
    mpObjMsgText->setLayout(layout);
    mLayout = layout;
}

bool uGUIBase::cReferenceUITextBox::isEndKeyboard() const {
    return mState == STATE_NONE;
}

bool uGUIBase::cReferenceUITextBox::wakeupKeyboard() {
    if (mState == STATE_NONE) {
        setSequence(5u, true);
        if (tryWakeupKeyboard()) {
            mState = STATE_OPEN;
        } else {
            mState = STATE_WAIT;
        }
    }
    return true;
}

bool uGUIBase::cReferenceUITextBox::tryWakeupKeyboard() {
    if (mpUnit != nullptr) {
        if (mpUnit->mpActiveTextBox != nullptr) {
            return false;
        } else {
            if (sKeyboardInterface::getInstance()->isBusy()) {
                return false;
            } else {
                const sKeyboardInterface::KEYBOARD_TYPE keyboard_type = static_cast<const sKeyboardInterface::KEYBOARD_TYPE>(mKeyboardType);
                sKeyboardInterface::getInstance()->setKeyboardSetting(keyboard_type, "", mMsg.ptr(), static_cast<s32>(mLenMaxText));
                if (sKeyboardInterface::getInstance()->requestOpenPad(0u, static_cast<cInputTextKeyboardHook*>(&mpUnit->mInputTextKeyboardHook))) {
                    sGUI* t0 = sGUI::getInstance();
                    uGUIBase* t1 = mpUnit;
                    cGUIObjMessage* t2 = mpObjMsgText;
                    static_cast<sGUIExt*>(t0)->setInputTextProperty(t2, t1->mPos, t1->getScaleForDefaultResolution(1.0f), 0.0f, static_cast<const cGUIObjPolygon*>(nullptr));
                    mpUnit->mpActiveTextBox = this;
                    return true;
                } else {
                    return false;
                }
            }
        }
    } else {
        return false;
    }
}

bool uGUIBase::cReferenceUITextBox::wakeupKeyboard(s32 keyboardType) {
    mKeyboardType = keyboardType;
    if (mState == STATE_NONE) {
        setSequence(5u, true);
        if (tryWakeupKeyboard()) {
            mState = STATE_OPEN;
        } else {
            mState = STATE_WAIT;
        }
    }
    return true;
}

bool uGUIBase::cReferenceUITextBox::wakeupKeyboard(s32 keyboardType, MT_CTSTR initText) {
    mMsg = initText;
    return wakeupKeyboard(keyboardType);
}

void uGUIBase::cAdjustableWindow::setWindowSize(uGUIBase::cAdjustableWindow::CELL align, MtSize size, const MtFloat2& ofs, uGUIBase::cAdjustableWindow::CELL ctrlpt) {
    MtFloat2 ofs2 = ofs;
    MtSize tmpSize = size - mDefaultCenterSize;
    switch (align) {
    case CELL_LT:
        ofs2.x += tmpSize.w * 0.5f;
        ofs2.y += tmpSize.h * 0.5f;
        break;
    case CELL_LB:
        ofs2.x += tmpSize.w * 0.5f;
        ofs2.y -= tmpSize.h * 0.5f;
        break;
    case CELL_CT:
        ofs2.y += tmpSize.h * 0.5f;
        break;
    default:
        break;
    }
    _setWindowData(ctrlpt, size, ofs2);
}

MtSize uGUIBase::cAdjustableWindow::getWindowSize() const {
    MtSize size;
    size.w = static_cast<s32>(getSize(CELL_LT).w + getSize(CELL_CT).w + getSize(CELL_RT).w);
    size.h = static_cast<s32>(getSize(CELL_LT).h + getSize(CELL_LC).h + getSize(CELL_LB).h);
    return size;
}

void uGUIBase::cReferenceUITextBox::setSequence(u32 id, bool reset) {
    this->uGUIBase::cSupportInstAnim::setSequence(id, reset);
    resetTextSize();
    if (mpObjMsgText == nullptr) {
        return;
    }
    mpObjMsgText->setAutoWrap(mAutoWrap);
    if (mDefaultFontSize.wh != mFontSize.wh) {
        mpObjMsgText->setFontSize(mFontSize);
        mpObjMsgText->setLayout(mLayout);
        if (mMsg.value != nullptr) {
            mpObjMsgText->setMessage(mMsg.ptr(), mMsg.value->length);
        } else {
            mpObjMsgText->setMessage(mMsg.ptr(), 0u);
        }
    }
}

MtObject* uGUIBase::cReferenceUIButton::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIButton;
}

uGUIBase::cReferenceUIButton::cReferenceUIButton() {
    memset(static_cast<void*>(&mpObjL), 0, 316ul);
    mIsEnable = true;
    mFocus = false;
    mIsChangeSizeForced = false;
}

void uGUIBase::cReferenceUIButton::setup(uGUIBase* pParentGUI, cGUIInstance* pInst, MT_CTSTR pMsgInit, f32 fSize) {
    if (pParentGUI == nullptr) {
        return;
    }
    setParentUnit(pParentGUI);
    registerThis();
    if (pInst == nullptr || pInst->getDTI() != cGUIInstAnimation::DTI) {
        return;
    }
    kindCast(mpInstance, pInst);
    if (mpInstance == nullptr) {
        return;
    }
    applyObjectFromId(mpObjNullPointer, pInst, 15);
    applyObjectFromId(mpObjMouseOver, pInst, 16);
    applyObjectFromId(mpObjL, pInst, 2);
    applyObjectFromId(mpObjC, pInst, 4);
    applyObjectFromId(mpObjR, pInst, 3);
    applyObjectFromId(mpObjLFcs, pInst, 9);
    applyObjectFromId(mpObjCFcs, pInst, 14);
    applyObjectFromId(mpObjRFcs, pInst, 10);
    applyObjectFromId(mpObjMsgText, pInst, 6);
    setMessage(pMsgInit);
    if (fSize > 0.0f) {
        setBtnSize(fSize, false);
    }
}

void uGUIBase::cReferenceUIButton::setMessage(MT_CTSTR pMsg) {
    snprintf(&mMsg[0], 256ul, "%s", pMsg);
    if (mpUnit != nullptr) {
        mpUnit->setObjectMessage(static_cast<cGUIObject*>(mpObjMsgText), &mMsg[0], 0u, false);
    }
    setBtnSize(mBtnSize, false);
}

void uGUIBase::cReferenceUIButton::setBtnSize(f32 fSize, bool changeSizeForced) {
    if (mpObjL != nullptr && mpObjC != nullptr && mpObjR != nullptr && mpObjLFcs != nullptr && mpObjCFcs != nullptr && mpObjRFcs != nullptr && mpObjMouseOver != nullptr) {
        const f32 t0 = cGUIUtility::getMsgWidth(mpObjMsgText);
        f32 fSizeMin = 90.0f > t0 ? 90.0f : t0;
        if (changeSizeForced) {
            mIsChangeSizeForced = true;
        } else if (!mIsChangeSizeForced) {
            fSize = fSize > fSizeMin ? fSize : fSizeMin;
        }
        mpObjC->setSize(MtFloat2(fSize, mpObjC->getSize().y));
        mpObjCFcs->setSize(MtFloat2(fSize, mpObjC->getSize().y));
        mpObjL->setPositionX(fSize * -0.5f);
        mpObjLFcs->setPositionX(fSize * -0.5f);
        mpObjR->setPositionX(fSize * 0.5f);
        mpObjRFcs->setPositionX(fSize * 0.5f);
        mpObjMouseOver->setSize(MtFloat2(fSize, mpObjMouseOver->getSize().y));
        mBtnSize = fSize;
    }
}

void uGUIBase::cReferenceUIButton::setFocus(bool isFocus) {
    mFocus = isFocus;
    if (mIsEnable) {
        setSequence(static_cast<u32>((isFocus * 3) + 1), true);
    } else {
        setSequence(!isFocus ? 7u : 0xF4240u, true);
    }
    setBtnSize(mBtnSize, false);
}

bool uGUIBase::cReferenceUIButton::isFocus() {
    return mFocus;
}

void uGUIBase::cReferenceUIButton::setEnable(bool isEnable) {
    mIsEnable = isEnable;
    setFocus(mFocus);
}

s32 uGUIBase::cReferenceUIButton::getWidth() {
    return static_cast<s32>(cGUIUtility::getSize<cGUIObjTexture>(mpObjL).x + cGUIUtility::getSize<cGUIObjTexture>(mpObjC).x + cGUIUtility::getSize<cGUIObjTexture>(mpObjR).x);
}

void uGUIBase::cReferenceUIButton::adjust2Buttons(uGUIBase::cReferenceUIButton& right, s32 interval) {
    const s32 half_left_length = getWidth() >> 1;
    const s32 half_right_length = right.getWidth() >> 1;
    const s32 half_interval = interval >> 1;
    const f32 center = (getPositionX() + right.getPositionX()) * 0.5f;
    setPositionX(center - (half_right_length + half_interval));
    right.setPositionX(center + (half_left_length + half_interval));
}

u32 uGUIBase::cReferenceUIButton::addMouseTouchList(cControl* pOwner, s32 pos, s32 vol, bool autoErase) {
    if (pOwner != nullptr) {
        if (mpObjMouseOver != nullptr) {
            if (autoErase) {
                if (vol > -1) {
                    pOwner->eraseMouseTouchListPosVol(pos, vol);
                } else {
                    pOwner->eraseMouseTouchList(pos);
                }
            }
            return pOwner->addMouseTouchList(static_cast<cGUIInstance*>(mpInstance), static_cast<cGUIObject*>(mpObjMouseOver), pos, static_cast<cGUIObject*>(nullptr), 1u, 1u, vol);
        }
    }
    return 0xFFFFFFFF;
}

MtObject* uGUIBase::cReferenceUIButton2::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIButton2;
}

void uGUIBase::cReferenceUIButton2::setup(uGUIBase* pParentGUI, cGUIInstance* pInst, MT_CTSTR pMsgInit, f32 fSize) {
    if (pParentGUI == nullptr) {
        return;
    }
    setParentUnit(pParentGUI);
    registerThis();
    if (pInst == nullptr || pInst->getDTI() != cGUIInstAnimation::DTI) {
        return;
    }
    kindCast(mpInstance, pInst);
    if (mpInstance == nullptr) {
        return;
    }
    applyObjectFromId(mpObjL, pInst, 2);
    applyObjectFromId(mpObjC, pInst, 4);
    applyObjectFromId(mpObjR, pInst, 3);
    applyObjectFromId(mpObjLFcs, pInst, 9);
    applyObjectFromId(mpObjCFcs, pInst, 14);
    applyObjectFromId(mpObjRFcs, pInst, 10);
    applyObjectFromId(mpObjMsgText, pInst, 6);
    applyObjectFromId(mpObjNullPointer, pInst, 15);
    applyObjectFromId(mpObjMouseOver, pInst, 16);
    setMessage(pMsgInit);
    if (fSize > 0.0f) {
        setBtnSize(fSize, false);
    }
}

MtObject* uGUIBase::cReferenceUIToggleBtn::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIToggleBtn;
}

uGUIBase::cReferenceUIToggleBtn::cReferenceUIToggleBtn() {
    mType = 0;
    mValue = 0;
    mpCtrl = nullptr;
    mpObjTxt = nullptr;
    mpObjInfoL = nullptr;
    mpObjInfoC = nullptr;
    mpObjInfoR = nullptr;
    mpObjInfoColAdjust = nullptr;
    mpObjTexRight = nullptr;
    mpObjTexLeft = nullptr;
    mpObjNullIcon = nullptr;
    mpObjNullInfo = nullptr;
    mpObjNullBtn = nullptr;
    mValueForbid = 2;
    mIsEnable = true;
    mFocus = false;
    mSwitch = false;
    mIsTxtVisible = true;
}

void uGUIBase::cReferenceUIToggleBtn::setup(uGUIBase* pParentGUI, cGUIInstance* pInst, u8 uValueInit, u8 uValueForbid, u8 type, MT_CTSTR str) {
    if (pParentGUI == nullptr) { return; }
    setParentUnit(pParentGUI);
    registerThis();
    if (pInst == nullptr || pInst->getDTI() != cGUIInstAnimation::DTI) { return; }
    kindCast(mpInstance, pInst);
    if (mpInstance == nullptr) { return; }
    applyObjectFromId(mpObjNullPointer, pInst, 15);
    applyCast(mpObjNullBtn, mpInstance->getObjectFromId(18));
    applyCast(mpObjNullInfo, mpInstance->getObjectFromId(37));
    applyCast(mpObjNullIcon, mpInstance->getObjectFromId(28));
    applyCast(mpObjTexLeft, mpInstance->getObjectFromId(29));
    applyCast(mpObjTexRight, mpInstance->getObjectFromId(30));
    applyCast(mpObjNullPointer, mpInstance->getObjectFromId(15));
    applyCast(mpObjInfoColAdjust, mpInstance->getObjectFromId(39));
    applyCast(mpObjInfoR, mpInstance->getObjectFromId(38));
    applyCast(mpObjInfoC, mpInstance->getObjectFromId(4));
    applyCast(mpObjInfoL, mpInstance->getObjectFromId(3));
    applyCast(mpObjTxt, mpInstance->getObjectFromId(7));
    setTxt(str);
    mValue = uValueInit;
    mValueForbid = uValueForbid;
    mType = type;
    setupIconFrame();
    pParentGUI->deleteControl(mpCtrl);
    mpCtrl = nullptr;
    if (mType != TYPE_BAGGAGE_FREE && mType != TYPE_BAGGAGE_RENTAL) {
        mpCtrl = pParentGUI->createControl<cControl>(2, nullptr, 1);
        if (mpCtrl != nullptr) {
            mpCtrl->addMouseTouchListLight(mpInstance, getMouseOverObject(), 0, -1);
            mpCtrl->setMessageEvent(&uGUIBase::evCtrlcReferenceUIToggleBtnSwitch, nGUIExt::MOUSE_LCLICK, nullptr);
            mpCtrl->setMessageEvent(&uGUIBase::evCtrlcReferenceUIToggleBtnSwitch, nGUIExt::TRG_DECIDE, nullptr);
            mpCtrl->setFocus(true);
            if (mpCtrl != nullptr) { mpCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY); }
        }
    }
}

void uGUIBase::cReferenceUIToggleBtn::setTxt(MT_CTSTR str) {
    if (str == nullptr) {
        return;
    }
    
    MtString tmp;
    MT_CHAR buf[128];
    tmp.format(str);
    cGUIUtility::convSJIStoUTF8(tmp.ptr(), buf, sizeof(buf));
    if (mpObjTxt != nullptr) {
        mpObjTxt->setMessage(buf, static_cast<u32>(strlen(buf)));
    }
}

void uGUIBase::cReferenceUIToggleBtn::setupIconFrame() {
    const f32 frame = mValue;
    const f32 offset = mType == 1 ? 10.0f : mType == 2 ? 20.0f : mType == 3 ? 30.0f : mType == 4 ? 40.0f : 0.0f;
    const f32 tex_frame = frame + offset;
    setObjFrame(mpObjNullBtn, tex_frame);
    setObjFrame(mpObjNullIcon, tex_frame);
    setObjFrame(mpObjTexLeft, tex_frame);
    setObjFrame(mpObjTexRight, tex_frame);
    setObjFrame(mpObjInfoColAdjust, tex_frame);
    setObjFrame(mpObjInfoR, tex_frame);
    setObjFrame(mpObjInfoC, tex_frame);
    setObjFrame(mpObjInfoL, tex_frame);
    setObjFrame(mpObjTxt, tex_frame);
    cGUIUtility::setVisible(mpObjNullInfo, mIsTxtVisible);
}

u32 uGUIBase::evCtrlcReferenceUIToggleBtnSwitch(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->pSender != nullptr) {
            msg->pSender->setCurrentPos(static_cast<s32>((msg->current - (((msg->current + (static_cast<unsigned int>(msg->current + 1) >> 31)) + 1u) & 0xFFFFFFFEu)) + 1u), false);
            return 1;
        }
    }
    return 0;
}

void uGUIBase::cReferenceUIToggleBtn::setTxtVisible(bool isVisible) {
    mIsTxtVisible = isVisible;
    if (mpObjNullInfo == nullptr) {
        return;
    }
    mpObjNullInfo->setVisible(isVisible);
}

void uGUIBase::cReferenceUIToggleBtn::update() {
    mSwitch = false;
    updatePointerPos();
    if (mpInstance == nullptr) {
        return;
    }
    if (mIsEnable) {
        if (mFocus) {
            if (mpCtrl != nullptr) {
                mpCtrl->mCtrlF = mpCtrl->mCtrlF & 0xFFFFFFF7u;
            }
        } else {
            if (mpCtrl != nullptr) {
                mpCtrl->mCtrlF = mpCtrl->mCtrlF | 8u;
            }
        }
    } else {
        if (mpCtrl != nullptr) {
            mpCtrl->mCtrlF = mpCtrl->mCtrlF | 8u;
        }
    }
}

void uGUIBase::cReferenceUIToggleBtn::execute() {
    if (mpCtrl != nullptr && isVisible()) {
        mpCtrl->execute();
        if (mValue != mpCtrl->getCurrentPos()) {
            if (mpCtrl->getCurrentPos() % 2 == mValueForbid) {
                setValue(mValue);
            } else {
                setValue(mpCtrl->getCurrentPos() % 2);
                mSwitch = true;
            }
        }
    }
}

void uGUIBase::cReferenceUIToggleBtn::setValue(u8 uValue) {
    mValue = uValue;
    if (mpCtrl != nullptr) {
        mpCtrl->setCurrentPos(uValue, false);
        mpCtrl->clearMouseTouchList();
        addMouseTouchListDefault(mpCtrl, mValue, -1);
    }
    setupIconFrame();
}

void uGUIBase::cReferenceUIToggleBtn::setFocus(bool isFocus) {
    mFocus = isFocus;
    if (mIsEnable) {
        const u32 seq_id = isFocus ? 4u : 1u;
        if (mpUnit != nullptr) {
            cGUIInstAnimation* pInstAnim = mpInstance;
            mpUnit->setSequenceId(pInstAnim, 1u, false);
            mpUnit->setSequenceId(pInstAnim, seq_id, false);
        }
    } else {
        const u32 seq_id = isFocus ? 4u : 7u;
        if (mpUnit != nullptr) {
            cGUIInstAnimation* pInstAnim = mpInstance;
            mpUnit->setSequenceId(pInstAnim, 1u, false);
            mpUnit->setSequenceId(pInstAnim, seq_id, false);
        }
    }
    setupIconFrame();
}

void uGUIBase::cReferenceUIToggleBtn::setValueForbid(u8 uValue, bool bReset) {
    mValueForbid = uValue;
    if (bReset && mpCtrl != nullptr && mpInstance != nullptr && mValue == uValue) {
        mValue = uValue == 0;
        mpCtrl->setCurrentPos(mValue, false);
        mpCtrl->clearMouseTouchList();
        addMouseTouchListDefault(mpCtrl, mValue, -1);
        setupIconFrame();
    }
}

MtObject* uGUIBase::cReferenceUICloseBtn::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUICloseBtn;
}

uGUIBase::cReferenceUICloseBtn::cReferenceUICloseBtn() {
    mEnable = true;
    mpCtrl = nullptr;
}

void uGUIBase::cReferenceUICloseBtn::setup(uGUIBase* pParentGUI, cGUIInstance* pInst, uGUIBase::cReferenceUICloseBtn::CloseFunc pCloseFunc) {
    if (pParentGUI == nullptr) {
        return;
    }
    setParentUnit(pParentGUI);
    registerThis();
    if (pInst == nullptr || pInst->getDTI() != cGUIInstAnimation::DTI) {
        return;
    }
    kindCast(mpInstance, pInst);
    if (mpInstance == nullptr) {
        return;
    }
    pInst->setVisible(false);
    pParentGUI->deleteControl(mpCtrl);
    mpCtrl = nullptr;
    mpCtrl = pParentGUI->createControl<cControl>(1, nullptr, 1);
    if (mpCtrl == nullptr) {
        return;
    }
    mpCtrl->addMouseTouchList(mpInstance, getMouseOverObject(), 0, nullptr, 1, 1, -1);
    mpCtrl->setMessageEvent(pCloseFunc, nGUIExt::MOUSE_LCLICK, nullptr);
    mpCtrl->setFocus(true);
    mpCtrl->setUsePresetSE(true);
    mpCtrl->setPresetSE(nGUIExt::MOUSE_LCLICK, 5);
}

void uGUIBase::cReferenceUICloseBtn::update() {
    if (mpInstance == nullptr) {
        return;
    }
    mpInstance->setVisible(false);
    if (!mEnable) {
        return;
    }
    mpInstance->setVisible(true);
}

void uGUIBase::cReferenceUICloseBtn::execute() {
    if (!mEnable) {
        return;
    }
    if (mpCtrl == nullptr) {
        return;
    }
    mpCtrl->execute();
    if (!mpCtrl->isExecuteMsgEvent()) {
        return;
    }
    mpUnit->mEndReason = uGUIBase::END_REASON_CLOSE_BTN;
}

MtObject* uGUIBase::cReferenceUIWndwDrag::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIWndwDrag;
}

uGUIBase::cReferenceUIWndwDrag::cReferenceUIWndwDrag() {
    mDragOld = false;
    mDragEnable = false;
    mpObjPolygon = nullptr;
    mpInstNull = nullptr;
    mPosClick.z = 0.0f;
    mPosClick.pad_ = 0.0f;
    mPosClick.x = 0.0f;
    mPosClick.y = 0.0f;
}

void uGUIBase::cReferenceUIWndwDrag::setCollisionSize(MtFloat2 size) {
    if (mpObjPolygon != nullptr) {
        MtFloat2 sizeSet = mpObjPolygon->getSize();
        sizeSet.x = (size.x > 0.0f) ? size.x : sizeSet.x;
        sizeSet.y = (size.y > 0.0f) ? size.y : sizeSet.y;
        mpObjPolygon->setSize(sizeSet);
    }
}

void uGUIBase::cReferenceUIWndwDrag::update() {
}

MtObject* uGUIBase::cReferenceUIPullDown::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIPullDown;
}

void* uGUIBase::cReferenceUIPullDown::operator new(size_t sz, u32 align) {
    return uGUIBase::cReferenceUIPullDown::getAllocator()->memAlloc(sz, align, uGUIBase::cReferenceUIPullDown::DTI.getID());
}

MtObject* uGUIBase::cReferenceUIPullDown::cScrollListItemBasePD::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIPullDown::cScrollListItemBasePD;
}

MtObject* uGUIBase::cReferenceUIPullDown::cData::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIPullDown::cData;
}

MtObject* uGUIBase::cReferenceUIPullDown::cMsg::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIPullDown::cMsg;
}

uGUIBase::cReferenceUIPullDown::~cReferenceUIPullDown() {
    if (mpUnit != nullptr && mpUnit->isEnable()) {
        mpUnit->deleteControl(mpCtrl);
    }
}

void uGUIBase::cReferenceUIPullDown::setup(uGUIBase* pBase, u32 msg_pulldownID, u32 mask_pulldownID, u32 windowID, u32 cursorID, u32 mask_pulldownlistID, u32 msg_listID, u32 null_pull_scrollID, u32 null_scroll01ID, u32 scrbarID, f32 uiWidth, s32 visibleSize) {
    mpUnit = pBase;
    if (pBase != nullptr) {
        unsigned long t0 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(pBase) + 0);
        cGUIInstance* pMsgPulldown = pBase->getInstance(msg_pulldownID, false);
        uGUIBase* t2 = mpUnit;
        if (t2 != nullptr) {
            cGUIInstance* pMaskPulldown = t2->getInstance(mask_pulldownID, false);
            uGUIBase* t4 = mpUnit;
            if (t4 != nullptr) {
                cGUIInstance* pWindow = t4->getInstance(windowID, false);
                uGUIBase* t6 = mpUnit;
                if (t6 != nullptr) {
                    cGUIInstance* pCursor = t6->getInstance(cursorID, false);
                    uGUIBase* t8 = mpUnit;
                    if (t8 != nullptr) {
                        cGUIInstance* pMaskPulldownList = t8->getInstance(mask_pulldownlistID, false);
                        uGUIBase* t10 = mpUnit;
                        if (t10 != nullptr) {
                            cGUIInstance* t11 = t10->getInstance(msg_listID, false);
                            uGUIBase* t13 = mpUnit;
                            if (t13 != nullptr) {
                                cGUIInstance* pNullPullScrollId = t13->getInstance(null_pull_scrollID, false);
                                uGUIBase* t15 = mpUnit;
                                if (t15 != nullptr) {
                                    cGUIInstance* pNullScroll01Id = t15->getInstance(null_scroll01ID, false);
                                    uGUIBase* t17 = mpUnit;
                                    if (t17 != nullptr) {
                                        cGUIInstance* pScrbar = t17->getInstance(scrbarID, false);
                                        setup(pBase, pMsgPulldown, pMaskPulldown, pWindow, pCursor, pMaskPulldownList, t11, pNullPullScrollId, pNullScroll01Id, pScrbar, uiWidth, visibleSize);
                                    } else {
                                        setup(pBase, pMsgPulldown, pMaskPulldown, pWindow, pCursor, pMaskPulldownList, t11, pNullPullScrollId, pNullScroll01Id, static_cast<cGUIInstance*>(nullptr), uiWidth, visibleSize);
                                    }
                                } else {
                                    setup(pBase, pMsgPulldown, pMaskPulldown, pWindow, pCursor, pMaskPulldownList, t11, pNullPullScrollId, static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), uiWidth, visibleSize);
                                }
                            } else {
                                setup(pBase, pMsgPulldown, pMaskPulldown, pWindow, pCursor, pMaskPulldownList, t11, static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), uiWidth, visibleSize);
                            }
                        } else {
                            setup(pBase, pMsgPulldown, pMaskPulldown, pWindow, pCursor, pMaskPulldownList, static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), uiWidth, visibleSize);
                        }
                    } else {
                        setup(pBase, pMsgPulldown, pMaskPulldown, pWindow, pCursor, static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), uiWidth, visibleSize);
                    }
                } else {
                    setup(pBase, pMsgPulldown, pMaskPulldown, pWindow, static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), uiWidth, visibleSize);
                }
            } else {
                setup(pBase, pMsgPulldown, pMaskPulldown, static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), uiWidth, visibleSize);
            }
        } else {
            setup(pBase, pMsgPulldown, static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), uiWidth, visibleSize);
        }
    } else {
        setup(pBase, static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), static_cast<cGUIInstance*>(nullptr), uiWidth, visibleSize);
    }
}

__attribute__((weak)) void uGUIBase::cReferenceUIPullDown::setup(uGUIBase* pBase, cGUIInstance* pMsgPulldown, cGUIInstance* pMaskPulldown, cGUIInstance* pWindow, cGUIInstance* pCursor, cGUIInstance* pMaskPulldownList, cGUIInstance* pMsgList, cGUIInstance* pNullPullScrollId, cGUIInstance* pNullScroll01Id, cGUIInstance* pScrbar, f32 uiWidth, s32 visibleSize) {
    DDON_STUB("uGUIBase::cReferenceUIPullDown::setup")
    /* stub */
}

u32 uGUIBase::cReferenceUIPullDown_evCtrlCancel(cControl::Message* msg) {
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(msg->pData) + 1516) = 1;
    mInputEventId = 45;
    return 0;
}

u32 uGUIBase::cReferenceUIPullDown_evCtrlDecide(cControl::Message* msg) {
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(msg->pData) + 1516) = 1;
    mInputEventId = 46;
    return 0;
}

void uGUIBase::cAdjustableWindow::setWindowSizeDefaultPlus(uGUIBase::cAdjustableWindow::CELL align, const MtSize& size, const MtFloat2& ofs, uGUIBase::cAdjustableWindow::CELL ctrlpt) {
    MtSize tmp = mDefaultCenterSize + size;
    setWindowSize(align, tmp, ofs, ctrlpt);
}

void uGUIBase::cReferenceUIPullDown::createDuplicate(u32 num) {
    u32 setNum = num + 2;
    if (mDataArray.size() >= setNum) {
        return;
    }
    u32 startIdx = mDataArray.size();
    for (u32 i = startIdx; i < setNum; i++) {
        cData* pData = newData();
        if (pData != nullptr) {
            pData->setup(this, mData.mpINST_msg_list);
            pData->mInst.setRefPositionY(static_cast<f32>(i * 24));
            mDataArray.add(pData);
        }
    }
    initScrollList(startIdx);
}

void uGUIBase::cReferenceUIPullDown::resetFormSize() {
    const f32 center_x = cGUIUtility::getPosX(mData.mpOBJ_msg_pulldown_center);
    const f32 center_w = mDefaultCenterWidth + mDeltaWidth;
    const f32 right_x = center_x + center_w;
    cGUIUtility::setSizeX(mData.mpOBJ_msg_pulldown_center, center_w);
    cGUIUtility::setPosX(mData.mpOBJ_msg_pulldown_right, right_x);
    cGUIUtility::setSizeX(mData.mpOBJ_msg_pulldown_center_focus, center_w);
    cGUIUtility::setPosX(mData.mpOBJ_msg_pulldown_right_focus, right_x);
    const f32 message_w = mDefaultMessageWidth + mDeltaWidth;
    cGUIObjMessage* const obj_message = mTitleText.getObjMessage();
    cGUIUtility::setSizeX(obj_message, message_w);
    const f32 mouse_over_w = mDefaultMouseOverWidth + mDeltaWidth;
    cGUIUtility::setSizeX(mData.mpOBJ_msg_pulldown_mouseover, mouse_over_w);
}

void uGUIBase::cReferenceUIPullDown::resetWindowSize() {
    s32 dist = static_cast<s32>(mCursor.mDistY);
    s32 sizeY = dist * (mVisibleSize - 1);
    s32 sizeY2 = dist * mVisibleSize;
    s32 sizeY3 = static_cast<s32>(sizeY2 - cGUIUtility::getSize(mData.mpOBJ_mask_pulldownlist_bottom).y * 2.0f);
    mWindow.setWindowSize(uGUIBase::cAdjustableWindow::CELL_LT, MtSize(mWindow.getCenterSize().w, sizeY), MtFloat2::Zero, uGUIBase::cAdjustableWindow::CELL_CC);
    
    cGUIUtility::setSizeY(mData.mpOBJ_mask_pulldownlist_center, static_cast<f32>(sizeY3));
    cGUIUtility::setPosY(
        mData.mpOBJ_mask_pulldownlist_bottom,
        cGUIUtility::getPosY(mData.mpOBJ_mask_pulldownlist_center) + static_cast<f32>(sizeY3));
    
    cGUIUtility::setSizeY(
        mData.mpOBJ_mask_pulldown_center,
        sizeY2 + cGUIUtility::getSize(mData.mpOBJ_mask_pulldownlist_bottom).y * 2.0f - 6.0f);
    mEndPos = -(sizeY2 + cGUIUtility::getSize(mData.mpOBJ_mask_pulldownlist_bottom).y * 2.0f);
}

void uGUIBase::cReferenceUIPullDown::initScrollList(u32 startIdx) {
    if (startIdx == 0) {
        mScrList.setIsPullDown(true);
        mScrList.clearInfo();
        uGUIBase* pOwner = getParentUnit();
        cGUIInstance* pInstScrollBar = mData.mpINST_Scrbar;
        cGUIInstNull* pInstNullScroll = mData.mpINST_Null_Scroll01Id;
        cGUIObject* pObjWheelArea = getObjectFromId(mData.mpINST_mask_pulldownlist, 3);
        mScrList.mpOwner = pOwner;
        mScrList.mpSetupFunc = &uGUIBase::updateScrollListDisp_PullDown;
        mScrList.mpHideFunc = &uGUIBase::updateScrollListHide_PullDown;
        mScrList.cScrollCtrl::setup(pOwner, pInstScrollBar, pInstNullScroll, pObjWheelArea);
        if (pInstScrollBar != nullptr) {
            pInstScrollBar->setVisible(false);
        }
    }
    for (u32 idx = startIdx; idx < mDataArray.length(); idx++) {
        cData* pData = mDataArray[idx];
        cGUIInstAnimation* pInst = pData->mInst.getInsDupli();
        pData->mScrDispData.mpInstBase = pInst;
        pData->mScrDispData.mpInstMouseCollision = pInst;
        pData->mScrDispData.mpObjMouseCollision = pData->mpMouseover;
        mScrList.addItem(&pData->mScrDispData);
    }
}

void uGUIBase::cScrollList::clearInfo() {
    if (mInfoArray.isAutoDelete()) {
        mInfoArray.deleteAll(true);
    } else {
        mInfoArray.clear(true);
    }
    if (mVisualInfoArray.isAutoDelete()) {
        mVisualInfoArray.deleteAll(true);
    } else {
        mVisualInfoArray.clear(true);
    }
    if (mpOwner != nullptr) {
        mpOwner->deleteControl(mpVCtrl);
        mpVCtrl = nullptr;
    }
    mDispNum = 0;
}

void uGUIBase::updateScrollListDisp_PullDown(uGUIBase::cScrollListItemBase* pDispItem, uGUIBase::cScrollListInfoBase* pListItem, u32 Index) {
    if (pDispItem == nullptr || pListItem == nullptr) {
        return;
    }
    uGUIBase::cReferenceUIPullDown::cScrollListItemBasePD* pDispItemPD = static_cast<uGUIBase::cReferenceUIPullDown::cScrollListItemBasePD*>(pDispItem);
    uGUIBase::cReferenceUIPullDown* pOwnerPD = pDispItemPD->mpOwner;
    if (pOwnerPD == nullptr) {
        return;
    }
    u32 dispIndex = pOwnerPD->mScrList.getDispIndex(pDispItem);
    pOwnerPD->updateString(pOwnerPD->mDataArray[dispIndex], Index);
}

void uGUIBase::updateScrollListHide_PullDown(uGUIBase::cScrollListItemBase* pDispItem) {
}

__attribute__((weak)) void uGUIBase::cReferenceUIPullDown::updateScrollList(u32 listNum) {
    mScrList.clearInfo();
    if (listNum == 0) {
        return;
    }
    s32 top = 0;
    for (u32 idx = 0; idx < listNum; idx++) {
        cScrollListInfoBase* plist = new (16u) cScrollListInfoBase(static_cast<f32>(top), static_cast<f32>(top + 24u));
        mScrList.addInfo(plist);
        top += 24;
    }
    cGUIObjPolygon* ppoly;
    cGUIInstNull* pInstMask = mData.mpINST_mask_pulldownlist;
    f32 bar_length = 100.0f;
    mpUnit->getCastObject(ppoly, pInstMask, 3);
    if (ppoly != nullptr) {
        bar_length = ppoly->getSize().y;
    }
    mpUnit->getCastObject(ppoly, pInstMask, 2);
    if (ppoly != nullptr) {
        bar_length += ppoly->getSize().y;
    }
    mpUnit->getCastObject(ppoly, pInstMask, 4);
    if (ppoly != nullptr) {
        bar_length += ppoly->getSize().y;
    }
    const f32 visible_top = 0.0f;
    const f32 visible_bottom = bar_length;
    mScrList.setupList(bar_length, bar_length, visible_top, visible_bottom, 0, 0.0f, true);
    mScrList.mBar.setPosition(cGUIUtility::getPos(mData.mpINST_window) + mWindow.getPos(cAdjustableWindow::CELL_RT));
}

void* uGUIBase::cScrollListInfoBase::operator new(size_t sz, u32 align) {
    return uGUIBase::cScrollListInfoBase::getAllocator()->memAlloc(sz, align, uGUIBase::cScrollListInfoBase::DTI.getID());
}

void uGUIBase::cScrollList::setupList(f32 bar_length, f32 disp_range, f32 visible_top, f32 visible_bottom, s32 currentPos, f32 sliderPos, bool useLR) {
    setupList(bar_length, disp_range, true);
    mVisibleTopPos = visible_top;
    mVisibleBottomPos = visible_bottom;
    clear();
    setSliderPos(sliderPos, true);
    setupCtrl(useLR);
    if (mpVCtrl != nullptr) {
        mpVCtrl->setCurrentPos(currentPos, true);
    }
    setListPos(true);
    updateListItem();
    mIsNoScrollNoCursor = false;
}

__attribute__((weak)) void uGUIBase::cReferenceUIPullDown::cData::setup(uGUIBase::cReferenceUIPullDown* pPar, cGUIInstance* pInstance) {
    DDON_STUB("uGUIBase::cReferenceUIPullDown::cData::setup")
    /* stub */
}

f32 uGUIBase::cReferenceUIPullDown::setupObject(f32 width) {
    if (mData.mpINST_msg_pulldown != nullptr) {
        applyObjectFromId(mData.mpOBJ_msg_pulldown_left, mData.mpINST_msg_pulldown, 2);
        applyObjectFromId(mData.mpOBJ_msg_pulldown_center, mData.mpINST_msg_pulldown, 3);
        applyObjectFromId(mData.mpOBJ_msg_pulldown_right, mData.mpINST_msg_pulldown, 4);
        applyObjectFromId(mpObjNullPointer, mData.mpINST_msg_pulldown, 35);
        if (mSkillMode) {
            applyObjectFromId(mData.mpOBJ_msg_pulldown_left_focus, mData.mpINST_msg_pulldown, 41);
            applyObjectFromId(mData.mpOBJ_msg_pulldown_right_focus, mData.mpINST_msg_pulldown, 42);
            applyObjectFromId(mData.mpOBJ_msg_pulldown_center_focus, mData.mpINST_msg_pulldown, 43);
            applyObjectFromId(mData.mpOBJ_msg_pulldown_mouseover, mData.mpINST_msg_pulldown, 18);
        } else {
            applyObjectFromId(mData.mpOBJ_msg_pulldown_left_focus, mData.mpINST_msg_pulldown, 38);
            applyObjectFromId(mData.mpOBJ_msg_pulldown_right_focus, mData.mpINST_msg_pulldown, 39);
            applyObjectFromId(mData.mpOBJ_msg_pulldown_center_focus, mData.mpINST_msg_pulldown, 40);
            applyObjectFromId(mData.mpOBJ_msg_pulldown_mouseover, mData.mpINST_msg_pulldown, 42);
        }
    }
    if (mData.mpINST_msg_list != nullptr) {
        if (mSkillMode) {
            applyObjectFromId(mData.mpOBJ_msg_list_mouseover, mData.mpINST_msg_list, 5);
            applyObjectFromId(mData.mpOBJ_msg_list_m_list, mData.mpINST_msg_list, 2);
        } else {
            applyObjectFromId(mData.mpOBJ_msg_list_mouseover, mData.mpINST_msg_list, 3);
            applyObjectFromId(mData.mpOBJ_msg_list_m_list, mData.mpINST_msg_list, 2);
        }
    }
    if (mData.mpINST_mask_pulldown != nullptr) {
        applyObjectFromId(mData.mpOBJ_mask_pulldown_center, mData.mpINST_mask_pulldown, 2);
    }
    if (mData.mpINST_mask_pulldownlist != nullptr) {
        applyObjectFromId(mData.mpOBJ_mask_pulldownlist_top, mData.mpINST_mask_pulldownlist, 2);
        applyObjectFromId(mData.mpOBJ_mask_pulldownlist_center, mData.mpINST_mask_pulldownlist, 3);
        applyObjectFromId(mData.mpOBJ_mask_pulldownlist_bottom, mData.mpINST_mask_pulldownlist, 4);
    }
    const f32 mouse_over_x = cGUIUtility::getPosX(mData.mpOBJ_msg_pulldown_mouseover);
    const f32 mouse_over_w = cGUIUtility::getSize(mData.mpOBJ_msg_pulldown_mouseover).x;
    const f32 center_x = cGUIUtility::getPosX(mData.mpOBJ_msg_pulldown_center);
    const f32 mouse_over_right = mouse_over_x + mouse_over_w;
    const f32 default_w = mouse_over_right - center_x;
    f32 delta_w = 0.0f;
    if (width > 0.0f) {
        const f32 right_w = cGUIUtility::getSize(mData.mpOBJ_msg_pulldown_right).x;
        if (width < right_w) {
            width = right_w;
        }
        delta_w = width - default_w;
    }
    mDefaultMouseOverWidth = mouse_over_w;
    mDefaultCenterWidth = cGUIUtility::getSize(mData.mpOBJ_msg_pulldown_center).x;
    if (mData.mpINST_msg_pulldown != nullptr) {
        cGUIObjMessage* pMes = nullptr;
        applyObjectFromId(pMes, mData.mpINST_msg_pulldown, 5);
        mTitleText.setup(mpUnit, pMes);
        mDefaultMessageWidth = cGUIUtility::getSize(pMes).x;
    }
    const f32 size = cGUIUtility::getSize(mData.mpOBJ_mask_pulldownlist_top).y
        + cGUIUtility::getSize(mData.mpOBJ_mask_pulldownlist_center).y
        + cGUIUtility::getSize(mData.mpOBJ_mask_pulldownlist_bottom).y + 10.0f;
    cGUIUtility::setPosY(mData.mpINST_Null_pull_scroll, -size);
    return delta_w;
}

void uGUIBase::cReferenceUIPullDown::addMessage(MT_CTSTR str, bool isAnalyze) {
    cMsg* const p = newMsg();
    if (p == nullptr) {
        return;
    }
    p->mStr = str;
    p->mIsAnalyze = isAnalyze;
    mMsgArray.add(p);
    if (mMsgArray.mLength == 1) {
        setTitleText(p);
    }
}

__attribute__((weak)) void uGUIBase::cReferenceUIPullDown::setTitleText(const uGUIBase::cReferenceUIPullDown::cMsg* msg) {
    DDON_STUB("uGUIBase::cReferenceUIPullDown::setTitleText")
    /* stub */
}

void uGUIBase::cReferenceUIPullDown::execute() {
    if (mState == STATE_IDLE) {
        mScrList.mIsInputEvent = false;
        if (mScrList.mIsNoScrollNoCursor) {
            goto region_96e695;
        } else {
            if (mScrList.mIsCursorClear) {
                cVerticalList* v0_0 = mScrList.mpVCtrl;
                if (v0_0 == nullptr) {
                    goto region_96e695;
                } else {
                    if ((v0_0->mCtrlF & 8u) == 0) {
                        if (mScrList.mCursor.mpInstance != nullptr) {
                            mScrList.mCursor.mpInstance->setVisible(true);
                        }
                        mScrList.setListFocus(false);
                        mScrList.mIsCursorClear = false;
                    }
                }
            }
        }
        if (mScrList.mpVCtrl != nullptr) {
            mScrList.mpVCtrl->execute();
        }
        region_96e695:;
        mScrList.mIsExecuteCtrl = true;
        mScrList.mIsAutoUpdateMouseOperation = false;
        if (mpCtrl != nullptr) {
            mpCtrl->execute();
            return;
        }
    }
}

void uGUIBase::cScrollList::executeCtrl() {
    mIsInputEvent = false;
    if (!mIsNoScrollNoCursor) {
        if (mIsCursorClear) {
            if (mpVCtrl != nullptr) {
                if ((mpVCtrl->mCtrlF & 8u) == 0) {
                    if (mCursor.mpInstance != nullptr) {
                        mCursor.mpInstance->setVisible(true);
                    }
                    setListFocus(false);
                    mIsCursorClear = false;
                }
            }
        }
        if (mpVCtrl != nullptr) {
            mpVCtrl->execute();
        }
    }
    mIsExecuteCtrl = true;
    mIsAutoUpdateMouseOperation = false;
}

void uGUIBase::cReferenceUIPullDown::setMessageColor(u32 idx, MtColor color) {
    if (idx < mMsgArray.size()) {
        mMsgArray[idx]->mColor = color;
        if (mCursorIdx == idx) {
            mTitleText.setColor(mMsgArray[idx]->mColor);
        }
    }
}

__attribute__((weak)) void uGUIBase::cReferenceUIPullDown::update() {
    DDON_STUB("uGUIBase::cReferenceUIPullDown::update")
    /* stub */
}

void uGUIBase::cReferenceUIPullDown::setSequenceIdEx(cGUIInstAnimation* pInst, u32 id) {
    if (pInst != nullptr && pInst->getSequenceId() != id) {
        if (mData.mpINST_msg_pulldown == pInst) {
            cGUIObjMessage* const obj_message = mTitleText.getObjMessage();
            const MtColor color = obj_message != nullptr ? obj_message->mColor : sGUIExt::FONT_COLOR_DEFAULT;
            setSequenceId(pInst, id, false);
            if (mDeltaWidth != 0.0f && !mSkillMode) {
                resetFormSize();
            }
            cGUIUtility::setColor(obj_message, color);
        }
    }
}

void uGUIBase::cScrollList::setListPos(bool isImmediate) {
    if (mpVCtrl != nullptr) {
        setListPos(static_cast<u32>(mpVCtrl->getCurrentPos()), isImmediate);
    } else {
        setListPos(0u, isImmediate);
    }
}

bool uGUIBase::cScrollList::update(f32 delta_time) {
    const bool isExecuteCtrl = mIsExecuteCtrl;
    mIsExecuteCtrl = false;
    mIsInputEvent = false;
    bool isUpdateFirst = mClearFirst;
    mClearFirst = false;
    if (mIsNoScrollNoCursor) {
        return false;
    }
    if (mIsFocusCursor) {
        updateCursor();
    }
    if (mIsAutoDispPointer && !isUpdateFirst) {
        cScrollListInfoBase* pInfo = getInfo(mListPos);
        if (pInfo != nullptr) {
            setupPointerPos(pInfo->mpItem);
        }
    }
    if (mIsAutoUpdateMouseOperation || isExecuteCtrl) {
        if (updateMouseOperation(delta_time)) {
            return true;
        }
    }
    if (updateScroll(delta_time)) {
        return true;
    }
    return false;
}

void uGUIBase::cReferenceUIPullDown::reqSE(uGUIBase::cReferenceUIPullDown::SE type) {
    if (type == SE_CLOSE) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 11u);
    } else {
        if (type == SE_OPEN) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 6u);
        }
    }
}

void uGUIBase::cReferenceUIPullDown::deleteMsgList() {
    mMsgArray.deleteAll(true);
    mCursorIdx = 0;
    updateScrollList(0);
    udjustCursor(true);
}

void uGUIBase::cReferenceUIPullDown::close(bool isAnim) {
    if (isAnim) {
        if (mState != STATE_NONE) {
            mState = STATE_CLOSE_INIT;
        }
    } else {
        if (mState != STATE_NONE) {
            mState = STATE_NONE;
            mMovePos.mPos.x = mEndPos;
            mMovePos.mPos.y = 0.0f;
            mMovePos.mTimer = 0.0f;
            if (mData.mpINST_Null_pull_scroll != nullptr) {
                mData.mpINST_Null_pull_scroll->setPositionY(mEndPos);
            }
        }
    }
}

void uGUIBase::cReferenceUIPullDown::updateString(uGUIBase::cReferenceUIPullDown::cData* pData, u32 curIdx) {
    if (pData == nullptr) {
        return;
    }
    cGUIObjMessage* const obj_msg = pData->mpMsg;
    if (obj_msg == nullptr) {
        return;
    }
    if (curIdx < mMsgArray.mLength) {
        cMsg* const pMsg = static_cast<cMsg*>(mMsgArray.getBuffer()[static_cast<int>(curIdx)]);
        if (pMsg != nullptr) {
            if (pMsg->mIsAnalyze) {
                obj_msg->mMsgAttr = obj_msg->mMsgAttr | 8u;
            } else {
                obj_msg->mMsgAttr = obj_msg->mMsgAttr & 0xFFFFFFF7u;
            }
            obj_msg->setColor(pMsg->mColor);
            if (mpUnit != nullptr) {
                mpUnit->setObjectMessage(static_cast<cGUIObject*>(obj_msg), pMsg->mStr.ptr(), 0u, false);
            }
        }
    }
}

void uGUIBase::cReferenceUIPullDown::changeTitleText(u32 idx) {
    if (idx < mMsgArray.mLength) {
        mCursorIdx = static_cast<s32>(idx);
        setTitleText(static_cast<const cMsg*>(mMsgArray.getBuffer()[static_cast<int>(idx)]));
    }
}

u32 uGUIBase::cReferenceUIPullDown::addMouseTouchList(cControl* pOwner, s32 pos, s32 vol, bool autoErase) {
    if (pOwner != nullptr) {
        if (mData.mpOBJ_msg_pulldown_mouseover != nullptr) {
            if (autoErase) {
                if (vol > -1) {
                    pOwner->eraseMouseTouchListPosVol(pos, vol);
                } else {
                    pOwner->eraseMouseTouchList(pos);
                }
            }
            return pOwner->addMouseTouchList(static_cast<cGUIInstance*>(mData.mpINST_msg_pulldown), static_cast<cGUIObject*>(mData.mpOBJ_msg_pulldown_mouseover), pos, static_cast<cGUIObject*>(nullptr), 1u, 1u, vol);
        }
    }
    return 0xFFFFFFFF;
}

void uGUIBase::cReferenceUIPullDown::setForbid(bool bForbid, s32 sIdx) {
    mIsForbid = bForbid;
    if (sIdx > -1) {
        if (mScrList.mpVCtrl != nullptr) {
            mScrList.mpVCtrl->setCurrentPos(sIdx, false);
        }
        changeTitleText(static_cast<u32>(sIdx));
    }
}

bool uGUIBase::cReferenceUIPullDown::moveEvent() {
    if (mState == STATE_IDLE) {
        if (!mIsInputEvent && !mScrList.isInputEvent()) {
            return false;
        }
        if (mpUnit->mInputEventId <= 51u) {
            if (((0x2100000000000ul >> (mpUnit->mInputEventId & 63u)) & 1ul) == 0) {
                if (((0x8200000000000ul >> (mpUnit->mInputEventId & 63u)) & 1ul) != 0) {
                    mCancel = true;
                    mState = STATE_CLOSE_INIT;
                    return true;
                } else {
                    if (((0x4400000000000ul >> (mpUnit->mInputEventId & 63u)) & 1ul) != 0) {
                        mDecide = true;
                        mState = STATE_CLOSE_INIT;
                        if (mScrList.mpVCtrl != nullptr) {
                            if (mScrList.mpVCtrl->getCurrentPos() < static_cast<int>(mMsgArray.mLength)) {
                                changeTitleText(static_cast<u32>(mScrList.mpVCtrl->getCurrentPos()));
                            }
                        } else {
                            if (static_cast<int>(mMsgArray.mLength) > 0) {
                                changeTitleText(0u);
                            }
                        }
                        return true;
                    } else {
                        return false;
                    }
                }
            } else {
                if (mScrList.mpVCtrl != nullptr) {
                    mScrList.setListPos(static_cast<u32>(mScrList.mpVCtrl->getCurrentPos()), false);
                } else {
                    mScrList.setListPos(0u, false);
                }
                return true;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

void uGUIBase::cReferenceUIPullDown::setFocus(bool b) {
    if (mState == STATE_NONE) {
        mFocus = b;
        if (b) {
            setSequenceIdEx(mData.mpINST_msg_pulldown, !mIsForbid ? 4u : 0xF4241u);
        } else {
            setSequenceIdEx(mData.mpINST_msg_pulldown, !mIsForbid ? 1u : 7u);
        }
    }
}

void uGUIBase::cReferenceUIPullDown::setVisibleSize(s32 n) {
    mVisibleSize = n;
    mListSizeH = mCursor.mDistY * static_cast<float>(n);
    resetWindowSize();
    createDuplicate(static_cast<u32>(mVisibleSize));
    updateScrollList(mMsgArray.size());
    if (mData.mpINST_Null_pull_scroll == nullptr) {
        return;
    }
    mData.mpINST_Null_pull_scroll->setPositionY(mEndPos);
}

u32 uGUIBase::cScrollList::getDispIndex(uGUIBase::cScrollListItemBase* pItem) {
    if (mItemArray.mLength != 0) {
        u32 i = 0;
        do {
            if (pItem == mItemArray.getBuffer()[static_cast<int>(i)]) {
                return i;
            }
            i += 1u;
        } while (i < mItemArray.mLength);
    }
    return 0;
}

MtObject* uGUIBase::cReferenceUIPullDownSkill::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIPullDownSkill;
}

MtObject* uGUIBase::cReferenceUIPullDownSkill::cDataEx::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIPullDownSkill::cDataEx;
}

MtObject* uGUIBase::cReferenceUIPullDownSkill::cMsgEx::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIPullDownSkill::cMsgEx;
}

uGUIBase::cReferenceUIPullDownSkill::cReferenceUIPullDownSkill() {
    mVisibleSize = 10;
    memset(&mData, 0, sizeof(mData));
    mpMsgJp = nullptr;
    mSkillMode = true;
}

void uGUIBase::cReferenceUIPullDownSkill::setup(uGUIBase* pBase, cGUIInstance* pPulldown, cGUIInstance* pMaskPulldown, cGUIInstance* pWindow, cGUIInstance* pCursor, cGUIInstance* pMaskPulldownList, cGUIInstance* pMsgList, cGUIInstance* pNullPullScrollId, cGUIInstance* pNullScroll01Id, cGUIInstance* pScrbar, f32 uiWidth, s32 visibleSize) {
    cReferenceUIPullDown::setup(pBase, pPulldown, pMaskPulldown, pWindow, pCursor, pMaskPulldownList, pMsgList, pNullPullScrollId, pNullScroll01Id, pScrbar, uiWidth, visibleSize);
    cGUIObjMessage* pMes = static_cast<cGUIObjMessage*>(cReferenceUIPullDown::mData.mpINST_msg_pulldown->getObjectFromId(38));
    mNumText.setup(mpUnit, pMes);
    mpMsgJp = static_cast<cGUIObjMessage*>(cReferenceUIPullDown::mData.mpINST_msg_pulldown->getObjectFromId(39));
}

void uGUIBase::cReferenceUIPullDownSkill::addMessage(MT_CTSTR str, MT_CTSTR num) {
    cMsgEx* p = newMsg();
    if (p != nullptr) {
        p->mStr = str;
        p->mNum = num;
        mMsgArray.add(p);
        if (mMsgArray.length() == 1) {
            mTitleText = str;
            mNumText = num;
        }
    }
}

void uGUIBase::cReferenceUIPullDownSkill::updateString(uGUIBase::cReferenceUIPullDown::cData* pData, u32 curIdx) {
    if (curIdx >= mMsgArray.length() || pData == nullptr) {
        return;
    }
    cDataEx* pDataEx;
    kindCast(pDataEx, pData);
    if (pDataEx == nullptr) {
        return;
    }
    cMsgEx* pMsg;
    kindCast(pMsg, mMsgArray[curIdx]);
    if (pMsg == nullptr) {
        return;
    }
    const bool isJp = pMsg->mNum.length() != 0;
    setObjectMessage(pDataEx->mpMsg, pMsg->mStr, 0, false);
    setObjectMessage(pDataEx->mpMsgNum, isJp ? pMsg->mNum : "", 0, false);
    setObjectMessage(pDataEx->mpMsgJp, isJp ? "JP" : "", 0, false);
}

void uGUIBase::cReferenceUIPullDownSkill::changeTitleText(u32 idx) {
    if (idx < mMsgArray.mLength) {
        cMsgEx* pMsg = static_cast<cMsgEx*>(mMsgArray.getBuffer()[static_cast<int>(idx)]);
        if (pMsg != nullptr) {
            const MtDTI& t0 = pMsg->getDTI();
            MT_CTSTR v0_1 = uGUIBase::cReferenceUIPullDownSkill::cMsgEx::DTI.mName;
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_1 == v0_0->mName) {
                    mCursorIdx = static_cast<s32>(idx);
                    this->uGUIBase::cReferenceUIPullDownSkill::changeTitleText(pMsg->mStr.ptr(), pMsg->mNum.ptr());
                    return;
                } else {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

void uGUIBase::cReferenceUIPullDownSkill::changeTitleText(MT_CTSTR title, MT_CTSTR num) {
    const bool isJp = num != nullptr && num[0] != 0;
    mTitleText = title;
    mNumText = isJp ? num : "";
    cSupportBase::setObjectMessage(mpMsgJp, isJp ? "JP" : "", 0, false);
}

__attribute__((weak)) void uGUIBase::cReferenceUIPullDownSkill::cDataEx::setup(uGUIBase::cReferenceUIPullDown* pPar, cGUIInstance* pInstance) {
    DDON_STUB("uGUIBase::cReferenceUIPullDownSkill::cDataEx::setup")
    /* stub */
}

MtObject* uGUIBase::cReferenceUISimpleBtn::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUISimpleBtn;
}

uGUIBase::cReferenceUISimpleBtn::cReferenceUISimpleBtn() {
    mDisablefocusNo = 0;
    mUseDisableFocus = false;
    memset(static_cast<void*>(&mpMsg), 0, 266ul);
}

void uGUIBase::cReferenceUISimpleBtn::setup(uGUIBase* pBase, u32 instID, u32 ptrObjID, u32 msgObjID, MT_CTSTR pMsg) {
    mpUnit = pBase;
    if (pBase == nullptr) {
        return;
    }
    
    registerThis();
    if (mpUnit != nullptr) {
        mpInstance = static_cast<cGUIInstAnimation*>(mpUnit->getInstance(instID, false));
    }
    
    if (mpInstance != nullptr && ptrObjID != 0u) {
        mpObjNullPointer = mpUnit != nullptr && mpInstance->getRootObject() != nullptr
            ? mpInstance->getRootObject()->getObjectFromId(ptrObjID)
            : nullptr;
    }
    
    snprintf(mMsg, 255ul, "%s", pMsg);
    if (mpMsg != nullptr && mpUnit != nullptr) {
        mpUnit->setObjectMessage(mpMsg, mMsg, 0u, false);
    }
    
    if (mpInstance != nullptr && msgObjID != 0u) {
        mpMsg = static_cast<cGUIObjMessage*>(
            mpUnit != nullptr && mpInstance->getRootObject() != nullptr
                ? mpInstance->getRootObject()->getObjectFromId(msgObjID)
                : nullptr);
        if (mpUnit != nullptr) {
            mpUnit->setObjectMessage(mpMsg, mMsg, 0u, false);
        }
    }
}

void uGUIBase::cReferenceUISimpleBtn::setFocus(bool b) {
    mFocus = b;
    if (!mDisable) {
        const u32 t1 = b ? 4 : 1;
        if (mpUnit != nullptr) {
            setSequenceId(mpInstance, t1, false);
        }
    } else if (mUseDisableFocus) {
        const u32 t2 = b ? mDisablefocusNo : 7;
        if (mpUnit != nullptr) {
            setSequenceId(mpInstance, t2, false);
        }
    } else {
        if (mpUnit != nullptr) {
            setSequenceId(mpInstance, 7, false);
        }
    }
}

bool uGUIBase::cReferenceUISimpleBtn::isFocus() {
    return mFocus;
}

MtVector2 uGUIBase::cReferenceUISimpleBtn::getPointerPos() {
    if (mpObjNullPointer != nullptr) {
        return mpUnit->getObjectScreenPos(mpObjNullPointer, MtVector3::Zero) + MtVector2(0.0f, 8.0f);
    }
    if (mpUnit != nullptr) {
        return uGUIBase::getInstanceScreenPos(mpInstance, mpUnit->mPos) + MtVector2(0.0f, 8.0f);
    }
    return MtVector2::Zero;
}

MtObject* uGUIBase::cReferenceUIEditBtn::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIEditBtn;
}

uGUIBase::cReferenceUIEditBtn::cReferenceUIEditBtn() {
    mFocus = false;
    mDisable = false;
}

void uGUIBase::cReferenceUIEditBtn::setup(uGUIBase* pBase, u32 instID) {
    mpUnit = pBase;
    if (pBase == nullptr) {
        return;
    }
    registerThis();
    applyInstance(mpInstance, instID);
    applyCast(mpObjNullPointer, getObjectFromId(mpInstance, 17));
    setObjectMessageFromId(instID, 4, static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 26), 0, false);
}

void uGUIBase::cReferenceUIEditBtn::setFocus(bool b) {
    if (!mDisable) {
        mFocus = b;
        if (mpUnit != nullptr) {
            cGUIInstAnimation* v0_3 = mpInstance;
            if (v0_3 != nullptr) {
                const MtDTI& t0 = v0_3->getDTI();
                MT_CTSTR v0_1 = cGUIInstAnimation::DTI.mName;
                for (const MtDTI* v0_0 = &t0;;) {
                    if (v0_1 != v0_0->mName) {
                        if (v0_0->mpParent != nullptr) {
                            v0_0 = v0_0->mpParent;
                        } else {
                            break;
                        }
                    } else {
                        v0_3->setSequenceId(1u);
                        break;
                    }
                }
                const MtDTI& t2 = v0_3->getDTI();
                MT_CTSTR v2_1 = cGUIInstAnimation::DTI.mName;
                for (const MtDTI* v2_0 = &t2;;) {
                    if (v2_1 == v2_0->mName) {
                        v0_3->setSequenceId(static_cast<u32>((b * 3) + 1));
                        return;
                    } else {
                        if (v2_0->mpParent != nullptr) {
                            v2_0 = v2_0->mpParent;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
}

bool uGUIBase::cReferenceUIEditBtn::isFocus() {
    return mFocus;
}

__attribute__((weak)) void uGUIBase::cReferenceUIEditBtn::disable(bool b) {
    DDON_STUB("uGUIBase::cReferenceUIEditBtn::disable")
    /* stub */
}

MtObject* uGUIBase::cReferenceUICheckList::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUICheckList;
}

uGUIBase::cReferenceUICheckList::cReferenceUICheckList() {
    memset(&mData, 0, sizeof(mData));
    mListArray.setAutoDelete(true);
    mCtrlFocus = 0u;
    mCtrlFocusOld = 0u;
    mpHCtrl = nullptr;
    mpMtxCtrl = nullptr;
    mpCtrl = nullptr;
    mCheckboxID = 0u;
    mMsgCheckID = 0u;
    mCheckBoxNum = 0u;
    mMaxCheckNum = 0xffffffffu;
    mNeedCheckNum = 1u;
    mResult = RESULT_BUSY;
    u32 checklist_window_ObjectIdTable2[11] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
    setTblWindow(checklist_window_ObjectIdTable2);
    mWindowDefaultPos = MtFloat2::Zero;
    mWindowFrameDefaultPos = MtFloat2::Zero;
    mTitleDefaultPos = MtFloat2::Zero;
    mButtonDefaultPos = MtFloat2::Zero;
    mCancelButtonDefaultPos = MtFloat2::Zero;
    mIsVisible = true;
}

__attribute__((weak)) void uGUIBase::cReferenceUICheckList::setup(uGUIBase* pBase, s32 num, s32 col, u32 topNullID, u32 nullCheckboxID, u32 checkboxID, u32 msg_checkID, u32 msg_titleID, u32 windowID, u32 window_frameID, u32 msg_btnID, u32 msg_cancel_btnID) {
    DDON_STUB("uGUIBase::cReferenceUICheckList::setup")
    /* stub */
}

__attribute__((weak)) void uGUIBase::cReferenceUICheckList::addFactor(MT_CTSTR str, s32 posX, s32 posY) {
    DDON_STUB("uGUIBase::cReferenceUICheckList::addFactor")
    /* stub */
}

u32 uGUIBase::evCtrlcReferenceUICheckListCancel(cControl::Message* msg) {
    if (msg != nullptr) {
        if (msg->pSender != nullptr) {
            if (msg->pData != nullptr) {
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(msg->pData) + 1244) = 2;
                msg->changeSE = 5;
                mInputEventId = 57;
                return 1;
            }
        }
    }
    return 0;
}

u32 uGUIBase::evCtrlcReferenceUICheckListMove(cControl::Message* msg) {
    if (msg == nullptr || msg->pSender == nullptr || msg->pData == nullptr) {
        return 0;
    }
    cReferenceUICheckList* pCheckList = static_cast<cReferenceUICheckList*>(msg->pData);
    if (pCheckList->mpMtxCtrl == nullptr || pCheckList->mpHCtrl == nullptr) {
        return 0;
    }
    const u32 focus_old = pCheckList->mCtrlFocus;
    switch (msg->reason) {
        case nGUIExt::TRG_UP:
            switch (focus_old) {
                case cReferenceUICheckList::CF_CHECKLIST:
                    if (pCheckList->mpMtxCtrl->getCurrentRow() <= 0) {
                        pCheckList->mCtrlFocus = cReferenceUICheckList::CF_BUTTON;
                    }
                    break;
                case cReferenceUICheckList::CF_BUTTON:
                {
                    pCheckList->mCtrlFocus = cReferenceUICheckList::CF_CHECKLIST;
                    const s32 current_column = pCheckList->mpMtxCtrl->getCurrentColumn();
                    const s32 row_of_column = pCheckList->mpMtxCtrl->getRowOfColumn(current_column);
                    const s32 last_row = row_of_column - 1;
                    pCheckList->mpMtxCtrl->setCurrentRow(last_row);
                    break;
                }
            }
            break;
        case nGUIExt::TRG_DOWN:
            switch (focus_old) {
                case cReferenceUICheckList::CF_CHECKLIST:
                {
                    const s32 current_row = pCheckList->mpMtxCtrl->getCurrentRow();
                    const s32 current_column = pCheckList->mpMtxCtrl->getCurrentColumn();
                    const s32 row_of_column = pCheckList->mpMtxCtrl->getRowOfColumn(current_column);
                    const s32 last_row = row_of_column - 1;
                    if (current_row >= last_row) {
                        pCheckList->mCtrlFocus = cReferenceUICheckList::CF_BUTTON;
                    }
                    break;
                }
                case cReferenceUICheckList::CF_BUTTON:
                    pCheckList->mCtrlFocus = cReferenceUICheckList::CF_CHECKLIST;
                    pCheckList->mpMtxCtrl->setCurrentRow(0);
                    break;
            }
            break;
    }
    if (pCheckList->mCtrlFocus != focus_old) {
        msg->changeSE = 2;
        setInputEvent(INPUTEVENT_DUMMY);
    }
    return 0;
}

u32 uGUIBase::evCtrlcReferenceUICheckListMtxDecide(cControl::Message* msg) {
    if (msg == nullptr) {
        return 0;
    }
    if (msg->pSender == nullptr) {
        return 0;
    }
    cReferenceUICheckList* pCheckList = static_cast<cReferenceUICheckList*>(msg->pData);
    if (pCheckList == nullptr) {
        return 0;
    }
    const u32 current = pCheckList->mpMtxCtrl != nullptr ? pCheckList->mpMtxCtrl->getCurrentPos() : 0;
    if (current >= pCheckList->mListArray.length()) {
        return 0;
    }
    cReferenceUICheckList::cList* p = pCheckList->mListArray[current];
    if (p == nullptr) {
        return 0;
    }
    if (p->mIsLock) {
        if (p->mpMsgAnnounceLock != nullptr) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(p->mpMsgAnnounceLock, 1, nullptr, nullptr, 0, 0, true);
        }
        return 0;
    }
    if (pCheckList->mFlag.check(cReferenceUICheckList::FLAG_MODE_SINGLE)) {
        pCheckList->initAllCheck();
    }
    if (!p->mCheckbox.isCheck() && pCheckList->getCheckNum() >= pCheckList->mMaxCheckNum) {
        const MT_CTSTR error_text = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonDialog(), 0x167);
        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(error_text, 1, nullptr, nullptr, 0, 0, true);
        msg->changeSE = 0x14;
        setInputEvent(uGUIBase::INPUTEVENT_DUMMY);
        return 0;
    }
    p->mCheckbox.reverseCheck();
    if (pCheckList->mFlag.check(cReferenceUICheckList::FLAG_MODE_SINGLE)) {
        if (pCheckList->mpHCtrl != nullptr) {
            pCheckList->mpHCtrl->setCurrentPos(0, false);
        }
        pCheckList->mCtrlFocus = cReferenceUICheckList::CF_BUTTON;
    }
    msg->changeSE = 4;
    setInputEvent(uGUIBase::INPUTEVENT_DUMMY);
    return 1;
}

static auto ddon_emit_0x01adbcc0 __attribute__((used)) = &uGUIBase::evCtrlDummy;

u32 uGUIBase::evCtrlcReferenceUICheckListMtxClick(cControl::Message* msg) {
    if (msg != nullptr) {
        cReferenceUICheckList* pCheckList = static_cast<cReferenceUICheckList*>(msg->pData);
        if (pCheckList != nullptr) {
            pCheckList->mCtrlFocus = 0;
            pCheckList->updateDisp();
            return evCtrlcReferenceUICheckListMtxDecide(msg);
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

u32 uGUIBase::evCtrlcReferenceUICheckListHListDecide(cControl::Message* msg) {
    u32 ret = 0;
    if (msg != nullptr && msg->pSender != nullptr && msg->pData != nullptr) {
        cReferenceUICheckList* pCheckList = static_cast<cReferenceUICheckList*>(msg->pData);
        const s32 button_id = pCheckList->mpHCtrl != nullptr ? pCheckList->mpHCtrl->getCurrentPos() : cReferenceUICheckList::BUTTON_ID_DECIDE;
        switch (button_id) {
        case cReferenceUICheckList::BUTTON_ID_CANCEL:
            ret = evCtrlcReferenceUICheckListCancel(msg);
            break;
        case cReferenceUICheckList::BUTTON_ID_DECIDE:
            if (pCheckList->mButton.isFocus()) {
                u32 num = 0;
                for (u32 i = 0; i != pCheckList->mCheckBoxNum; i++) {
                    cReferenceUICheckList::cList* p = pCheckList->mListArray[i];
                    if (p != nullptr) {
                        num += p->mCheckbox.mCheck;
                    }
                }
                if (num >= pCheckList->mNeedCheckNum) {
                    pCheckList->mResult = cReferenceUICheckList::RESULT_DECIDED;
                    msg->changeSE = 4;
                    setInputEvent(56);
                    ret = 1;
                }
            }
            break;
        default:
            break;
        }
    }
    return ret;
}

u32 uGUIBase::evCtrlcReferenceUICheckListHListClick(cControl::Message* msg) {
    if (msg == nullptr) {
        return 0;
    }
    if (msg->pData == nullptr) {
        return 0;
    }
    cReferenceUICheckList* pCheckList = static_cast<cReferenceUICheckList*>(msg->pData);
    pCheckList->mCtrlFocus = cReferenceUICheckList::CF_BUTTON;
    pCheckList->updateDisp();
    return evCtrlcReferenceUICheckListHListDecide(msg);
}

void uGUIBase::cReferenceUICheckList::updateWindow() {
    mListSize.h = mCheckBoxNum / mListSize.w + (mCheckBoxNum % mListSize.w != 0 ? 1 : 0);
    updateWindowSize();
    f32 fRate = mWindow.getDefaultCenterSize().w != 0.0f ? mWindow.getCenterSize().w / mWindow.getDefaultCenterSize().w : 1.0f;
    if (mData.mpObjNullWndwLineTop != nullptr) {
        mData.mpObjNullWndwLineTop->setScaleX(fRate);
    }
    if (mData.mpObjNullWndwLineBottom != nullptr) {
        mData.mpObjNullWndwLineBottom->setScaleX(fRate);
    }
    if (mData.mpObjNullWndwFrmLineTop != nullptr) {
        mData.mpObjNullWndwFrmLineTop->setScaleX(fRate);
    }
    if (mpMtxCtrl != nullptr) {
        mpMtxCtrl->resetItemNum(mCheckBoxNum, mListSize.w, nullptr, mpMtxCtrl->getCurrentPos(), 0);
    }
}

void uGUIBase::cReferenceUICheckList::execute() {
    if (cGUIUtility::isExecute(mData.mpINST_Null) && mData.mpINST_Null->isVisible()) {
        if (mCtrlFocus == mCtrlFocusOld) {
            if (mpCtrl != nullptr) {
                mpCtrl->execute();
            }
            if (mpMtxCtrl != nullptr) {
                if (mCtrlFocus == mCtrlFocusOld && mCtrlFocus == CF_CHECKLIST) {
                    mpMtxCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
                } else {
                    mpMtxCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
                }
                mpMtxCtrl->execute();
            }
            if (mpHCtrl != nullptr) {
                if (mCtrlFocus == mCtrlFocusOld && mCtrlFocus == CF_BUTTON) {
                    mpHCtrl->clrCtrlF(cControl::CTRLF_DISABLEKEY);
                } else {
                    mpHCtrl->orCtrlF(cControl::CTRLF_DISABLEKEY);
                }
                mpHCtrl->execute();
            }
            if (sInputManager::getInstance()->getCustomKeyTrigger(nKeyCustom::KEY_CUSTOM_UI_START, 0)) {
                mCtrlFocus = CF_BUTTON;
                if (mpHCtrl != nullptr) {
                    mpHCtrl->setCurrentPos(0, false);
                }
                return;
            }
        }
        mCtrlFocusOld = mCtrlFocus;
    }
}

void uGUIBase::cReferenceUICheckList::update() {
    if (mResult <= 1) {
        mResult = 0;
    }
    if (mData.mpINST_Null && (mData.mpINST_Null->mAttr & 8u) != 0) {
        if (mFlag.check(2)) {
            mFlag.off(2);
            mData.mpINST_Null->setVisible(false);
            return;
        }
        mData.mpINST_Null->setVisible(mIsVisible);
        if (mData.mpINST_Null && (mData.mpINST_Null->mAttr & 1u) != 0) {
            if (mResult <= 1) {
                mResult = 1;
            }
            updateDisp();
        }
    }
}

void uGUIBase::cReferenceUICheckList::updateDisp() {
    mButton.setEnable(getCheckNum() >= mNeedCheckNum);
    if (mCtrlFocus == 0) {
        mButton.setFocus(false);
        mCancelButton.setFocus(false);
    } else if (mCtrlFocus == 1) {
        if (mpHCtrl == nullptr || mpHCtrl->getCurrentPos() == 0) {
            mButton.setFocus(true);
            mCancelButton.setFocus(false);
        } else {
            mButton.setFocus(false);
            mCancelButton.setFocus(true);
        }
    }
    mButton.update();
    mCancelButton.update();
    const u32 matrix_num = mpMtxCtrl != nullptr ? mpMtxCtrl->getItemNum() : 0;
    const u32 matrix_select = mpMtxCtrl != nullptr ? mpMtxCtrl->getCurrentPos() : 0;
    for (u32 i = 0; i < mCheckBoxNum; i++) {
        if (i < matrix_num) {
            cList* p = mListArray[i];
            if (p != nullptr) {
                p->mCheckbox.setFocus(mCtrlFocus == 0 && matrix_select == i);
                p->mCheckbox.update();
            }
        }
    }
}

void uGUIBase::cReferenceUICheckList::setMessage(MT_CTSTR str, s32 idx) {
    if (idx < static_cast<s32>(mListArray.size())) {
        cList* p = static_cast<cList*>(mListArray.getBuffer()[idx]);
        if (p != nullptr) {
            uGUIBase* pUnit = mpUnit;
            if (pUnit != nullptr) {
                cGUIObjMessage* pObjMsg = p->mpOBJ_msg_check_m_keyword;
                if (pObjMsg != nullptr) {
                    cGUIUtility::setSizeX(pObjMsg, 1024.0f);
                    pUnit->setObjectMessage(pObjMsg, str, 0u, false);
                    cGUIUtility::setSizeX(pObjMsg, cGUIUtility::getMsgWidth(pObjMsg));
                }
            }
            cGUIUtility::setSizeX(p->mpOBJ_msg_check_mouseover, cGUIUtility::getMsgWidth(p->mpOBJ_msg_check_m_keyword));
        }
    }
}

void uGUIBase::cReferenceUICheckList::setCheck(s32 idx, bool b) {
    if (idx < static_cast<int>(mListArray.mLength)) {
        if (mListArray.getBuffer()[idx] != nullptr) {
            if (!static_cast<cList*>(mListArray.getBuffer()[idx])->mCheckbox.mIsForbid) {
                static_cast<cList*>(mListArray.getBuffer()[idx])->mCheckbox.mCheck = b;
                static_cast<cList*>(mListArray.getBuffer()[idx])->mCheckbox._update();
            }
        }
    }
}

bool uGUIBase::cReferenceUICheckList::isCheck(s32 idx) {
    if (idx < static_cast<int>(mListArray.mLength)) {
        if (mListArray.getBuffer()[idx] != nullptr) {
            return static_cast<cList*>(mListArray.getBuffer()[idx])->mCheckbox.mCheck;
        }
    }
    return false;
}

void uGUIBase::cReferenceUICheckList::initAllCheck() {
    u32 i = 0;
    if (mListArray.size() != 0) {
        do {
            if (mListArray.getBuffer()[static_cast<int>(i)] != nullptr) {
                if (!static_cast<cList*>(mListArray.getBuffer()[static_cast<int>(i)])->mCheckbox.mIsForbid) {
                    static_cast<cList*>(mListArray.getBuffer()[static_cast<int>(i)])->mCheckbox.mCheck = false;
                    static_cast<cList*>(mListArray.getBuffer()[static_cast<int>(i)])->mCheckbox._update();
                }
            }
            i += 1u;
        } while (i < mListArray.size());
    }
}

void uGUIBase::cReferenceUICheckList::setCheckBoxNum(u32 num, bool bResetCtrl) {
    mCheckBoxNum = num;
    updateWindow();
    if (!bResetCtrl) {
        return;
    }
    if (mpMtxCtrl != nullptr) {
        mpMtxCtrl->setCurrentPos(0, false);
    }
    if (mpHCtrl == nullptr) {
        return;
    }
    mpHCtrl->setCurrentPos(0, false);
}

void uGUIBase::cReferenceUICheckList::setVisible(bool b) {
    mIsVisible = b;
    if (mData.mpINST_Null == nullptr) {
        return;
    }
    mData.mpINST_Null->setVisible(b);
}

bool uGUIBase::cReferenceUICheckList::isVisible() {
    if (mData.mpINST_Null != nullptr) {
        return static_cast<bool>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mData.mpINST_Null) + 88)) & 1);
    } else {
        return false;
    }
}

void uGUIBase::cReferenceUICheckList::setLock(u32 uIdx, bool bLock, MT_CTSTR pMsgAnnounceLock) {
    if (uIdx >= mListArray.length()) {
        return;
    }
    mListArray[uIdx]->mIsLock = bLock;
    mListArray[uIdx]->mpMsgAnnounceLock = pMsgAnnounceLock;
}

MtSizeF uGUIBase::cReferenceUICheckList::calcWindowSize(f32 totalWidth, f32 rowHeight, s32 rowNum, MtFloat2& outWindowFrameOffset, MtFloat2& outTitleOffset, MtFloat2& outCheckboxOffset, MtFloat2& outButtonOffset) {
    MtSizeF window_size;
    const MtSizeF default_window_size(mWindow.getDefaultWindowSize());
    const f32 window_x = cGUIUtility::getPosX(mData.mpINST_window);
    const f32 window_margin_l = default_window_size.w * 0.5f - window_x;
    const f32 checkbox_x = cGUIUtility::getPosX(mData.mpINST_Null_checkbox);
    const f32 checkbox_width = cGUIUtility::getSize(mData.mpOBJ_checkbox_box).x;
    const f32 checkbox_margin_l = window_margin_l + checkbox_x - checkbox_width * 0.5f;
    const f32 window_size_h_plus = (rowNum - 1) * rowHeight;
    window_size.w = checkbox_margin_l * 2.0f + totalWidth;
    window_size.h = window_size_h_plus + default_window_size.h;
    const f32 window_size_w_plus = window_size.w - default_window_size.w;
    outWindowFrameOffset = MtFloat2(window_size_w_plus * 0.5f, 0.0f);
    outTitleOffset = MtFloat2::Zero;
    outCheckboxOffset = MtFloat2::Zero;
    outButtonOffset = MtFloat2(window_size_w_plus * 0.5f, window_size_h_plus);
    return window_size;
}

MtSize uGUIBase::cAdjustableWindow::getDefaultWindowSize() const {
    MtSize size;
    size.w = getSize(CELL_LT).w + mDefaultCenterSize.w + getSize(CELL_RT).w;
    size.h = getSize(CELL_LT).h + mDefaultCenterSize.h + getSize(CELL_LB).h;
    return size;
}

void uGUIBase::cReferenceUICheckList::setWindowSize(uGUIBase::cAdjustableWindow& window, const MtSize& windowSize) {
    MtSize size_diff = windowSize - window.getDefaultWindowSize();
    window.setWindowSizeDefaultPlus(cAdjustableWindow::CELL_LT, size_diff, MtFloat2::Zero, cAdjustableWindow::CELL_CC);
}

void uGUIBase::cReferenceUICheckList::updateWindowSize() {
    const f32 col_intarval = 30.0f;
    const f32 row_height = 24.0f;
    const f32 checkbox_width = cGUIUtility::getSize(mData.mpOBJ_checkbox_box).x;
    const f32 message_x = cGUIUtility::getPosX(mData.mpINST_msg_check);
    f32 width = 0.0f;
    for (s32 col = 0; col < mListSize.w; col++) {
        f32 col_width = 0.0f;
        if (col > 0) {
            width += col_intarval;
        }
        for (s32 row = 0; row < mListSize.h; row++) {
            const s32 list_index = row * mListSize.w + col;
            if (list_index < static_cast<s32>(mListArray.size())) {
                cList* const list = mListArray[list_index];
                if (list != nullptr) {
                    const f32 message_width = cGUIUtility::getMsgWidth(list->mpOBJ_msg_check_m_keyword);
                    const f32 total_width = message_x + checkbox_width * 0.5f + message_width;
                    col_width = col_width < total_width ? total_width : col_width;
                    list->mOffset.x = width;
                    list->mOffset.y = row * row_height;
                }
            }
        }
        width += col_width;
    }
    const f32 title_message_width = cGUIUtility::getMsgWidth(mData.mpTitleMsg);
    width = width < title_message_width ? title_message_width : width;
    const f32 button_ok_l = mButtonDefaultPos.x;
    const f32 button_ok_r = button_ok_l + mButton.getWidth();
    const f32 button_cancel_l = mCancelButtonDefaultPos.x;
    const f32 button_cancel_r = button_cancel_l + mCancelButton.getWidth();
    const f32 button_l = button_ok_l < button_cancel_l ? button_ok_l : button_cancel_l;
    const f32 button_r = button_ok_r > button_cancel_r ? button_ok_r : button_cancel_r;
    const f32 button_width = button_r - button_l;
    width = width < button_width ? button_width : width;
    MtFloat2 window_frame_offset;
    MtFloat2 title_offset;
    MtFloat2 checkbox_offset;
    MtFloat2 button_offset;
    const MtSizeF window_size = calcWindowSize(width, row_height, mListSize.h, window_frame_offset, title_offset, checkbox_offset, button_offset);
    setWindowSize(mWindow, MtSize(window_size));
    cGUIUtility::setPosX(mData.mpINST_window_frame, mWindowFrameDefaultPos.x + window_frame_offset.x);
    cGUIUtility::setPosY(mData.mpINST_window_frame, mWindowFrameDefaultPos.y + window_frame_offset.y);
    cGUIUtility::setPosX(mData.mpINST_msg_title, mTitleDefaultPos.x + title_offset.x);
    cGUIUtility::setPosY(mData.mpINST_msg_title, mTitleDefaultPos.y + title_offset.y);
    for (u32 i = 0; i < mListArray.length(); i++) {
        cList* pList = mListArray[i];
        if (pList != nullptr) {
            const bool is_visible = i < mCheckBoxNum;
            pList->mInst.setVisible(is_visible);
            pList->mInst.setExecute(is_visible);
            if (is_visible) {
                pList->mInst.setRefPositionX(pList->mOffset.x + checkbox_offset.x);
                pList->mInst.setRefPositionY(pList->mOffset.y + checkbox_offset.y);
            }
        }
    }
    mButton.setPositionX(mButtonDefaultPos.x + button_offset.x);
    mButton.setPositionY(mButtonDefaultPos.y + button_offset.y);
    mCancelButton.setPositionX(mCancelButtonDefaultPos.x + button_offset.x);
    mCancelButton.setPositionY(mCancelButtonDefaultPos.y + button_offset.y);
}

MtObject* uGUIBase::cReferenceUICheckListForClan::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUICheckListForClan;
}

uGUIBase::cReferenceUICheckListForClan::cReferenceUICheckListForClan() : mMottoMsgs(), mDayHourMsgs(), mFeatureMsgs() {
    mForm = FORM_NONE;
    mPage = 0;
}

void uGUIBase::cReferenceUICheckListForClan::init(s32 enableNum, s32 max) {
    initAllCheck();
    setCheckBoxNum(enableNum, true);
    setMaxCheckNum(max);
    setMoveDecide(false);
    initCtrlPos(0);
    setModeSingle(false);
    setWait(true);
    setNeedCheckNum(1);
    if (mpMtxCtrl != nullptr) {
        mpMtxCtrl->clearMouseTouchList();
        for (u32 i = 0; i < mCheckBoxNum; i++) {
            cList* const pList = mListArray[i];
            if (pList != nullptr) {
                pList->mCheckbox.addMouseTouchListDefault(mpMtxCtrl, i, 0);
            }
        }
    }
}

__attribute__((weak)) void uGUIBase::cReferenceUICheckListForClan::setForm(uGUIBase::cReferenceUICheckListForClan::FORM form, u32& param, u32 page, bool isForSearch) {
    DDON_STUB("uGUIBase::cReferenceUICheckListForClan::setForm")
    /* stub */
}

void uGUIBase::cReferenceUICheckListForClan::setForm(uGUIBase::cReferenceUICheckListForClan::FORM form, CClanParam* pClanParam, u32 page, bool isForSearch) {
    if (pClanParam == nullptr) {
        return;
    }
    if (form != FORM_FEATURE) {
        if (form == FORM_TIME) {
            if (page == 1) {
                setForm(FORM_TIME, pClanParam->m_ClanUserParam.m_unActiveTime, 1u, isForSearch);
            } else {
                if (page == 0) {
                    setForm(FORM_TIME, pClanParam->m_ClanUserParam.m_unActiveDays, 0u, isForSearch);
                }
            }
        } else {
            if (form == FORM_MOTTO) {
                setForm(FORM_MOTTO, pClanParam->m_ClanUserParam.m_unMotto, page, isForSearch);
            }
        }
    } else {
        setForm(FORM_FEATURE, pClanParam->m_ClanUserParam.m_unCharacteristic, page, isForSearch);
    }
}

MtObject* uGUIBase::cReferenceUIClanEmblem::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIClanEmblem;
}

uGUIBase::cReferenceUIClanEmblem::cReferenceUIClanEmblem() : mMarkId(0), mBaseId(0) {
    memset(&mInst, 0, sizeof(mInst));
    mColorIds.fill(0);
}

void uGUIBase::cReferenceUIClanEmblem::setup(uGUIBase* pBase, cGUIInstance* pEmblembase, cGUIInstance* pFix_pattern, cGUIInstance* pEmblem, cGUIInstance* pEmblemframe) {
    mpUnit = pBase;
    if (mpUnit == nullptr) {
        return;
    }
    registerThis();
    kindCast<cGUIInstAnimation>(mpInstance, pEmblembase);
    kindCast<cGUIInstAnimation>(mInst.mpEmblembase, pEmblembase);
    kindCast<cGUIInstAnimation>(mInst.mpFix_pattern, pFix_pattern);
    kindCast<cGUIInstAnimation>(mInst.mpEmblem, pEmblem);
    kindCast<cGUIInstAnimation>(mInst.mpEmblemframe, pEmblemframe);
    applyObjectFromId(mDataObj.emblembase_back, mInst.mpEmblembase, 2);
    applyObjectFromId(mDataObj.fix_pattern_f_pattern, mInst.mpFix_pattern, 2);
    if (mInst.mpEmblem != nullptr) {
        cGUIObject* const obj_tex_ref = mInst.mpEmblem->getObjectFromId(6);
        mTexRefArcLoader.setup(obj_tex_ref);
    }
    mpObjNullPointer = getObjectFromId(pEmblembase, 6);
}

void uGUIBase::cReferenceUIClanEmblem::updateArcLoader(f32 deltaTime) {
    mTexRefArcLoader.update(deltaTime);
}

void uGUIBase::cReferenceUIClanEmblem::setFocus(bool b) {
    if (mpUnit != nullptr) {
        cGUIInstAnimation* v0_3 = mInst.mpEmblemframe;
        if (v0_3 != nullptr) {
            const MtDTI& t0 = v0_3->getDTI();
            MT_CTSTR v0_1 = cGUIInstAnimation::DTI.mName;
            for (const MtDTI* v0_0 = &t0;;) {
                if (v0_1 != v0_0->mName) {
                    if (v0_0->mpParent != nullptr) {
                        v0_0 = v0_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    v0_3->setSequenceId(1u);
                    break;
                }
            }
            const MtDTI& t2 = v0_3->getDTI();
            MT_CTSTR v2_1 = cGUIInstAnimation::DTI.mName;
            for (const MtDTI* v2_0 = &t2;;) {
                if (v2_1 == v2_0->mName) {
                    v0_3->setSequenceId(static_cast<u32>((b * 3) + 1));
                    return;
                } else {
                    if (v2_0->mpParent != nullptr) {
                        v2_0 = v2_0->mpParent;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

bool uGUIBase::cReferenceUIClanEmblem::isFocus() {
    if (mInst.mpEmblemframe != nullptr) {
        return mInst.mpEmblemframe->getSequenceId() == 4;
    } else {
        return false;
    }
}

void uGUIBase::cReferenceUIClanEmblem::setEmblemBase(s32 emblemBaseId) {
    if (mBaseId == emblemBaseId) {
        return;
    }
    if (emblemBaseId > 0) {
        if (static_cast<sGUIExt*>(sGUI::getInstance())->getClanEmblemBaseNum() >= emblemBaseId) {
            if (mInst.mpFix_pattern != nullptr) {
                mInst.mpFix_pattern->setCurrentFrame(static_cast<float>(emblemBaseId - 1), true);
            }
            mBaseId = emblemBaseId;
        } else {
            if (mInst.mpFix_pattern != nullptr) {
                mInst.mpFix_pattern->setCurrentFrame(0.0f, true);
            }
            mBaseId = 0;
        }
    } else {
        if (mInst.mpFix_pattern != nullptr) {
            mInst.mpFix_pattern->setCurrentFrame(0.0f, true);
        }
        mBaseId = 0;
    }
}

__attribute__((weak)) void uGUIBase::cReferenceUIClanEmblem::setEmblemMark(s32 emblemMarkId) {
    DDON_STUB("uGUIBase::cReferenceUIClanEmblem::setEmblemMark")
    /* stub */
}

void uGUIBase::cReferenceUIClanEmblem::setVisible(uGUIBase::cReferenceUIClanEmblem::INST_TYPE instType, bool b) {
    cGUIInstAnimation* * v0_1;
    switch (instType) {
        case INST_TYPE_EMBLEM:
        {
            v0_1 = &mInst.mpEmblem;
            break;
        }
        case INST_TYPE_PATTERN:
        {
            v0_1 = &mInst.mpFix_pattern;
            break;
        }
        case INST_TYPE_BASE:
        {
            v0_1 = reinterpret_cast<cGUIInstAnimation* *>(&mInst);
            break;
        }
        case INST_TYPE_FRAME:
        {
            v0_1 = &mInst.mpEmblemframe;
            break;
        }
        default:
        {
            return;
        }
    }
    if ((*v0_1) != nullptr) {
        (*v0_1)->cGUIInstance::setVisible(b);
        return;
    }
}

void uGUIBase::cReferenceUIClanEmblem::setColor(uGUIBase::cReferenceUIClanEmblem::COLOR_TYPE colorType, s32 colorId) {
    if (static_cast<u32>(colorType) < COLOR_TYPE_NUM) {
        if (mColorIds[colorType] != colorId) {
            MtColor color = MtColor::White;
            if (colorId > 0 && colorId <= static_cast<sGUIExt*>(sGUI::getInstance())->getClanEmblemColorNum(getParentUnit())) {
                color = static_cast<sGUIExt*>(sGUI::getInstance())->getClanEmblemColor(getParentUnit(), colorId);
            } else {
                colorId = 0;
            }
            setColor(colorType, color);
            mColorIds[colorType] = colorId;
        }
    }
}

void uGUIBase::cReferenceUIClanEmblem::applyParam(const CClanParam& param) {
    setEmblemMark(param.m_ClanUserParam.m_ucEmblemMarkType);
    const u8 t0 = param.m_ClanUserParam.m_ucEmblemBaseType;
    if (static_cast<unsigned int>(t0) != static_cast<unsigned int>(mBaseId)) {
        if (t0 != 0) {
            if (static_cast<sGUIExt*>(sGUI::getInstance())->getClanEmblemBaseNum() >= static_cast<int>(t0)) {
                if (mInst.mpFix_pattern != nullptr) {
                    mInst.mpFix_pattern->setCurrentFrame(static_cast<float>(t0 - 1), true);
                }
                mBaseId = t0;
            } else {
                if (mInst.mpFix_pattern != nullptr) {
                    mInst.mpFix_pattern->setCurrentFrame(0.0f, true);
                }
                mBaseId = 0;
            }
        } else {
            if (mInst.mpFix_pattern != nullptr) {
                mInst.mpFix_pattern->setCurrentFrame(0.0f, true);
            }
            mBaseId = 0;
        }
    }
    setColor(COLOR_TYPE_MAIN, param.m_ClanUserParam.m_ucEmblemBaseMainColor);
    setColor(COLOR_TYPE_SUB, param.m_ClanUserParam.m_ucEmblemBaseSubColor);
}

void uGUIBase::cReferenceUIClanEmblem::applyParam(const nNet::stClanEmblem& emblem) {
    setEmblemMark(emblem.mark);
    const u8 t0 = emblem.base;
    if (static_cast<unsigned int>(t0) != static_cast<unsigned int>(mBaseId)) {
        if (t0 != 0) {
            if (static_cast<sGUIExt*>(sGUI::getInstance())->getClanEmblemBaseNum() >= static_cast<int>(t0)) {
                if (mInst.mpFix_pattern != nullptr) {
                    mInst.mpFix_pattern->setCurrentFrame(static_cast<float>(t0 - 1), true);
                }
                mBaseId = t0;
            } else {
                if (mInst.mpFix_pattern != nullptr) {
                    mInst.mpFix_pattern->setCurrentFrame(0.0f, true);
                }
                mBaseId = 0;
            }
        } else {
            if (mInst.mpFix_pattern != nullptr) {
                mInst.mpFix_pattern->setCurrentFrame(0.0f, true);
            }
            mBaseId = 0;
        }
    }
    setColor(COLOR_TYPE_MAIN, emblem.baseMainColor);
    setColor(COLOR_TYPE_SUB, emblem.baseSubColor);
}

MtObject* uGUIBase::cReferenceUINumBox::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUINumBox;
}

void* uGUIBase::cReferenceUINumBox::operator new(size_t sz, u32 align) {
    return uGUIBase::cReferenceUINumBox::getAllocator()->memAlloc(sz, align, uGUIBase::cReferenceUINumBox::DTI.getID());
}

uGUIBase::cReferenceUINumBox::cReferenceUINumBox() {
    memset(static_cast<void*>(&mpInstance), 0, 160ul);
    mIsEnable = true;
    mIsFocus = false;
    mIsUseComma = false;
    mIsChangeNum = false;
    mpCtrl = nullptr;
    mNumPlace = 0;
    mCWidth = 1.0f;
    mIsPushAllowR = false;
    mIsSetInputEvent = false;
    mIsPushAllowL = false;
    mPOfsWidth = 0.0f;
    mLRSize = 0.0f;
}

uGUIBase::cReferenceUINumBox::~cReferenceUINumBox() {
    static_cast<sGUIExt*>(sGUI::getInstance())->resetActiveNumBox(static_cast<void*>(this));
}

__attribute__((weak)) void uGUIBase::cReferenceUINumBox::setup(uGUIBase* pUnit, cGUIInstAnimation* pInst, s32 Min, s32 Max, s32 Num) {
    DDON_STUB("uGUIBase::cReferenceUINumBox::setup")
    /* stub */
}

u32 uGUIBase::cReferenceUINumBoxEvCtrlCursorRMove(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        void* t0 = pMsg->pData;
        if (t0 != nullptr) {
            if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 16)) != 0) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 272) = 1;
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 16)) + 2104) = 25;
                return 1;
            }
        }
        return 0;
    } else {
        return 0;
    }
}

u32 uGUIBase::cReferenceUINumBoxEvCtrlCursorLMove(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        void* t0 = pMsg->pData;
        if (t0 != nullptr) {
            if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 16)) != 0) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 272) = 1;
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 16)) + 2104) = 24;
                return 1;
            }
        }
        return 0;
    } else {
        return 0;
    }
}

u32 uGUIBase::cReferenceUINumBoxEvCtrlCursorUMove(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        void* t0 = pMsg->pData;
        if (t0 != nullptr) {
            if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 16)) != 0) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 272) = 1;
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 16)) + 2104) = 22;
                return 1;
            }
        }
        return 0;
    } else {
        return 0;
    }
}

u32 uGUIBase::cReferenceUINumBoxEvCtrlCursorDMove(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        void* t0 = pMsg->pData;
        if (t0 != nullptr) {
            if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 16)) != 0) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 272) = 1;
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 16)) + 2104) = 23;
                return 1;
            }
        }
        return 0;
    } else {
        return 0;
    }
}

u32 uGUIBase::cReferenceUINumBoxEvCtrlCursorCancel(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        void* t0 = pMsg->pData;
        if (t0 != nullptr) {
            if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 16)) != 0) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 272) = 1;
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 16)) + 2104) = 27;
                return 1;
            }
        }
        return 0;
    } else {
        return 0;
    }
}

u32 uGUIBase::cReferenceUINumBoxEvCtrlCursorDecide(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        void* t0 = pMsg->pData;
        if (t0 != nullptr) {
            if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 16)) != 0) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 272) = 1;
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 16)) + 2104) = 26;
                return 1;
            }
        }
        return 0;
    } else {
        return 0;
    }
}

u32 uGUIBase::cReferenceUINumBoxEvCtrlLClickOOMT(cControl::Message* pMsg) {
    if (pMsg != nullptr) {
        void* t0 = pMsg->pData;
        if (t0 != nullptr) {
            if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 16)) != 0) {
                *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(t0) + 272) = 1;
                *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t0) + 16)) + 2104) = 29;
                return 1;
            }
        }
        return 0;
    } else {
        return 0;
    }
}

u32 uGUIBase::cReferenceUINumBoxEvCtrlMouseWheel(cControl::Message* pMsg) {
    cControl* const sender = pMsg->pSender;
    if ((sender != nullptr && sender->mMouseExec.mIsOOMT) || pMsg->click_vol == cReferenceUINumBox::MOUSE_OVER_CENTER) {
        switch (pMsg->reason) {
            case nGUIExt::MOUSE_WHEEL_FORWARD:
                cReferenceUINumBoxEvCtrl(pMsg, INPUTEVENT_NUMBOX_MOUSE_WHEEL_FORWARD);
                break;
            case nGUIExt::MOUSE_WHEEL_BACK:
                cReferenceUINumBoxEvCtrl(pMsg, INPUTEVENT_NUMBOX_MOUSE_WHEEL_BACK);
                break;
        }
    }
    return 0;
}

void uGUIBase::cReferenceUINumBox::setNum(s32 Num) {
    const s32 old = getCurrentNum();
    if (mMinNum == mMaxNum) {
        mCurrentNum = mMinNum;
        mGrayOutType = 3;
        if (old != mMinNum) {
            mIsChangeNum = true;
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
        }
    } else {
        if (mMinNum < Num) {
            if (Num < mMaxNum) {
                mCurrentNum = Num;
                mGrayOutType = 0;
                if (old != Num) {
                    mIsChangeNum = true;
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
                }
            } else {
                mCurrentNum = mMaxNum;
                mGrayOutType = 2;
                if (old != mMaxNum) {
                    mIsChangeNum = true;
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
                }
            }
        } else {
            mCurrentNum = mMinNum;
            mGrayOutType = 1;
            if (old != mMinNum) {
                mIsChangeNum = true;
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
            }
        }
    }
    dispRefresh();
}

void uGUIBase::cReferenceUINumBox::setEnable(bool isEnable) {
    mIsEnable = isEnable;
}

void uGUIBase::cReferenceUINumBox::setMax(s32 n) {
    setMaxNum(n);
    const s32 Num = getCurrentNum();
    if (mMinNum == mMaxNum) {
        mCurrentNum = mMinNum;
        mGrayOutType = GRAYOUT_LR;
    } else if (Num <= mMinNum) {
        mCurrentNum = mMinNum;
        mGrayOutType = GRAYOUT_L;
    } else if (Num >= mMaxNum) {
        mCurrentNum = mMaxNum;
        mGrayOutType = GRAYOUT_R;
    } else {
        mCurrentNum = Num;
        mGrayOutType = GRAYOUT_NONE;
    }
    if (mpCtrl != nullptr) {
        const s32 keta = cGUIUtility::getKetaNum(mMaxNum);
        mpCtrl->resetItemNum(sGUIExt::KetaTable[keta], nullptr, 0);
        mpCtrl->setCurrentPos(mEditNum, false);
    }
}

s32 uGUIBase::cReferenceUINumBox::getMaxNum() const {
    return mMaxNum;
}

void uGUIBase::cReferenceUINumBox::addMouseTouchList(cControl* pOwner, u32 id) {
    if (pOwner == nullptr) {
        return;
    }
    if (mpInstance == nullptr) {
        return;
    }
    pOwner->addMouseTouchList(static_cast<cGUIInstance*>(mpInstance), static_cast<cGUIObject*>(mpCMouseOver), static_cast<s32>(id), static_cast<cGUIObject*>(nullptr), 1u, 1u, 2);
    pOwner->addMouseTouchList(static_cast<cGUIInstance*>(mpInstance), static_cast<cGUIObject*>(mpLMouseOver), static_cast<s32>(id), static_cast<cGUIObject*>(nullptr), 1u, 1u, 0);
    pOwner->addMouseTouchList(static_cast<cGUIInstance*>(mpInstance), static_cast<cGUIObject*>(mpRMouseOver), static_cast<s32>(id), static_cast<cGUIObject*>(nullptr), 1u, 1u, 1);
}

void uGUIBase::cReferenceUINumBox::setFocus(bool IsFocus) {
    mIsFocus = IsFocus;
}

bool uGUIBase::cReferenceUINumBox::isFocus() {
    return mIsFocus;
}

void uGUIBase::cReferenceUINumBox::setMode(uGUIBase::cReferenceUINumBox::MODE mode) {
    if (mMode == mode) {
        return;
    }
    if (static_cast<u32>(mode) == 1) {
        if (mMinNum >= mMaxNum) {
            return;
        }
        if (!static_cast<sGUIExt*>(sGUI::getInstance())->setActiveNumBox(this)) {
            return;
        }
        mEditNum = mCurrentNum;
        mGrayOutType = 3;
    } else if (static_cast<u32>(mMode) == 1) {
        static_cast<sGUIExt*>(sGUI::getInstance())->resetActiveNumBox(this);
        s32 t0 = mEditNum;
        s32 t1 = mMinNum;
        s32 t2 = mMaxNum;
        s32 t3 = t1 >= t0 ? t1 : t0;
        s32 t4 = t3 > t2 ? t2 : t3;
        mCurrentNum = t4;
        if (t1 == t2) {
            mCurrentNum = t1;
            mGrayOutType = 3;
        } else if (t1 >= t4) {
            mCurrentNum = t1;
            mGrayOutType = 1;
        } else if (t2 <= t4) {
            mCurrentNum = t2;
            mGrayOutType = 2;
        } else {
            mCurrentNum = t4;
            mGrayOutType = 0;
        }
    }
    mMode = mode;
}

s32 uGUIBase::cReferenceUINumBox::getMinNum() const {
    return mMinNum;
}

void uGUIBase::cReferenceUINumBox::pushLArrow(s32 AddNum) {
    // Approximate from the ELF
    s32 t0 = getCurrentNum();
    if (mMinNum == t0) {
        return;
    }
    if (mMinNum == mMaxNum) {
        mCurrentNum = mMinNum;
        mGrayOutType = 3;
        mIsChangeNum = true;
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
    } else {
        if (mMinNum < (AddNum + t0)) {
            if ((AddNum + t0) < mMaxNum) {
                mCurrentNum = AddNum + t0;
                mGrayOutType = 0;
                if (t0 != mCurrentNum) {
                    mIsChangeNum = true;
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
                }
            } else {
                mCurrentNum = mMaxNum;
                mGrayOutType = 2;
                if (t0 != mMaxNum) {
                    mIsChangeNum = true;
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
                }
            }
        } else {
            mCurrentNum = mMinNum;
            mGrayOutType = 1;
            mIsChangeNum = true;
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
        }
    }
    dispRefresh();
    mIsPushAllowL = true;
}

void uGUIBase::cReferenceUINumBox::pushRArrow(s32 AddNum) {
    // Approximate from the ELF
    s32 t0 = getCurrentNum();
    if (mMaxNum == t0) {
        return;
    }
    if (mMaxNum == mMinNum) {
        mCurrentNum = mMaxNum;
        mGrayOutType = 3;
        mIsChangeNum = true;
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
    } else {
        if (mMinNum < (AddNum + t0)) {
            if ((AddNum + t0) < mMaxNum) {
                mCurrentNum = AddNum + t0;
                mGrayOutType = 0;
                if (t0 != mCurrentNum) {
                    mIsChangeNum = true;
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
                }
            } else {
                mCurrentNum = mMaxNum;
                mGrayOutType = 2;
                mIsChangeNum = true;
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
            }
        } else {
            mCurrentNum = mMinNum;
            mGrayOutType = 1;
            if (t0 != mMinNum) {
                mIsChangeNum = true;
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 2u);
            }
        }
    }
    dispRefresh();
    mIsPushAllowR = true;
}

void uGUIBase::cReferenceUINumBox::dispRefresh() {
    if (mpText != nullptr) {
        MtString str;
        const s32 t1 = mCurrentNum;
        if (mIsUseComma) {
            cGUIUtility::makeNumberString(str, t1, false);
        } else {
            str.format("%d", t1);
        }
        MT_CTSTR t2 = str.ptr();
        if (mpUnit != nullptr) {
            mpUnit->setObjectMessage(mpText, t2, 0u, false);
        }
    }
}

void uGUIBase::cReferenceUINumBox::resetInputRange(s32 Min, s32 Max) {
    setMinNum(Min);
    setMaxNum(Max);
    const s32 Num = getCurrentNum();
    if (mMinNum == mMaxNum) {
        mCurrentNum = mMinNum;
        mGrayOutType = GRAYOUT_LR;
    } else if (Num <= mMinNum) {
        mCurrentNum = mMinNum;
        mGrayOutType = GRAYOUT_L;
    } else if (Num >= mMaxNum) {
        mCurrentNum = mMaxNum;
        mGrayOutType = GRAYOUT_R;
    } else {
        mCurrentNum = Num;
        mGrayOutType = GRAYOUT_NONE;
    }
    if (mpCtrl != nullptr) {
        const s32 keta = cGUIUtility::getKetaNum(mMaxNum);
        mpCtrl->resetItemNum(sGUIExt::KetaTable[keta], nullptr, 0);
        mpCtrl->setCurrentPos(mEditNum, false);
    }
    dispRefresh();
}

void uGUIBase::cReferenceUINumBox::moveInput() {
    if (mpUnit == nullptr) {
        return;
    }
    if (mpUnit->mInputEventId != INPUTEVENT_NONE) {
        return;
    }
    switch (mMode) {
    case MODE_DEFAULT:
        mIsSetInputEvent = false;
        break;
    case MODE_EDIT: {
        if (mpCtrl == nullptr) {
            break;
        }
        mpCtrl->execute();
        if (getInputEvent() != INPUTEVENT_NONE) {
            break;
        }
        bool is_trigger_key = false;
        struct KeyEvent
        {
            u32 mKey;
            u32 mEvent;
        };
        static const KeyEvent key_events[] = {
            {sKeyboard::KB_0, INPUTEVENT_NUMBOX_KEY_NUMBER_0},
            {sKeyboard::KB_1, INPUTEVENT_NUMBOX_KEY_NUMBER_1},
            {sKeyboard::KB_2, INPUTEVENT_NUMBOX_KEY_NUMBER_2},
            {sKeyboard::KB_3, INPUTEVENT_NUMBOX_KEY_NUMBER_3},
            {sKeyboard::KB_4, INPUTEVENT_NUMBOX_KEY_NUMBER_4},
            {sKeyboard::KB_5, INPUTEVENT_NUMBOX_KEY_NUMBER_5},
            {sKeyboard::KB_6, INPUTEVENT_NUMBOX_KEY_NUMBER_6},
            {sKeyboard::KB_7, INPUTEVENT_NUMBOX_KEY_NUMBER_7},
            {sKeyboard::KB_8, INPUTEVENT_NUMBOX_KEY_NUMBER_8},
            {sKeyboard::KB_9, INPUTEVENT_NUMBOX_KEY_NUMBER_9},
            {sKeyboard::KB_NUMPAD0, INPUTEVENT_NUMBOX_KEY_NUMBER_0},
            {sKeyboard::KB_NUMPAD1, INPUTEVENT_NUMBOX_KEY_NUMBER_1},
            {sKeyboard::KB_NUMPAD2, INPUTEVENT_NUMBOX_KEY_NUMBER_2},
            {sKeyboard::KB_NUMPAD3, INPUTEVENT_NUMBOX_KEY_NUMBER_3},
            {sKeyboard::KB_NUMPAD4, INPUTEVENT_NUMBOX_KEY_NUMBER_4},
            {sKeyboard::KB_NUMPAD5, INPUTEVENT_NUMBOX_KEY_NUMBER_5},
            {sKeyboard::KB_NUMPAD6, INPUTEVENT_NUMBOX_KEY_NUMBER_6},
            {sKeyboard::KB_NUMPAD7, INPUTEVENT_NUMBOX_KEY_NUMBER_7},
            {sKeyboard::KB_NUMPAD8, INPUTEVENT_NUMBOX_KEY_NUMBER_8},
            {sKeyboard::KB_NUMPAD9, INPUTEVENT_NUMBOX_KEY_NUMBER_9},
            {sKeyboard::KB_RETURN, INPUTEVENT_NUMBOX_DECIDE},
            {sKeyboard::KB_BACK, INPUTEVENT_NUMBOX_KEY_BACKSPACE},
            {sKeyboard::KB_DELETE, INPUTEVENT_NUMBOX_KEY_DELETE},
        };
        for (u32 i = 0; i < sizeof(key_events) / sizeof(key_events[0]); i++) {
            const KeyEvent& key_event = key_events[i];
            if (sKeyboard::getInstance()->getTrigger(key_event.mKey, sKeyboard::TYPE_DEFAULT)) {
                setInputEvent(key_event.mEvent);
                is_trigger_key = true;
            }
        }
        if (!is_trigger_key) {
            if (mpCtrl->isSetKeyInfo()) {
                setInputEvent(INPUTEVENT_NUMBOX_MOVE);
            }
        }
        break;
    }
    default:
        break;
    }
}

void uGUIBase::cReferenceUINumBox::moveEvent() {
    if (mpUnit == nullptr) { return; }
    if (!mIsSetInputEvent) { return; }
    mIsSetInputEvent = false;
    bool is_change_num = true;
    const u32 input_event = mpUnit->getInputEvent();
    switch (input_event) {
    case INPUTEVENT_NUMBOX_UP: {
        const s32 max_keta = cGUIUtility::getKetaNum(getMaxNum());
        const s32 max_keta_num = sGUIExt::KetaTable[max_keta];
        const s32 max_value = max_keta_num - 1;
        if (getEditNum() == max_value) { setEditNum(0); }
        else {
            const s32 num = getEditNum() + sGUIExt::KetaTable[mNumPlace];
            setEditNum(num < max_value ? num : max_value);
        }
        break;
    }
    case INPUTEVENT_NUMBOX_DOWN: {
        const s32 max_keta = cGUIUtility::getKetaNum(getMaxNum());
        const s32 max_keta_num = sGUIExt::KetaTable[max_keta];
        const s32 max_value = max_keta_num - 1;
        if (getEditNum() == 0) { setEditNum(max_value); }
        else {
            const s32 num = getEditNum() - sGUIExt::KetaTable[mNumPlace];
            setEditNum(num > 0 ? num : 0);
        }
        break;
    }
    case INPUTEVENT_NUMBOX_LEFT: {
        const s32 num_place_max = cGUIUtility::getKetaNum(getMaxNum()) - 1;
        if (mNumPlace < num_place_max) { mNumPlace++; }
        else { setEditNum(getMaxNum()); }
        break;
    }
    case INPUTEVENT_NUMBOX_RIGHT:
        if (mNumPlace <= 0) { setEditNum(getMinNum()); }
        else { mNumPlace--; }
        break;
    case INPUTEVENT_NUMBOX_KEY_NUMBER_0:
    case INPUTEVENT_NUMBOX_KEY_NUMBER_1:
    case INPUTEVENT_NUMBOX_KEY_NUMBER_2:
    case INPUTEVENT_NUMBOX_KEY_NUMBER_3:
    case INPUTEVENT_NUMBOX_KEY_NUMBER_4:
    case INPUTEVENT_NUMBOX_KEY_NUMBER_5:
    case INPUTEVENT_NUMBOX_KEY_NUMBER_6:
    case INPUTEVENT_NUMBOX_KEY_NUMBER_7:
    case INPUTEVENT_NUMBOX_KEY_NUMBER_8:
    case INPUTEVENT_NUMBOX_KEY_NUMBER_9: {
        const s32 input_num = input_event - INPUTEVENT_NUMBOX_KEY_NUMBER_0;
        const s32 num = getEditNum();
        const s32 max_keta = cGUIUtility::getKetaNum(getMaxNum());
        const s32 max_keta_num = sGUIExt::KetaTable[max_keta];
        const s32 keta_num = sGUIExt::KetaTable[mNumPlace];
        const s32 upper_keta_num = num / keta_num;
        u32 calc_num = (upper_keta_num * 10 + input_num) * keta_num % max_keta_num;
        if (mNumPlace > 0) { calc_num += num % keta_num; }
        setEditNum(calc_num);
        break;
    }
    case INPUTEVENT_NUMBOX_KEY_BACKSPACE:
    case INPUTEVENT_NUMBOX_KEY_DELETE: {
        const s32 num = getEditNum();
        if (mNumPlace > 0) {
            const s32 keta_num = sGUIExt::KetaTable[mNumPlace];
            const s32 upper_keta_num = num / keta_num / 10;
            const s32 lower_keta_num = num % keta_num;
            setEditNum(upper_keta_num * keta_num + lower_keta_num);
            if (input_event == INPUTEVENT_NUMBOX_KEY_DELETE) { mNumPlace--; }
        } else { setEditNum(num / 10); }
        break;
    }
    case INPUTEVENT_NUMBOX_DECIDE:
        setMode(MODE_DEFAULT);
        is_change_num = false;
        break;
    case INPUTEVENT_NUMBOX_CANCEL:
        setEditNum(getOldNum());
        setMode(MODE_DEFAULT);
        is_change_num = false;
        break;
    case INPUTEVENT_NUMBOX_LCLICK_OOMT:
        setMode(MODE_DEFAULT);
        is_change_num = false;
        break;
    case INPUTEVENT_NUMBOX_MOUSE_WHEEL_FORWARD: {
        const s32 num = getEditNum();
        const s32 max_num = getMax();
        if (num < max_num) { setEditNum(num + 1); }
        else if (num != max_num) { setEditNum(max_num); }
        else { is_change_num = false; }
        break;
    }
    case INPUTEVENT_NUMBOX_MOUSE_WHEEL_BACK: {
        const s32 num = getEditNum();
        const s32 min_num = getMin();
        if (num > min_num) { setEditNum(num - 1); }
        else if (num != min_num) { setEditNum(min_num); }
        else { is_change_num = false; }
        break;
    }
    default: is_change_num = false; break;
    }
    if (is_change_num && mpCtrl != nullptr) { mpCtrl->setCurrentPos(getEditNum(), false); }
}

void uGUIBase::cReferenceUINumBox::update() {
    cSupportInstAnim::update();
    if (mpInstance == nullptr) {
        return;
    }
    if (mMode == MODE_EDIT) {
        if (mpUnit == nullptr || !mpUnit->isWindowActive()) {
            setMode(MODE_DEFAULT);
        }
    }
    if (mMode != mModeOld) {
        setOldNum(getCurrentNum());
    }
    u32 seq_id = 7;
    if (mIsEnable) {
        if (mMode == MODE_EDIT) {
            seq_id = 1000009;
        } else if (mIsFocus) {
            seq_id = 4;
        } else {
            seq_id = 6;
        }
    }
    setSequence(seq_id);
    setStatusArrow(mIsPushAllowL, mIsPushAllowR);
    moveEdit();
    mModeOld = mMode;
    mIsPushAllowL = false;
    mIsPushAllowR = false;
    mIsChangeNum = false;
}

void uGUIBase::cReferenceUINumBox::setStatusArrow(bool IsLPush, bool IsRPush) {
    if (mGrayOutType != 1) {
        if (mGrayOutType == 2) {
            setStatusLArrow(true, IsLPush);
            setStatusRArrow(false, IsRPush);
        } else {
            if (mGrayOutType == 3) {
                setStatusLArrow(false, IsLPush);
                setStatusRArrow(false, IsRPush);
            } else {
                setStatusLArrow(true, IsLPush);
                setStatusRArrow(true, IsRPush);
            }
        }
    } else {
        setStatusLArrow(false, IsLPush);
        setStatusRArrow(true, IsRPush);
    }
}

void uGUIBase::cReferenceUINumBox::moveEdit() {
    if (mMode == MODE_DEFAULT) {
        mNumPlace = 0;
        dispRefresh();
        return;
    }
    if (mpText != nullptr) {
        MtString result;
        MtString str;
        MtString comma;
        s32 num;
        result.format("");
        comma.format("<COL 969696FF>%s</COL>", ",");
        s32 keta = 0;
        num = getEditNum();
        for (s32 n = num; n / 10 != 0; n /= 10) {
            keta++;
        }
        if (keta < mNumPlace) {
            keta = mNumPlace;
        }
        for (s32 idx = 0; idx <= keta; idx++) {
            if (mIsUseComma && idx % 3 == 0 && idx != 0) {
                result = comma + result;
            }
            if (idx == mNumPlace) {
                str.format("<COL D2C88CFF>%d</COL>", num % 10);
            } else {
                str.format("<COL 969696FF>%d</COL>", num % 10);
            }
            num /= 10;
            result = str + result;
        }
        setObjectMessage(mpText, result, 0u, false);
    }
    if (mpCtrl != nullptr) {
        if (!mpCtrl->mFocus) {
            mpCtrl->setFocus(true);
        }
    }
}

void uGUIBase::cReferenceUINumBox::updatePointerPos() {
    bool bOk = setupPointerPos();
    if (mIsPosPointerReqAuto && bOk && isFocus()) {
        static_cast<sGUIExt*>(sGUI::getInstance())->setPointerPosReq(mpUnit, getPointerPos(), getPrioPointer(), getPrioGrp(), nullptr);
    }
}

void uGUIBase::cReferenceUINumBox::setWidth(f32 Size) {
    if (mpBGCenter != nullptr && mpBGLeft != nullptr && mpBGRight != nullptr && mpSelCenter != nullptr && mpSelLeft != nullptr && mpSelRight != nullptr && mpDirectPoly != nullptr && mpLArrow != nullptr && mpRArrow != nullptr && mpLPushArrow != nullptr && mpRPushArrow != nullptr) {
        mpBGCenter->setSize(MtFloat2(Size, mpBGCenter->getSize().y));
        mpSelCenter->setSize(MtFloat2(Size, mpSelCenter->getSize().y));
        mpDirectPoly->setSize(MtFloat2(Size - mPOfsWidth, mpDirectPoly->getSize().y));
        mpBGLeft->setPositionX(Size * -0.5f);
        mpSelLeft->setPositionX(Size * -0.5f);
        mpLArrow->setPositionX(Size * -0.5f);
        mpLPushArrow->setPositionX(Size * -0.5f);
        mpBGRight->setPositionX(Size * 0.5f);
        mpSelRight->setPositionX(Size * 0.5f);
        mpRArrow->setPositionX(Size * 0.5f);
        mpRPushArrow->setPositionX(Size * 0.5f);
    }
}

void uGUIBase::cReferenceUINumBox::setStatusLArrow(bool IsEnable, bool IsPush) {
    if (mpInstance->getSequenceId() == 4) {
        if (mpLArrow != nullptr) {
            if (IsEnable) {
                mpLArrow->setCurrentFrame(0.0f, true);
            } else {
                mpLArrow->setCurrentFrame(1.0f, true);
            }
        }
        if (mpLPushArrow != nullptr) {
            if (IsPush) {
                mpLPushArrow->setCurrentFrame(0.0f, false);
            } else {
                mpLPushArrow->setCurrentFrame(2.0f, false);
            }
        }
    } else {
        if (mpLArrow != nullptr) {
            mpLArrow->setCurrentFrame(1.0f, true);
        }
        if (mpLPushArrow != nullptr) {
            mpLPushArrow->setCurrentFrame(2.0f, false);
        }
    }
}

void uGUIBase::cReferenceUINumBox::setStatusRArrow(bool IsEnable, bool IsPush) {
    if (mpInstance->getSequenceId() == 4) {
        if (mpRArrow != nullptr) {
            if (IsEnable) {
                mpRArrow->setCurrentFrame(0.0f, true);
            } else {
                mpRArrow->setCurrentFrame(1.0f, true);
            }
        }
        if (mpRPushArrow != nullptr) {
            if (IsPush) {
                mpRPushArrow->setCurrentFrame(0.0f, false);
            } else {
                mpRPushArrow->setCurrentFrame(2.0f, false);
            }
        }
    } else {
        if (mpRArrow != nullptr) {
            mpRArrow->setCurrentFrame(1.0f, true);
        }
        if (mpRPushArrow != nullptr) {
            mpRPushArrow->setCurrentFrame(2.0f, false);
        }
    }
}

MtObject* uGUIBase::cReferenceUIPageDot::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIPageDot;
}

MtObject* uGUIBase::cReferenceUIPageDot::cPageDotWork::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIPageDot::cPageDotWork;
}

uGUIBase::cReferenceUIPageDot::cReferenceUIPageDot() {
    mWork.mAutoDelete = true;
    mpInstPager = nullptr;
    mCurrentPos = 0;
    mDispPageNum = 0;
    mEnable = true;
    mFocus = true;
}

__attribute__((weak)) void uGUIBase::cReferenceUIPageDot::setup(uGUIBase* pParentGUI, cGUIInstance* pInstPoint, cGUIInstance* pInstPager, u32 uPageMax, u32 uDispPageNum) {
    DDON_STUB("uGUIBase::cReferenceUIPageDot::setup")
    /* stub */
}

void uGUIBase::cReferenceUIPageDot::updateDisp() {
    if (mDispPageNum == 0) {
        return;
    }
    f32 fPosStart = static_cast<s32>((mDispPageNum - 1) * -DIST_PAGEDOT) * 0.5f;
    for (u32 i = 0; i < mWork.length(); i++) {
        cPageDotWork* pWork = mWork.at(i);
        if (pWork == nullptr || pWork->mpInst == nullptr || pWork->mpObj == nullptr) {
            continue;
        }
        if (i >= mDispPageNum) {
            pWork->mpInst->setVisible(false);
            continue;
        }
        pWork->mpInst->setVisible(true);
        pWork->mpInst->setPositionX(fPosStart + static_cast<f32>(i * DIST_PAGEDOT));
        MtColor colFocus(205, 180, 45, 255);
        MtColor colUnFocus(80, 80, 80, 255);
        pWork->mpObj->setColor(i == mCurrentPos ? colFocus : colUnFocus, 0);
        pWork->mpObj->setColor(i == mCurrentPos ? colFocus : colUnFocus, 1);
        pWork->mpObj->setColor(i == mCurrentPos ? colFocus : colUnFocus, 2);
        pWork->mpObj->setColor(i == mCurrentPos ? colFocus : colUnFocus, 3);
    }
}

void uGUIBase::cReferenceUIPageDot::setCurrentPos(u32 uPos) {
    u32 j0;
    if (mDispPageNum != 0) {
        j0 = uPos % mDispPageNum;
    } else {
        j0 = uPos;
    }
    u32 t0 = mCurrentPos;
    mCurrentPos = j0;
    if (t0 != j0) {
        updateDisp();
    }
}

void uGUIBase::cReferenceUIPageDot::setDispPageNum(u32 uNum) {
    uNum = mWork.length() > uNum ? uNum : mWork.length();
    bool bUpdateDisp = mDispPageNum != uNum;
    mDispPageNum = uNum;
    if (bUpdateDisp) {
        updateDisp();
    }
}

void uGUIBase::cReferenceUIPageDot::setVisible(bool visible) {
    u32 i = 0;
    if (mWork.mLength != 0) {
        do {
            if (mWork.mpArray[i] != nullptr) {
                if (static_cast<cPageDotWork*>(mWork.mpArray[i])->mpInst != nullptr) {
                    static_cast<cPageDotWork*>(mWork.mpArray[i])->mpInst->setVisible(visible);
                }
            }
            i += 1u;
        } while (i < mWork.mLength);
    }
}

void uGUIBase::cReferenceUIPageDot::setFocus(bool b) {
    mFocus = b;
    if (mWork.size() != 0) {
        u32 v0_0 = mWork.size();
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mWork.getBuffer()[static_cast<int>(i0_3)] == nullptr) {
                v1_0 = v0_0;
            } else {
                static_cast<cPageDotWork*>(mWork.getBuffer()[static_cast<int>(i0_3)])->mpInst->setExecute(true);
                v1_0 = mWork.size();
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (!mEnable) {
        setEnable(false);
        return;
    } else {
        if (mpUnit != nullptr) {
            cGUIInstAnimation* v3_3 = mpInstPager;
            if (v3_3 != nullptr) {
                const MtDTI& t0 = v3_3->getDTI();
                MT_CTSTR v3_1 = cGUIInstAnimation::DTI.mName;
                for (const MtDTI* v3_0 = &t0;;) {
                    if (v3_1 != v3_0->mName) {
                        if (v3_0->mpParent != nullptr) {
                            v3_0 = v3_0->mpParent;
                        } else {
                            break;
                        }
                    } else {
                        v3_3->setSequenceId(1u);
                        v3_3->resetCurrentFrame();
                        break;
                    }
                }
                const MtDTI& t3 = v3_3->getDTI();
                MT_CTSTR v5_1 = cGUIInstAnimation::DTI.mName;
                for (const MtDTI* v5_0 = &t3;;) {
                    if (v5_1 == v5_0->mName) {
                        v3_3->setSequenceId(static_cast<u32>((b * 3) + 1));
                        v3_3->resetCurrentFrame();
                        return;
                    } else {
                        if (v5_0->mpParent != nullptr) {
                            v5_0 = v5_0->mpParent;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
}

void uGUIBase::cReferenceUIPageDot::setEnable(bool b) {
    mEnable = b;
    if (b) {
        setFocus(isFocus());
        return;
    } else {
        if (mWork.size() != 0) {
            u32 v0_0 = mWork.size();
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (mWork.getBuffer()[static_cast<int>(i0_3)] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    static_cast<cPageDotWork*>(mWork.getBuffer()[static_cast<int>(i0_3)])->mpInst->setExecute(false);
                    v1_0 = mWork.size();
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    if (mpUnit != nullptr) {
        cGUIInstAnimation* v3_3 = mpInstPager;
        if (v3_3 != nullptr) {
            const MtDTI& t0 = v3_3->getDTI();
            MT_CTSTR v3_1 = cGUIInstAnimation::DTI.mName;
            for (const MtDTI* v3_0 = &t0;;) {
                if (v3_1 != v3_0->mName) {
                    if (v3_0->mpParent != nullptr) {
                        v3_0 = v3_0->mpParent;
                    } else {
                        break;
                    }
                } else {
                    v3_3->setSequenceId(1u);
                    break;
                }
            }
            const MtDTI& t2 = v3_3->getDTI();
            MT_CTSTR v5_1 = cGUIInstAnimation::DTI.mName;
            for (const MtDTI* v5_0 = &t2;;) {
                if (v5_1 == v5_0->mName) {
                    v3_3->setSequenceId(7u);
                    return;
                } else {
                    if (v5_0->mpParent != nullptr) {
                        v5_0 = v5_0->mpParent;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

MtVector2 uGUIBase::cReferenceUIPageDot::getPointerPos() {
    MtVector2 result;
    if (mpInstance != nullptr) {
        f32 t0 = mpInstance->mMat.m[3].y;
        result.x = 0.0f + mpInstance->mMat.m[3].x;
        result.y = 0.0f + t0;
        return result;
    } else {
        result.x = MtVector2::Zero.x;
        result.y = MtVector2::Zero.y;
        return result;
    }
}

MtObject* uGUIBase::cReferenceUIRadioButton::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIRadioButton;
}

MtObject* uGUIBase::cReferenceUIRadioButton::cObject::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIRadioButton::cObject;
}

uGUIBase::cReferenceUIRadioButton::~cReferenceUIRadioButton() {
    if (mpUnit != nullptr && mpUnit->isEnable()) {
        if (mpCtrl != nullptr) {
            mpUnit->deleteControl(mpCtrl);
        }
    }
}

__attribute__((weak)) void uGUIBase::cReferenceUIRadioButton::setup(uGUIBase* pBase, cGUIInstance* pInst, s32 num, s32 select, const MtVector2& nextMove) {
    DDON_STUB("uGUIBase::cReferenceUIRadioButton::setup")
    /* stub */
}

void uGUIBase::cReferenceUIRadioButton::setSelect(s32 idx, bool select) {
    if (mMode == MODE_SINGLE) {
        mSingleObject.setSelect(select);
    } else if (mMode == MODE_MULTI) {
        for (s32 i = 0; i < static_cast<s32>(mArray.length()); i++) {
            bool check = i == idx && select;
            mArray[i]->setSelect(check);
            if (i == idx) {
                mSelectIdx = idx;
            }
        }
    }
    if (mpCtrl != nullptr) {
        mpCtrl->setCurrentPos(idx, false);
    }
}

void uGUIBase::cReferenceUIRadioButton::setFocus(bool b) {
    mFocus = b;
    if (mMode == MODE_SINGLE) {
        mSingleObject.setFocus(b);
    }
}

void uGUIBase::cReferenceUIRadioButton::cObject::setFocus(bool b) {
    mIsFocus = b;
    setSeq();
}

bool uGUIBase::cReferenceUIRadioButton::isFocus() {
    return mFocus;
}

void uGUIBase::cReferenceUIRadioButton::setMessage(u32 idx, MT_CTSTR msg) {
    if (mMode == MODE_SINGLE) {
        if (mpUnit != nullptr) {
            mpUnit->setObjectMessage(static_cast<cGUIObject*>(mSingleObject.mpObjMsgTitle), msg, 0u, false);
        }
    } else {
        if (mpUnit != nullptr) {
            mpUnit->setObjectMessage(static_cast<cGUIObject*>(static_cast<cObject*>(mArray.getBuffer()[static_cast<int>(idx)])->mpObjMsgTitle), msg, 0u, false);
        }
    }
}

void uGUIBase::cReferenceUIRadioButton::execute() {
    if (mpCtrl != nullptr) {
        mpCtrl->execute();
        const s32 idxV = mpCtrl->getCurrentPos();
        if (mMode == MODE_MULTI) {
            for (s32 i = 0; i < static_cast<s32>(mArray.size()); i++) {
                mArray[i]->setFocus(i == idxV);
            }
        }
        if (!mFlag.check(FLAG_DISABLE_BUTTON) && isFocus()) {
            if (sInputManager::getInstance()->getSystemKeyTrigger(nKeyCustom::KEY_CUSTOM_UI_DECIDE, 0) != 0) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 4u);
                setSelect(idxV, true);
                mSelectIdx = idxV;
            }
        }
    }
}

s32 uGUIBase::cReferenceUIRadioButton::getSelectIndex() {
    if (mMode == MODE_SINGLE) {
        return static_cast<signed char>(mSingleObject.isSelect() + 255);
    } else {
        return mSelectIdx;
    }
}

void uGUIBase::cReferenceUIRadioButton::addMouseTouchList(cControl* pCtrl, s32 startPos, s32 vol, bool autoErase) {
    if (pCtrl != nullptr) {
        switch (mMode) {
            case MODE_SINGLE:
            {
                cObject* pObj = &mSingleObject;
                if (pObj->mpObjMouseOver != nullptr) {
                    if (autoErase) {
                        if (vol >= 0) {
                            pCtrl->eraseMouseTouchListPosVol(startPos, vol);
                        } else {
                            pCtrl->eraseMouseTouchList(startPos);
                        }
                    }
                    pCtrl->addMouseTouchList(pObj->mInst.getInsDupli(), pObj->mpObjMouseOver, startPos, nullptr, 1, 1, vol);
                }
                break;
            }
            case MODE_MULTI:
            {
                u32 length = mArray.size();
                for (u32 i = 0; i < length; i++) {
                    cObject* pObj = mArray[i];
                    if (pObj != nullptr && pObj->mpObjMouseOver != nullptr) {
                        if (autoErase) {
                            if (vol >= 0) {
                                pCtrl->eraseMouseTouchListPosVol(startPos + i, vol);
                            } else {
                                pCtrl->eraseMouseTouchList(startPos + i);
                            }
                        }
                        pCtrl->addMouseTouchList(pObj->mInst.getInsDupli(), pObj->mpObjMouseOver, startPos + i, nullptr, 1, 1, vol);
                    }
                }
                break;
            }
        }
    }
}

void uGUIBase::cReferenceUIRadioButton::deleteInstance() {
    if (mpUnit != nullptr) {
        for (u32 i = 0; i < mArray.size(); i++) {
            mArray[i]->mInst.deleteInstance();
        }
        mArray.deleteAll(true);
    }
}

bool uGUIBase::cReferenceUIRadioButton::setupPointerPos() {
    mPosPointer = MtVector2::Zero;
    switch (mMode) {
        case MODE_SINGLE:
            if (mpUnit != nullptr && mpObjNullPointer != nullptr) {
                MtVector2 obj_pos;
                obj_pos.x = mpObjNullPointer->mMat.m[3].x;
                obj_pos.y = mpObjNullPointer->mMat.m[3].y;
                if (obj_pos.x != MtVector2::Zero.x || obj_pos.y != MtVector2::Zero.y) {
                    const f32 pos_x = obj_pos.x + mpUnit->mPos.x;
                    const f32 pos_y = obj_pos.y + mpUnit->mPos.y;
                    mPosPointer.x = pos_x;
                    mPosPointer.y = pos_y;
                    if (mPosPointer.x != MtVector2::Zero.x || mPosPointer.y != MtVector2::Zero.y) {
                        return true;
                    }
                }
            }
            mPosPointer = MtVector2::Zero;
            return false;
        case MODE_MULTI:
            if (mpUnit != nullptr) {
                for (u32 i = 0; i < mArray.size(); i++) {
                    cObject* pObject = mArray[i];
                    if (pObject->mIsFocus) {
                        mPosPointer = mpUnit->getObjectScreenPos(pObject->mpObjNullPointer, mpUnit->mPos);
                        return (mPosPointer.x != MtVector2::Zero.x) | (mPosPointer.y != MtVector2::Zero.y);
                    }
                }
            }
            break;
        default:
            break;
    }
    return false;
}

MtObject* uGUIBase::cReferenceUINumPager::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUINumPager;
}

void uGUIBase::cReferenceUINumPager::setup(uGUIBase* pBase, cGUIInstance* pInst, s32 num, s32 max, u8 uColorType) {
    if (pBase == nullptr && pInst == nullptr) {
        return;
    }
    kindCast(mpInstance, pInst);
    if (mpInstance == nullptr) {
        return;
    }
    mpUnit = pBase;
    registerThis();
    applyCast(mpOBJ_message, mpInstance->getObjectFromId(4));
    applyCast(mpOBJ_left, mpInstance->getObjectFromId(5));
    applyCast(mpOBJ_right, mpInstance->getObjectFromId(6));
    applyCast(mpOBJ_mouseover_left, getInstance()->getObjectFromId(12));
    applyCast(mpOBJ_mouseover_right, getInstance()->getObjectFromId(13));
    mNum = num;
    mMax = max;
    changeString();
    setColorType(uColorType);
    mpPagerCtrl = mpUnit->createControl<cControl>(2, nullptr, 1);
    if (mpPagerCtrl != nullptr) {
        mpPagerCtrl->setMessageEvent(&uGUIBase::evCtrlNumPagerMouseClick, nGUIExt::MOUSE_LCLICK, this);
        mpPagerCtrl->setMessageEvent(&uGUIBase::evCtrlNumPagerMouseWheel, nGUIExt::MOUSE_WHEEL_FORWARD, this);
        mpPagerCtrl->setMessageEvent(&uGUIBase::evCtrlNumPagerMouseWheel, nGUIExt::MOUSE_WHEEL_BACK, this);
        mpPagerCtrl->setUsePresetSE(true);
        mpPagerCtrl->setPresetSE(nGUIExt::MOUSE_LCLICK, 2);
        mpPagerCtrl->setFocus(true);
        addMouseTouchList(mpPagerCtrl);
    }
}

void uGUIBase::cReferenceUINumPager::changeString() {
    MtStringEx<16> tmp;
    s32 num = mNum + 1;
    if (mbLimitCtrl) {
        if (mNum >= mMax) {
            num = mMax;
        }
    }
    if (mIsRankView) {
        s32 max = std::min(mTotal, num * mDispNumOnPage);
        tmp.format("%d-%d/%d", (num - 1) * mDispNumOnPage + 1, max, mTotal);
    } else {
        tmp.format("%02d/%02d", num, mMax);
    }
    setObjectMessage(mpOBJ_message, tmp, 0, false);
    bool right = true;
    bool left = true;
    if (mMax <= 1) {
        left = false;
        right = false;
    } else if (mpOwnerCtrl != nullptr && !mpOwnerCtrl->isTrgLoop()) {
        if (mNum <= 0) {
            left = false;
        } else if (num >= mMax) {
            right = false;
        }
    }
    cGUIUtility::setVisible(mpOBJ_left, left);
    cGUIUtility::setVisible(mpOBJ_mouseover_left, left);
    cGUIUtility::setVisible(mpOBJ_right, right);
    cGUIUtility::setVisible(mpOBJ_mouseover_right, right);
}

u32 uGUIBase::evCtrlNumPagerMouseClick(cControl::Message* msg) {
    s32 dir = 0;
    switch (msg->mouse_hit_id) {
        case cReferenceUINumPager::MOUSE_OVER_LEFT:
            setInputEvent(INPUTEVENT_NUMPAGER_CLICK_L);
            dir = -1;
            break;
        case cReferenceUINumPager::MOUSE_OVER_RIGHT:
            setInputEvent(INPUTEVENT_NUMPAGER_CLICK_R);
            dir = 1;
            break;
    }
    if (dir != 0) {
        cReferenceUINumPager* pPager = static_cast<cReferenceUINumPager*>(msg->pData);
        cControl* pOwnerCtrl = pPager->getOwnerCtrl();
        if (pOwnerCtrl != nullptr) {
            s32 addPos = dir;
            pOwnerCtrl->checkLoop(2, dir, msg->reason, addPos);
            pOwnerCtrl->setCurrentPos(pOwnerCtrl->getCurrentPos() + addPos, false);
        }
    } else {
        msg->changeSE = 0;
    }
    return 0;
}

u32 uGUIBase::evCtrlNumPagerMouseWheel(cControl::Message* msg) {
    if (msg->mouse_hit_id == cReferenceUINumPager::MOUSE_OVER_WHEEL) {
        s32 dir = 0;
        switch (msg->reason) {
            case nGUIExt::MOUSE_WHEEL_FORWARD:
                setInputEvent(INPUTEVENT_NUMPAGER_CLICK_L);
                dir = -1;
                break;
            case nGUIExt::MOUSE_WHEEL_BACK:
                setInputEvent(INPUTEVENT_NUMPAGER_CLICK_R);
                dir = 1;
                break;
        }
        if (dir != 0) {
            cReferenceUINumPager* pPager = static_cast<cReferenceUINumPager*>(msg->pData);
            cControl* pOwnerCtrl = pPager->getOwnerCtrl();
            if (pOwnerCtrl != nullptr) {
                s32 addPos = dir;
                pOwnerCtrl->checkLoop(2, dir, msg->reason, addPos);
                pOwnerCtrl->setCurrentPos(pOwnerCtrl->getCurrentPos() + addPos, false);
            }
        }
    }
    return 0;
}

void uGUIBase::cReferenceUINumPager::addMouseTouchList(cControl* pOwner) {
    if (pOwner == nullptr) {
        return;
    }
    pOwner->clearMouseTouchList();
    pOwner->addMouseTouchList(static_cast<cGUIInstance*>(getInstance()), static_cast<cGUIObject*>(mpOBJ_mouseover_left), 0, static_cast<cGUIObject*>(nullptr), 1u, 1u, 0);
    pOwner->addMouseTouchList(static_cast<cGUIInstance*>(getInstance()), static_cast<cGUIObject*>(mpOBJ_mouseover_right), 1, static_cast<cGUIObject*>(nullptr), 1u, 1u, 1);
}

void uGUIBase::cReferenceUINumPager::execute() {
    if (mpPagerCtrl == nullptr) {
        return;
    }
    mpPagerCtrl->execute();
}

void uGUIBase::cReferenceUINumPager::update() {
    if (mpOwnerCtrl != nullptr) {
        if (mpOwnerCtrl->getItemNum() != mMax) {
            setMax(mpOwnerCtrl->getItemNum());
        }
        if ((mpOwnerCtrl != nullptr ? mpOwnerCtrl->getCurrentPos() : 0) != mNum) {
            setNum(mpOwnerCtrl != nullptr ? mpOwnerCtrl->getCurrentPos() : 0);
        }
    }
    cSupportInstAnim::update();
}

void uGUIBase::cReferenceUINumPager::setOwnerCtrl(cControl* pOwnerCtrl) {
    if (pOwnerCtrl == nullptr) {
        return;
    }
    mpOwnerCtrl = pOwnerCtrl;
    mNum = pOwnerCtrl->getCurrentPos();
    changeString();
    mMax = mpOwnerCtrl->getItemNum();
    changeString();
}

void uGUIBase::cReferenceUINumPager::addNum(s32 n) {
    if (static_cast<int>((mMax <= 0) ? static_cast<unsigned int>(-mMax) : mMax) > 1) {
        if ((n + mNum) > -1) {
            mNum = static_cast<s32>(((n + mNum) < mMax) ? static_cast<unsigned int>(n + mNum) : 0u);
        } else {
            mNum = mMax - 1;
        }
    }
    changeString();
}

void uGUIBase::cReferenceUINumPager::addMouseWheelTouchListInstAnimation(u32 instAnimationId) {
    if (mpUnit == nullptr) {
        return;
    }
    cGUIInstance* t0 = mpUnit->getInstance(instAnimationId, false);
    if (t0 == nullptr) {
        return;
    }
    cGUIInstAnimation* inst_anim = static_cast<cGUIInstAnimation*>(t0);
    if (inst_anim->getRootObject() == nullptr) {
        return;
    }
    if (mpPagerCtrl == nullptr) {
        return;
    }
    u32 t1 = mpPagerCtrl->addMouseTouchList(static_cast<cGUIInstance*>(getInstance()), static_cast<cGUIObject*>(inst_anim->getRootObject()), 2, static_cast<cGUIObject*>(nullptr), 0u, 0u, 2);
    if (t1 == 0xFFFFFFFFu) {
        return;
    }
    mpPagerCtrl->setMouseTouchListLimitedReason(t1, 1536u);
}

void uGUIBase::cReferenceUINumPager::addMouseWheelTouchListInstScissorMask(u32 instScissorMaskId) {
    if (mpUnit == nullptr) {
        return;
    }
    cGUIInstance* t0 = mpUnit->getInstance(instScissorMaskId, false);
    if (t0 == nullptr) {
        return;
    }
    if (mpPagerCtrl == nullptr) {
        return;
    }
    u32 t1 = mpPagerCtrl->addMouseTouchList(t0, static_cast<cGUIObject*>(nullptr), 2, static_cast<cGUIObject*>(nullptr), 0u, 0u, 2);
    if (t1 == 0xFFFFFFFFu) {
        return;
    }
    mpPagerCtrl->setMouseTouchListLimitedReason(t1, 1536u);
}

MtObject* uGUIBase::cReferenceUIIconButton::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIIconButton;
}

uGUIBase::cReferenceUIIconButton::cReferenceUIIconButton() {
    mIsFocus = false;
    mIsSelected = false;
    mShape = SHAPE_QUAD;
    mIconFrame = 0;
    mColorFrame = 0;
    mOBJ_fix_job_waku01 = nullptr;
    mOBJ_fix_job_f_job = nullptr;
    mIsEnable = true;
    mJobId = 0;
}

uGUIBase::cReferenceUIIconButton::~cReferenceUIIconButton() {
}

void uGUIBase::cReferenceUIIconButton::setup(uGUIBase* pUnit, cGUIInstAnimation* inst, uGUIBase::cReferenceUIIconButton::SHAPE shape) {
    mpInstance = inst;
    mpUnit = pUnit;
    mShape = shape;
    registerThis();
    if (inst != nullptr) {
        if (mpInstance != nullptr) {
            cGUIObject* v1_0;
            if (mpUnit != nullptr) {
                cGUIObject* v0_0;
                if (mpInstance->mpObjRoot == nullptr) {
                    v0_0 = nullptr;
                } else {
                    v0_0 = mpInstance->mpObjRoot->getObjectFromId(6u);
                }
                mpObjNullPointer = v0_0;
                v1_0 = v0_0;
            } else {
                v1_0 = mpObjNullPointer;
            }
            if (v1_0 != nullptr) {
                u32 v2_1;
                if (mAutoClear) {
                    v2_1 = v1_0->mAttr | 32u;
                } else {
                    v2_1 = v1_0->mAttr & 0xFFFFFFDFu;
                }
                v1_0->mAttr = v2_1;
            }
        }
        inst->setSequenceId(1u);
        cGUIObject* v4_0;
        if (inst->mpObjRoot != nullptr) {
            cGUIObject* t0 = inst->mpObjRoot->getObjectFromId(2u);
            cGUIObjRoot* t1 = inst->mpObjRoot;
            mOBJ_fix_job_f_job = static_cast<cGUIObjTexture*>(t0);
            if (t1 == nullptr) {
                v4_0 = nullptr;
            } else {
                v4_0 = t1->getObjectFromId(3u);
            }
        } else {
            mOBJ_fix_job_f_job = nullptr;
            v4_0 = nullptr;
        }
        mOBJ_fix_job_waku01 = static_cast<cGUIObjTexture*>(v4_0);
    }
}

void uGUIBase::cReferenceUIIconButton::setPositionX(f32 x) {
    if (mpInstance == nullptr) {
        return;
    }
    mpInstance->setPositionX(x);
}

f32 uGUIBase::cReferenceUIIconButton::getPositionX() const {
    if (mpInstance != nullptr) {
        return mpInstance->mPosition.x;
    } else {
        return 0.0f;
    }
}

void uGUIBase::cReferenceUIIconButton::setFocus(bool isFocus) {
    if (mpInstance == nullptr) {
        return;
    }
    setState(isFocus, mIsSelected);
}

void uGUIBase::cReferenceUIIconButton::setState(bool isFocus, bool isSelected) {
    mIsFocus = isFocus;
    mIsSelected = isSelected;
    if (mpInstance == nullptr) {
        return;
    }
    if (mShape == SHAPE_CIRCLE) {
        mpInstance->setSequenceId(isFocus ? 1000005 : 1000004);
        setIconFrame(mIconFrame);
        setColorFrame(mColorFrame);
    } else {
        u32 seq_id;
        if (!mIsEnable) {
            seq_id = 7;
        } else if (isFocus && isSelected) {
            seq_id = 1000003;
        } else if (isFocus) {
            seq_id = 4;
        } else if (isSelected) {
            seq_id = 1000002;
        } else {
            seq_id = 1;
        }
        if (mpInstance->getSequenceId() != seq_id) {
            mpInstance->setSequenceId(seq_id);
            setIconFrame(mIconFrame);
            setColorFrame(mColorFrame);
        }
    }
}

void uGUIBase::cReferenceUIIconButton::setSelected(bool isSelected) {
    if (mpInstance == nullptr) {
        return;
    }
    setState(mIsFocus, isSelected);
}

void uGUIBase::cReferenceUIIconButton::setJobId(u32 jobId) {
    s32 icon_frame = 0;
    s32 color_frame = 0;
    if (jobId >= nHuman::JOB_ID_TOP && jobId < nHuman::JOB_ID_END) {
        icon_frame = jobId - 1;
        const u32 role_id = sGame::getInstance()->getFromJobToRole(static_cast<nHuman::JOB_ENUM>(jobId));
        if (role_id >= nHuman::ROLE_ID_TOP && role_id < nHuman::ROLE_ID_END) {
            color_frame = role_id;
        }
    }
    mJobId = jobId;
    setIconFrame(icon_frame);
    setColorFrame(color_frame);
}

void uGUIBase::cReferenceUIIconButton::setType(uGUIBase::cReferenceUIIconButton::TYPE type) {
    setIconFrame(type);
    setColorFrame(0);
}

void uGUIBase::cReferenceUIIconButton::setEnable(bool isEnable) {
    mIsEnable = isEnable;
    setState(mIsFocus, mIsSelected);
}

void uGUIBase::cReferenceUIIconButton::update() {
    updatePointerPos();
    setState(mIsFocus, mIsSelected);
}

MtObject* uGUIBase::cReferenceUIEditSlider::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIEditSlider;
}

uGUIBase::cReferenceUIEditSlider::cReferenceUIEditSlider() {
    mpMsgNum = nullptr;
    mFocus = false;
    mpTexSlider = nullptr;
    mpTexCenter = nullptr;
    mpTexRight = nullptr;
    mpTexLeft = nullptr;
    mpTexPointDecide = nullptr;
    mpTexPoint[0] = nullptr;
    mpTexPoint[1] = nullptr;
    mpTexPoint[2] = nullptr;
    mpTexPoint[3] = nullptr;
    mpTexPoint[4] = nullptr;
    mpMsgHead = nullptr;
    mpMsgLeft = nullptr;
    mpObjNullSlider = nullptr;
    mpObjDefault = nullptr;
    mpObjMouseOverSlider = nullptr;
    mSizeX = 0.0f;
    mDiv = 0.0f;
    mPos = 0;
    mPosDefault = 0;
    mPosDecide = 0;
    mSliderOffset = 0;
    mpCtrl = nullptr;
    mVisibleNum = true;
    mIsSliderLock = false;
    mDefSpdUpChk = 1;
    mDefSpdAddAddRate = 0.05f;
    mDefSpdAddAddMaxRate = 0.05f;
    mSliderDragFlow = 0;
}

uGUIBase::cReferenceUIEditSlider::~cReferenceUIEditSlider() {
    if (mpUnit != nullptr) {
        if (mpUnit->isEnable()) {
            if (mpCtrl != nullptr) {
                mpUnit->deleteControl(mpCtrl);
            }
        }
    }
}

void uGUIBase::cReferenceUIEditSlider::setup(uGUIBase* pBase, cGUIInstance* pInst, s32 sizeX, s32 div, s32 pos, MT_CTSTR leftName, MT_CTSTR topName) {
    mpUnit = pBase;
    registerThis();
    mpInstance = static_cast<cGUIInstAnimation*>(pInst);
    if (mpInstance == nullptr) {
        return;
    }
    applyObjectFromId(mpObjNullPointer, mpInstance, 34);
    applyObjectFromId(mpObjMouseOver, mpInstance, 37);
    applyObjectFromId(mpObjMouseOverSlider, mpInstance, 35);
    applyCast(mpMsgHead, mpInstance->getObjectFromId(24));
    applyCast(mpMsgLeft, mpInstance->getObjectFromId(26));
    applyCast(mpMsgNum, mpInstance->getObjectFromId(27));
    applyCast(mpTexSlider, mpInstance->getObjectFromId(17));
    applyCast(mpTexCenter, mpInstance->getObjectFromId(20));
    applyCast(mpTexRight, mpInstance->getObjectFromId(19));
    applyCast(mpTexLeft, mpInstance->getObjectFromId(15));
    applyCast(mpTexPointDecide, mpInstance->getObjectFromId(22));
    applyCast(mpObjNullSlider, mpInstance->getObjectFromId(6));
    applyCast(mpObjDefault, mpInstance->getObjectFromId(21));
    u32 tblPointInstId[5] = {28, 29, 30, 31, 32};
    for (u32 i = 0; i < 5; i++) {
        applyCast(mpTexPoint[i], mpInstance->getObjectFromId(tblPointInstId[i]));
        if (mpTexPoint[i] != nullptr) {
            mpTexPoint[i]->setVisible(false);
        }
    }
    if (topName != nullptr) {
        setObjectMessage(mpMsgHead, topName, 0, false);
    }
    if (leftName != nullptr) {
        setObjectMessage(mpMsgLeft, leftName, 0, false);
    }
    mSizeX = static_cast<f32>(sizeX);
    mDiv = static_cast<f32>(div);
    if (static_cast<u32>(mDiv) != 0) {
        if (static_cast<u32>(mDiv) <= 5) {
            for (u32 i = 0; i < static_cast<u32>(mDiv); i++) {
                if (mpTexPoint[i] != nullptr) {
                    mpTexPoint[i]->setVisible(i < mDiv + 1.0f);
                    mpTexPoint[i]->setPositionX(static_cast<f32>(i) * (mSizeX / mDiv));
                }
            }
        }
    }
    mpCtrl = mpUnit->createControl<cHorizontalList>(static_cast<s32>(mDiv) + 1, nullptr, 1);
    if (mpCtrl != nullptr) {
        mpCtrl->setFocus(true);
        mpCtrl->setLoop(false);
        mpCtrl->setTrgLoop(false);
        mpCtrl->setSpdUpAddAdd(1);
        mpCtrl->setSpdUpAddMax(20);
        mpCtrl->setMessageEvent(&uGUIBase::evCtrlDummy, nGUIExt::TRG_LEFT, nullptr);
        mpCtrl->setMessageEvent(&uGUIBase::evCtrlDummy, nGUIExt::TRG_RIGHT, nullptr);
        mpCtrl->setUsePresetSE(true);
        mpCtrl->setPresetSE(nGUIExt::TRG_LEFT, 12);
        mpCtrl->setPresetSE(nGUIExt::TRG_RIGHT, 12);
    }
    setSliderPos(pos, true);
    setupSize();
    mMovePos.setPos(0.0f);
    setSpdUpChk(mDefSpdUpChk);
    if (mDefSpdAddAddRate > 1.1920929e-07f) {
        setSpdUpAddAdd(static_cast<s32>(mDefSpdAddAddRate * mDiv));
        setSpdUpAddMax(static_cast<s32>(mDefSpdAddAddMaxRate * mDiv));
    }
}

void uGUIBase::cReferenceUIEditSlider::setSliderPos(s32 n, bool bInit) {
    if (mpCtrl != nullptr) {
        mPos = n;
        if (n < 0) {
            mPos = 0;
        } else if (n >= mpCtrl->getItemNum()) {
            mPos = mpCtrl->getItemNum() - 1;
        }
        mpCtrl->setCurrentPos(mPos, false);
        if (bInit) {
            if (mpTexSlider != nullptr) {
                if (mDiv != 0.0f) {
                    f32 size = cGUIUtility::getPosX(mpTexRight) + cGUIUtility::getSize(mpTexRight).x;
                    f32 oneSize = size / mDiv;
                    f32 move = oneSize * mPos;
                    mpTexSlider->setPositionX(move);
                }
                if (mpTexSlider != nullptr) {
                    mMovePos.setPos(mpTexSlider->getPositionX());
                }
            }
        } else {
            f32 size = cGUIUtility::getSize(mpObjMouseOver).x;
            f32 oneSize = size / mDiv;
            f32 move = oneSize * mPos;
            if (mpUnit != nullptr) {
                mMovePos.start(move, mFocus ? 2.0f : 1.0f);
                mMovePos.update(mpUnit->getDeltaTime());
            }
            cGUIUtility::setPosX(mpTexSlider, mMovePos.getPos());
        }
        setMsgNumStr(mPos, bInit);
        if (bInit) {
            setDefaultPos(mPos);
            setDecidePos(mPos);
        }
    }
}

void uGUIBase::cReferenceUIEditSlider::setupSize() {
    cGUIUtility::setSizeX(mpTexCenter, mSizeX);
    cGUIUtility::setPosX(mpTexRight, cGUIUtility::getPosX(mpTexCenter) + mSizeX);
    const f32 size_x = cGUIUtility::getSize(mpTexLeft).x + mSizeX + cGUIUtility::getSize(mpTexRight).x;
    cGUIUtility::setSizeX(mpObjMouseOver, size_x);
}

void uGUIBase::cReferenceUIEditSlider::setDefaultPos(s32 sPos) {
    mPosDefault = sPos;
    if (mpObjDefault != nullptr && mDiv != 0.0f) {
        f32 size = cGUIUtility::getPosX(mpTexRight) + cGUIUtility::getSize(mpTexRight).x;
        f32 oneSize = size / mDiv;
        f32 move = oneSize * mPosDefault;
        mpObjDefault->setPositionX(move);
    }
}

void uGUIBase::cReferenceUIEditSlider::setDecidePos(s32 sPos) {
    mPosDecide = sPos;
    if (mpTexPointDecide != nullptr && mDiv != 0.0f) {
        f32 size = cGUIUtility::getPosX(mpTexRight) + cGUIUtility::getSize(mpTexRight).x;
        f32 oneSize = size / mDiv;
        f32 move = oneSize * mPosDecide;
        mpTexPointDecide->setPositionX(move);
    }
}

void uGUIBase::cReferenceUIEditSlider::setMsgNumStr(s32 n, bool bInit) {
    MtString str;
    str.format("%d", n);
    MT_CTSTR t1 = str.ptr();
    if (mpUnit != nullptr) {
        mpUnit->setObjectMessage(mpMsgNum, t1, 0u, false);
    }
}

void uGUIBase::cReferenceUIEditSlider::setSliderOffset(s32 n) {
    mSliderOffset = n;
    if (mpObjNullSlider == nullptr) {
        return;
    }
    mpObjNullSlider->setPositionX(static_cast<float>(n));
}

__attribute__((weak)) bool uGUIBase::cReferenceUIEditSlider::executeMouse() {
    DDON_STUB("uGUIBase::cReferenceUIEditSlider::executeMouse")
    return {};
}

bool uGUIBase::cReferenceUIEditSlider::execute(bool isSkipMouse) {
    if (static_cast<sGUIExt*>(sGUI::getInstance())->mMenuUIF & sGUIExt::MENUIF_ERRDIALOG) {
        return false;
    }
    if (static_cast<sGUIExt*>(sGUI::getInstance())->isChatMenuUI()) {
        return false;
    }
    if (mpCtrl == nullptr) {
        return false;
    }
    const s32 sPosOld = mpCtrl->getCurrentPos();
    const bool isExecMouse = isSkipMouse ? false : executeMouse();
    if (isFocus() && !isExecMouse) {
        mpCtrl->execute();
    }
    setSliderPos(mpCtrl->getCurrentPos(), false);
    return isExecMouse || sPosOld != mpCtrl->getCurrentPos();
}

void uGUIBase::cReferenceUIEditSlider::setFocus(bool b) {
    mFocus = b;
    if (mpCtrl == nullptr || !mIsSliderLock) {
        setSequenceId(mpInstance, b * 3 + 1, false);
    }
    setupSize();
    setSliderOffset(mSliderOffset);
    setSliderPos(mPos, false);
    setDefaultPos(mPosDefault);
    setDecidePos(mPosDecide);
    for (u32 i = 0; i < 5; i++) {
        if (mpTexPoint[i] != nullptr) {
            mpTexPoint[i]->setVisible(false);
            if (static_cast<u32>(mDiv) != 0 && static_cast<u32>(mDiv) <= 5) {
                mpTexPoint[i]->setVisible(i < mDiv + 1.0f);
                mpTexPoint[i]->setPositionX((mSizeX / mDiv) * i);
            }
        }
    }
}

MtVector2 uGUIBase::cReferenceUIEditSlider::getPointerPos() {
    return mpUnit != nullptr
        ? getInstanceScreenPos(mpInstance, MtVector3::Zero) + mpUnit->mPos
        : getInstanceScreenPos(mpInstance, MtVector3::Zero);
}

void uGUIBase::cReferenceUIEditSlider::setVisibleTexPointAll(bool visible) {
    if (mpTexPoint[0] != nullptr) {
        mpTexPoint[0]->cGUIObject::setVisible(visible);
    }
    if (mpTexPoint[1] != nullptr) {
        mpTexPoint[1]->cGUIObject::setVisible(visible);
    }
    if (mpTexPoint[2] != nullptr) {
        mpTexPoint[2]->cGUIObject::setVisible(visible);
    }
    if (mpTexPoint[3] != nullptr) {
        mpTexPoint[3]->cGUIObject::setVisible(visible);
    }
    if (mpTexPoint[4] == nullptr) {
        return;
    }
    mpTexPoint[4]->cGUIObject::setVisible(visible);
}

void uGUIBase::cReferenceUIEditSlider::setVisibleTexDecideObj(bool visible) {
    if (mpTexPointDecide == nullptr) {
        return;
    }
    mpTexPointDecide->setVisible(visible);
}

void uGUIBase::cReferenceUIEditSlider::setVisibleNullSlider(bool visible) {
    if (mpObjNullSlider == nullptr) {
        return;
    }
    mpObjNullSlider->setVisible(visible);
}

void uGUIBase::cReferenceUIEditSlider::setVisibleDefaultObj(bool visible) {
    if (mpObjDefault == nullptr) {
        return;
    }
    mpObjDefault->setVisible(visible);
}

MtObject* uGUIBase::cReferenceUITooltip::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUITooltip;
}

uGUIBase::cReferenceUITooltip::cReferenceUITooltip() {
    memset(static_cast<void*>(&mpObjMsg), 0, 288ul);
}

void uGUIBase::cReferenceUITooltip::setup(uGUIBase* pParentGUI, cGUIInstance* pInst, MT_CTSTR pMsg) {
    if (pParentGUI != nullptr) {
        setParentUnit(pParentGUI);
        registerThis();
        if (pInst == nullptr || pInst->getDTI() != cGUIInstAnimation::DTI) {
            return;
        }
        kindCast(mpInstance, pInst);
        if (mpInstance == nullptr) {
            return;
        }
        mpInstance->setVisible(false);
        applyCast<cGUIObjMessage*, cGUIObject*>(mpObjMsg, mpInstance->getObjectFromId(6));
        applyCast<cGUIObjTexture*, cGUIObject*>(mpTextL, mpInstance->getObjectFromId(3));
        applyCast<cGUIObjTexture*, cGUIObject*>(mpTextC, mpInstance->getObjectFromId(4));
        applyCast<cGUIObjTexture*, cGUIObject*>(mpTextR, mpInstance->getObjectFromId(5));
        if (mpObjMsg != nullptr && mpTextL != nullptr && mpTextC != nullptr && mpTextR != nullptr) {
            setObjectMessage(mpObjMsg, pMsg, 0, false);
            adjustSize();
        }
    }
}

void uGUIBase::cReferenceUITooltip::adjustSize() {
    if (mpObjMsg != nullptr && mpTextL != nullptr && mpTextC != nullptr && mpTextR != nullptr) {
        mpTextC->setSize(MtFloat2(mpObjMsg->getMessageWidth(), mpTextC->getSize().y));
        mpTextR->setPositionX(mpObjMsg->getMessageWidth());
        mpObjMsg->setSize(MtFloat2(mpObjMsg->getMessageWidth(), mpObjMsg->getMessageHeight()));
    }
}

void uGUIBase::cReferenceUITooltip::setMessage(MT_CTSTR pMsg) {
    if (mpObjMsg != nullptr && strcmp(pMsg, mMsgOld) != 0) {
        snprintf(mMsgOld, 255, pMsg);
        if (mpUnit != nullptr) {
            mpUnit->setObjectMessage(mpObjMsg, pMsg, 0u, false);
        }
        if (mpObjMsg != nullptr && mpTextL != nullptr && mpTextC != nullptr && mpTextR != nullptr) {
            mpTextC->setSize(MtFloat2(mpObjMsg->getMessageWidth(), mpTextC->getSize().y));
            mpTextR->setPositionX(mpObjMsg->getMessageWidth());
            mpObjMsg->setSize(MtFloat2(mpObjMsg->getMessageWidth(), mpObjMsg->getMessageHeight()));
        }
    }
}

f32 uGUIBase::cReferenceUITooltip::getMessageWidth() const {
    if (mpObjMsg != nullptr) {
        return mpObjMsg->getMessageWidth();
    } else {
        return 0.0f;
    }
}

f32 uGUIBase::cReferenceUITooltip::getMessageHeight() const {
    if (mpObjMsg != nullptr) {
        return mpObjMsg->getMessageHeight();
    } else {
        return 0.0f;
    }
}

MtObject* uGUIBase::cReferenceUIIconFriend::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cReferenceUIIconFriend;
}

uGUIBase::cReferenceUIIconFriend::cReferenceUIIconFriend() {
}

void uGUIBase::cReferenceUIIconFriend::setup(uGUIBase* pUnit, cGUIInstance* pInst) {
    setParentUnit(pUnit);
    registerThis();
    kindCast(mpInstance, pInst);
}

void uGUIBase::cReferenceUIIconFriend::setStatus(u32 status) {
    if (mpInstance == nullptr) {
        return;
    }
    mpInstance->setCurrentFrame(static_cast<float>(status), true);
}

MtObject* uGUIBase::cScreenAdjustPos::MyDTI::newInstance() const {
    return new (16u) cScreenAdjustPos;
}

uGUIBase::cScreenAdjustPos::cScreenAdjustPos() : mBasePos(MtVector4::Zero), mEndPos(MtVector4::Zero), m2DScreenDir(MtVector4::Zero), mOverSize(MtVector3::One) {
    mScale = MtVector3::One;
    mLenMax = 1000.0f;
    mScaleMax = 0.5f;
    mIsScreenOut = false;
}

MtObject* uGUIBase::cAdjustableWindow::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cAdjustableWindow;
}

uGUIBase::cAdjustableWindow::cAdjustableWindow() {
    this->mpInstance = nullptr;
    this->mpObjWindows.fill(nullptr);
    this->mDefaultSize = ::MtSize::Zero;
    this->mDefaultCenterSize = ::MtSize::Zero;
}

void uGUIBase::cAdjustableWindow::_setup9(uGUIBase* pUnit, cGUIInstance* pInst, const u32* table, u32 arrayNum, u32 stIdx) {
    mpUnit = pUnit;
    mpInstance = pInst;
    mpObjWindows.fill(nullptr);
    applyObjectFromId(mpObjWindows[CELL_LT], pInst, table[stIdx++]);
    applyObjectFromId(mpObjWindows[CELL_CT], pInst, table[stIdx++]);
    applyObjectFromId(mpObjWindows[CELL_RT], pInst, table[stIdx++]);
    applyObjectFromId(mpObjWindows[CELL_LB], pInst, table[stIdx++]);
    applyObjectFromId(mpObjWindows[CELL_CB], pInst, table[stIdx++]);
    applyObjectFromId(mpObjWindows[CELL_RB], pInst, table[stIdx++]);
    applyObjectFromId(mpObjWindows[CELL_LC], pInst, table[stIdx++]);
    applyObjectFromId(mpObjWindows[CELL_RC], pInst, table[stIdx++]);
    applyObjectFromId(mpObjWindows[CELL_CC], pInst, table[stIdx]);
    mDefaultSize = getWindowSize();
    mDefaultCenterSize = getSize(CELL_CC);
}

void uGUIBase::cAdjustableWindow::_setup8(uGUIBase* pUnit, cGUIInstance* pInst, const u32* table, u32 arrayNum, u32 stIdx) {
    mpUnit = pUnit;
    mpInstance = pInst;
    mpObjWindows.fill(nullptr);
    applyObjectFromId(mpObjWindows[CELL_LT], pInst, table[stIdx++]);
    applyObjectFromId(mpObjWindows[CELL_CT], pInst, table[stIdx++]);
    applyObjectFromId(mpObjWindows[CELL_RT], pInst, table[stIdx++]);
    applyObjectFromId(mpObjWindows[CELL_LB], pInst, table[stIdx++]);
    applyObjectFromId(mpObjWindows[CELL_CB], pInst, table[stIdx++]);
    applyObjectFromId(mpObjWindows[CELL_RB], pInst, table[stIdx++]);
    applyObjectFromId(mpObjWindows[CELL_LC], pInst, table[stIdx++]);
    applyObjectFromId(mpObjWindows[CELL_RC], pInst, table[stIdx]);
    mDefaultSize = getWindowSize();
    mDefaultCenterSize.w = static_cast<s32>(getSize(CELL_CT).w);
    mDefaultCenterSize.h = static_cast<s32>(getSize(CELL_LC).h);
}

__attribute__((weak)) void uGUIBase::cAdjustableWindow::_setWindowData(uGUIBase::cAdjustableWindow::CELL align, MtSize& size, MtFloat2& ofs) {
    DDON_STUB("uGUIBase::cAdjustableWindow::_setWindowData")
    /* stub */
}

uGUIBase::cScrollCtrl::cScrollCtrl() : mpInstNullScroll(nullptr) {
    mNullDefaultPos = 0.0f;
    mScrollDist = 64;
    mIsAutoUpdateMouseOperation = true;
}

void uGUIBase::cScrollCtrl::setSliderPos(f32 scroll_pos, bool isImmediate) {
    const f32 target_pos = std::max(0.0f, std::min(mBar.getMoveRange(), scroll_pos));
        if (isImmediate) {
            mPosCtrl.setPos(target_pos);
            mBar.setSliderPos(target_pos);
            cGUIUtility::setPosY(mpInstNullScroll, mNullDefaultPos - target_pos);
        } else {
            mPosCtrl.start(target_pos, 4.0f);
        }
}

f32 uGUIBase::cScrollCtrl::getSliderPos() {
    if (mpInstNullScroll != nullptr) {
        return -(mpInstNullScroll->mPosition.y - mNullDefaultPos);
    } else {
        return -(0.0f - mNullDefaultPos);
    }
}

void uGUIBase::cScrollCtrl::moveScroll(s32 scroll_num) {
    if (scroll_num != 0) {
        f32 pos = mPosCtrl.getTargetPos() + scroll_num * mScrollDist;
        setSliderPos(pos, false);
        const f32 near_dist = 3.0f;
        if (scroll_num < 0) {
            if (pos < near_dist) {
                setSliderPos(0.0f, false);
            }
        } else {
            const f32 bottom = mBar.getMoveRange();
            if (bottom - pos < near_dist) {
                setSliderPos(bottom, false);
            }
        }
    }
}

bool uGUIBase::cScrollCtrl::update(f32 delta_time) {
    if (mIsAutoUpdateMouseOperation && updateMouseOperation(delta_time)) {
        return true;
    }
    return updateScroll(delta_time);
}

bool uGUIBase::cScrollCtrl::updateScroll(f32 delta_time) {
    if (mPosCtrl.update(delta_time)) {
        mBar.setSliderPos(mPosCtrl.getPos());
        cGUIUtility::setPosY(mpInstNullScroll, mNullDefaultPos - mPosCtrl.getPos());
        return true;
    }
    return false;
}

bool uGUIBase::cScrollCtrl::updateMouseOperation(f32 delta_time) {
    mBar.execute(false);
    if (mBar.isDrag()) {
        setSliderPos(mBar.mScrollPos, true);
        return true;
    }
    const s32 dir = mBar.getWheelMoveDir();
    if (dir != 0) {
        f32 target_pos = static_cast<f32>(dir * mScrollDist) + mPosCtrl.getTargetPos();
        const f32 range = mBar.mListRange - mBar.mDispRange;
        target_pos = target_pos < range ? target_pos : range;
        target_pos = target_pos > 0.0f ? target_pos : 0.0f;
        mPosCtrl.mTargetPos.x = target_pos;
        mPosCtrl.mTargetPos.y = 0.0f;
        const f32 dist_x = mPosCtrl.mPos.x - mPosCtrl.mTargetPos.x;
        const f32 dist_y = mPosCtrl.mPos.y - mPosCtrl.mTargetPos.y;
        mPosCtrl.mDist.x = dist_x;
        mPosCtrl.mDist.y = dist_y;
        mPosCtrl.mFrame = ((dist_x == MtVector2::Zero.x) & (dist_y == MtVector2::Zero.y)) ? 1.1920929e-07f : 4.0f;
        mPosCtrl.mTimer = mPosCtrl.mFrame;
    }
    if (mIsAutoUpdateMouseOperation) {
        return false;
    }
    return updateScroll(delta_time);
}

MtObject* uGUIBase::cScrollListItemBase::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cScrollListItemBase;
}

void uGUIBase::cScrollListItemBase::operator delete(void* p_addr) {
    uGUIBase::cScrollListItemBase::getAllocator()->memFree(p_addr);
}

MtObject* uGUIBase::cScrollListInfoBase::MyDTI::newInstance() const {
    return new (16u) uGUIBase::cScrollListInfoBase(0.0f, 0.0f);
}

void uGUIBase::cScrollListInfoBase::addMouseTouchList(cControl* pCtrl, s32 pos) {
    if (pCtrl == nullptr) {
        return;
    }
    if (mpItem == nullptr) {
        return;
    }
    adjustMouseCollisionSize(mpItem->mpObjMouseCollision);
    pCtrl->addMouseTouchListLight(mpItem->mpInstMouseCollision, mpItem->mpObjMouseCollision, pos, -1);
}

void uGUIBase::cScrollListInfoBase::adjustMouseCollisionSize(cGUIObject* objMouseCollision) {
    if (objMouseCollision == nullptr) {
        return;
    }
    cGUIUtility::AdjustMouseCollisionSize(static_cast<cGUIObjPolygon*>(objMouseCollision), mMouseBottomPos - mMouseTopPos);
}

void uGUIBase::cScrollList::setupList(f32 bar_length, f32 disp_range, bool isResetPos) {
    cScrollListInfoBase* pInfo;
    f32 list_range = 0.0f;
    for (u32 i = 0; i < mInfoArray.length(); ++i) {
        pInfo = mInfoArray[i];
        if (pInfo != nullptr) {
            list_range = pInfo->mBottomPos > list_range ? pInfo->mBottomPos : list_range;
            if (pInfo->mMouseTopPos == 0.0f && pInfo->mMouseBottomPos == 0.0f) {
                pInfo->mMouseTopPos = pInfo->mTopPos;
                pInfo->mMouseBottomPos = pInfo->mBottomPos;
            }
        }
    }
    mBar.setSize(bar_length, list_range, disp_range, true);
    if (isResetPos) {
        resetPos();
        mListPos = 0;
    }
}

void uGUIBase::cScrollList::clear() {
    cScrollListInfoBase* pInfo;
    for (u32 i = 0; i < mInfoArray.length(); i++) {
        pInfo = mInfoArray[i];
        if (pInfo != nullptr) {
            pInfo->mpItem = nullptr;
            pInfo->mIsVisible = false;
            pInfo->mIsMouseCheck = false;
        }
    }
    for (u32 i = 0; i < mVisualInfoArray.length(); i++) {
        pInfo = mVisualInfoArray[i];
        if (pInfo != nullptr) {
            pInfo->mpItem = nullptr;
            pInfo->mIsVisible = false;
        }
    }
    mPointObjPos = MtVector2::Zero;
    if (mpOwner != nullptr && mpHideFunc != nullptr) {
        cScrollListItemBase* pItem;
        for (u32 i = 0; i < mItemArray.length(); i++) {
            pItem = mItemArray[i];
            if (pItem != nullptr) {
                if (pItem->mpInstBase != nullptr) {
                    pItem->mpInstBase->setVisible(false);
                    pItem->mpInstBase->setExecute(false);
                }
                (mpOwner->*mpHideFunc)(pItem);
                pItem->mIsVisible = false;
                pItem->setUseIndex(-1);
            }
        }
        for (u32 i = 0; i < mVisualItemArray.length(); i++) {
            pItem = mVisualItemArray[i];
            if (pItem != nullptr) {
                if (pItem->mpInstBase != nullptr) {
                    pItem->mpInstBase->setVisible(false);
                    pItem->mpInstBase->setExecute(false);
                }
                (mpOwner->*mpHideFunc)(pItem);
                pItem->mIsVisible = false;
                pItem->setUseIndex(-1);
            }
        }
    }
    if (mpVCtrl != nullptr) {
        mpVCtrl->clearMouseTouchList();
    }
    mDispNum = 0;
    mClearFirst = true;
}

void uGUIBase::cScrollList::setupCtrl(bool useLR) {
    mIsInputEvent = false;
    mpMsgEventFunc = nullptr;
    if (mpOwner != nullptr) {
        mpOwner->deleteControl(mpVCtrl);
        if (length() != 0) {
            mpVCtrl = mpOwner->createControl<cVerticalList>(length(), nullptr, mDispNum);
            if (mpVCtrl != nullptr) {
                mpVCtrl->setUsePresetSE(true);
                mpVCtrl->setFocus(true);
                mpVCtrl->setTrgLoop(true);
                mpVCtrl->setMessageEvent(&uGUIBase::evCtrlScrollListUp, nGUIExt::TRG_UP, this);
                mpVCtrl->setMessageEvent(&uGUIBase::evCtrlScrollListDown, nGUIExt::TRG_DOWN, this);
                if (useLR) {
                    cVerticalList* ctrl = mpVCtrl;
                    ctrl->setScrollList(true);
                    ctrl->setPresetSE(nGUIExt::TRG_LEFT, 2);
                    ctrl->setPresetSE(nGUIExt::TRG_RIGHT, 2);
                    mpVCtrl->setMessageEvent(&uGUIBase::evCtrlScrollListLeft, nGUIExt::TRG_LEFT, this);
                    mpVCtrl->setMessageEvent(&uGUIBase::evCtrlScrollListRight, nGUIExt::TRG_RIGHT, this);
                }
                mpVCtrl->setMessageEvent(&uGUIBase::evCtrlScrollListMouseSelect, nGUIExt::MOUSE_SELECT, this);
                mpVCtrl->setMessageEvent(&uGUIBase::evCtrlScrollListMouseDecide, nGUIExt::MOUSE_DECIDE, this);
                mpVCtrl->setMessageEventOOMT(&uGUIBase::evCtrlScrollListMouseLClickOOMT, nGUIExt::MOUSE_LCLICK, this);
                mpVCtrl->setMessageEvent(&uGUIBase::evCtrlScrollListDecide, nGUIExt::TRG_DECIDE, this);
                mpVCtrl->setMessageEvent(&uGUIBase::evCtrlScrollListTopbtn, nGUIExt::TRG_TOPBTN, this);
                mpVCtrl->setMessageEvent(&uGUIBase::evCtrlScrollListChkout, nGUIExt::TRG_CHKOUT, this);
                mpVCtrl->setPresetSE(nGUIExt::MOUSE_SELECT, 2);
                mpVCtrl->setPresetSE(nGUIExt::MOUSE_DECIDE, 4);
                mpVCtrl->setPresetSE(nGUIExt::NOT_SELECT, 0);
            }
        } else {
            mpVCtrl = nullptr;
        }
    }
}

__attribute__((weak)) void uGUIBase::cScrollList::updateListItem() {
    DDON_STUB("uGUIBase::cScrollList::updateListItem")
    /* stub */
}

void uGUIBase::cScrollList::setupList(cGUIInstNull* pInstMask, u32 topObjId, u32 centerObjId, u32 bottomObjId, s32 currentPos, f32 sliderPos, bool useLR) {
    cGUIObjPolygon* ppoly = nullptr;
    
    f32 bar_length = 100.0f;
    f32 disp_range = 100.0f;
    f32 visible_top = 0.0f;
    f32 visible_bottom = 100.0f;
    
    ppoly = pInstMask != nullptr ? static_cast<cGUIObjPolygon*>(static_cast<cGUIInstAnimation*>(pInstMask)->getObjectFromId(centerObjId)) : nullptr;
    if (ppoly != nullptr) {
        bar_length = ppoly->getSize().y;
        disp_range = bar_length;
        visible_bottom = bar_length;
    }
    
    setupList(bar_length, disp_range, visible_top, visible_bottom, currentPos, sliderPos, useLR);
}

void uGUIBase::cScrollList::clearCursorFocus() {
    mIsCursorClear = true;
    if (mCursor.mpInstance != nullptr) {
        mCursor.mpInstance->setVisible(false);
    }
    setListFocus(true);
}

u32 uGUIBase::evCtrlScrollListUp(cControl::Message* msg) {
    cScrollList* pScrollList = static_cast<cScrollList*>(msg->pData);
    if (pScrollList->mpMsgEventFunc != static_cast<uGUIBase::cScrollList::MsgEventFunc>(0)) {
        if ((pScrollList->mpOwner->*pScrollList->mpMsgEventFunc)(msg)) {
            pScrollList->mIsInputEvent = true;
            if (pScrollList->mIsPullDown) {
                mInputEventId = 44;
            } else {
                mInputEventId = 9;
            }
        }
    } else {
        pScrollList->mIsInputEvent = true;
        if (pScrollList->mIsPullDown) {
            mInputEventId = 44;
        } else {
            mInputEventId = 9;
        }
    }
    return 0;
}

u32 uGUIBase::evCtrlScrollListDown(cControl::Message* msg) {
    cScrollList* pScrollList = static_cast<cScrollList*>(msg->pData);
    if (pScrollList->mpMsgEventFunc != static_cast<uGUIBase::cScrollList::MsgEventFunc>(0)) {
        if ((pScrollList->mpOwner->*pScrollList->mpMsgEventFunc)(msg)) {
            pScrollList->mIsInputEvent = true;
            if (pScrollList->mIsPullDown) {
                mInputEventId = 44;
            } else {
                mInputEventId = 10;
            }
        }
    } else {
        pScrollList->mIsInputEvent = true;
        if (pScrollList->mIsPullDown) {
            mInputEventId = 44;
        } else {
            mInputEventId = 10;
        }
    }
    return 0;
}

u32 uGUIBase::evCtrlScrollListLeft(cControl::Message* msg) {
    cScrollList* pScrollList = static_cast<cScrollList*>(msg->pData);
    if (pScrollList->mpMsgEventFunc != static_cast<uGUIBase::cScrollList::MsgEventFunc>(0)) {
        if ((pScrollList->mpOwner->*pScrollList->mpMsgEventFunc)(msg)) {
            pScrollList->mIsInputEvent = true;
            if (pScrollList->mIsPullDown) {
                mInputEventId = 44;
            } else {
                mInputEventId = 11;
            }
        }
    } else {
        pScrollList->mIsInputEvent = true;
        if (pScrollList->mIsPullDown) {
            mInputEventId = 44;
        } else {
            mInputEventId = 11;
        }
    }
    return 0;
}

u32 uGUIBase::evCtrlScrollListRight(cControl::Message* msg) {
    cScrollList* pScrollList = static_cast<cScrollList*>(msg->pData);
    if (pScrollList->mpMsgEventFunc != static_cast<uGUIBase::cScrollList::MsgEventFunc>(0)) {
        if ((pScrollList->mpOwner->*pScrollList->mpMsgEventFunc)(msg)) {
            pScrollList->mIsInputEvent = true;
            if (pScrollList->mIsPullDown) {
                mInputEventId = 44;
            } else {
                mInputEventId = 12;
            }
        }
    } else {
        pScrollList->mIsInputEvent = true;
        if (pScrollList->mIsPullDown) {
            mInputEventId = 44;
        } else {
            mInputEventId = 12;
        }
    }
    return 0;
}

u32 uGUIBase::evCtrlScrollListMouseSelect(cControl::Message* msg) {
    cScrollList* pScrollList = static_cast<cScrollList*>(msg->pData);
    if (pScrollList->mpMsgEventFunc != static_cast<uGUIBase::cScrollList::MsgEventFunc>(0)) {
        if ((pScrollList->mpOwner->*pScrollList->mpMsgEventFunc)(msg)) {
            pScrollList->mIsInputEvent = true;
            pScrollList->mClickVol = msg->click_vol;
            if (pScrollList->mIsPullDown) {
                mInputEventId = 49;
            } else {
                mInputEventId = 13;
            }
        }
    } else {
        pScrollList->mIsInputEvent = true;
        pScrollList->mClickVol = msg->click_vol;
        if (pScrollList->mIsPullDown) {
            mInputEventId = 49;
        } else {
            mInputEventId = 13;
        }
    }
    return 0;
}

u32 uGUIBase::evCtrlScrollListMouseDecide(cControl::Message* msg) {
    cScrollList* pScrollList = static_cast<cScrollList*>(msg->pData);
    if (pScrollList->mpMsgEventFunc != static_cast<uGUIBase::cScrollList::MsgEventFunc>(0)) {
        if ((pScrollList->mpOwner->*pScrollList->mpMsgEventFunc)(msg)) {
            pScrollList->mIsInputEvent = true;
            pScrollList->mClickVol = msg->click_vol;
            if (pScrollList->isDecideEventSMenu()) {
                mInputEventId = 4;
                mSMENUdecide = true;
            } else {
                if (pScrollList->mIsPullDown) {
                    mInputEventId = 50;
                } else {
                    mInputEventId = 14;
                }
            }
        }
    } else {
        pScrollList->mIsInputEvent = true;
        pScrollList->mClickVol = msg->click_vol;
        if (pScrollList->isDecideEventSMenu()) {
            mInputEventId = 4;
            mSMENUdecide = true;
        } else {
            if (pScrollList->mIsPullDown) {
                mInputEventId = 50;
            } else {
                mInputEventId = 14;
            }
        }
    }
    return 0;
}

u32 uGUIBase::evCtrlScrollListMouseLClickOOMT(cControl::Message* msg) {
    uGUIBase::cScrollList* pScrollList = static_cast<uGUIBase::cScrollList*>(msg->pData);
    if (pScrollList->isPullDown()) {
        setInputEvent(INPUTEVENT_PULLDOWN_LCLICK_OOMT);
        pScrollList->setIsInputEvent(true);
    }
    return 0;
}

u32 uGUIBase::evCtrlScrollListDecide(cControl::Message* msg) {
    cScrollList* pScrollList = static_cast<cScrollList*>(msg->pData);
    if (pScrollList->mpMsgEventFunc != static_cast<uGUIBase::cScrollList::MsgEventFunc>(0)) {
        if ((pScrollList->mpOwner->*pScrollList->mpMsgEventFunc)(msg)) {
            pScrollList->mIsInputEvent = true;
            if (pScrollList->isAdjustDecide()) {
                if (pScrollList->mpVCtrl != nullptr) {
                    if ((pScrollList->mpVCtrl->mCtrlF & 8u) == 0) {
                        if (static_cast<unsigned int>(pScrollList->mpVCtrl->mCurrentPos) < pScrollList->mInfoArray.mLength) {
                            if (pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos] != nullptr) {
                                if (static_cast<cScrollListInfoBase*>(pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos])->mIsCheckScroll) {
                                    if (pScrollList->mPosCtrl.getTargetPos() > static_cast<cScrollListInfoBase*>(pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos])->mTopPos) {
                                        if (pScrollList->mIsPullDown) {
                                            mInputEventId = 44;
                                        } else {
                                            mInputEventId = 15;
                                        }
                                    } else {
                                        if (static_cast<cScrollListInfoBase*>(pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos])->mBottomPos > (pScrollList->mPosCtrl.getTargetPos() + pScrollList->mBar.mDispRange)) {
                                            if (pScrollList->mIsPullDown) {
                                                mInputEventId = 44;
                                            } else {
                                                mInputEventId = 15;
                                            }
                                        }
                                    }
                                } else {
                                    if (!static_cast<cScrollListInfoBase*>(pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos])->mIsVisible) {
                                        if (pScrollList->mIsPullDown) {
                                            mInputEventId = 44;
                                        } else {
                                            mInputEventId = 15;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        pScrollList->mIsInputEvent = true;
        if (pScrollList->isAdjustDecide()) {
            if (pScrollList->mpVCtrl != nullptr) {
                if ((pScrollList->mpVCtrl->mCtrlF & 8u) == 0) {
                    if (static_cast<unsigned int>(pScrollList->mpVCtrl->mCurrentPos) < pScrollList->mInfoArray.mLength) {
                        if (pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos] != nullptr) {
                            if (static_cast<cScrollListInfoBase*>(pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos])->mIsCheckScroll) {
                                if (pScrollList->mPosCtrl.getTargetPos() > static_cast<cScrollListInfoBase*>(pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos])->mTopPos) {
                                    if (pScrollList->mIsPullDown) {
                                        mInputEventId = 44;
                                    } else {
                                        mInputEventId = 15;
                                    }
                                } else {
                                    if (static_cast<cScrollListInfoBase*>(pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos])->mBottomPos > (pScrollList->mPosCtrl.getTargetPos() + pScrollList->mBar.mDispRange)) {
                                        if (pScrollList->mIsPullDown) {
                                            mInputEventId = 44;
                                        } else {
                                            mInputEventId = 15;
                                        }
                                    }
                                }
                            } else {
                                if (!static_cast<cScrollListInfoBase*>(pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos])->mIsVisible) {
                                    if (pScrollList->mIsPullDown) {
                                        mInputEventId = 44;
                                    } else {
                                        mInputEventId = 15;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

u32 uGUIBase::evCtrlScrollListTopbtn(cControl::Message* msg) {
    cScrollList* pScrollList = static_cast<cScrollList*>(msg->pData);
    if (pScrollList->mpMsgEventFunc != static_cast<uGUIBase::cScrollList::MsgEventFunc>(0)) {
        if ((pScrollList->mpOwner->*pScrollList->mpMsgEventFunc)(msg)) {
            pScrollList->mIsInputEvent = true;
            if (pScrollList->isAdjustTopbtn()) {
                if (pScrollList->mpVCtrl != nullptr) {
                    if ((pScrollList->mpVCtrl->mCtrlF & 8u) == 0) {
                        if (static_cast<unsigned int>(pScrollList->mpVCtrl->mCurrentPos) < pScrollList->mInfoArray.mLength) {
                            if (pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos] != nullptr) {
                                if (static_cast<cScrollListInfoBase*>(pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos])->mIsCheckScroll) {
                                    if (pScrollList->mPosCtrl.getTargetPos() > static_cast<cScrollListInfoBase*>(pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos])->mTopPos) {
                                        if (pScrollList->mIsPullDown) {
                                            mInputEventId = 44;
                                        } else {
                                            mInputEventId = 15;
                                        }
                                    } else {
                                        if (static_cast<cScrollListInfoBase*>(pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos])->mBottomPos > (pScrollList->mPosCtrl.getTargetPos() + pScrollList->mBar.mDispRange)) {
                                            if (pScrollList->mIsPullDown) {
                                                mInputEventId = 44;
                                            } else {
                                                mInputEventId = 15;
                                            }
                                        }
                                    }
                                } else {
                                    if (!static_cast<cScrollListInfoBase*>(pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos])->mIsVisible) {
                                        if (pScrollList->mIsPullDown) {
                                            mInputEventId = 44;
                                        } else {
                                            mInputEventId = 15;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        pScrollList->mIsInputEvent = true;
        if (pScrollList->isAdjustTopbtn()) {
            if (pScrollList->mpVCtrl != nullptr) {
                if ((pScrollList->mpVCtrl->mCtrlF & 8u) == 0) {
                    if (static_cast<unsigned int>(pScrollList->mpVCtrl->mCurrentPos) < pScrollList->mInfoArray.mLength) {
                        if (pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos] != nullptr) {
                            if (static_cast<cScrollListInfoBase*>(pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos])->mIsCheckScroll) {
                                if (pScrollList->mPosCtrl.getTargetPos() > static_cast<cScrollListInfoBase*>(pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos])->mTopPos) {
                                    if (pScrollList->mIsPullDown) {
                                        mInputEventId = 44;
                                    } else {
                                        mInputEventId = 15;
                                    }
                                } else {
                                    if (static_cast<cScrollListInfoBase*>(pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos])->mBottomPos > (pScrollList->mPosCtrl.getTargetPos() + pScrollList->mBar.mDispRange)) {
                                        if (pScrollList->mIsPullDown) {
                                            mInputEventId = 44;
                                        } else {
                                            mInputEventId = 15;
                                        }
                                    }
                                }
                            } else {
                                if (!static_cast<cScrollListInfoBase*>(pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos])->mIsVisible) {
                                    if (pScrollList->mIsPullDown) {
                                        mInputEventId = 44;
                                    } else {
                                        mInputEventId = 15;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

u32 uGUIBase::evCtrlScrollListChkout(cControl::Message* msg) {
    cScrollList* pScrollList = static_cast<cScrollList*>(msg->pData);
    if (pScrollList->mpMsgEventFunc != static_cast<uGUIBase::cScrollList::MsgEventFunc>(0)) {
        if ((pScrollList->mpOwner->*pScrollList->mpMsgEventFunc)(msg)) {
            pScrollList->mIsInputEvent = true;
            if (pScrollList->isAdjustChkout()) {
                if (pScrollList->mpVCtrl != nullptr) {
                    if ((pScrollList->mpVCtrl->mCtrlF & 8u) == 0) {
                        if (static_cast<unsigned int>(pScrollList->mpVCtrl->mCurrentPos) < pScrollList->mInfoArray.mLength) {
                            if (pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos] != nullptr) {
                                if (static_cast<cScrollListInfoBase*>(pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos])->mIsCheckScroll) {
                                    if (pScrollList->mPosCtrl.getTargetPos() > static_cast<cScrollListInfoBase*>(pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos])->mTopPos) {
                                        if (pScrollList->mIsPullDown) {
                                            mInputEventId = 44;
                                        } else {
                                            mInputEventId = 15;
                                        }
                                    } else {
                                        if (static_cast<cScrollListInfoBase*>(pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos])->mBottomPos > (pScrollList->mPosCtrl.getTargetPos() + pScrollList->mBar.mDispRange)) {
                                            if (pScrollList->mIsPullDown) {
                                                mInputEventId = 44;
                                            } else {
                                                mInputEventId = 15;
                                            }
                                        }
                                    }
                                } else {
                                    if (!static_cast<cScrollListInfoBase*>(pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos])->mIsVisible) {
                                        if (pScrollList->mIsPullDown) {
                                            mInputEventId = 44;
                                        } else {
                                            mInputEventId = 15;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        pScrollList->mIsInputEvent = true;
        if (pScrollList->isAdjustChkout()) {
            if (pScrollList->mpVCtrl != nullptr) {
                if ((pScrollList->mpVCtrl->mCtrlF & 8u) == 0) {
                    if (static_cast<unsigned int>(pScrollList->mpVCtrl->mCurrentPos) < pScrollList->mInfoArray.mLength) {
                        if (pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos] != nullptr) {
                            if (static_cast<cScrollListInfoBase*>(pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos])->mIsCheckScroll) {
                                if (pScrollList->mPosCtrl.getTargetPos() > static_cast<cScrollListInfoBase*>(pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos])->mTopPos) {
                                    if (pScrollList->mIsPullDown) {
                                        mInputEventId = 44;
                                    } else {
                                        mInputEventId = 15;
                                    }
                                } else {
                                    if (static_cast<cScrollListInfoBase*>(pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos])->mBottomPos > (pScrollList->mPosCtrl.getTargetPos() + pScrollList->mBar.mDispRange)) {
                                        if (pScrollList->mIsPullDown) {
                                            mInputEventId = 44;
                                        } else {
                                            mInputEventId = 15;
                                        }
                                    }
                                }
                            } else {
                                if (!static_cast<cScrollListInfoBase*>(pScrollList->mInfoArray.getBuffer()[pScrollList->mpVCtrl->mCurrentPos])->mIsVisible) {
                                    if (pScrollList->mIsPullDown) {
                                        mInputEventId = 44;
                                    } else {
                                        mInputEventId = 15;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

void uGUIBase::cScrollList::setupCursor(cGUIInstance* pInst, const MtFloat2& size, f32 fDistY) {
    mCursor.setCtrlPos(0, false);
    mCursor.setup(mpOwner, pInst, size, fDistY);
    mCursor.setPosPointerReqAuto(true);
    mCursor.setVisible(false);
}

void uGUIBase::cScrollList::setListFocus(bool isClear) {
    if (mpOwner == nullptr) {
        return;
    }
    cScrollListItemBase* pItem;
    for (u32 i = 0; i < mItemArray.length(); ++i) {
        pItem = mItemArray[i];
        if (pItem != nullptr && (pItem->mpInstFocus != nullptr || pItem->mpRefUIFocus != nullptr)) {
            if (pItem->mIsVisible) {
                cScrollListInfoBase* pInfo = mInfoArray[pItem->getUseIndex()];
                s32 useIndex = pItem->getUseIndex();
                bool isCursorOn = useIndex == mListPos;
                u32 oldSequeceId = cGUIUtility::getSequenceId(pItem->mpInstFocus);
                if (pInfo != nullptr && pInfo->mIsDisable) {
                    cGUIUtility::setSequenceId(pItem->mpInstFocus, pItem->getDisableSeqID(), false);
                } else if (isCursorOn) {
                    if (mIsDecide) {
                        cGUIUtility::setSequenceId(pItem->mpInstFocus, pItem->getSelectSeqID(), false);
                    } else {
                        if (isClear) {
                            cGUIUtility::setSequenceId(pItem->mpInstFocus, pItem->getDefaultSeqID(), false);
                        } else {
                            cGUIUtility::setSequenceId(pItem->mpInstFocus, pItem->getFocusSeqID(), false);
                        }
                    }
                } else {
                    cGUIUtility::setSequenceId(pItem->mpInstFocus, pItem->getDefaultSeqID(), false);
                }
                pItem->setRefUIFocus(isCursorOn);
                if (mSeqChangeCallSetupFunc) {
                    if (mpOwner != nullptr && mpSetupFunc != nullptr &&
                        oldSequeceId != cGUIUtility::getSequenceId(pItem->mpInstFocus)) {
                        (mpOwner->*mpSetupFunc)(pItem, pInfo, useIndex);
                    }
                }
                if (pInfo != nullptr) {
                    pInfo->adjustMouseCollisionSize(pItem->mpObjMouseCollision);
                }
            }
        }
    }
}

void uGUIBase::cScrollList::setListPos(u32 pos, bool isImmediate) {
    f32 directPos = 0.0f;
    if (pos < mInfoArray.length()) {
        cScrollListInfoBase* pInfo = mInfoArray[pos];
        if (pInfo != nullptr) {
            if (pInfo->mIsCheckScroll) {
                const f32 screen_height = mBar.getDispRange();
                const f32 scroll_top = mPosCtrl.getTargetPos();
                const f32 scroll_bottom = scroll_top + screen_height;
                if (pInfo->mTopPos < scroll_top) {
                    setSliderPos(pInfo->mTopPos, isImmediate);
                } else if (pInfo->mBottomPos > scroll_bottom) {
                    setSliderPos(pInfo->mBottomPos - screen_height, isImmediate);
                }
            }
            directPos = pInfo->mMouseTopPos;
        }
    }
    mListPos = pos;
    mPointObjPos = MtVector2::Zero;
    if (mpVCtrl != nullptr) {
        mpVCtrl->setCurrentPos(pos, false);
    }
    if (mIsDirectPosSet) {
        mCursor.setCtrlPos(mListPos, directPos, isImmediate);
    } else {
        mCursor.setCtrlPos(mListPos, isImmediate);
    }
    setListFocus(false);
    if (isImmediate) {
        updateListItem();
    }
}

bool uGUIBase::cScrollList::isVisiblePos() {
    int t0 = (mpVCtrl != nullptr) ? mpVCtrl->getCurrentPos() : 0;
    if (static_cast<unsigned int>(t0) < mInfoArray.mLength) {
        if (mInfoArray.getBuffer()[t0] != nullptr) {
            if (static_cast<cScrollListInfoBase*>(mInfoArray.getBuffer()[t0])->mIsCheckScroll) {
                if (mPosCtrl.getTargetPos() > static_cast<cScrollListInfoBase*>(mInfoArray.getBuffer()[t0])->mTopPos) {
                    return false;
                } else {
                    return !(static_cast<cScrollListInfoBase*>(mInfoArray.getBuffer()[t0])->mBottomPos > (mPosCtrl.getTargetPos() + mBar.mDispRange));
                }
            } else {
                return static_cast<cScrollListInfoBase*>(mInfoArray.getBuffer()[t0])->mIsVisible;
            }
        } else {
            return true;
        }
    } else {
        return true;
    }
}

void uGUIBase::cScrollList::updateCursor() {
    s32 index = mCursor.getCtrlPos();
    if (index < mInfoArray.length()) {
        cScrollListInfoBase* pInfo = mInfoArray[index];
        if (pInfo != nullptr) {
            if (mCursor.isVisible()) {
                if (!pInfo->mIsVisible) {
                    mCursor.setVisible(false);
                }
            } else if (pInfo->mIsVisible) {
                if (!mIsCursorClear) {
                    mCursor.setVisible(true);
                }
            }
        }
    } else {
        if (mCursor.isVisible()) {
            mCursor.setVisible(false);
        }
    }
    mCursor.update();
}

void uGUIBase::cScrollList::setupPointerPos(uGUIBase::cScrollListItemBase* pItem) {
    if (pItem != nullptr) {
        if (pItem->mpObjPointerTarget != nullptr) {
            mPointObjPos = cGUIUtility::getScreenPos(pItem->mpObjPointerTarget);
        } else if (pItem->mpInstPointerTarget != nullptr) {
            mPointObjPos = cGUIUtility::getScreenPos(pItem->mpInstPointerTarget);
        }
        if (mPointObjPos != MtVector2::Zero) {
            if (mpOwner != nullptr) {
                mPointerPos = mPointObjPos + MtVector2(mpOwner->mPos);
            }
            mPointerPos.y -= mPosCtrl.getMoveLength();
            static_cast<sGUIExt*>(sGUI::getInstance())->setPointerPosReq(mpOwner, mPointerPos, mPointerPrio, getPrioGrp(), nullptr);
        }
    } else {
        mPointObjPos = MtVector2::Zero;
    }
}

bool uGUIBase::cScrollList::updateMouseOperation(f32 delta_time) {
    if (mpVCtrl != nullptr) {
        if (!mpVCtrl->isExecuteEnable() || !mpVCtrl->isMouseMove()) {
            return false;
        }
    }
    mBar.execute(false);
    if (mBar.isDrag()) {
        setSliderPos(mBar.mScrollPos, true);
        updateListItem();
        return true;
    }
    const s32 dir = mBar.getWheelMoveDir();
    if (dir != 0) {
        f32 target_pos = static_cast<f32>(dir * mScrollDist) + mPosCtrl.getTargetPos();
        const f32 range = mBar.mListRange - mBar.mDispRange;
        target_pos = target_pos < range ? target_pos : range;
        target_pos = target_pos > 0.0f ? target_pos : 0.0f;
        mPosCtrl.mTargetPos.x = target_pos;
        mPosCtrl.mTargetPos.y = 0.0f;
        const f32 dist_x = mPosCtrl.mPos.x - mPosCtrl.mTargetPos.x;
        const f32 dist_y = mPosCtrl.mPos.y - mPosCtrl.mTargetPos.y;
        mPosCtrl.mDist.x = dist_x;
        mPosCtrl.mDist.y = dist_y;
        mPosCtrl.mFrame = ((dist_x == MtVector2::Zero.x) & (dist_y == MtVector2::Zero.y)) ? 1.1920929e-07f : 4.0f;
        mPosCtrl.mTimer = mPosCtrl.mFrame;
    }
    if (!mIsAutoUpdateMouseOperation && cScrollCtrl::updateScroll(delta_time)) {
        updateListItem();
        return true;
    }
    return false;
}

void uGUIBase::cScrollList::resetListItem() {
    clear();
    updateListItem();
}

void uGUIBase::cScrollList::setupAllItem() {
    if (mpOwner == nullptr || mpSetupFunc == nullptr) {
        return;
    }
    cScrollListInfoBase* pInfo;
    {
        const u32 info_num = mInfoArray.length();
        for (u32 i = 0; i < info_num; i++) {
            pInfo = mInfoArray[i];
            if (pInfo->mIsVisible && pInfo->mpItem != nullptr) {
                (mpOwner->*mpSetupFunc)(pInfo->mpItem, pInfo, i);
                pInfo->mpItem->setUseIndex(i);
            }
        }
    }
    {
        const u32 info_num = mVisualInfoArray.length();
        for (u32 i = 0; i < info_num; i++) {
            pInfo = mVisualInfoArray[i];
            if (pInfo->mIsVisible && pInfo->mpItem != nullptr) {
                (mpOwner->*mpSetupFunc)(pInfo->mpItem, pInfo, i);
                pInfo->mpItem->setUseIndex(i);
            }
        }
    }
}

void uGUIBase::cScrollList::setFocus(bool flag) {
    if (mpVCtrl == nullptr) {
        return;
    }
    mpVCtrl->setFocus(flag);
}

void uGUIBase::cScrollList::setEnableKey(bool flag) {
    if (mpVCtrl == nullptr) {
        return;
    }
    if (flag) {
        mpVCtrl->mCtrlF = mpVCtrl->mCtrlF & 0xFFFFFFF7u;
    } else {
        mpVCtrl->mCtrlF = mpVCtrl->mCtrlF | 8u;
    }
}

bool uGUIBase::cScrollList::moveEvent() {
    if (mIsInputEvent) {
        if (mpOwner->getInputEvent() <= 15u) {
            if ((((48640u >> (mpOwner->getInputEvent() & 31u)) & 1u) == 0) && (((16400u >> (mpOwner->getInputEvent() & 31u)) & 1u) == 0)) {
                return false;
            }
            if (mpVCtrl != nullptr) {
                setListPos(static_cast<u32>(mpVCtrl->getCurrentPos()), false);
            } else {
                setListPos(0u, false);
            }
            return true;
        }
    }
    return false;
}

u32 uGUIBase::cScrollList::getInputEvent() {
    if (mIsInputEvent) {
        return mpOwner->getInputEvent();
    } else {
        return 0;
    }
}

uGUIBase::cScrollListItemBase* uGUIBase::cScrollList::getCurrentItem() {
    int t0 = (mpVCtrl != nullptr) ? mpVCtrl->getCurrentPos() : 0;
    if (static_cast<unsigned int>(t0) < mInfoArray.mLength) {
        if (mInfoArray.getBuffer()[t0] != nullptr) {
            return static_cast<cScrollListInfoBase*>(mInfoArray.getBuffer()[t0])->mpItem;
        }
    }
    return nullptr;
}

void uGUIBase::cScrollList::setFocusCursor(bool bFocus) {
    if (bFocus) {
        mIsFocusCursor = true;
        if (mCursor.mpInstance != nullptr) {
            mCursor.mpInstance->setVisible(true);
        }
    } else {
        mIsFocusCursor = false;
        if (mCursor.mpInstance != nullptr) {
            mCursor.mpInstance->setVisible(false);
        }
    }
}

uGUIBase::cClanPolicyMessages::cClanPolicyMessages() : mMottoMsgObjs(), mDayMsgObjs(), mHourMsgObjs(), mFeatureMsgObjs() {
    mpParent = nullptr;
    mHour = 0;
    mFeature = 0;
    mMotto = 0;
    mDay = 0;
}

uGUIBase::cClanPolicyMessages::~cClanPolicyMessages() {
}

void uGUIBase::cClanPolicyMessages::setup(uGUIBase* unit, const uGUIBase::cClanPolicyMessages::MsgObjParam(&mottoMsgObjParams)[2], const uGUIBase::cClanPolicyMessages::MsgObjParam(&dayMsgObjParams)[1], const uGUIBase::cClanPolicyMessages::MsgObjParam(&hourMsgObjParams)[1], const uGUIBase::cClanPolicyMessages::MsgObjParam(&featureMsgObjParams)[4]) {
    mpParent = unit;
    if (unit != nullptr) {
        for (u32 i = 0; i < 2; i++) {
            mMottoMsgObjs.elems[i] = static_cast<cGUIObjMessage*>(unit->getObjectFromId(mottoMsgObjParams[i].mInstId, mottoMsgObjParams[i].mObjId));
        }
        for (u32 i = 0; i < 1; i++) {
            mDayMsgObjs.elems[i] = static_cast<cGUIObjMessage*>(unit->getObjectFromId(dayMsgObjParams[i].mInstId, dayMsgObjParams[i].mObjId));
        }
        for (u32 i = 0; i < 1; i++) {
            mHourMsgObjs.elems[i] = static_cast<cGUIObjMessage*>(unit->getObjectFromId(hourMsgObjParams[i].mInstId, hourMsgObjParams[i].mObjId));
        }
        for (u32 i = 0; i < 4; i++) {
            mFeatureMsgObjs.elems[i] = static_cast<cGUIObjMessage*>(unit->getObjectFromId(featureMsgObjParams[i].mInstId, featureMsgObjParams[i].mObjId));
        }
    }
}

__attribute__((weak)) void uGUIBase::cClanPolicyMessages::applyPolicy(u32 motto, u32 day, u32 hour, u32 feature) {
    DDON_STUB("uGUIBase::cClanPolicyMessages::applyPolicy")
    /* stub */
}

void uGUIBase::setServerErrorEnd(u32 ErrorCode) {
    end();
}

u32 uGUIBase::evCtrlControlMgrCancel(cControl::Message* pMsg) {
    cGUIControlMgr::stControl* pControl = static_cast<cGUIControlMgr::stControl*>(pMsg->pData);
    if (pControl != nullptr && pControl->mpMsgEventFunc != nullptr) {
        if (!(this->*pControl->mpMsgEventFunc)(pMsg)) {
            return 0;
        }
    }
    this->setInputEvent(16);
    return 1;
}

u32 uGUIBase::evCtrlControlMgrStart(cControl::Message* pMsg) {
    cGUIControlMgr::stControl* pControl = static_cast<cGUIControlMgr::stControl*>(pMsg->pData);
    if (pControl != nullptr && pControl->mpMsgEventFunc != nullptr) {
        if (!(this->*pControl->mpMsgEventFunc)(pMsg)) {
            return 0;
        }
    }
    this->setInputEvent(17);
    return 1;
}

u32 uGUIBase::evCtrlControlMgrDecide(cControl::Message* pMsg) {
    cGUIControlMgr::stControl* pControl = static_cast<cGUIControlMgr::stControl*>(pMsg->pData);
    if (pControl != nullptr && pControl->mpMsgEventFunc != nullptr) {
        if (!(this->*pControl->mpMsgEventFunc)(pMsg)) {
            return 0;
        }
    }
    this->setInputEvent(18);
    return 1;
}

u32 uGUIBase::evCtrlControlMgrTabMove(cControl::Message* pMsg) {
    cGUIControlMgr::stControl* pControl = static_cast<cGUIControlMgr::stControl*>(pMsg->pData);
    if (pControl != nullptr && pControl->mpMsgEventFunc != nullptr) {
        if (!(this->*pControl->mpMsgEventFunc)(pMsg)) {
            return 0;
        }
    }
    this->setInputEvent(19);
    return 1;
}

u32 uGUIBase::evCtrlControlMgrVListMove(cControl::Message* pMsg) {
    cGUIControlMgr::stControl* pControl = static_cast<cGUIControlMgr::stControl*>(pMsg->pData);
    if (pControl != nullptr && pControl->mpMsgEventFunc != nullptr) {
        if (!(this->*pControl->mpMsgEventFunc)(pMsg)) {
            return 0;
        }
    }
    this->setInputEvent(20);
    return 1;
}

u32 uGUIBase::evCtrlControlMgrHListMove(cControl::Message* pMsg) {
    cGUIControlMgr::stControl* pControl = static_cast<cGUIControlMgr::stControl*>(pMsg->pData);
    if (pControl != nullptr && pControl->mpMsgEventFunc != nullptr) {
        if (!(this->*pControl->mpMsgEventFunc)(pMsg)) {
            return 0;
        }
    }
    this->setInputEvent(21);
    return 1;
}

u32 uGUIBase::evCtrlPageListMoveParent(cControl::Message* msg) {
    if (msg == nullptr) {
        return 0;
    }
    cGUIPageList* pPageList = static_cast<cGUIPageList*>(msg->pData);
    if (pPageList == nullptr) {
        return 0;
    }
    u32 eventId = pPageList->evCtrlMoveParent(msg);
    if (eventId == 0) {
        return 0;
    }
    pPageList->setFlag(cGUIPageList::FLAG_INPUT_EVENT, true);
    setInputEvent(eventId);
    return 1;
}

u32 uGUIBase::evCtrlPageListMoveCursor(cControl::Message* msg) {
    if (msg == nullptr) {
        return 0;
    }
    cGUIPageList* pPageList = static_cast<cGUIPageList*>(msg->pData);
    if (pPageList == nullptr) {
        return 0;
    }
    u32 eventId = pPageList->evCtrlMoveCursor(msg);
    if (eventId == 0) {
        return 0;
    }
    pPageList->setFlag(cGUIPageList::FLAG_INPUT_EVENT, true);
    setInputEvent(eventId);
    return 1;
}

u32 uGUIBase::evCtrlPageListMovePage(cControl::Message* msg) {
    if (msg == nullptr) {
        return 0;
    }
    cGUIPageList* pPageList = static_cast<cGUIPageList*>(msg->pData);
    if (pPageList == nullptr) {
        return 0;
    }
    u32 eventId = pPageList->evCtrlMovePage(msg);
    if (eventId == 0) {
        return 0;
    }
    pPageList->setFlag(cGUIPageList::FLAG_INPUT_EVENT, true);
    setInputEvent(eventId);
    return 1;
}

u32 uGUIBase::evCtrlPageListMouseSelect(cControl::Message* msg) {
    if (msg == nullptr) {
        return 0;
    }
    cGUIPageList* pPageList = static_cast<cGUIPageList*>(msg->pData);
    if (pPageList == nullptr) {
        return 0;
    }
    u32 eventId = pPageList->evCtrlMouseSelect(msg);
    if (eventId == 0) {
        return 0;
    }
    pPageList->setFlag(cGUIPageList::FLAG_INPUT_EVENT, true);
    setInputEvent(eventId);
    return 1;
}

u32 uGUIBase::evCtrlPageListMouseDecide(cControl::Message* msg) {
    if (msg != nullptr) {
        cGUIPageList* const page_list = static_cast<cGUIPageList*>(msg->pData);
        if (page_list != nullptr) {
            const u32 event_id = page_list->evCtrlMouseDecide(msg);
            if (event_id != 0) {
                page_list->mFlags = page_list->mFlags | 1u;
                mInputEventId = event_id;
                switch (event_id - 4u) {
                    case 0:
                    {
                        mSMENUdecide = true;
                        return 1;
                    }
                    case 1:
                    {
                        mSMENUcancel = true;
                        return 1;
                    }
                    case 2:
                    {
                        mSMENUchkout = true;
                        return 1;
                    }
                    case 3:
                    {
                        mSMENUtopbtn = true;
                        return 1;
                    }
                    case 4:
                    {
                        mSMENUdecide = true;
                        mSMENUcancel = true;
                        return 1;
                    }
                    default:
                    {
                        return 1;
                    }
                }
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

void uGUIBase::setWindowTitle(u32 InstId, u32 EngObjId, u32 JpObjId, MT_CTSTR pEngName, MT_CTSTR pJpName) {
    cGUIInstAnimation* pinst;
    getCastInstance(pinst, InstId);
    if (pinst == nullptr) {
        return;
    }
    cGUIObjMessage* pEngObj = static_cast<cGUIObjMessage*>(getObjectFromId(pinst, EngObjId));
    cGUIObjMessage* pJpObj = static_cast<cGUIObjMessage*>(getObjectFromId(pinst, JpObjId));
    bool noEnglishTitle = true;
    if (pEngObj != nullptr) {
        noEnglishTitle = false;
        setObjectMessage(pEngObj, pEngName, 0u, false);
    }
    if (pJpObj == nullptr) {
        return;
    }
    setObjectMessage(pJpObj, pJpName, 0u, false);
    if (!noEnglishTitle) {
        setMessageHorizontalInterval(pEngObj, pJpObj, 8.0f, true);
    }
}

void uGUIBase::setWindowTitle(cGUIObjMessage* pEngObj, cGUIObjMessage* pJpObj, MT_CTSTR pEngName, MT_CTSTR pJpName) {
    if (pEngObj != nullptr) {
        setObjectMessage(static_cast<cGUIObject*>(pEngObj), pEngName, 0u, false);
        if (pJpObj != nullptr) {
            setObjectMessage(static_cast<cGUIObject*>(pJpObj), pJpName, 0u, false);
            pJpObj->setPositionX(pEngObj->mPosition.x + (pEngObj->getMessageWidth() + 8.0f));
        }
    } else {
        if (pJpObj != nullptr) {
            setObjectMessage(static_cast<cGUIObject*>(pJpObj), pJpName, 0u, false);
        }
    }
}

bool uGUIBase::isMouseOver() const {
    u32 length = mControls.mLength;
    if (length != 0) {
        MtObject* * v0_2 = mControls.mpArray;
        for (u32 i = 0;;) {
            cControl* pCtrl = static_cast<cControl*>(v0_2[i]);
            if (pCtrl != nullptr) {
                if (pCtrl->mMouseExec.mIsMouseOver) {
                    return true;
                }
            }
            if ((i + 1u) < length) {
                i = i + 1u;
            } else {
                break;
            }
        }
    }
    return false;
}

void uGUIBase::setUseIGUIExtNetFunc(u32 ReqID) {
    mGUIExtNetMgrUseId = cGUIExtNetMgr::checkAfterRequest(mGUIExtNetMgrUseId, ReqID);
}

void uGUIBase::setUseIItemMangerNetFunc(sItemManager::stRequest* pRequest) {
    mpItemMgrRequest = pRequest;
}

bool uGUIBase::isForceSamplerLinear(cGUIObject* pObj) const {
    if (mpInstNullBase != nullptr) {
        if (mpInstNullBase->mScale.x > 1.0f) {
            return true;
        }
    }
    return false;
}

uGUIPopCmd01* uGUIBase::createPopCmd01(bool isChatSubMenu) {
    return cGUIUtility::createPopCmd01(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(mMoveLine)), mBasePointerPrio - mPointerPrioRange, getUnitGroup(), isChatSubMenu, false);
}

bool uGUIBase::InputTextKeyboardHook::onKeyEvent(const nInputTextKeyboardHook::Keycode& keycode) {
    if (mOwner != nullptr) {
        return mOwner->onKeyEvent(keycode);
    } else {
        return false;
    }
}

bool uGUIBase::onKeyEvent(const nInputTextKeyboardHook::Keycode& keycode) {
    u32 i = 0;
    do {
        if (cControl::IsSameKeycode(keycode, cControl::tblKey[i])) {
            mInputTextKeyReq = keycode;
            return true;
        }
        i += 1u;
    } while (i <= 11u);
    return false;
}

const MtDTI& uGUIBase::cVerticalList::getDTI() const {
    return uGUIBase::cVerticalList::DTI;
}

const MtDTI& uGUIBase::cHorizontalList::getDTI() const {
    return uGUIBase::cHorizontalList::DTI;
}

bool uGUIBase::cHorizontalList::isTabType() const {
    return mTabType;
}

const MtDTI& uGUIBase::cKeepInScreen::getDTI() const {
    return uGUIBase::cKeepInScreen::DTI;
}

const MtDTI& uGUIBase::cSupportInstAnim::getDTI() const {
    return uGUIBase::cSupportInstAnim::DTI;
}

void uGUIBase::cSupportInstAnim::setExecute(bool b) {
    if (mpInstance == nullptr) {
        return;
    }
    mpInstance->setExecute(b);
}

bool uGUIBase::cSupportInstAnim::isExecute() {
    if (mpInstance != nullptr) {
        return static_cast<bool>(static_cast<unsigned long>(static_cast<unsigned char>(mpInstance->mAttr) & 8) >> 3);
    } else {
        return false;
    }
}

void uGUIBase::cSupportInstAnim::setPointerPos(const MtVector2& v2Pos) {
    mPosPointer.x = v2Pos.x;
    mPosPointer.y = v2Pos.y;
}

MtVector2 uGUIBase::cSupportInstAnim::getPointerPos() {
    return mPosPointer;
}

void uGUIBase::cSupportInstAnim::setPosPointerReqAuto(bool bAuto) {
    setPosPointerReqAuto(bAuto, mpUnit->getBasePointerPriority());
}

void uGUIBase::cSupportInstAnim::setPosPointerReqAuto(bool bAuto, u32 uPrio) {
    mIsPosPointerReqAuto = bAuto;
    mPrioPointer = uPrio;
    setPointerPos(MtVector2::Zero);
}

const MtDTI& uGUIBase::cReferenceUIBase::getDTI() const {
    return uGUIBase::cReferenceUIBase::DTI;
}

void uGUIBase::cReferenceUIBase::updatePointerPos() {
    if (mIsPosPointerReqAuto && isVisible() && isFocus()) {
        if (setupPointerPos()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->setPointerPosReq(mpUnit, getPointerPos(), getPrioPointer(), getPrioGrp(), nullptr);
        }
    }
}

s32 uGUIBase::cReferenceUIBase::getVItemNum() {
    return 1;
}

const MtDTI& uGUIBase::cReferenceUISelector::getDTI() const {
    return uGUIBase::cReferenceUISelector::DTI;
}

const MtDTI& uGUIBase::cReferenceUIIconItem::getDTI() const {
    return uGUIBase::cReferenceUIIconItem::DTI;
}

void uGUIBase::cReferenceUIIconItem::updatePointerPos() {
    if (mIsPosPointerReqAuto && isVisible() && isFocus()) {
        if (setupPointerPos()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->setPointerPosReq(mpUnit, getPointerPos(), getPrioPointer(), getPrioGrp(), nullptr);
        }
    }
}

bool uGUIBase::cReferenceUIIconItem::isFocus() {
    return mIsFocus;
}

const MtDTI& uGUIBase::cReferenceUIIconSkill::getDTI() const {
    return uGUIBase::cReferenceUIIconSkill::DTI;
}

void uGUIBase::cReferenceUIIconSkill::updatePointerPos() {
    if (mIsPosPointerReqAuto && isVisible() && isFocus()) {
        if (setupPointerPos()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->setPointerPosReq(mpUnit, getPointerPos(), getPrioPointer(), getPrioGrp(), nullptr);
        }
    }
}

bool uGUIBase::cReferenceUIIconSkill::isFocus() {
    return mIsFocus;
}

const MtDTI& uGUIBase::cReferenceUIVlCursor::getDTI() const {
    return uGUIBase::cReferenceUIVlCursor::DTI;
}

void uGUIBase::cReferenceUIVlCursor::updatePointerPos() {
    if (!mIsNoUpdatePointerPos) {
        bool bOk = setupPointerPos();
        if (mIsPosPointerReqAuto && bOk && isVisible()) {
            MtVector2 targetPos = getPointerPos() + MtVector2(mPosTarget - getPosition());
            static_cast<sGUIExt*>(sGUI::getInstance())->setPointerPosReq(mpUnit, getPointerPos(), getPrioPointer(), getPrioGrp(), &targetPos);
        }
    } else {
        mIsNoUpdatePointerPos = false;
    }
}

const MtDTI& uGUIBase::cReferenceUICheckbox::getDTI() const {
    return uGUIBase::cReferenceUICheckbox::DTI;
}

void uGUIBase::cReferenceUICheckbox::updatePointerPos() {
    if (mIsPosPointerReqAuto && isVisible() && isFocus()) {
        if (setupPointerPos()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->setPointerPosReq(mpUnit, getPointerPos(), getPrioPointer(), getPrioGrp(), nullptr);
        }
    }
}

bool uGUIBase::cReferenceUICheckbox::isFocus() {
    return mFocus;
}

const MtDTI& uGUIBase::cReferenceUIButton::getDTI() const {
    return uGUIBase::cReferenceUIButton::DTI;
}

void uGUIBase::cReferenceUIButton::updatePointerPos() {
    bool bOk = setupPointerPos();
    if (mIsPosPointerReqAuto && bOk && isVisible() && isFocus()) {
        static_cast<sGUIExt*>(sGUI::getInstance())->setPointerPosReq(mpUnit, getPointerPos(), getPrioPointer(), getPrioGrp(), nullptr);
    }
}

const MtDTI& uGUIBase::cReferenceUIButton2::getDTI() const {
    return uGUIBase::cReferenceUIButton2::DTI;
}

const MtDTI& uGUIBase::cReferenceUIToggleBtn::getDTI() const {
    return uGUIBase::cReferenceUIToggleBtn::DTI;
}

void uGUIBase::cReferenceUIToggleBtn::updatePointerPos() {
    bool bOk = setupPointerPos();
    if (mIsPosPointerReqAuto && bOk && isVisible() && isFocus()) {
        static_cast<sGUIExt*>(sGUI::getInstance())->setPointerPosReq(mpUnit, getPointerPos(), getPrioPointer(), getPrioGrp(), nullptr);
    }
}

bool uGUIBase::cReferenceUIToggleBtn::isFocus() {
    return mFocus;
}

const MtDTI& uGUIBase::cReferenceUISimpleBtn::getDTI() const {
    return uGUIBase::cReferenceUISimpleBtn::DTI;
}

void uGUIBase::cReferenceUISimpleBtn::updatePointerPos() {
    bool bOk = setupPointerPos();
    if (mIsPosPointerReqAuto && bOk && isVisible() && isFocus()) {
        static_cast<sGUIExt*>(sGUI::getInstance())->setPointerPosReq(mpUnit, getPointerPos(), getPrioPointer(), getPrioGrp(), nullptr);
    }
}

const MtDTI& uGUIBase::cReferenceUICheckList::getDTI() const {
    return uGUIBase::cReferenceUICheckList::DTI;
}

const MtDTI& uGUIBase::cReferenceUIRadioButton::getDTI() const {
    return uGUIBase::cReferenceUIRadioButton::DTI;
}

void uGUIBase::cReferenceUIRadioButton::updatePointerPos() {
    bool bOk = setupPointerPos();
    if (mIsPosPointerReqAuto && bOk && isVisible() && isFocus()) {
        static_cast<sGUIExt*>(sGUI::getInstance())->setPointerPosReq(mpUnit, getPointerPos(), getPrioPointer(), getPrioGrp(), nullptr);
    }
}

s32 uGUIBase::cReferenceUIRadioButton::getVItemNum() {
    return static_cast<s32>(mArray.size());
}

const MtDTI& uGUIBase::cReferenceUINumPager::getDTI() const {
    return uGUIBase::cReferenceUINumPager::DTI;
}

const MtDTI& uGUIBase::cReferenceUIEditSlider::getDTI() const {
    return uGUIBase::cReferenceUIEditSlider::DTI;
}

void uGUIBase::cReferenceUIEditSlider::updatePointerPos() {
    bool bOk = setupPointerPos();
    if (mIsPosPointerReqAuto && bOk && isVisible() && isFocus()) {
        static_cast<sGUIExt*>(sGUI::getInstance())->setPointerPosReq(mpUnit, getPointerPos(), getPrioPointer(), getPrioGrp(), nullptr);
    }
}

const MtDTI& uGUIBase::cReferenceUIIconButton::getDTI() const {
    return uGUIBase::cReferenceUIIconButton::DTI;
}

void uGUIBase::cReferenceUIIconButton::updatePointerPos() {
    if (mIsPosPointerReqAuto && isVisible() && isFocus()) {
        if (setupPointerPos()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->setPointerPosReq(mpUnit, getPointerPos(), getPrioPointer(), getPrioGrp(), nullptr);
        }
    }
}

bool uGUIBase::cReferenceUIIconButton::isFocus() {
    return mIsFocus;
}

const MtDTI& uGUIBase::cScrollListInfoBase::getDTI() const {
    return uGUIBase::cScrollListInfoBase::DTI;
}

const MtDTI& uGUIBase::cReferenceUIPullDown::cData::getDTI() const {
    return uGUIBase::cReferenceUIPullDown::cData::DTI;
}

const MtDTI& uGUIBase::cReferenceUIPullDown::getDTI() const {
    return uGUIBase::cReferenceUIPullDown::DTI;
}

void uGUIBase::cReferenceUIPullDown::updatePointerPos() {
    bool bOk = setupPointerPos();
    if (mIsPosPointerReqAuto && bOk && mData.mpINST_msg_pulldown != nullptr && mData.mpINST_msg_pulldown->isVisible() && isFocus()) {
        static_cast<sGUIExt*>(sGUI::getInstance())->setPointerPosReq(mpUnit, getPointerPos(), getPrioPointer(), getPrioGrp(), nullptr);
    }
}

uGUIBase::cReferenceUIPullDown::cData* uGUIBase::cReferenceUIPullDown::newData() {
    return new (16u) cData;
}

uGUIBase::cReferenceUIPullDown::cMsg* uGUIBase::cReferenceUIPullDown::newMsg() {
    return new (16u) cMsg;
}

const MtDTI& uGUIBase::cReferenceUIPullDownSkill::cDataEx::getDTI() const {
    return uGUIBase::cReferenceUIPullDownSkill::cDataEx::DTI;
}

const MtDTI& uGUIBase::getDTI() const {
    return uGUIBase::DTI;
}

bool uGUIBase::isSMENUdecide() {
    return mSMENUdecide;
}

bool uGUIBase::isSMENUcancel() {
    return mSMENUcancel;
}

bool uGUIBase::isSMENUchkout() {
    return mSMENUchkout;
}

bool uGUIBase::isSMENUtopbtn() {
    return mSMENUtopbtn;
}

void uGUIBase::setStopAllContol(bool b) {
    mIsStopAllControl = b;
}

s32 uGUIBase::getSMenuCursorX() {
    return uGUIBase::DISABLE_IDX;
}

s32 uGUIBase::getSMenuCursorXOrder(s32 orderId) {
    return uGUIBase::DISABLE_IDX;
}

s32 uGUIBase::getSMenuCursorY() {
    return uGUIBase::DISABLE_IDX;
}

s32 uGUIBase::getSMenuCursorYOrder(s32 orderId) {
    return uGUIBase::DISABLE_IDX;
}

s32 uGUIBase::getSMenuTab() {
    return uGUIBase::DISABLE_IDX;
}

cGUIInstance* uGUIBase::getInstance(const u32 id, bool isAssert) const {
    return this->uGUI::getInstance(id, isAssert);
}

const MtDTI& uGUIBase::cReferenceUIWndwDrag::getDTI() const {
    return uGUIBase::cReferenceUIWndwDrag::DTI;
}

const MtDTI& uGUIBase::cMatrix::getDTI() const {
    return uGUIBase::cMatrix::DTI;
}

void uGUIBase::cMatrix::setLoop(bool flag) {
    mEnableLoop = flag;
    mEnableLoopX = flag;
    mEnableLoopY = flag;
}

void uGUIBase::cMatrix::setTrgLoop(bool flag) {
    mEnableTrgLoop = flag;
    mEnableTrgLoopX = flag;
    mEnableTrgLoopY = flag;
}

const MtDTI& uGUIBase::cUnitWatcher::getDTI() const {
    return uGUIBase::cUnitWatcher::DTI;
}

const MtDTI& uGUIBase::cReferenceUIChargesInfo::getDTI() const {
    return uGUIBase::cReferenceUIChargesInfo::DTI;
}

const MtDTI& uGUIBase::cReferenceUIIconEquip::getDTI() const {
    return uGUIBase::cReferenceUIIconEquip::DTI;
}

const MtDTI& uGUIBase::cReferenceUIIconItemCharges::getDTI() const {
    return uGUIBase::cReferenceUIIconItemCharges::DTI;
}

const MtDTI& uGUIBase::cReferenceUITab::getDTI() const {
    return uGUIBase::cReferenceUITab::DTI;
}

const MtDTI& uGUIBase::cReferenceUIBtnGuide::getDTI() const {
    return uGUIBase::cReferenceUIBtnGuide::DTI;
}

const MtDTI& uGUIBase::cReferenceUITextBox::getDTI() const {
    return uGUIBase::cReferenceUITextBox::DTI;
}

const MtDTI& uGUIBase::cReferenceUICloseBtn::getDTI() const {
    return uGUIBase::cReferenceUICloseBtn::DTI;
}

const MtDTI& uGUIBase::cReferenceUIPullDownSkill::getDTI() const {
    return uGUIBase::cReferenceUIPullDownSkill::DTI;
}

uGUIBase::cReferenceUIPullDown::cData* uGUIBase::cReferenceUIPullDownSkill::newData() {
    return new (16u) uGUIBase::cReferenceUIPullDownSkill::cDataEx;
}

uGUIBase::cReferenceUIPullDownSkill::cMsgEx* uGUIBase::cReferenceUIPullDownSkill::newMsg() {
    void* t1 = MtMemoryAllocator::getAllocator(cMsgEx::DTI)->memAlloc(sizeof(cMsgEx), 16u, cMsgEx::DTI.getID());
    alignas(cMsgEx) char t2[sizeof(cMsgEx)];
    cMsgEx* t3 = reinterpret_cast<cMsgEx*>(t2);
    t3->mStr.value = nullptr;
    t3->mColor.rgba = 0;
    t3->mIsAnalyze = false;
    t3->mNum.value = nullptr;
    alignas(cMsg) char t4[sizeof(cMsg)];
    cMsg* t5 = new (t4) cMsg(*t3);
    alignas(cMsgEx) char t6[sizeof(cMsgEx)];
    cMsgEx* t7 = new (t6) cMsgEx(*t3);
    cMsgEx* t8 = static_cast<cMsgEx*>(t1);
    // workaround
    *reinterpret_cast<void**>(t8) = *reinterpret_cast<void**>(t5);
    t8->mStr.value = nullptr;
    t8->mColor = sGUIExt::FONT_COLOR_DEFAULT;
    t8->mIsAnalyze = true;
    *reinterpret_cast<void**>(t8) = *reinterpret_cast<void**>(t7);
    t8->mNum.value = nullptr;
    return t8;
}

const MtDTI& uGUIBase::cReferenceUIEditBtn::getDTI() const {
    return uGUIBase::cReferenceUIEditBtn::DTI;
}

const MtDTI& uGUIBase::cReferenceUIClanEmblem::getDTI() const {
    return uGUIBase::cReferenceUIClanEmblem::DTI;
}

const MtDTI& uGUIBase::cReferenceUINumBox::getDTI() const {
    return uGUIBase::cReferenceUINumBox::DTI;
}

const MtDTI& uGUIBase::cReferenceUIPageDot::getDTI() const {
    return uGUIBase::cReferenceUIPageDot::DTI;
}

bool uGUIBase::cReferenceUIPageDot::isFocus() {
    if (mEnable) {
        return mFocus;
    } else {
        return false;
    }
}

const MtDTI& uGUIBase::cValueList::getDTI() const {
    return uGUIBase::cValueList::DTI;
}

const MtDTI& uGUIBase::cInterpolationValue::getDTI() const {
    return uGUIBase::cInterpolationValue::DTI;
}

const MtDTI& uGUIBase::cReferenceUISlider::getDTI() const {
    return uGUIBase::cReferenceUISlider::DTI;
}

const MtDTI& uGUIBase::cReferenceUIScrollBar::getDTI() const {
    return uGUIBase::cReferenceUIScrollBar::DTI;
}

const MtDTI& uGUIBase::cReferenceUICursor::getDTI() const {
    return uGUIBase::cReferenceUICursor::DTI;
}

const MtDTI& uGUIBase::cReferenceUIGoldRim::getDTI() const {
    return uGUIBase::cReferenceUIGoldRim::DTI;
}

const MtDTI& uGUIBase::cReferenceUIIconJob::getDTI() const {
    return uGUIBase::cReferenceUIIconJob::DTI;
}

void uGUIBase::cReferenceUIIconJob::updatePointerPos() {
    if (mIsPosPointerReqAuto && isVisible() && isFocus()) {
        if (setupPointerPos()) {
            static_cast<sGUIExt*>(sGUI::getInstance())->setPointerPosReq(mpUnit, getPointerPos(), getPrioPointer(), getPrioGrp(), nullptr);
        }
    }
}

void uGUIBase::cReferenceUIIconJob::setFocus(bool isFocus) {
    mIsFocus = isFocus;
}

bool uGUIBase::cReferenceUIIconJob::isFocus() {
    return mIsFocus;
}

const MtDTI& uGUIBase::cReferenceUIIconStatus::getDTI() const {
    return uGUIBase::cReferenceUIIconStatus::DTI;
}

const MtDTI& uGUIBase::cReferenceUIIconQuest::getDTI() const {
    return uGUIBase::cReferenceUIIconQuest::DTI;
}

const MtDTI& uGUIBase::cReferenceUIIconSCM::getDTI() const {
    return uGUIBase::cReferenceUIIconSCM::DTI;
}

const MtDTI& uGUIBase::cReferenceUIIconGameMenu::getDTI() const {
    return uGUIBase::cReferenceUIIconGameMenu::DTI;
}

const MtDTI& uGUIBase::cReferenceUIIconComm::getDTI() const {
    return uGUIBase::cReferenceUIIconComm::DTI;
}

const MtDTI& uGUIBase::cReferenceUIIconOnlineStatus::getDTI() const {
    return uGUIBase::cReferenceUIIconOnlineStatus::DTI;
}

const MtDTI& uGUIBase::cReferenceUIIconClanTitle::getDTI() const {
    return uGUIBase::cReferenceUIIconClanTitle::DTI;
}

const MtDTI& uGUIBase::cReferenceUIGammaBoard::getDTI() const {
    return uGUIBase::cReferenceUIGammaBoard::DTI;
}

const MtDTI& uGUIBase::cReferenceUICheckListForClan::getDTI() const {
    return uGUIBase::cReferenceUICheckListForClan::DTI;
}

const MtDTI& uGUIBase::cReferenceUITooltip::getDTI() const {
    return uGUIBase::cReferenceUITooltip::DTI;
}

const MtDTI& uGUIBase::cReferenceUIIconFriend::getDTI() const {
    return uGUIBase::cReferenceUIIconFriend::DTI;
}

const MtDTI& uGUIBase::cScreenAdjustPos::getDTI() const {
    return uGUIBase::cScreenAdjustPos::DTI;
}

const MtDTI& uGUIBase::cAdjustableWindow::getDTI() const {
    return uGUIBase::cAdjustableWindow::DTI;
}

const MtDTI& uGUIBase::cSupportBase::getDTI() const {
    return uGUIBase::cSupportBase::DTI;
}

const MtDTI& uGUIBase::cScrollListItemBase::getDTI() const {
    return uGUIBase::cScrollListItemBase::DTI;
}

const MtDTI& uGUIBase::cReferenceUIRadioButton::cObject::getDTI() const {
    return uGUIBase::cReferenceUIRadioButton::cObject::DTI;
}

const MtDTI& uGUIBase::cReferenceUIPageDot::cPageDotWork::getDTI() const {
    return uGUIBase::cReferenceUIPageDot::cPageDotWork::DTI;
}

uGUIBase::cReferenceUICheckList::cList::~cList() {
}

const MtDTI& uGUIBase::cReferenceUIPullDownSkill::cMsgEx::getDTI() const {
    return uGUIBase::cReferenceUIPullDownSkill::cMsgEx::DTI;
}

const MtDTI& uGUIBase::cReferenceUIPullDown::cMsg::getDTI() const {
    return uGUIBase::cReferenceUIPullDown::cMsg::DTI;
}

const MtDTI& uGUIBase::cReferenceUIPullDown::cScrollListItemBasePD::getDTI() const {
    return uGUIBase::cReferenceUIPullDown::cScrollListItemBasePD::DTI;
}

const MtDTI& uGUIBase::cReferenceUIBtnGuide::cWork::getDTI() const {
    return uGUIBase::cReferenceUIBtnGuide::cWork::DTI;
}

const MtDTI& uGUIBase::cReferenceUITab::cTabWork::getDTI() const {
    return uGUIBase::cReferenceUITab::cTabWork::DTI;
}

const MtDTI& uGUIBase::cReferenceUIIconShake::getDTI() const {
    return uGUIBase::cReferenceUIIconShake::DTI;
}

const MtDTI& uGUIBase::cReferenceUIIconStorage::getDTI() const {
    return uGUIBase::cReferenceUIIconStorage::DTI;
}

const MtDTI& uGUIBase::cReferenceUIIconCraftLv::getDTI() const {
    return uGUIBase::cReferenceUIIconCraftLv::DTI;
}

const MtDTI& uGUIBase::cReferenceUIChargesInfo::cData::getDTI() const {
    return uGUIBase::cReferenceUIChargesInfo::cData::DTI;
}

const MtDTI& uGUIBase::cReferenceUIDropIcon::getDTI() const {
    return uGUIBase::cReferenceUIDropIcon::DTI;
}

static auto ddon_emit_0x01ae17f0 __attribute__((used)) = &uGUIBase::forceExitFunc;

const MtDTI& uGUIBase::cMaskScroll::getDTI() const {
    return uGUIBase::cMaskScroll::DTI;
}

const MtDTI& uGUIBase::cMsgAnalyzer::getDTI() const {
    return uGUIBase::cMsgAnalyzer::DTI;
}

inline uGUIBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::MyDTI uGUIBase::DTI("uGUIBase", &::uGUI::DTI, 2256ul, 0u, 0u);

inline uGUIBase::cVerticalList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cVerticalList::MyDTI uGUIBase::cVerticalList::DTI("uGUIBase::cVerticalList", &::cControl::DTI, 3160ul, 0u, 1u);

inline uGUIBase::cHorizontalList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cHorizontalList::MyDTI uGUIBase::cHorizontalList::DTI("uGUIBase::cHorizontalList", &::cControl::DTI, 3160ul, 0u, 1u);

inline uGUIBase::cMatrix::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cMatrix::MyDTI uGUIBase::cMatrix::DTI("uGUIBase::cMatrix", &::cControl::DTI, 3184ul, 0u, 1u);

inline uGUIBase::cSupportBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cSupportBase::MyDTI uGUIBase::cSupportBase::DTI("uGUIBase::cSupportBase", &::MtObject::DTI, 24ul, 0u, 0u);

inline uGUIBase::cMaskScroll::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cMaskScroll::MyDTI uGUIBase::cMaskScroll::DTI("uGUIBase::cMaskScroll", &::MtObject::DTI, 56ul, 0u, 1u);

inline uGUIBase::cKeepInScreen::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cKeepInScreen::MyDTI uGUIBase::cKeepInScreen::DTI("uGUIBase::cKeepInScreen", &::MtObject::DTI, 40ul, 0u, 1u);

inline uGUIBase::cMsgAnalyzer::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cMsgAnalyzer::MyDTI uGUIBase::cMsgAnalyzer::DTI("uGUIBase::cMsgAnalyzer", &::MtObject::DTI, 168ul, 0u, 1u);

inline uGUIBase::cValueList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cValueList::MyDTI uGUIBase::cValueList::DTI("uGUIBase::cValueList", &::MtObject::DTI, 736ul, 0u, 0u);

inline uGUIBase::cInterpolationValue::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cInterpolationValue::MyDTI uGUIBase::cInterpolationValue::DTI("uGUIBase::cInterpolationValue", &::MtObject::DTI, 40ul, 0u, 0u);

inline uGUIBase::cUnitWatcher::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cUnitWatcher::MyDTI uGUIBase::cUnitWatcher::DTI("uGUIBase::cUnitWatcher", &::MtObject::DTI, 56ul, 0u, 0u);

inline uGUIBase::cSupportInstAnim::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cSupportInstAnim::MyDTI uGUIBase::cSupportInstAnim::DTI("uGUIBase::cSupportInstAnim", &::uGUIBase::cSupportBase::DTI, 56ul, 0u, 0u);

inline uGUIBase::cReferenceUIBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIBase::MyDTI uGUIBase::cReferenceUIBase::DTI("uGUIBase::cReferenceUIBase", &::uGUIBase::cSupportInstAnim::DTI, 80ul, 0u, 0u);

inline uGUIBase::cReferenceUISlider::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUISlider::MyDTI uGUIBase::cReferenceUISlider::DTI("uGUIBase::cReferenceUISlider", &::uGUIBase::cSupportInstAnim::DTI, 88ul, 0u, 0u);

inline uGUIBase::cReferenceUIScrollBar::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIScrollBar::MyDTI uGUIBase::cReferenceUIScrollBar::DTI("uGUIBase::cReferenceUIScrollBar", &::uGUIBase::cReferenceUIBase::DTI, 168ul, 0u, 0u);

inline uGUIBase::cReferenceUIDropIcon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIDropIcon::MyDTI uGUIBase::cReferenceUIDropIcon::DTI("uGUIBase::cReferenceUIDropIcon", &::uGUIBase::cReferenceUIBase::DTI, 88ul, 0u, 0u);

inline uGUIBase::cReferenceUICursor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUICursor::MyDTI uGUIBase::cReferenceUICursor::DTI("uGUIBase::cReferenceUICursor", &::uGUIBase::cSupportInstAnim::DTI, 224ul, 0u, 0u);

inline uGUIBase::cReferenceUISelector::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUISelector::MyDTI uGUIBase::cReferenceUISelector::DTI("uGUIBase::cReferenceUISelector", &::uGUIBase::cReferenceUIBase::DTI, 864ul, 0u, 0u);

inline uGUIBase::cReferenceUIGoldRim::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIGoldRim::MyDTI uGUIBase::cReferenceUIGoldRim::DTI("uGUIBase::cReferenceUIGoldRim", &::uGUIBase::cSupportInstAnim::DTI, 144ul, 0u, 0u);

inline uGUIBase::cReferenceUIChargesInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIChargesInfo::MyDTI uGUIBase::cReferenceUIChargesInfo::DTI("uGUIBase::cReferenceUIChargesInfo", &::uGUIBase::cReferenceUIBase::DTI, 344ul, 0u, 0u);

inline uGUIBase::cReferenceUIChargesInfo::cData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIChargesInfo::cData::MyDTI uGUIBase::cReferenceUIChargesInfo::cData::DTI("uGUIBase::cReferenceUIChargesInfo::cData", &::MtObject::DTI, 40ul, 0u, 0u);

inline uGUIBase::cReferenceUIIconItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIIconItem::MyDTI uGUIBase::cReferenceUIIconItem::DTI("uGUIBase::cReferenceUIIconItem", &::uGUIBase::cReferenceUIBase::DTI, 384ul, 0u, 0u);

inline uGUIBase::cReferenceUIIconEquip::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIIconEquip::MyDTI uGUIBase::cReferenceUIIconEquip::DTI("uGUIBase::cReferenceUIIconEquip", &::uGUIBase::cReferenceUIIconItem::DTI, 400ul, 0u, 0u);

inline uGUIBase::cReferenceUIIconItemCharges::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIIconItemCharges::MyDTI uGUIBase::cReferenceUIIconItemCharges::DTI("uGUIBase::cReferenceUIIconItemCharges", &::uGUIBase::cReferenceUIIconItem::DTI, 720ul, 0u, 0u);

inline uGUIBase::cReferenceUIIconJob::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIIconJob::MyDTI uGUIBase::cReferenceUIIconJob::DTI("uGUIBase::cReferenceUIIconJob", &::uGUIBase::cReferenceUIBase::DTI, 88ul, 0u, 0u);

inline uGUIBase::cReferenceUIIconSkill::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIIconSkill::MyDTI uGUIBase::cReferenceUIIconSkill::DTI("uGUIBase::cReferenceUIIconSkill", &::uGUIBase::cReferenceUIBase::DTI, 192ul, 0u, 0u);

inline uGUIBase::cReferenceUIIconStatus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIIconStatus::MyDTI uGUIBase::cReferenceUIIconStatus::DTI("uGUIBase::cReferenceUIIconStatus", &::uGUIBase::cSupportInstAnim::DTI, 72ul, 0u, 0u);

inline uGUIBase::cReferenceUIIconCraftLv::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIIconCraftLv::MyDTI uGUIBase::cReferenceUIIconCraftLv::DTI("uGUIBase::cReferenceUIIconCraftLv", &::uGUIBase::cReferenceUIBase::DTI, 88ul, 0u, 0u);

inline uGUIBase::cReferenceUIIconStorage::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIIconStorage::MyDTI uGUIBase::cReferenceUIIconStorage::DTI("uGUIBase::cReferenceUIIconStorage", &::uGUIBase::cReferenceUIBase::DTI, 80ul, 0u, 0u);

inline uGUIBase::cReferenceUIIconShake::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIIconShake::MyDTI uGUIBase::cReferenceUIIconShake::DTI("uGUIBase::cReferenceUIIconShake", &::uGUIBase::cReferenceUIBase::DTI, 104ul, 0u, 0u);

inline uGUIBase::cReferenceUIIconQuest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIIconQuest::MyDTI uGUIBase::cReferenceUIIconQuest::DTI("uGUIBase::cReferenceUIIconQuest", &::uGUIBase::cReferenceUIBase::DTI, 224ul, 0u, 0u);

inline uGUIBase::cReferenceUIIconSCM::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIIconSCM::MyDTI uGUIBase::cReferenceUIIconSCM::DTI("uGUIBase::cReferenceUIIconSCM", &::uGUIBase::cReferenceUIBase::DTI, 80ul, 0u, 0u);

inline uGUIBase::cReferenceUIIconGameMenu::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIIconGameMenu::MyDTI uGUIBase::cReferenceUIIconGameMenu::DTI("uGUIBase::cReferenceUIIconGameMenu", &::uGUIBase::cReferenceUIBase::DTI, 80ul, 0u, 0u);

inline uGUIBase::cReferenceUIIconComm::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIIconComm::MyDTI uGUIBase::cReferenceUIIconComm::DTI("uGUIBase::cReferenceUIIconComm", &::uGUIBase::cReferenceUIBase::DTI, 80ul, 0u, 0u);

inline uGUIBase::cReferenceUIIconOnlineStatus::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIIconOnlineStatus::MyDTI uGUIBase::cReferenceUIIconOnlineStatus::DTI("uGUIBase::cReferenceUIIconOnlineStatus", &::uGUIBase::cReferenceUIBase::DTI, 80ul, 0u, 0u);

inline uGUIBase::cReferenceUIIconClanTitle::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIIconClanTitle::MyDTI uGUIBase::cReferenceUIIconClanTitle::DTI("uGUIBase::cReferenceUIIconClanTitle", &::uGUIBase::cReferenceUIBase::DTI, 80ul, 0u, 0u);

inline uGUIBase::cReferenceUIVlCursor::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIVlCursor::MyDTI uGUIBase::cReferenceUIVlCursor::DTI("uGUIBase::cReferenceUIVlCursor", &::uGUIBase::cSupportInstAnim::DTI, 176ul, 0u, 0u);

inline uGUIBase::cReferenceUITab::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUITab::MyDTI uGUIBase::cReferenceUITab::DTI("uGUIBase::cReferenceUITab", &::uGUIBase::cReferenceUIBase::DTI, 176ul, 0u, 0u);

inline uGUIBase::cReferenceUITab::cTabWork::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUITab::cTabWork::MyDTI uGUIBase::cReferenceUITab::cTabWork::DTI("uGUIBase::cReferenceUITab::cTabWork", &::MtObject::DTI, 344ul, 0u, 0u);

inline uGUIBase::cReferenceUIBtnGuide::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIBtnGuide::MyDTI uGUIBase::cReferenceUIBtnGuide::DTI("uGUIBase::cReferenceUIBtnGuide", &::uGUIBase::cReferenceUIBase::DTI, 152ul, 0u, 0u);

inline uGUIBase::cReferenceUIBtnGuide::cWork::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIBtnGuide::cWork::MyDTI uGUIBase::cReferenceUIBtnGuide::cWork::DTI("uGUIBase::cReferenceUIBtnGuide::cWork", &::MtObject::DTI, 368ul, 0u, 0u);

inline uGUIBase::cReferenceUICheckbox::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUICheckbox::MyDTI uGUIBase::cReferenceUICheckbox::DTI("uGUIBase::cReferenceUICheckbox", &::uGUIBase::cReferenceUIBase::DTI, 80ul, 0u, 0u);

inline uGUIBase::cReferenceUITextBox::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUITextBox::MyDTI uGUIBase::cReferenceUITextBox::DTI("uGUIBase::cReferenceUITextBox", &::uGUIBase::cReferenceUIBase::DTI, 360ul, 0u, 0u);

inline uGUIBase::cReferenceUIButton::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIButton::MyDTI uGUIBase::cReferenceUIButton::DTI("uGUIBase::cReferenceUIButton", &::uGUIBase::cReferenceUIBase::DTI, 400ul, 0u, 0u);

inline uGUIBase::cReferenceUIButton2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIButton2::MyDTI uGUIBase::cReferenceUIButton2::DTI("uGUIBase::cReferenceUIButton2", &::uGUIBase::cReferenceUIButton::DTI, 400ul, 0u, 0u);

inline uGUIBase::cReferenceUIToggleBtn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIToggleBtn::MyDTI uGUIBase::cReferenceUIToggleBtn::DTI("uGUIBase::cReferenceUIToggleBtn", &::uGUIBase::cReferenceUIBase::DTI, 176ul, 0u, 0u);

inline uGUIBase::cReferenceUICloseBtn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUICloseBtn::MyDTI uGUIBase::cReferenceUICloseBtn::DTI("uGUIBase::cReferenceUICloseBtn", &::uGUIBase::cReferenceUIBase::DTI, 88ul, 0u, 0u);

inline uGUIBase::cReferenceUIWndwDrag::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIWndwDrag::MyDTI uGUIBase::cReferenceUIWndwDrag::DTI("uGUIBase::cReferenceUIWndwDrag", &::uGUIBase::cReferenceUIBase::DTI, 128ul, 0u, 0u);

inline uGUIBase::cReferenceUIPullDown::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIPullDown::MyDTI uGUIBase::cReferenceUIPullDown::DTI("uGUIBase::cReferenceUIPullDown", &::uGUIBase::cReferenceUIBase::DTI, 1552ul, 0u, 0u);

inline uGUIBase::cReferenceUIPullDown::cData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIPullDown::cData::MyDTI uGUIBase::cReferenceUIPullDown::cData::DTI("uGUIBase::cReferenceUIPullDown::cData", &::MtObject::DTI, 160ul, 0u, 0u);

inline uGUIBase::cReferenceUIPullDown::cMsg::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIPullDown::cMsg::MyDTI uGUIBase::cReferenceUIPullDown::cMsg::DTI("uGUIBase::cReferenceUIPullDown::cMsg", &::MtObject::DTI, 24ul, 0u, 0u);

inline uGUIBase::cReferenceUIPullDownSkill::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIPullDownSkill::MyDTI uGUIBase::cReferenceUIPullDownSkill::DTI("uGUIBase::cReferenceUIPullDownSkill", &::uGUIBase::cReferenceUIPullDown::DTI, 1680ul, 0u, 0u);

inline uGUIBase::cReferenceUIPullDownSkill::cDataEx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIPullDownSkill::cDataEx::MyDTI uGUIBase::cReferenceUIPullDownSkill::cDataEx::DTI("uGUIBase::cReferenceUIPullDownSkill::cDataEx", &::uGUIBase::cReferenceUIPullDown::cData::DTI, 176ul, 0u, 0u);

inline uGUIBase::cReferenceUIPullDownSkill::cMsgEx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIPullDownSkill::cMsgEx::MyDTI uGUIBase::cReferenceUIPullDownSkill::cMsgEx::DTI("uGUIBase::cReferenceUIPullDownSkill::cMsgEx", &::uGUIBase::cReferenceUIPullDown::cMsg::DTI, 32ul, 0u, 0u);

inline uGUIBase::cReferenceUISimpleBtn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUISimpleBtn::MyDTI uGUIBase::cReferenceUISimpleBtn::DTI("uGUIBase::cReferenceUISimpleBtn", &::uGUIBase::cReferenceUIBase::DTI, 360ul, 0u, 0u);

inline uGUIBase::cReferenceUIEditBtn::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIEditBtn::MyDTI uGUIBase::cReferenceUIEditBtn::DTI("uGUIBase::cReferenceUIEditBtn", &::uGUIBase::cReferenceUIBase::DTI, 80ul, 0u, 0u);

inline uGUIBase::cReferenceUICheckList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUICheckList::MyDTI uGUIBase::cReferenceUICheckList::DTI("uGUIBase::cReferenceUICheckList", &::uGUIBase::cReferenceUIBase::DTI, 1336ul, 0u, 0u);

inline uGUIBase::cReferenceUICheckListForClan::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUICheckListForClan::MyDTI uGUIBase::cReferenceUICheckListForClan::DTI("uGUIBase::cReferenceUICheckListForClan", &::uGUIBase::cReferenceUICheckList::DTI, 1408ul, 0u, 0u);

inline uGUIBase::cReferenceUIClanEmblem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIClanEmblem::MyDTI uGUIBase::cReferenceUIClanEmblem::DTI("uGUIBase::cReferenceUIClanEmblem", &::uGUIBase::cReferenceUIBase::DTI, 264ul, 0u, 0u);

inline uGUIBase::cReferenceUINumBox::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUINumBox::MyDTI uGUIBase::cReferenceUINumBox::DTI("uGUIBase::cReferenceUINumBox", &::uGUIBase::cReferenceUIBase::DTI, 280ul, 0u, 0u);

inline uGUIBase::cReferenceUIPageDot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIPageDot::MyDTI uGUIBase::cReferenceUIPageDot::DTI("uGUIBase::cReferenceUIPageDot", &::uGUIBase::cReferenceUIBase::DTI, 136ul, 0u, 0u);

inline uGUIBase::cReferenceUIPageDot::cPageDotWork::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIPageDot::cPageDotWork::MyDTI uGUIBase::cReferenceUIPageDot::cPageDotWork::DTI("uGUIBase::cReferenceUIPageDot::cPageDotWork", &::MtObject::DTI, 24ul, 0u, 0u);

inline uGUIBase::cReferenceUIRadioButton::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIRadioButton::MyDTI uGUIBase::cReferenceUIRadioButton::DTI("uGUIBase::cReferenceUIRadioButton", &::uGUIBase::cReferenceUIBase::DTI, 240ul, 0u, 0u);

inline uGUIBase::cReferenceUIRadioButton::cObject::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIRadioButton::cObject::MyDTI uGUIBase::cReferenceUIRadioButton::cObject::DTI("uGUIBase::cReferenceUIRadioButton::cObject", &::uGUIBase::cSupportBase::DTI, 96ul, 0u, 0u);

inline uGUIBase::cReferenceUINumPager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUINumPager::MyDTI uGUIBase::cReferenceUINumPager::DTI("uGUIBase::cReferenceUINumPager", &::uGUIBase::cReferenceUIBase::DTI, 168ul, 0u, 0u);

inline uGUIBase::cReferenceUIIconButton::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIIconButton::MyDTI uGUIBase::cReferenceUIIconButton::DTI("uGUIBase::cReferenceUIIconButton", &::uGUIBase::cReferenceUIBase::DTI, 120ul, 0u, 0u);

inline uGUIBase::cReferenceUIEditSlider::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIEditSlider::MyDTI uGUIBase::cReferenceUIEditSlider::DTI("uGUIBase::cReferenceUIEditSlider", &::uGUIBase::cReferenceUIBase::DTI, 304ul, 0u, 0u);

inline uGUIBase::cReferenceUITooltip::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUITooltip::MyDTI uGUIBase::cReferenceUITooltip::DTI("uGUIBase::cReferenceUITooltip", &::uGUIBase::cReferenceUIBase::DTI, 368ul, 0u, 0u);

inline uGUIBase::cReferenceUIIconFriend::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cReferenceUIIconFriend::MyDTI uGUIBase::cReferenceUIIconFriend::DTI("uGUIBase::cReferenceUIIconFriend", &::uGUIBase::cReferenceUIBase::DTI, 80ul, 0u, 0u);

inline uGUIBase::cScreenAdjustPos::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cScreenAdjustPos::MyDTI uGUIBase::cScreenAdjustPos::DTI("uGUIBase::cScreenAdjustPos", &::MtObject::DTI, 128ul, 0u, 0u);

inline uGUIBase::cAdjustableWindow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cAdjustableWindow::MyDTI uGUIBase::cAdjustableWindow::DTI("uGUIBase::cAdjustableWindow", &::uGUIBase::cSupportBase::DTI, 160ul, 0u, 0u);

inline uGUIBase::cScrollListItemBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cScrollListItemBase::MyDTI uGUIBase::cScrollListItemBase::DTI("uGUIBase::cScrollListItemBase", &::cUIObject::DTI, 88ul, 0u, 0u);

inline uGUIBase::cScrollListInfoBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIBase::cScrollListInfoBase::MyDTI uGUIBase::cScrollListInfoBase::DTI("uGUIBase::cScrollListInfoBase", &::cUIObject::DTI, 40ul, 0u, 0u);

inline void uGUIBase::cReferenceUIIconJob::noBaseSelectSeauence() {
    if (mpInstance != nullptr) {
        mpInstance->setSequenceId(1000002);
    }
}

template MtTypedArray<uGUIBase::cKeepInScreen>::~MtTypedArray();

template MtTypedArray<cControl>::~MtTypedArray();

template MtTypedArray<uGUIBase::cReferenceUIBase>::~MtTypedArray();

template MtTypedArray<uGUIBase::cReferenceUIChargesInfo::cData>::~MtTypedArray();

template MtTypedArray<uGUIBase::cReferenceUIPullDown::cMsg>::~MtTypedArray();

template MtTypedArray<uGUIBase::cReferenceUIPullDown::cData>::~MtTypedArray();

template MtTypedArray<uGUIBase::cReferenceUIRadioButton::cObject>::~MtTypedArray();

template MtTypedArray<uGUIBase::cReferenceUICheckList::cList>::~MtTypedArray();

template MtTypedArray<uGUIBase::cReferenceUIPageDot::cPageDotWork>::~MtTypedArray();

template MtTypedArray<uGUIBase::cReferenceUIBtnGuide::cWork>::~MtTypedArray();

template MtTypedArray<uGUIBase::cReferenceUITab::cTabWork>::~MtTypedArray();

template const char* MtStringEx<8>::format(const char*, ...);

template nDDOUtility::cNoObjectArray<uGUIBase::cDuplicateData>::~cNoObjectArray();

template nDDOUtility::cNoObjectArray<uGUIBase::cVarData>::~cNoObjectArray();

template nDDOUtility::cNoObjectArray<cGUIInstAnimVariable>::~cNoObjectArray();

template uGUIBase::cDupliInstance<cGUIInstAnimation*>::~cDupliInstance();

template uGUIBase::cDupliInstance<cGUIInstNull*>::~cDupliInstance();

template uGUIBase::cExGUIMessageObj<64>::~cExGUIMessageObj();

template uGUIBase::cVerticalList* uGUIBase::createControl<uGUIBase::cVerticalList>(int, const unsigned int*, int);

template uGUIBase::cMatrix* uGUIBase::createControl<uGUIBase::cMatrix>(int, int, const unsigned int*, int, int);


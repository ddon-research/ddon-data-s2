// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIJobSelect.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cControl.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../XFramework/nGUI.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nHuman.h"
#include "../../generated/shared/nKeyCustom.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/uCoord.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUISystemMsg.h"
#include "uGUIsMenuBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

extern const uGUIJobSelect::cJobInfo elf_JOB_INFO_TBL_25afe40[11] __asm__("_ZL12JOB_INFO_TBL") __attribute__((visibility("hidden")));
namespace nGUIExt { using StringKeyCustomIconTag = MtStringEx<128>; }
namespace nCharacterEdit { using GuideIconTag = nGUIExt::StringKeyCustomIconTag; }
namespace nCharacterEdit { void getGuideIconTag(nCharacterEdit::GuideIconTag& guideIconTag, nKeyCustom::KB_CUSTOM keyCustom); }

inline uGUIJobSelect::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobSelect::MyDTI uGUIJobSelect::DTI("uGUIJobSelect", &::uGUIsMenuBase::DTI, 2736ul, 0u, 0u);

alignas(4) unsigned char uGUIJobSelect_JOB_ID_LIST_bytes[16] __asm__("_ZN13uGUIJobSelect11JOB_ID_LISTE") = {0x01, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00};

inline uGUIJobSelect::cItem::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobSelect::cItem::MyDTI uGUIJobSelect::cItem::DTI("uGUIJobSelect::cItem", &::MtObject::DTI, 160ul, 0u, 0u);

inline uGUIJobSelect::cJobInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIJobSelect::cJobInfo::MyDTI uGUIJobSelect::cJobInfo::DTI("uGUIJobSelect::cJobInfo", &::MtObject::DTI, 16ul, 0u, 0u);

MtObject* uGUIJobSelect::MyDTI::newInstance() const {
    return new (16u) uGUIJobSelect;
}

void* uGUIJobSelect::operator new(size_t sz, u32 align) {
    return uGUIJobSelect::getAllocator()->memAlloc(sz, align, uGUIJobSelect::DTI.getID());
}

MtObject* uGUIJobSelect::cItem::MyDTI::newInstance() const {
    return new (16u) uGUIJobSelect::cItem;
}

MtObject* uGUIJobSelect::cJobInfo::MyDTI::newInstance() const {
    return new (16u) uGUIJobSelect::cJobInfo;
}

uGUIJobSelect::uGUIJobSelect() : uGUIsMenuBase(0u, false) {
    memset(&mData, 0, sizeof(mData));
    mpGUIRes = nullptr;
    mProc = PR_SELECT;
    mpButtonCtrl = nullptr;
    mpCtrlV = nullptr;
    mItemArray.setAutoDelete(true);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIJobSelect"), 0u, false);
    mVAR_change_flow = 2;
    mpOBJ_msg_info_m_arms00 = nullptr;
    mpOBJ_msg_info_m_arms01 = nullptr;
    mpOBJ_msg_info_m_caption = nullptr;
    mpOBJ_msg_info_m_header0 = nullptr;
    mpOBJ_msg_info_m_name0 = nullptr;
    mpOBJ_msg_info_m_top = nullptr;
    mpGUISystemMsg = nullptr;
    mEditDialogRno = EDIT_DIALOG_INIT;
    mpGUIMsgsSecond.fill(nullptr);
}

uGUIJobSelect::~uGUIJobSelect() {
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGUIMsgsSecond.elems[0] != nullptr) {
        mpGUIMsgsSecond.elems[0]->cResource::release();
        mpGUIMsgsSecond.elems[0] = nullptr;
    }
    if (mpGUIMsgsSecond.elems[1] == nullptr) {
        return;
    }
    mpGUIMsgsSecond.elems[1]->cResource::release();
    mpGUIMsgsSecond.elems[1] = nullptr;
}

void uGUIJobSelect::createProperty(MtPropertyList& s) {
    this->uGUIsMenuBase::createProperty(s);
}

bool uGUIJobSelect::loadResource() {
    if (mpGUIRes == nullptr) {
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_JOBSEL_GUI"), 129u, 1418709948l))) != nullptr) {
            if (loadGMDarc(getArcTag(0u), "RES_ID_JOB_INFO_GMD", 0u)) {
                if (loadGMDarc(getArcTag(0u), "RES_ID_CHARACTER_EDIT_JOB_GMD", 1u)) {
                    if (loadGMDarc(getArcTag(0u), "RES_ID_CHARACTER_EDIT_HELP_GMD", 2u)) {
                        if (loadGMDarc(getArcTag(0u), "RES_ID_CHARACTER_EDIT_DIALOG_GMD", 3u)) {
                            if ((mpGUIMsgsSecond.elems[0] == nullptr) && ((mpGUIMsgsSecond.elems[0] = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_JOB_SKILL_MANAGER_GMD"), 129u, 0l))) == nullptr)) {
                                return false;
                            }
                            if ((mpGUIMsgsSecond.elems[1] == nullptr) && ((mpGUIMsgsSecond.elems[1] = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_WEAPON_CTGR_GMD"), 129u, 0l))) == nullptr)) {
                                return false;
                            }
                            return true;
                        }
                    }
                }
            }
        }
    } else {
        if (loadGMDarc(getArcTag(0u), "RES_ID_JOB_INFO_GMD", 0u)) {
            if (loadGMDarc(getArcTag(0u), "RES_ID_CHARACTER_EDIT_JOB_GMD", 1u)) {
                if (loadGMDarc(getArcTag(0u), "RES_ID_CHARACTER_EDIT_HELP_GMD", 2u)) {
                    if (loadGMDarc(getArcTag(0u), "RES_ID_CHARACTER_EDIT_DIALOG_GMD", 3u)) {
                        if ((mpGUIMsgsSecond.elems[0] == nullptr) && ((mpGUIMsgsSecond.elems[0] = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_JOB_SKILL_MANAGER_GMD"), 129u, 0l))) == nullptr)) {
                            return false;
                        }
                        if ((mpGUIMsgsSecond.elems[1] == nullptr) && ((mpGUIMsgsSecond.elems[1] = static_cast<rGUIMessage*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_WEAPON_CTGR_GMD"), 129u, 0l))) == nullptr)) {
                            return false;
                        }
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

void uGUIJobSelect::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(0u), true);
    setPlay(true);
    setupInstObj();
    setupCtrl();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIJobSelect::updateInit);
    if (mProc != PR_END) {
        return;
    }
    setPlayingFlow(getFlow(34u), false);
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIJobSelect::updateExit);
}

void uGUIJobSelect::setupInstObj() {
    setObjectMessageFromId(206, 11, getGMDMsg(0, EDIT_GMD_TYPE_JOB), 0, false);
    getCastInstance(mData.mpINST_msg_info, 566);
    mpOBJ_msg_info_m_arms00 = static_cast<cGUIObjMessage*>(getObjectFromId(566, 26));
    mpOBJ_msg_info_m_arms01 = static_cast<cGUIObjMessage*>(getObjectFromId(566, 27));
    mpOBJ_msg_info_m_caption = static_cast<cGUIObjMessage*>(getObjectFromId(566, 17));
    getCastObjectMessage(mpOBJ_msg_info_m_header0, 566, 16, getGMDMsgSecond(28, EDIT_GMD_TYPE_SECOND_SKILL));
    getCastObjectMessage(mpOBJ_msg_info_m_name0, 566, 28, getGMDMsgSecond(29, EDIT_GMD_TYPE_SECOND_SKILL));
    getCastObjectMessage(mpOBJ_msg_info_m_top, 566, 3, getGMDMsgSecond(27, EDIT_GMD_TYPE_SECOND_SKILL));
    struct GuideParam
    {
        u32 mIconObjId;
        u32 mMessageObjId;
        u32 mMessageId;
        nKeyCustom::KB_CUSTOM mButtonType;
    };
    const GuideParam guide_params[2] = {
        {3, 5, 22, nKeyCustom::KEY_CUSTOM_LSTICK_UP},
        {6, 7, 23, nKeyCustom::KEY_CUSTOM_RSTICK_UP},
    };
    for (u32 i = 0; i < 2; i++) {
        const GuideParam& guide_param = guide_params[i];
        MtStringEx<128> guide_icon_tag;
        ::nCharacterEdit::getGuideIconTag(guide_icon_tag, guide_param.mButtonType);
        cGUIObjMessage* obj_message_icon;
        getCastObjectMessage(obj_message_icon, 487, guide_param.mIconObjId, guide_icon_tag.ptr());
        cGUIObjMessage* obj_message_text;
        getCastObjectMessage(obj_message_text, 487, guide_param.mMessageObjId, getGMDMsg(guide_param.mMessageId, EDIT_GMD_TYPE_HELP));
        const f32 icon_w = cGUIUtility::getMsgWidth(obj_message_icon) * 0.5f + 4.0f;
        cGUIUtility::setPosX(obj_message_text, icon_w);
    }
    mRefCursor.setup(this, getInstance(540, false), MtFloat2(getVariableInitParamS32FromId(19), getVariableInitParamS32FromId(18)), getVariableInitParamS32FromId(26));
    mRefCursor.setPosPointerReqAuto(false);
    for (u32 i = 0; i < 4; i++) {
        cItem* pItemData = new (16u) cItem();
        if (pItemData != nullptr) {
            cGUIInstance* pOrgInst = getInstance(570, false);
            cGUIInstance* pInst = getInstance(570, false);
            pItemData->mInst.setup(this, pOrgInst, pInst != nullptr ? ManageDuplicateAuto(pInst) : nullptr);
            pItemData->mJob.setup(this, pItemData->mInst.getInstance(569));
            pItemData->mJob.set(static_cast<nHuman::JOB_ENUM>(::elf_JOB_INFO_TBL_25afe40[getJobLocalIdx(i)].mJobID));
            if (pItemData->mInst.isSafePtr()) {
                pItemData->mpInstAnim = static_cast<cGUIInstAnimation*>(pItemData->mInst.getInsDupli()->getDuplicateInstanceFromId(568));
            }
            cGUIObjPolygon*& pObj = pItemData->mpObjJobMouseOver;
            if (pItemData->mInst.isSafePtr()) {
                cGUIInstAnimation* pInstAnim = static_cast<cGUIInstAnimation*>(pItemData->mInst.getInsDupli()->getDuplicateInstanceFromId(568));
                if (pInstAnim != nullptr) {
                    pObj = static_cast<cGUIObjPolygon*>(pInstAnim->getObjectFromId(568));
                    if (pObj != nullptr) {
                        pObj->setAutoClear(pItemData->mInst.getAutoClear());
                    }
                }
            } else {
                pObj = nullptr;
            }
            MT_CTSTR name = getGMDMsg(::elf_JOB_INFO_TBL_25afe40[getJobLocalIdx(i)].mJobNameGmdIdx, EDIT_GMD_TYPE_JOB);
            if (pItemData->mInst.isSafePtr()) {
                cGUIInstAnimation* pInstAnim = static_cast<cGUIInstAnimation*>(pItemData->mInst.getInsDupli()->getDuplicateInstanceFromId(568));
                if (pInstAnim != nullptr) {
                    pItemData->mpMsg = static_cast<cGUIObjMessage*>(pInstAnim->getObjectFromId(4));
                    if (pItemData->mpMsg != nullptr) {
                        pItemData->mpMsg->setAutoClear(pItemData->mInst.getAutoClear());
                    }
                }
            } else {
                pItemData->mpMsg = nullptr;
            }
            pItemData->mInst.setObjectMessage(pItemData->mpMsg, name, 0, false);
            pItemData->mInst.setRefPositionY(getVariableInitParamS32FromId(26) * i);
            mItemArray.add(pItemData);
        }
    }
    cGUIUtility::setVisible(getInstance(570, false), false);
}

void uGUIJobSelect::setupCtrl() {
    uGUIBase::cVerticalList* pCtrl = createControl<uGUIBase::cVerticalList>(4, nullptr, 4);
    mpCtrlV = pCtrl;
    if (pCtrl != nullptr) {
        pCtrl->setMessageEvent(&uGUIJobSelect::evCtrlDecide, nGUIExt::TRG_DECIDE, nullptr);
        pCtrl->setMessageEvent(&uGUIJobSelect::evCtrlCancel, nGUIExt::TRG_CANCEL, nullptr);
        pCtrl->setMessageEvent(&uGUIJobSelect::evCtrlVMove, nGUIExt::TRG_UP, nullptr);
        pCtrl->setMessageEvent(&uGUIJobSelect::evCtrlVMove, nGUIExt::TRG_DOWN, nullptr);
        pCtrl->setMessageEvent(&uGUIJobSelect::evCtrlMouseClick, nGUIExt::MOUSE_LCLICK, nullptr);
        u32 itemNum = 4;
        for (u32 i = 0; i < itemNum; i++) {
            const cItem* pItemData = mItemArray[i];
            if (pItemData != nullptr) {
                pCtrl->addMouseTouchList(pItemData->mpInstAnim, pItemData->mpObjJobMouseOver, i, nullptr, 1, 1, -1);
            }
        }
        pCtrl->setUsePresetSE(true);
        pCtrl->setTrgLoop(true);
        pCtrl->setFocus(true);
    }
}

u32 uGUIJobSelect::evCtrlDecide(cControl::Message* msg) {
    if (mProc == PR_SELECT) {
        setInputEvent(67u);
    }
    return 0;
}

u32 uGUIJobSelect::evCtrlCancel(cControl::Message* msg) {
    if (mProc == PR_SELECT) {
        setInputEvent(69u);
    }
    return 0;
}

u32 uGUIJobSelect::evCtrlVMove(cControl::Message* msg) {
    setInputEvent(1u);
    return 0;
}

u32 uGUIJobSelect::evCtrlMouseClick(cControl::Message* msg) {
    if (mpCtrlV != nullptr) {
        if (mpCtrlV->mOldPos == mpCtrlV->mCurrentPos) {
            setInputEvent(67u);
        } else {
            setInputEvent(68u);
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 1u);
        }
    }
    return 0;
}

void uGUIJobSelect::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes != nullptr) {
        mpGUIRes->release();
        mpGUIRes = nullptr;
    }
    if (mpGUISystemMsg == nullptr) {
        return;
    }
    mpGUISystemMsg->kill();
    mpGUISystemMsg = nullptr;
}

void uGUIJobSelect::updatePtr() {
    if (mpGUISystemMsg == nullptr) {
        return;
    }
    if (mpGUISystemMsg->isEnable()) {
        return;
    }
    mpGUISystemMsg = nullptr;
}

void uGUIJobSelect::move() {
    this->uGUIsMenuBase::move();
}

void uGUIJobSelect::updateExit() {
    if ((mAttr & 1u) == 0) {
        end();
    }
}

nHuman::JOB_ENUM uGUIJobSelect::getSelectJob() {
    if (mpCtrlV != nullptr) {
        if (static_cast<unsigned long>(mpCtrlV->mCurrentPos) <= 3) {
            return static_cast<nHuman::JOB_ENUM>(elf_JOB_INFO_TBL_25afe40[uGUIJobSelect::JOB_ID_LIST[mpCtrlV->mCurrentPos]].mJobID);
        } else {
            return static_cast<nHuman::JOB_ENUM>(elf_JOB_INFO_TBL_25afe40->mJobID);
        }
    } else {
        return nHuman::JOB_ID_TOP;
    }
}

void uGUIJobSelect::updateInit() {
    updateWait();
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIJobSelect::updateWait);
}

__attribute__((weak)) void uGUIJobSelect::updateWait() {
    DDON_STUB("uGUIJobSelect::updateWait")
    /* stub */
}

void uGUIJobSelect::moveDialog() {
    if (mEditDialogRno == EDIT_DIALOG_WAIT) {
        if (mpGUISystemMsg != nullptr) {
            if (mpGUISystemMsg->mResult == RESULT_EXIT) {
                const s32 choice = mpGUISystemMsg->getChoicePos(-1);
                if (choice != 1) {
                    if (choice == 0) {
                        mExitType = EXIT_TYPE_OK;
                        if (mProc != PR_END) {
                            mProc = PR_END;
                            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIJobSelect::updateInit);
                            setPlayingFlow(getFlow(34u), false);
                            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIJobSelect::updateExit);
                        }
                    } else {
                        if (mProc != PR_SELECT) {
                            mProc = PR_SELECT;
                            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIJobSelect::updateInit);
                        }
                    }
                } else {
                    if (mProc != PR_SELECT) {
                        mProc = PR_SELECT;
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIJobSelect::updateInit);
                    }
                }
                if (mpGUISystemMsg != nullptr) {
                    mpGUISystemMsg->kill();
                    mpGUISystemMsg = nullptr;
                }
                mEditDialogRno = EDIT_DIALOG_END;
            }
        } else {
            if (mProc != PR_SELECT) {
                mProc = PR_SELECT;
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIJobSelect::updateInit);
            }
        }
    } else {
        if (mEditDialogRno == EDIT_DIALOG_INIT) {
            if (mpGUISystemMsg != nullptr) {
                mpGUISystemMsg->kill();
                mpGUISystemMsg = nullptr;
                MT_CTSTR mainMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 6u);
                MT_CTSTR decideMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 7u);
                MT_CTSTR cancelMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 8u);
                if ((mpGUISystemMsg = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, mainMsg, 1, decideMsg, cancelMsg, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false)) != nullptr) {
                    mEditDialogRno = EDIT_DIALOG_WAIT;
                } else {
                    if (mProc != PR_SELECT) {
                        mProc = PR_SELECT;
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIJobSelect::updateInit);
                    }
                }
            } else {
                MT_CTSTR mainMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 6u);
                MT_CTSTR decideMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 7u);
                MT_CTSTR cancelMsg = static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[1], 8u);
                if ((mpGUISystemMsg = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, mainMsg, 1, decideMsg, cancelMsg, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false)) != nullptr) {
                    mEditDialogRno = EDIT_DIALOG_WAIT;
                } else {
                    if (mProc != PR_SELECT) {
                        mProc = PR_SELECT;
                        mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIJobSelect::updateInit);
                    }
                }
            }
        }
    }
}

void uGUIJobSelect::moveInput() {
    this->uGUIBase::moveInput();
    if (mProc == PR_WARNING) {
        return;
    }
    nGUI::FLOW* t0 = getPlayingFlow();
    if (t0 != nullptr) {
        if (t0->id == 29) {
            if (mpButtonCtrl != nullptr) {
                nGUI::FLOW* t1 = getPlayingFlow();
                if (t1 != nullptr) {
                    if (getProcessEndCondition(t1->id) == 3) {
                        mpButtonCtrl->execute();
                    }
                }
                if (mpCtrlV != nullptr) {
                    nGUI::FLOW* t2 = getPlayingFlow();
                    if (t2 != nullptr) {
                        if (getProcessEndCondition(t2->id) == 3) {
                            mpCtrlV->execute();
                        }
                    }
                }
            } else {
                if (mpCtrlV != nullptr) {
                    nGUI::FLOW* t2 = getPlayingFlow();
                    if (t2 != nullptr) {
                        if (getProcessEndCondition(t2->id) == 3) {
                            mpCtrlV->execute();
                        }
                    }
                }
            }
        }
    } else {
        if (mpButtonCtrl != nullptr) {
            nGUI::FLOW* t1 = getPlayingFlow();
            if (t1 != nullptr) {
                if (getProcessEndCondition(t1->id) == 3) {
                    mpButtonCtrl->execute();
                }
            }
            if (mpCtrlV != nullptr) {
                nGUI::FLOW* t2 = getPlayingFlow();
                if (t2 != nullptr) {
                    if (getProcessEndCondition(t2->id) == 3) {
                        mpCtrlV->execute();
                    }
                }
            }
        } else {
            if (mpCtrlV != nullptr) {
                nGUI::FLOW* t2 = getPlayingFlow();
                if (t2 != nullptr) {
                    if (getProcessEndCondition(t2->id) == 3) {
                        mpCtrlV->execute();
                    }
                }
            }
        }
    }
}

void uGUIJobSelect::moveEvent() {
    if (getInputEvent() == 69) {
        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(0u, 5u);
        mExitType = EXIT_TYPE_CANCEL;
        if (mProc != PR_END) {
            mProc = PR_END;
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIJobSelect::updateInit);
            setPlayingFlow(getFlow(34u), false);
            mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIJobSelect::updateExit);
        }
    } else {
        if (getInputEvent() == 67) {
            mEditDialogRno = EDIT_DIALOG_INIT;
            if (mProc != PR_WARNING) {
                mProc = PR_WARNING;
                mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIJobSelect::updateInit);
            }
        }
    }
}

const MtDTI& uGUIJobSelect::getDTI() const {
    return uGUIJobSelect::DTI;
}

const MtDTI& uGUIJobSelect::cJobInfo::getDTI() const {
    return uGUIJobSelect::cJobInfo::DTI;
}

const MtDTI& uGUIJobSelect::cItem::getDTI() const {
    return uGUIJobSelect::cItem::DTI;
}

template MtTypedArray<uGUIJobSelect::cItem>::~MtTypedArray();


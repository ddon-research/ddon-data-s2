// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIQuestActive.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "cCharacterData.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cEndContentsManager.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cLightQuestManager.h"
#include "cQuestManagerBase.h"
#include "../../XFramework/cResource.h"
#include "nCharacterData.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/rSoundRequest.h"
#include "sContextManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "sQuestManagerExt.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using f32 = float;
void SetMessageTime(cGUIObjMessage* pOBJ_msg_time_m_time_sec, cGUIObjMessage* pOBJ_msg_time_m_time_msec, f32 time, bool isPlus);
using u32 = unsigned int;
void SetMessagePoint(cGUIObjMessage* pOBJ_msg_point_m_point, u32 point, bool isPlus);

static const nQuest::QUEST_UI_DISP_TYPE QuestSortTableMain[5] = {
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(0),
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(1),
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(2),
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(3),
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(4),
};

static const nQuest::QUEST_UI_DISP_TYPE QuestSortTableSet[5] = {
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(1),
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(0),
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(2),
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(3),
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(4),
};

static const nQuest::QUEST_UI_DISP_TYPE QuestSortTableLight[5] = {
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(2),
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(3),
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(0),
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(1),
    static_cast<const nQuest::QUEST_UI_DISP_TYPE>(4),
};

const MtDTI& uGUIQuestActive::getDTI() const {
    return uGUIQuestActive::DTI;
}

void* uGUIQuestActive::operator new(size_t sz, u32 align) {
    return uGUIQuestActive::getAllocator()->memAlloc(sz, align, uGUIQuestActive::DTI.getID());
}

__attribute__((weak)) void uGUIQuestActive::instTitleSetupAsQuestName(uGUIQuestActive::InstTitle& instTitle, cGUIInstNull* pINST_Null_quest, u32 instanceId) {
    DDON_STUB("uGUIQuestActive::instTitleSetupAsQuestName")
    /* stub */
}

__attribute__((weak)) void uGUIQuestActive::instTitleSetupAsQuestPurpose(uGUIQuestActive::InstTitle& instTitle, cGUIInstNull* pINST_Null_quest, u32 instanceId) {
    DDON_STUB("uGUIQuestActive::instTitleSetupAsQuestPurpose")
    /* stub */
}

__attribute__((weak)) void uGUIQuestActive::contentSetup(uGUIQuestActive::Content& content) {
    DDON_STUB("uGUIQuestActive::contentSetup")
    /* stub */
}

void uGUIQuestActive::contentSetPoint(uGUIQuestActive::Content& content, u32 point) {
    if (content.mpINST_msg_point == nullptr || content.mpINST_msg_point->getSequenceId() != 1000003u) {
        cGUIObjMessage* const t1 = content.mpOBJ_msg_point_m_point;
        MtString str;
        cGUIUtility::makeNumberString(str, static_cast<s32>(point > 9999999u ? 9999999u : point), false);
        if (t1 != nullptr) {
            t1->setMessage(str.ptr(), str.length());
        }
    } else {
        cGUIObjMessage* const t2 = content.mpOBJ_msg_point_m_point01;
        MtString str;
        cGUIUtility::makeNumberString(str, static_cast<s32>(point > 9999999u ? 9999999u : point), false);
        if (t2 != nullptr) {
            t2->setMessage(str.ptr(), str.length());
        }
    }
}

__attribute__((weak)) void uGUIQuestActive::contentSetTime(uGUIQuestActive::Content& content, f32 time) {
    DDON_STUB("uGUIQuestActive::contentSetTime")
    /* stub */
}

void uGUIQuestActive::contentEventAddTime(uGUIQuestActive::Content& content, f32 time) {
    // Approximate from the ELF
    if (content.mpINST_msg_time != nullptr) {
        if (content.mpINST_msg_time->getSequenceId() == 0xF4243) {
            f32 t0 = content.mAddTime;
            content.mAddTime = t0 + time;
            SetMessageTime(content.mpOBJ_msg_time_m_time01, content.mpOBJ_msg_time_m_time02, t0 + time, true);
        } else {
            if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
                u32 t1 = content.mpOBJ_msg_time_msg_childtime->getChildSequenceId();
                if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
                    f32 t2 = content.mpOBJ_msg_time_msg_childtime->getChildAnimationCurrentFrame();
                    setSequenceId(content.mpINST_msg_time, 0xF4243u, true);
                    if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
                        content.mpOBJ_msg_time_msg_childtime->setChildSequenceId(t1);
                        if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
                            content.mpOBJ_msg_time_msg_childtime->setChildAnimationCurrentFrame(t2);
                        }
                    }
                    content.mAddTime = time;
                    if (mpSeRes != nullptr) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(mpSeRes, 3u);
                        SetMessageTime(content.mpOBJ_msg_time_m_time01, content.mpOBJ_msg_time_m_time02, content.mAddTime, true);
                    } else {
                        SetMessageTime(content.mpOBJ_msg_time_m_time01, content.mpOBJ_msg_time_m_time02, time, true);
                    }
                } else {
                    setSequenceId(content.mpINST_msg_time, 0xF4243u, true);
                    if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
                        content.mpOBJ_msg_time_msg_childtime->setChildSequenceId(t1);
                        if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
                            content.mpOBJ_msg_time_msg_childtime->setChildAnimationCurrentFrame(0.0f);
                        }
                    }
                    content.mAddTime = time;
                    if (mpSeRes != nullptr) {
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(mpSeRes, 3u);
                        SetMessageTime(content.mpOBJ_msg_time_m_time01, content.mpOBJ_msg_time_m_time02, content.mAddTime, true);
                    } else {
                        SetMessageTime(content.mpOBJ_msg_time_m_time01, content.mpOBJ_msg_time_m_time02, time, true);
                    }
                }
            } else {
                setSequenceId(content.mpINST_msg_time, 0xF4243u, true);
                if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
                    content.mpOBJ_msg_time_msg_childtime->setChildSequenceId(0u);
                    if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
                        content.mpOBJ_msg_time_msg_childtime->setChildAnimationCurrentFrame(0.0f);
                    }
                }
                content.mAddTime = time;
                if (mpSeRes != nullptr) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(mpSeRes, 3u);
                    SetMessageTime(content.mpOBJ_msg_time_m_time01, content.mpOBJ_msg_time_m_time02, content.mAddTime, true);
                } else {
                    SetMessageTime(content.mpOBJ_msg_time_m_time01, content.mpOBJ_msg_time_m_time02, time, true);
                }
            }
        }
    } else {
        if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
            u32 t1 = content.mpOBJ_msg_time_msg_childtime->getChildSequenceId();
            if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
                f32 t2 = content.mpOBJ_msg_time_msg_childtime->getChildAnimationCurrentFrame();
                setSequenceId(content.mpINST_msg_time, 0xF4243u, true);
                if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
                    content.mpOBJ_msg_time_msg_childtime->setChildSequenceId(t1);
                    if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
                        content.mpOBJ_msg_time_msg_childtime->setChildAnimationCurrentFrame(t2);
                    }
                }
                content.mAddTime = time;
                if (mpSeRes != nullptr) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(mpSeRes, 3u);
                    SetMessageTime(content.mpOBJ_msg_time_m_time01, content.mpOBJ_msg_time_m_time02, content.mAddTime, true);
                } else {
                    SetMessageTime(content.mpOBJ_msg_time_m_time01, content.mpOBJ_msg_time_m_time02, time, true);
                }
            } else {
                setSequenceId(content.mpINST_msg_time, 0xF4243u, true);
                if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
                    content.mpOBJ_msg_time_msg_childtime->setChildSequenceId(t1);
                    if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
                        content.mpOBJ_msg_time_msg_childtime->setChildAnimationCurrentFrame(0.0f);
                    }
                }
                content.mAddTime = time;
                if (mpSeRes != nullptr) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(mpSeRes, 3u);
                    SetMessageTime(content.mpOBJ_msg_time_m_time01, content.mpOBJ_msg_time_m_time02, content.mAddTime, true);
                } else {
                    SetMessageTime(content.mpOBJ_msg_time_m_time01, content.mpOBJ_msg_time_m_time02, time, true);
                }
            }
        } else {
            setSequenceId(content.mpINST_msg_time, 0xF4243u, true);
            if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
                content.mpOBJ_msg_time_msg_childtime->setChildSequenceId(0u);
                if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
                    content.mpOBJ_msg_time_msg_childtime->setChildAnimationCurrentFrame(0.0f);
                }
            }
            content.mAddTime = time;
            if (mpSeRes != nullptr) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(mpSeRes, 3u);
                SetMessageTime(content.mpOBJ_msg_time_m_time01, content.mpOBJ_msg_time_m_time02, content.mAddTime, true);
            } else {
                SetMessageTime(content.mpOBJ_msg_time_m_time01, content.mpOBJ_msg_time_m_time02, time, true);
            }
        }
    }
}

void uGUIQuestActive::contentCheckAnimationAddTime(uGUIQuestActive::Content& content) {
    if (content.mpINST_msg_time == nullptr) {
        return;
    }
    if (content.mpINST_msg_time->getSequenceId() != 0xF4243) {
        return;
    }
    if (!isEndAnimation(static_cast<cGUIInstance*>(content.mpINST_msg_time))) {
        return;
    }
    if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
        u32 t0 = content.mpOBJ_msg_time_msg_childtime->getChildSequenceId();
        if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
            f32 t1 = content.mpOBJ_msg_time_msg_childtime->getChildAnimationCurrentFrame();
            setSequenceId(content.mpINST_msg_time, 1u, true);
            if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
                content.mpOBJ_msg_time_msg_childtime->setChildSequenceId(t0);
                if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
                    content.mpOBJ_msg_time_msg_childtime->setChildAnimationCurrentFrame(t1);
                }
            }
        } else {
            setSequenceId(content.mpINST_msg_time, 1u, true);
            if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
                content.mpOBJ_msg_time_msg_childtime->setChildSequenceId(t0);
                if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
                    content.mpOBJ_msg_time_msg_childtime->setChildAnimationCurrentFrame(0.0f);
                }
            }
        }
    } else {
        setSequenceId(content.mpINST_msg_time, 1u, true);
        if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
            content.mpOBJ_msg_time_msg_childtime->setChildSequenceId(0u);
            if (content.mpOBJ_msg_time_msg_childtime != nullptr) {
                content.mpOBJ_msg_time_msg_childtime->setChildAnimationCurrentFrame(0.0f);
            }
        }
    }
}

__attribute__((weak)) void uGUIQuestActive::checkMode() {
    DDON_STUB("uGUIQuestActive::checkMode")
    /* stub */
}

void uGUIQuestActive::clearAllMessages() {
    if (mQuests.elems[0].mInstTitle.mpOBJ_msg != nullptr) {
        mQuests.elems[0].mInstTitle.mpOBJ_msg->clearMessage();
    }
    if (mQuests.elems[0].mPurposes.elems[0].mpOBJ_msg != nullptr) {
        mQuests.elems[0].mPurposes.elems[0].mpOBJ_msg->clearMessage();
    }
    if (mQuests.elems[0].mPurposes.elems[1].mpOBJ_msg != nullptr) {
        mQuests.elems[0].mPurposes.elems[1].mpOBJ_msg->clearMessage();
    }
    if (mQuests.elems[0].mPurposes.elems[2].mpOBJ_msg != nullptr) {
        mQuests.elems[0].mPurposes.elems[2].mpOBJ_msg->clearMessage();
    }
    if (mQuests.elems[1].mInstTitle.mpOBJ_msg != nullptr) {
        mQuests.elems[1].mInstTitle.mpOBJ_msg->clearMessage();
    }
    if (mQuests.elems[1].mPurposes.elems[0].mpOBJ_msg != nullptr) {
        mQuests.elems[1].mPurposes.elems[0].mpOBJ_msg->clearMessage();
    }
    if (mQuests.elems[1].mPurposes.elems[1].mpOBJ_msg != nullptr) {
        mQuests.elems[1].mPurposes.elems[1].mpOBJ_msg->clearMessage();
    }
    if (mQuests.elems[1].mPurposes.elems[2].mpOBJ_msg != nullptr) {
        mQuests.elems[1].mPurposes.elems[2].mpOBJ_msg->clearMessage();
    }
    if (mQuests.elems[2].mInstTitle.mpOBJ_msg != nullptr) {
        mQuests.elems[2].mInstTitle.mpOBJ_msg->clearMessage();
    }
    if (mQuests.elems[2].mPurposes.elems[0].mpOBJ_msg != nullptr) {
        mQuests.elems[2].mPurposes.elems[0].mpOBJ_msg->clearMessage();
    }
    if (mQuests.elems[2].mPurposes.elems[1].mpOBJ_msg != nullptr) {
        mQuests.elems[2].mPurposes.elems[1].mpOBJ_msg->clearMessage();
    }
    if (mQuests.elems[2].mPurposes.elems[2].mpOBJ_msg != nullptr) {
        mQuests.elems[2].mPurposes.elems[2].mpOBJ_msg->clearMessage();
    }
    mContent.clearAllMessages();
}

uGUIQuestActive::uGUIQuestActive() : uGUIBase(0u, false) {
    mpGUIRes = nullptr;
    mpSeRes = nullptr;
    mpINST_Null = nullptr;
    mpINST_Null_all = nullptr;
    mpINST_Null_quest = nullptr;
    mpINST_move_color = nullptr;
    mpOBJ_move_color_Null = nullptr;
    mpOBJ_move_color_ColorAdjust = nullptr;
    mpINST_partyquest = nullptr;
    mpOBJ_partyquest_m_partyquest = nullptr;
    mpOBJ_partyquest_m_name = nullptr;
    mNullX = 0.0f;
    mNullYs.fill(0.0f);
    ActiveQuestInfo invalid_active_quest_info = {nQuest::INVALID_SCHEDULE_ID, 0u, 0u};
    mActiveQuestInfos.fill(invalid_active_quest_info);
    mActiveQuestNum = 0u;
    mStep = STEP_DEFAULT;
    mNextActiveQuestInfos.fill(invalid_active_quest_info);
    mNextActiveQuestNum = 0u;
    mNextLostBitmap = 0u;
    mNextMoveBitmap = 0u;
    mNextAddBitmap = 0u;
    mNextDispIndexs.fill(0u);
    mCnt = 0.0f;
    mMode = MODE_QUEST;
    orBaseF(BASEF_HUD);
    setEndType(ENDTYPE_EXIT);
    setArcTag(rArchiveListArray::convTagId("uGUIQuestActive"), 0u, false);
}

uGUIQuestActive::~uGUIQuestActive() {
    if (mpSeRes != nullptr) {
        mpSeRes->release();
        mpSeRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIQuestActive::loadResource() {
    if (mpGUIRes == nullptr) {
        u32 t0 = getArcTag(0u);
        if ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(t0, rArchiveListArray::convSearchId("RES_ID_ACTIVEQUEST01_GUI"), 129u, 1436867506l))) != nullptr) {
            if (!sQuestManagerExt::getInstance()->isCycleContentsPlayNowAll()) {
                cQuestManagerBase* t1 = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS);
                if (t1 != nullptr) {
                    if (static_cast<cEndContentsManager*>(t1)->isPlayNow()) {
                        if (mpSeRes == nullptr) {
                            u32 t2 = getArcTag(0u);
                            if ((mpSeRes = static_cast<rSoundRequest*>(uiCreateResource(t2, rArchiveListArray::convSearchId("RES_ID_ID_MISSION_SRQR"), 129u, 0l))) != nullptr) {
                                return true;
                            } else {
                                return false;
                            }
                        } else {
                            return true;
                        }
                    } else {
                        return true;
                    }
                } else {
                    return true;
                }
            } else {
                if (mpSeRes == nullptr) {
                    u32 t2 = getArcTag(0u);
                    if ((mpSeRes = static_cast<rSoundRequest*>(uiCreateResource(t2, rArchiveListArray::convSearchId("RES_ID_ID_MISSION_SRQR"), 129u, 0l))) != nullptr) {
                        return true;
                    } else {
                        return false;
                    }
                } else {
                    return true;
                }
            }
        } else {
            return false;
        }
    } else {
        if (!sQuestManagerExt::getInstance()->isCycleContentsPlayNowAll()) {
            cQuestManagerBase* t1 = sQuestManagerExt::getInstance()->getQuestManager(nQuest::QUEST_TYPE_END_CONTENTS);
            if (t1 != nullptr) {
                if (static_cast<cEndContentsManager*>(t1)->isPlayNow()) {
                    if (mpSeRes == nullptr) {
                        u32 t2 = getArcTag(0u);
                        if ((mpSeRes = static_cast<rSoundRequest*>(uiCreateResource(t2, rArchiveListArray::convSearchId("RES_ID_ID_MISSION_SRQR"), 129u, 0l))) != nullptr) {
                            return true;
                        } else {
                            return false;
                        }
                    } else {
                        return true;
                    }
                } else {
                    return true;
                }
            } else {
                return true;
            }
        } else {
            if (mpSeRes == nullptr) {
                u32 t2 = getArcTag(0u);
                if ((mpSeRes = static_cast<rSoundRequest*>(uiCreateResource(t2, rArchiveListArray::convSearchId("RES_ID_ID_MISSION_SRQR"), 129u, 0l))) != nullptr) {
                    return true;
                } else {
                    return false;
                }
            } else {
                return true;
            }
        }
    }
}

__attribute__((weak)) void uGUIQuestActive::setup() {
    DDON_STUB("uGUIQuestActive::setup")
    /* stub */
}

void uGUIQuestActive::kill() {
    this->uGUIBase::kill();
    if (mpSeRes != nullptr) {
        mpSeRes->release();
        mpSeRes = nullptr;
    }
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIQuestActive::evAddPoint(u32 point) {
    if (mContent.mpINST_msg_point != nullptr) {
        if (mContent.mpINST_msg_point->getSequenceId() == 0xF4243) {
            u32 t0 = mContent.mAddPoint;
            mContent.mAddPoint = point + t0;
            SetMessagePoint(mContent.mpOBJ_msg_point_m_point00, point + t0, true);
        } else {
            setSequenceId(mContent.mpINST_msg_point, 0xF4243u, true);
            mContent.mAddPoint = point;
            if (mpSeRes != nullptr) {
                static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(mpSeRes, 2u);
                SetMessagePoint(mContent.mpOBJ_msg_point_m_point00, mContent.mAddPoint, true);
            } else {
                SetMessagePoint(mContent.mpOBJ_msg_point_m_point00, point, true);
            }
        }
    } else {
        setSequenceId(static_cast<cGUIInstAnimation*>(nullptr), 0xF4243u, true);
        mContent.mAddPoint = point;
        if (mpSeRes != nullptr) {
            static_cast<sGUIExt*>(sGUI::getInstance())->requestSE(mpSeRes, 2u);
            SetMessagePoint(mContent.mpOBJ_msg_point_m_point00, mContent.mAddPoint, true);
        } else {
            SetMessagePoint(mContent.mpOBJ_msg_point_m_point00, point, true);
        }
    }
}

void uGUIQuestActive::evAddTime(f32 time) {
    contentEventAddTime(mContent, time);
}

void uGUIQuestActive::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIQuestActive::updateWait);
}

__attribute__((weak)) void uGUIQuestActive::updateWait() {
    DDON_STUB("uGUIQuestActive::updateWait")
    /* stub */
}

__attribute__((weak)) bool uGUIQuestActive::updateQuest() {
    DDON_STUB("uGUIQuestActive::updateQuest")
    return {};
}

__attribute__((weak)) bool uGUIQuestActive::updateContent() {
    DDON_STUB("uGUIQuestActive::updateContent")
    return {};
}

__attribute__((weak)) void uGUIQuestActive::updateDisp(const uGUIQuestActive::ActiveQuestInfos& activeQuestInfos, u32 activeQuestNum) {
    DDON_STUB("uGUIQuestActive::updateDisp")
    /* stub */
}

__attribute__((weak)) u32 uGUIQuestActive::getActiveQuestInfos(uGUIQuestActive::ActiveQuestInfos& activeQuestInfos) {
    DDON_STUB("uGUIQuestActive::getActiveQuestInfos")
    return {};
}

inline uGUIQuestActive::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIQuestActive::MyDTI uGUIQuestActive::DTI("uGUIQuestActive", &::uGUIBase::DTI, 4272ul, 0u, 0u);

MtObject* uGUIQuestActive::MyDTI::newInstance() const {
    return new (16u) uGUIQuestActive;
}

__attribute__((weak)) void uGUIQuestActive::Quest::setup(uGUIQuestActive* uGui, cGUIInstNull* pINST_Null_quest, bool isDuplicate) {
    DDON_STUB("uGUIQuestActive::Quest::setup")
    /* stub */
}

void uGUIQuestActive::Quest::setTitle(uGUIQuestActive* uGui, MT_CTSTR title) {
    bool is_title_visible = false;
    if (uGui != nullptr && title != nullptr) {
        if (title[0] != '\0') {
        is_title_visible = true;
        uGui->instTitleSetMessage(mInstTitle, title);
        }
    }
    cGUIUtility::setVisible(mInstTitle.mpINST_anim, is_title_visible);
    if (!is_title_visible) {
        mInstTitle.clearMessage();
    }
}

__attribute__((weak)) void uGUIQuestActive::Quest::setScheduleId(uGUIQuestActive* uGui, const uGUIQuestActive::ActiveQuestInfo& activeQuestInfo) {
    DDON_STUB("uGUIQuestActive::Quest::setScheduleId")
    /* stub */
}

void uGUIQuestActive::Content::clearAllMessages() {
    if (mpOBJ_msg_time_m_time01 != nullptr) {
        mpOBJ_msg_time_m_time01->clearMessage();
    }
    if (mpOBJ_msg_time_m_time02 != nullptr) {
        mpOBJ_msg_time_m_time02->clearMessage();
    }
    if (mpOBJ_msg_childtime_m_time != nullptr) {
        mpOBJ_msg_childtime_m_time->clearMessage();
    }
    if (mpOBJ_msg_childtime_m_time00 != nullptr) {
        mpOBJ_msg_childtime_m_time00->clearMessage();
    }
    if (mpOBJ_msg_childtime01_m_time != nullptr) {
        mpOBJ_msg_childtime01_m_time->clearMessage();
    }
    if (mpOBJ_msg_childtime01_m_time00 != nullptr) {
        mpOBJ_msg_childtime01_m_time00->clearMessage();
    }
    if (mpOBJ_msg_point_m_point != nullptr) {
        mpOBJ_msg_point_m_point->clearMessage();
    }
    if (mpOBJ_msg_point_m_point01 != nullptr) {
        mpOBJ_msg_point_m_point01->clearMessage();
    }
    if (mpOBJ_msg_point_m_point00 != nullptr) {
        mpOBJ_msg_point_m_point00->clearMessage();
    }
    if (mInstTitle.mpOBJ_msg != nullptr) {
        mInstTitle.mpOBJ_msg->clearMessage();
    }
    if (mPurposes.elems[0].mpOBJ_msg != nullptr) {
        mPurposes.elems[0].mpOBJ_msg->clearMessage();
    }
    if (mPurposes.elems[1].mpOBJ_msg != nullptr) {
        mPurposes.elems[1].mpOBJ_msg->clearMessage();
    }
    if (mPurposes.elems[2].mpOBJ_msg != nullptr) {
        mPurposes.elems[2].mpOBJ_msg->clearMessage();
        return;
    }
}

__attribute__((weak)) void SetMessagePoint(cGUIObjMessage* pOBJ_msg_point_m_point, u32 point, bool isPlus) {
    DDON_STUB("SetMessagePoint")
    /* stub */
}

__attribute__((weak)) void SetMessageTime(cGUIObjMessage* pOBJ_msg_time_m_time_sec, cGUIObjMessage* pOBJ_msg_time_m_time_msec, f32 time, bool isPlus) {
    DDON_STUB("SetMessageTime")
    /* stub */
}

template MtTypedArray<nQuest::cGUIActiveData>::~MtTypedArray();


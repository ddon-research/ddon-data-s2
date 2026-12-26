// Reconstructed from the game's DWARF debug information.
#include <new>
#include <sce_atomic.h>
#include <string.h>
#include <system_error>
#include "uGUICaplinkMenuBase.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cCaplinkChatGroupCreate.h"
#include "../../XFramework/cCaplinkContext.h"
#include "../../XFramework/cCaplinkDataDef.h"
#include "../../XFramework/cCaplinkReport.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "cUIObject.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rGUIMessage.h"
#include "sCaplinkManager.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sUnit.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#include "uGUICaplinkFilter.h"
#include "uGUICaplinkMessage.h"
#include "uGUICaplinkProfile.h"
#include "uGUICaplinkTopMenu.h"
#include "uGUIDialogTextBox.h"
#include "uGUIPopCmd01.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUICaplinkMenuBase::getDTI() const {
    return uGUICaplinkMenuBase::DTI;
}

uGUICaplinkMenuBase::uGUICaplinkMenuBase(u32 initFlags) : uGUIBase(initFlags | 1u, false), mRnoSubMenu(0u), mCmdSelect(0u), mSubResult(SUB_RESULT_NONE), mSubMenuPos(MtVector3::Zero), mpInstNullPointer(nullptr), mpObjNullPointer(nullptr), mpOwner(nullptr), mpGUITextBox(nullptr), mpGUISystemMsg(nullptr), mpGUIPopCmd(nullptr), mpGUICaplinkProfile(nullptr), mpGUICaplinkMessage(nullptr), mpGUICaplinkFilter(nullptr) {
    memset(mVal, 0, sizeof(mVal));
    mCmdVal.setAutoDelete(true);
    orBaseF(BASEF_AAM | BASEF_WINDOW);
}

uGUICaplinkMenuBase::~uGUICaplinkMenuBase() {
}

void uGUICaplinkMenuBase::createProperty(MtPropertyList& s) {
    this->uGUI::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mRnoSubMenu", &mRnoSubMenu, 0u, 0u);
}

void uGUICaplinkMenuBase::kill() {
    if (mpGUITextBox != nullptr) {
        mpGUITextBox->kill();
        mpGUITextBox = nullptr;
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (mpGUIPopCmd != nullptr) {
        mpGUIPopCmd->kill();
        mpGUIPopCmd = nullptr;
    }
    if (mpGUICaplinkProfile != nullptr) {
        mpGUICaplinkProfile->kill();
        mpGUICaplinkProfile = nullptr;
    }
    if (mpGUICaplinkMessage != nullptr) {
        mpGUICaplinkMessage->kill();
        mpGUICaplinkMessage = nullptr;
    }
    if (mpGUICaplinkFilter != nullptr) {
        mpGUICaplinkFilter->kill();
        mpGUICaplinkFilter = nullptr;
    }
    this->uGUIBase::kill();
}

void uGUICaplinkMenuBase::updatePtr() {
    if (mpGUITextBox != nullptr) {
        if (!mpGUITextBox->isEnable()) {
            mpGUITextBox = nullptr;
        }
    }
    if (mpGUISystemMsg != nullptr) {
        if (!mpGUISystemMsg->isEnable()) {
            mpGUISystemMsg = nullptr;
        }
    }
    if (mpGUIPopCmd != nullptr) {
        if (!mpGUIPopCmd->isEnable()) {
            mpGUIPopCmd = nullptr;
        }
    }
    if (mpGUICaplinkProfile != nullptr) {
        if (!mpGUICaplinkProfile->isEnable()) {
            mpGUICaplinkProfile = nullptr;
        }
    }
    if (mpGUICaplinkMessage != nullptr) {
        if (!mpGUICaplinkMessage->isEnable()) {
            mpGUICaplinkMessage = nullptr;
        }
    }
    if (mpGUICaplinkFilter != nullptr) {
        if (!mpGUICaplinkFilter->isEnable()) {
            mpGUICaplinkFilter = nullptr;
        }
    }
}

void uGUICaplinkMenuBase::update() {
    this->uGUIBase::update();
}

void uGUICaplinkMenuBase::initProf(MT_CTSTR unique_id) {
    mUniqueId = unique_id;
    if (mpGUICaplinkProfile != nullptr) {
        mpGUICaplinkProfile->kill();
        mpGUICaplinkProfile = nullptr;
    }
    if (mUniqueId.length() != 0) {
        mpGUICaplinkProfile = new (16u) uGUICaplinkProfile(1);
        mpGUICaplinkProfile->setUniqueId(this, mUniqueId.ptr());
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpGUICaplinkProfile, getUnitGroup());
        mpGUICaplinkProfile->setBasePointerPriority(getNextBasePointerPriority(), 0);
    }
}

void uGUICaplinkMenuBase::updateProf() {
    if (mpGUICaplinkProfile != nullptr) {
        if (mpGUICaplinkProfile->mResult == RESULT_EXIT) {
            mpGUICaplinkProfile->mEndType = 0;
            mpGUICaplinkProfile->end();
            mpGUICaplinkProfile = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
            returnFlow();
        }
    } else {
        mpGUICaplinkProfile = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        returnFlow();
    }
}

void uGUICaplinkMenuBase::initFriendRequest(MT_CTSTR unique_id, MT_CTSTR name) {
    if (unique_id == mUniqueId.ptr()) {
        if (name == mName.ptr()) {
            mRnoSubMenu = 0;
        } else {
            if (mName.value != nullptr) {
                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                }
                mName.value = nullptr;
            }
            if (name != nullptr) {
                size_t t2 = strlen(name);
                if (static_cast<unsigned int>(t2) != 0) {
                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                    mName.value = static_cast<MtString::STRING*>(t3);
                    mName.value->ref = 1;
                    mName.value->length = static_cast<unsigned int>(t2);
                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                    mRnoSubMenu = 0;
                } else {
                    mName.value = nullptr;
                    mRnoSubMenu = 0;
                }
            } else {
                mName.value = nullptr;
                mRnoSubMenu = 0;
            }
        }
    } else {
        if (mUniqueId.value == nullptr) {
            if (unique_id != nullptr) {
                size_t t0 = strlen(unique_id);
                if (static_cast<unsigned int>(t0) != 0) {
                    void* t1 = (MtString::mpAllocator)->memAlloc((t0 & 0xFFFFFFFFul) + 12ul, 16u);
                    mUniqueId.value = static_cast<MtString::STRING*>(t1);
                    mUniqueId.value->ref = 1;
                    mUniqueId.value->length = static_cast<unsigned int>(t0);
                    strcpy(reinterpret_cast<char*>(mUniqueId.value->str), unique_id);
                    if (name == mName.ptr()) {
                        mRnoSubMenu = 0;
                    } else {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (name != nullptr) {
                            size_t t2 = strlen(name);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t3);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    if (name == mName.ptr()) {
                        mRnoSubMenu = 0;
                    } else {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (name != nullptr) {
                            size_t t2 = strlen(name);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t3);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    }
                }
            } else {
                mUniqueId.value = nullptr;
                if (name != mName.ptr()) {
                    if (mName.value != nullptr) {
                        if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                            (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                        }
                        mName.value = nullptr;
                    }
                    if (name != nullptr) {
                        size_t t2 = strlen(name);
                        if (static_cast<unsigned int>(t2) != 0) {
                            void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                            mName.value = static_cast<MtString::STRING*>(t3);
                            mName.value->ref = 1;
                            mName.value->length = static_cast<unsigned int>(t2);
                            strcpy(reinterpret_cast<char*>(mName.value->str), name);
                            mRnoSubMenu = 0;
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mName.value = nullptr;
                        mRnoSubMenu = 0;
                    }
                } else {
                    mRnoSubMenu = 0;
                }
            }
        } else {
            if (sceAtomicAdd32Relaxed(&mUniqueId.value->ref, -1) != 1) {
                mUniqueId.value = nullptr;
                if (unique_id != nullptr) {
                    size_t t0 = strlen(unique_id);
                    if (static_cast<unsigned int>(t0) != 0) {
                        void* t1 = (MtString::mpAllocator)->memAlloc((t0 & 0xFFFFFFFFul) + 12ul, 16u);
                        mUniqueId.value = static_cast<MtString::STRING*>(t1);
                        mUniqueId.value->ref = 1;
                        mUniqueId.value->length = static_cast<unsigned int>(t0);
                        strcpy(reinterpret_cast<char*>(mUniqueId.value->str), unique_id);
                        if (name == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (name != nullptr) {
                                size_t t2 = strlen(name);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t3);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    } else {
                        mUniqueId.value = nullptr;
                        if (name != mName.ptr()) {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (name != nullptr) {
                                size_t t2 = strlen(name);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t3);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mRnoSubMenu = 0;
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    if (name != mName.ptr()) {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (name != nullptr) {
                            size_t t2 = strlen(name);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t3);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mRnoSubMenu = 0;
                    }
                }
            } else {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mUniqueId.value));
                mUniqueId.value = nullptr;
                if (unique_id != nullptr) {
                    size_t t0 = strlen(unique_id);
                    if (static_cast<unsigned int>(t0) != 0) {
                        void* t1 = (MtString::mpAllocator)->memAlloc((t0 & 0xFFFFFFFFul) + 12ul, 16u);
                        mUniqueId.value = static_cast<MtString::STRING*>(t1);
                        mUniqueId.value->ref = 1;
                        mUniqueId.value->length = static_cast<unsigned int>(t0);
                        strcpy(reinterpret_cast<char*>(mUniqueId.value->str), unique_id);
                        if (name == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (name != nullptr) {
                                size_t t2 = strlen(name);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t3);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    } else {
                        mUniqueId.value = nullptr;
                        if (name == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (name != nullptr) {
                                size_t t2 = strlen(name);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t3);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    if (name != mName.ptr()) {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (name != nullptr) {
                            size_t t2 = strlen(name);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t3);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mRnoSubMenu = 0;
                    }
                }
            }
        }
    }
}

void uGUICaplinkMenuBase::updateFriendRequest() {
    enum {
        RNO_MESSAGE = 0,
        RNO_MESSAGE_INPUT = 1,
        RNO_REQ_WAIT = 2,
        RNO_NOTICE = 3,
        RNO_NOTICE_WAIT = 4,
        RNO_END = 5,
    };
    switch (mRnoSubMenu) {
        case RNO_MESSAGE:
            reqMessageDialog(getGMDMsg(43, 0), getGMDMsg(186, 0), "", "",
                             getGMDMsg(17, 0), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), true);
            mRnoSubMenu = RNO_MESSAGE_INPUT;
            break;
        case RNO_MESSAGE_INPUT:
            switch (updateMessageDialog()) {
                case 0:
                    sCaplinkManager::getInstance()->friendEntrySend(mUniqueId.ptr(), mMessage.ptr(), 1);
                    mRnoSubMenu = RNO_REQ_WAIT;
                    break;
                case 1:
                    mRnoSubMenu = RNO_END;
                    break;
            }
            break;
        case RNO_REQ_WAIT:
            switch (sCaplinkManager::getInstance()->getFriendEntrySendAns().getStatus()) {
                case nCaplink::ContextListener::STATUS_FINISH:
                    mRnoSubMenu = RNO_NOTICE;
                    break;
                case nCaplink::ContextListener::STATUS_NONE:
                case nCaplink::ContextListener::STATUS_ERROR:
                    mRnoSubMenu = RNO_END;
                    break;
            }
            break;
        case RNO_NOTICE:
            reqNotice(getGMDMsg(11, 0), mName.ptr(), nullptr);
            mRnoSubMenu = RNO_NOTICE_WAIT;
            break;
        case RNO_NOTICE_WAIT:
            if (isEndNotice()) {
                mSubResult = SUB_RESULT_SUCCESS;
                mRnoSubMenu = RNO_END;
            }
            break;
        default:
            clearString();
            returnFlow();
            break;
    }
}

void uGUICaplinkMenuBase::initAttribute(MT_CTSTR unique_id) {
    mUniqueId = unique_id;
    mRnoSubMenu = 0;
}

bool uGUICaplinkMenuBase::updateAttribute() {
    enum {
        RNO_SELECT_INIT = 0,
        RNO_SELECT = 1,
        RNO_REQ = 2,
        RNO_REQ_WAIT = 3,
        RNO_UPDATE_REQ = 4,
        RNO_UPDATE_REQ_WAIT = 5,
        RNO_NOTICE = 6,
        RNO_NOTICE_WAIT = 7,
        RNO_END = 8,
    };
    switch (mRnoSubMenu) {
        case RNO_SELECT_INIT: {
            static const s32 index[4] = {3, 0, 1, 2};
            const sCaplinkManager::cFriendData* pData = sCaplinkManager::getInstance()->getFriendData(mUniqueId.ptr());
            const s32 pos = (pData != nullptr && pData->mAttribute >= 0 && pData->mAttribute < 4) ? index[pData->mAttribute] : 0;
            if (mpGUISystemMsg != nullptr) {
                mpGUISystemMsg->exitGUI();
            }
            mpGUISystemMsg = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
            mpGUISystemMsg = new (16u) uGUISystemMsg(0u, 0u, false);
            mpGUISystemMsg->setMode(uGUISystemMsg::MODE_LIST);
            mpGUISystemMsg->setText(getGMDMsg(85, 0), -1);
            mpGUISystemMsg->addChoiceInfo(getGMDMsg(76, 0), 0u, nHuman::JOB_ID_NONE, -1, true);
            mpGUISystemMsg->addChoiceInfo(getGMDMsg(77, 0), 0u, nHuman::JOB_ID_NONE, -1, true);
            mpGUISystemMsg->addChoiceInfo(getGMDMsg(78, 0), 0u, nHuman::JOB_ID_NONE, -1, true);
            mpGUISystemMsg->addChoiceInfo(getGMDMsg(79, 0), 0u, nHuman::JOB_ID_NONE, -1, true);
            mpGUISystemMsg->setDefaultChoicePos(pos, -1);
            sUnit* unit = sUnit::getInstance();
            unit->addBottom(static_cast<MOVE_LINE>(unit->getNextMoveLineId(getMoveLine())), mpGUISystemMsg, getUnitGroup());
            mpGUISystemMsg->setBasePointerPriority(getNextBasePointerPriority(), 0);
            mRnoSubMenu = RNO_SELECT;
            break;
        }
        case RNO_SELECT:
            if (mpGUISystemMsg == nullptr || mpGUISystemMsg->getResult() == RESULT_EXIT) {
                mRnoSubMenu = RNO_END;
                if (mpGUISystemMsg != nullptr) {
                    const s32 select = mpGUISystemMsg->getChoicePos(-1);
                    if (select >= 0 && select < 4) {
                        static const s32 attr[4] = {1, 2, 3, 0};
                        mVal[0] = attr[select];
                        mRnoSubMenu = RNO_REQ;
                    }
                    if (mpGUISystemMsg != nullptr) {
                        mpGUISystemMsg->exitGUI();
                    }
                    mpGUISystemMsg = nullptr;
                    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
                }
            }
            break;
        case RNO_REQ:
            sCaplinkManager::getInstance()->friendAttribute(mUniqueId.ptr(), static_cast<s8>(mVal[0]));
            mRnoSubMenu = RNO_REQ_WAIT;
            break;
        case RNO_REQ_WAIT:
            switch (sCaplinkManager::getInstance()->getFriendAttributeAns().getStatus()) {
                case nCaplink::ContextListener::STATUS_FINISH: {
                    mRnoSubMenu = RNO_END;
                    const sCaplinkManager::cFriendData* pData = sCaplinkManager::getInstance()->getFriendData(mUniqueId.ptr());
                    if (pData != nullptr) {
                        sCaplinkManager::cFriendData data = *pData;
                        data.mAttribute = static_cast<s8>(mVal[0]);
                        sCaplinkManager::getInstance()->setFriendData(data);
                        mRnoSubMenu = RNO_UPDATE_REQ;
                    }
                    break;
                }
                case nCaplink::ContextListener::STATUS_NONE:
                case nCaplink::ContextListener::STATUS_ERROR:
                    mRnoSubMenu = RNO_END;
                    break;
            }
            break;
        case RNO_UPDATE_REQ:
            sCaplinkManager::getInstance()->reqFriendContentUpdate(true);
            mRnoSubMenu = RNO_UPDATE_REQ_WAIT;
            break;
        case RNO_UPDATE_REQ_WAIT:
            if (sCaplinkManager::getInstance()->isCompleteRequest()) {
                mRnoSubMenu = RNO_NOTICE;
            }
            break;
        case RNO_NOTICE:
            reqNotice(getGMDMsg(194, 0), nullptr, nullptr);
            mRnoSubMenu = RNO_NOTICE_WAIT;
            break;
        case RNO_NOTICE_WAIT:
            if (isEndNotice()) {
                mSubResult = SUB_RESULT_SUCCESS;
                mRnoSubMenu = RNO_END;
            }
            break;
        default:
            clearString();
            return false;
    }
    return true;
}

void uGUICaplinkMenuBase::initTag(MT_CTSTR unique_id) {
    mUniqueId = unique_id;
    mRnoSubMenu = 0;
}

void uGUICaplinkMenuBase::updateTag() {
    enum {
        RNO_SELECT_INIT = 0,
        RNO_SELECT = 1,
        RNO_NOTICE = 2,
        RNO_NOTICE_WAIT = 3,
        RNO_END = 4,
    };
    switch (mRnoSubMenu) {
        case RNO_SELECT_INIT: {
            if (mpGUICaplinkFilter != nullptr) {
                mpGUICaplinkFilter->exitGUI();
            }
            mpGUICaplinkFilter = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
            mpGUICaplinkFilter = new (16u) uGUICaplinkFilter;
            mpGUICaplinkFilter->setFriendMode(mUniqueId.ptr());
            sUnit* unit = sUnit::getInstance();
            unit->addBottom(static_cast<MOVE_LINE>(unit->getNextMoveLineId(getMoveLine())), mpGUICaplinkFilter, getUnitGroup());
            mpGUICaplinkFilter->setBasePointerPriority(getNextBasePointerPriority(), 0);
            mRnoSubMenu = RNO_SELECT;
            break;
        }
        case RNO_SELECT:
            if (mpGUICaplinkFilter == nullptr || mpGUICaplinkFilter->getResult() == RESULT_EXIT) {
                mRnoSubMenu = RNO_END;
                if (mpGUICaplinkFilter != nullptr) {
                    if (mpGUICaplinkFilter->getReqRet() == uGUICaplinkFilter::REQ_RET_DONE) {
                        mRnoSubMenu = RNO_NOTICE;
                    }
                    mpGUICaplinkFilter->exitGUI();
                }
                mpGUICaplinkFilter = nullptr;
                static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
            }
            break;
        case RNO_NOTICE:
            reqNotice(getGMDMsg(195, 0), nullptr, nullptr);
            mRnoSubMenu = RNO_NOTICE_WAIT;
            break;
        case RNO_NOTICE_WAIT:
            if (isEndNotice()) {
                mRnoSubMenu = RNO_END;
            }
            break;
        default:
            clearString();
            returnFlow();
            break;
    }
}

void uGUICaplinkMenuBase::initInvite(MT_CTSTR unique_id, MT_CTSTR name) {
    if (unique_id == mUniqueId.ptr()) {
        if (name == mName.ptr()) {
            mRnoSubMenu = 0;
        } else {
            if (mName.value != nullptr) {
                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                }
                mName.value = nullptr;
            }
            if (name != nullptr) {
                size_t t2 = strlen(name);
                if (static_cast<unsigned int>(t2) != 0) {
                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                    mName.value = static_cast<MtString::STRING*>(t3);
                    mName.value->ref = 1;
                    mName.value->length = static_cast<unsigned int>(t2);
                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                    mRnoSubMenu = 0;
                } else {
                    mName.value = nullptr;
                    mRnoSubMenu = 0;
                }
            } else {
                mName.value = nullptr;
                mRnoSubMenu = 0;
            }
        }
    } else {
        if (mUniqueId.value == nullptr) {
            if (unique_id != nullptr) {
                size_t t0 = strlen(unique_id);
                if (static_cast<unsigned int>(t0) != 0) {
                    void* t1 = (MtString::mpAllocator)->memAlloc((t0 & 0xFFFFFFFFul) + 12ul, 16u);
                    mUniqueId.value = static_cast<MtString::STRING*>(t1);
                    mUniqueId.value->ref = 1;
                    mUniqueId.value->length = static_cast<unsigned int>(t0);
                    strcpy(reinterpret_cast<char*>(mUniqueId.value->str), unique_id);
                    if (name == mName.ptr()) {
                        mRnoSubMenu = 0;
                    } else {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (name != nullptr) {
                            size_t t2 = strlen(name);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t3);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    if (name == mName.ptr()) {
                        mRnoSubMenu = 0;
                    } else {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (name != nullptr) {
                            size_t t2 = strlen(name);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t3);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    }
                }
            } else {
                mUniqueId.value = nullptr;
                if (name != mName.ptr()) {
                    if (mName.value != nullptr) {
                        if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                            (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                        }
                        mName.value = nullptr;
                    }
                    if (name != nullptr) {
                        size_t t2 = strlen(name);
                        if (static_cast<unsigned int>(t2) != 0) {
                            void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                            mName.value = static_cast<MtString::STRING*>(t3);
                            mName.value->ref = 1;
                            mName.value->length = static_cast<unsigned int>(t2);
                            strcpy(reinterpret_cast<char*>(mName.value->str), name);
                            mRnoSubMenu = 0;
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mName.value = nullptr;
                        mRnoSubMenu = 0;
                    }
                } else {
                    mRnoSubMenu = 0;
                }
            }
        } else {
            if (sceAtomicAdd32Relaxed(&mUniqueId.value->ref, -1) != 1) {
                mUniqueId.value = nullptr;
                if (unique_id != nullptr) {
                    size_t t0 = strlen(unique_id);
                    if (static_cast<unsigned int>(t0) != 0) {
                        void* t1 = (MtString::mpAllocator)->memAlloc((t0 & 0xFFFFFFFFul) + 12ul, 16u);
                        mUniqueId.value = static_cast<MtString::STRING*>(t1);
                        mUniqueId.value->ref = 1;
                        mUniqueId.value->length = static_cast<unsigned int>(t0);
                        strcpy(reinterpret_cast<char*>(mUniqueId.value->str), unique_id);
                        if (name == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (name != nullptr) {
                                size_t t2 = strlen(name);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t3);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    } else {
                        mUniqueId.value = nullptr;
                        if (name != mName.ptr()) {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (name != nullptr) {
                                size_t t2 = strlen(name);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t3);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mRnoSubMenu = 0;
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    if (name != mName.ptr()) {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (name != nullptr) {
                            size_t t2 = strlen(name);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t3);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mRnoSubMenu = 0;
                    }
                }
            } else {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mUniqueId.value));
                mUniqueId.value = nullptr;
                if (unique_id != nullptr) {
                    size_t t0 = strlen(unique_id);
                    if (static_cast<unsigned int>(t0) != 0) {
                        void* t1 = (MtString::mpAllocator)->memAlloc((t0 & 0xFFFFFFFFul) + 12ul, 16u);
                        mUniqueId.value = static_cast<MtString::STRING*>(t1);
                        mUniqueId.value->ref = 1;
                        mUniqueId.value->length = static_cast<unsigned int>(t0);
                        strcpy(reinterpret_cast<char*>(mUniqueId.value->str), unique_id);
                        if (name == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (name != nullptr) {
                                size_t t2 = strlen(name);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t3);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    } else {
                        mUniqueId.value = nullptr;
                        if (name == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (name != nullptr) {
                                size_t t2 = strlen(name);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t3);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    if (name != mName.ptr()) {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (name != nullptr) {
                            size_t t2 = strlen(name);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t3);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mRnoSubMenu = 0;
                    }
                }
            }
        }
    }
}

void uGUICaplinkMenuBase::updateInvite() {
    enum {
        RNO_MESSAGE = 0,
        RNO_MESSAGE_INPUT = 1,
        RNO_REQ_WAIT = 2,
        RNO_NOTICE = 3,
        RNO_NOTICE_WAIT = 4,
        RNO_END = 5,
    };
    switch (mRnoSubMenu) {
        case RNO_MESSAGE:
            reqMessageDialog(getGMDMsg(104, 0), getGMDMsg(187, 0), "", "",
                             static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 3u), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), true);
            mRnoSubMenu = RNO_MESSAGE_INPUT;
            break;
        case RNO_MESSAGE_INPUT:
            switch (updateMessageDialog()) {
                case 0:
                    sCaplinkManager::getInstance()->contentInvite(mUniqueId.ptr(), mMessage.ptr());
                    mRnoSubMenu = RNO_REQ_WAIT;
                    break;
                case 1:
                    mRnoSubMenu = RNO_END;
                    break;
            }
            break;
        case RNO_REQ_WAIT:
            switch (sCaplinkManager::getInstance()->getContentInviteAns().getStatus()) {
                case nCaplink::ContextListener::STATUS_FINISH:
                    mRnoSubMenu = RNO_NOTICE;
                    break;
                case nCaplink::ContextListener::STATUS_NONE:
                case nCaplink::ContextListener::STATUS_ERROR:
                    mRnoSubMenu = RNO_END;
                    break;
            }
            break;
        case RNO_NOTICE:
            reqNotice(getGMDMsg(9, 0), mName.ptr(), nullptr);
            mRnoSubMenu = RNO_NOTICE_WAIT;
            break;
        case RNO_NOTICE_WAIT:
            if (isEndNotice()) {
                mSubResult = SUB_RESULT_SUCCESS;
                mRnoSubMenu = RNO_END;
            }
            break;
        default:
            clearString();
            returnFlow();
            break;
    }
}

void uGUICaplinkMenuBase::initReport(MT_CTSTR unique_id, s32 place) {
    mUniqueId = unique_id;
    mVal[0] = place;
    mRnoSubMenu = 0;
}

void uGUICaplinkMenuBase::updateReport() {
    enum {
        RNO_MESSAGE = 0,
        RNO_MESSAGE_INPUT = 1,
        RNO_REQ_WAIT = 2,
        RNO_NOTICE = 3,
        RNO_NOTICE_WAIT = 4,
        RNO_END = 5,
    };
    switch (mRnoSubMenu) {
        case RNO_MESSAGE:
            mRnoSubMenu = RNO_END;
            if (mUniqueId.length() == 0) {
                break;
            }
            reqMessageDialog(getGMDMsg(73, 0), "", getGMDMsg(83, 0), "",
                             static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 3u), static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 4u), true);
            mRnoSubMenu = RNO_MESSAGE_INPUT;
            break;
        case RNO_MESSAGE_INPUT:
            switch (updateMessageDialog()) {
                case 0:
                    sCaplinkManager::getInstance()->report(mUniqueId.ptr(), mVal[0], mMessage.ptr());
                    mRnoSubMenu = RNO_REQ_WAIT;
                    break;
                case 1:
                    mRnoSubMenu = RNO_END;
                    break;
            }
            break;
        case RNO_REQ_WAIT: {
            const nCaplink::ReportAns& listener = sCaplinkManager::getInstance()->getReportAns();
            switch (listener.getStatus()) {
                case nCaplink::ContextListener::STATUS_FINISH:
                    mRnoSubMenu = RNO_NOTICE;
                    break;
                case nCaplink::ContextListener::STATUS_NONE:
                case nCaplink::ContextListener::STATUS_ERROR:
                    mRnoSubMenu = RNO_END;
                    break;
            }
            break;
        }
        case RNO_NOTICE:
            reqNotice(getGMDMsg(84, 0), nullptr, nullptr);
            mRnoSubMenu = RNO_NOTICE_WAIT;
            break;
        case RNO_NOTICE_WAIT:
            if (isEndNotice()) {
                mSubResult = SUB_RESULT_SUCCESS;
                mRnoSubMenu = RNO_END;
            }
            break;
        default:
            clearString();
            returnFlow();
            break;
    }
}

void uGUICaplinkMenuBase::initBeginTalk() {
    mRnoSubMenu = 0;
}

__attribute__((weak)) bool uGUICaplinkMenuBase::updateBeginTalk() {
    DDON_STUB("uGUICaplinkMenuBase::updateBeginTalk")
    return {};
}

void uGUICaplinkMenuBase::initAddTalk(s32 id_type, MT_CTSTR id) {
    mVal[0] = id_type;
    mUniqueId = id;
    mRnoSubMenu = 0;
}

__attribute__((weak)) bool uGUICaplinkMenuBase::updateAddTalk() {
    DDON_STUB("uGUICaplinkMenuBase::updateAddTalk")
    return {};
}

void uGUICaplinkMenuBase::initRelease(MT_CTSTR unique_id, MT_CTSTR name) {
    if (unique_id == mUniqueId.ptr()) {
        if (name == mName.ptr()) {
            mRnoSubMenu = 0;
        } else {
            if (mName.value != nullptr) {
                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                }
                mName.value = nullptr;
            }
            if (name != nullptr) {
                size_t t2 = strlen(name);
                if (static_cast<unsigned int>(t2) != 0) {
                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                    mName.value = static_cast<MtString::STRING*>(t3);
                    mName.value->ref = 1;
                    mName.value->length = static_cast<unsigned int>(t2);
                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                    mRnoSubMenu = 0;
                } else {
                    mName.value = nullptr;
                    mRnoSubMenu = 0;
                }
            } else {
                mName.value = nullptr;
                mRnoSubMenu = 0;
            }
        }
    } else {
        if (mUniqueId.value == nullptr) {
            if (unique_id != nullptr) {
                size_t t0 = strlen(unique_id);
                if (static_cast<unsigned int>(t0) != 0) {
                    void* t1 = (MtString::mpAllocator)->memAlloc((t0 & 0xFFFFFFFFul) + 12ul, 16u);
                    mUniqueId.value = static_cast<MtString::STRING*>(t1);
                    mUniqueId.value->ref = 1;
                    mUniqueId.value->length = static_cast<unsigned int>(t0);
                    strcpy(reinterpret_cast<char*>(mUniqueId.value->str), unique_id);
                    if (name == mName.ptr()) {
                        mRnoSubMenu = 0;
                    } else {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (name != nullptr) {
                            size_t t2 = strlen(name);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t3);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    if (name == mName.ptr()) {
                        mRnoSubMenu = 0;
                    } else {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (name != nullptr) {
                            size_t t2 = strlen(name);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t3);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    }
                }
            } else {
                mUniqueId.value = nullptr;
                if (name != mName.ptr()) {
                    if (mName.value != nullptr) {
                        if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                            (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                        }
                        mName.value = nullptr;
                    }
                    if (name != nullptr) {
                        size_t t2 = strlen(name);
                        if (static_cast<unsigned int>(t2) != 0) {
                            void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                            mName.value = static_cast<MtString::STRING*>(t3);
                            mName.value->ref = 1;
                            mName.value->length = static_cast<unsigned int>(t2);
                            strcpy(reinterpret_cast<char*>(mName.value->str), name);
                            mRnoSubMenu = 0;
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mName.value = nullptr;
                        mRnoSubMenu = 0;
                    }
                } else {
                    mRnoSubMenu = 0;
                }
            }
        } else {
            if (sceAtomicAdd32Relaxed(&mUniqueId.value->ref, -1) != 1) {
                mUniqueId.value = nullptr;
                if (unique_id != nullptr) {
                    size_t t0 = strlen(unique_id);
                    if (static_cast<unsigned int>(t0) != 0) {
                        void* t1 = (MtString::mpAllocator)->memAlloc((t0 & 0xFFFFFFFFul) + 12ul, 16u);
                        mUniqueId.value = static_cast<MtString::STRING*>(t1);
                        mUniqueId.value->ref = 1;
                        mUniqueId.value->length = static_cast<unsigned int>(t0);
                        strcpy(reinterpret_cast<char*>(mUniqueId.value->str), unique_id);
                        if (name == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (name != nullptr) {
                                size_t t2 = strlen(name);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t3);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    } else {
                        mUniqueId.value = nullptr;
                        if (name != mName.ptr()) {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (name != nullptr) {
                                size_t t2 = strlen(name);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t3);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mRnoSubMenu = 0;
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    if (name != mName.ptr()) {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (name != nullptr) {
                            size_t t2 = strlen(name);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t3);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mRnoSubMenu = 0;
                    }
                }
            } else {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mUniqueId.value));
                mUniqueId.value = nullptr;
                if (unique_id != nullptr) {
                    size_t t0 = strlen(unique_id);
                    if (static_cast<unsigned int>(t0) != 0) {
                        void* t1 = (MtString::mpAllocator)->memAlloc((t0 & 0xFFFFFFFFul) + 12ul, 16u);
                        mUniqueId.value = static_cast<MtString::STRING*>(t1);
                        mUniqueId.value->ref = 1;
                        mUniqueId.value->length = static_cast<unsigned int>(t0);
                        strcpy(reinterpret_cast<char*>(mUniqueId.value->str), unique_id);
                        if (name == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (name != nullptr) {
                                size_t t2 = strlen(name);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t3);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    } else {
                        mUniqueId.value = nullptr;
                        if (name == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (name != nullptr) {
                                size_t t2 = strlen(name);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t3);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    if (name != mName.ptr()) {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (name != nullptr) {
                            size_t t2 = strlen(name);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t3);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mRnoSubMenu = 0;
                    }
                }
            }
        }
    }
}

bool uGUICaplinkMenuBase::updateRelease() {
    // Approximate from the ELF
    switch (mRnoSubMenu) {
        case 0:
        {
            mRnoSubMenu = 6;
            if (mUniqueId.value == nullptr) {
                return true;
            } else {
                if (mUniqueId.value->length == 0) {
                    return true;
                } else {
                    reqDialog(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 81u), mName.ptr(), static_cast<MT_CTSTR>(nullptr), 1);
                    mRnoSubMenu = 1;
                    return true;
                }
            }
            break;
        }
        case 1:
        {
            if (mpGUISystemMsg != nullptr) {
                if (mpGUISystemMsg->mResult != RESULT_EXIT) {
                    return true;
                } else {
                    s32 t0 = mpGUISystemMsg->getChoicePos(-1);
                    if (mpGUISystemMsg == nullptr) {
                        mpGUISystemMsg = nullptr;
                        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
                        if (t0 != 1) {
                            if (t0 != 0) {
                                return true;
                            } else {
                                mRnoSubMenu = 2;
                                return true;
                            }
                        } else {
                            mRnoSubMenu = 6;
                            return true;
                        }
                    } else {
                        mpGUISystemMsg->mEndType = 0;
                        mpGUISystemMsg->end();
                        mpGUISystemMsg = nullptr;
                        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
                        if (t0 != 1) {
                            if (t0 != 0) {
                                return true;
                            } else {
                                mRnoSubMenu = 2;
                                return true;
                            }
                        } else {
                            mRnoSubMenu = 6;
                            return true;
                        }
                    }
                }
            } else {
                mRnoSubMenu = 6;
                return true;
            }
            break;
        }
        case 2:
        {
            sCaplinkManager::getInstance()->friendRelease(mUniqueId.ptr());
            mRnoSubMenu = 3;
            return true;
        }
        case 3:
        {
            if (sCaplinkManager::getInstance()->mFriendReleaseAns.getStatus() != 0) {
                if (sCaplinkManager::getInstance()->mFriendReleaseAns.getStatus() != 3) {
                    if (sCaplinkManager::getInstance()->mFriendReleaseAns.getStatus() != 2) {
                        return true;
                    } else {
                        sCaplinkManager::getInstance()->deleteFriendData(mUniqueId.ptr());
                        mRnoSubMenu = 4;
                        return true;
                    }
                } else {
                    mRnoSubMenu = 6;
                    return true;
                }
            } else {
                mRnoSubMenu = 6;
                return true;
            }
            break;
        }
        case 4:
        {
            reqNotice(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(mpGUIMsgs.elems[0], 82u), mName.ptr(), static_cast<MT_CTSTR>(nullptr));
            mRnoSubMenu = 5;
            return true;
        }
        case 5:
        {
            if (mpGUISystemMsg != nullptr) {
                if (mpGUISystemMsg->mResult != RESULT_EXIT) {
                    return true;
                } else {
                    mpGUISystemMsg->mEndType = 0;
                    mpGUISystemMsg->end();
                    mpGUISystemMsg = nullptr;
                    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
                    if (mpGUISystemMsg != nullptr) {
                        return true;
                    } else {
                        mSubResult = 1;
                        mRnoSubMenu = 6;
                        return true;
                    }
                }
            } else {
                mSubResult = 1;
                mRnoSubMenu = 6;
                return true;
            }
            break;
        }
        default:
        {
            if (mUniqueId.value == nullptr) {
                mUniqueId.value = nullptr;
                if (mName.value == nullptr) {
                    mName.value = nullptr;
                    if (mMessage.value == nullptr) {
                        mMessage.value = nullptr;
                        return false;
                    } else {
                        if (sceAtomicAdd32Relaxed(&mMessage.value->ref, -1) != 1) {
                            mMessage.value = nullptr;
                            mMessage.value = nullptr;
                            return false;
                        } else {
                            (MtString::mpAllocator)->memFree(static_cast<void*>(mMessage.value));
                            mMessage.value = nullptr;
                            mMessage.value = nullptr;
                            return false;
                        }
                    }
                } else {
                    if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) != 1) {
                        mName.value = nullptr;
                        mName.value = nullptr;
                        if (mMessage.value == nullptr) {
                            mMessage.value = nullptr;
                            return false;
                        } else {
                            if (sceAtomicAdd32Relaxed(&mMessage.value->ref, -1) != 1) {
                                mMessage.value = nullptr;
                                mMessage.value = nullptr;
                                return false;
                            } else {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mMessage.value));
                                mMessage.value = nullptr;
                                mMessage.value = nullptr;
                                return false;
                            }
                        }
                    } else {
                        (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                        mName.value = nullptr;
                        mName.value = nullptr;
                        if (mMessage.value == nullptr) {
                            mMessage.value = nullptr;
                            return false;
                        } else {
                            if (sceAtomicAdd32Relaxed(&mMessage.value->ref, -1) != 1) {
                                mMessage.value = nullptr;
                                mMessage.value = nullptr;
                                return false;
                            } else {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mMessage.value));
                                mMessage.value = nullptr;
                                mMessage.value = nullptr;
                                return false;
                            }
                        }
                    }
                }
            } else {
                if (sceAtomicAdd32Relaxed(&mUniqueId.value->ref, -1) != 1) {
                    mUniqueId.value = nullptr;
                    mUniqueId.value = nullptr;
                    if (mName.value == nullptr) {
                        mName.value = nullptr;
                        if (mMessage.value == nullptr) {
                            mMessage.value = nullptr;
                            return false;
                        } else {
                            if (sceAtomicAdd32Relaxed(&mMessage.value->ref, -1) != 1) {
                                mMessage.value = nullptr;
                                mMessage.value = nullptr;
                                return false;
                            } else {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mMessage.value));
                                mMessage.value = nullptr;
                                mMessage.value = nullptr;
                                return false;
                            }
                        }
                    } else {
                        if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) != 1) {
                            mName.value = nullptr;
                            mName.value = nullptr;
                            if (mMessage.value == nullptr) {
                                mMessage.value = nullptr;
                                return false;
                            } else {
                                if (sceAtomicAdd32Relaxed(&mMessage.value->ref, -1) != 1) {
                                    mMessage.value = nullptr;
                                    mMessage.value = nullptr;
                                    return false;
                                } else {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mMessage.value));
                                    mMessage.value = nullptr;
                                    mMessage.value = nullptr;
                                    return false;
                                }
                            }
                        } else {
                            (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            mName.value = nullptr;
                            mName.value = nullptr;
                            if (mMessage.value == nullptr) {
                                mMessage.value = nullptr;
                                return false;
                            } else {
                                if (sceAtomicAdd32Relaxed(&mMessage.value->ref, -1) != 1) {
                                    mMessage.value = nullptr;
                                    mMessage.value = nullptr;
                                    return false;
                                } else {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mMessage.value));
                                    mMessage.value = nullptr;
                                    mMessage.value = nullptr;
                                    return false;
                                }
                            }
                        }
                    }
                } else {
                    (MtString::mpAllocator)->memFree(static_cast<void*>(mUniqueId.value));
                    mUniqueId.value = nullptr;
                    mUniqueId.value = nullptr;
                    if (mName.value == nullptr) {
                        mName.value = nullptr;
                        if (mMessage.value == nullptr) {
                            mMessage.value = nullptr;
                            return false;
                        } else {
                            if (sceAtomicAdd32Relaxed(&mMessage.value->ref, -1) != 1) {
                                mMessage.value = nullptr;
                                mMessage.value = nullptr;
                                return false;
                            } else {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mMessage.value));
                                mMessage.value = nullptr;
                                mMessage.value = nullptr;
                                return false;
                            }
                        }
                    } else {
                        if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) != 1) {
                            mName.value = nullptr;
                            mName.value = nullptr;
                            if (mMessage.value == nullptr) {
                                mMessage.value = nullptr;
                                return false;
                            } else {
                                if (sceAtomicAdd32Relaxed(&mMessage.value->ref, -1) != 1) {
                                    mMessage.value = nullptr;
                                    mMessage.value = nullptr;
                                    return false;
                                } else {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mMessage.value));
                                    mMessage.value = nullptr;
                                    mMessage.value = nullptr;
                                    return false;
                                }
                            }
                        } else {
                            (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            mName.value = nullptr;
                            mName.value = nullptr;
                            if (mMessage.value == nullptr) {
                                mMessage.value = nullptr;
                                return false;
                            } else {
                                if (sceAtomicAdd32Relaxed(&mMessage.value->ref, -1) != 1) {
                                    mMessage.value = nullptr;
                                    mMessage.value = nullptr;
                                    return false;
                                } else {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mMessage.value));
                                    mMessage.value = nullptr;
                                    mMessage.value = nullptr;
                                    return false;
                                }
                            }
                        }
                    }
                }
            }
            break;
        }
    }
}

void uGUICaplinkMenuBase::initLeave(s32 id_type, MT_CTSTR id, MT_CTSTR name) {
    mVal[0] = id_type;
    if (id == mUniqueId.ptr()) {
        if (name == mName.ptr()) {
            mRnoSubMenu = 0;
        } else {
            if (mName.value != nullptr) {
                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                }
                mName.value = nullptr;
            }
            if (name != nullptr) {
                size_t t2 = strlen(name);
                if (static_cast<unsigned int>(t2) != 0) {
                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                    mName.value = static_cast<MtString::STRING*>(t3);
                    mName.value->ref = 1;
                    mName.value->length = static_cast<unsigned int>(t2);
                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                    mRnoSubMenu = 0;
                } else {
                    mName.value = nullptr;
                    mRnoSubMenu = 0;
                }
            } else {
                mName.value = nullptr;
                mRnoSubMenu = 0;
            }
        }
    } else {
        if (mUniqueId.value == nullptr) {
            if (id != nullptr) {
                size_t t0 = strlen(id);
                if (static_cast<unsigned int>(t0) != 0) {
                    void* t1 = (MtString::mpAllocator)->memAlloc((t0 & 0xFFFFFFFFul) + 12ul, 16u);
                    mUniqueId.value = static_cast<MtString::STRING*>(t1);
                    mUniqueId.value->ref = 1;
                    mUniqueId.value->length = static_cast<unsigned int>(t0);
                    strcpy(reinterpret_cast<char*>(mUniqueId.value->str), id);
                    if (name == mName.ptr()) {
                        mRnoSubMenu = 0;
                    } else {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (name != nullptr) {
                            size_t t2 = strlen(name);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t3);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    if (name == mName.ptr()) {
                        mRnoSubMenu = 0;
                    } else {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (name != nullptr) {
                            size_t t2 = strlen(name);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t3);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    }
                }
            } else {
                mUniqueId.value = nullptr;
                if (name != mName.ptr()) {
                    if (mName.value != nullptr) {
                        if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                            (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                        }
                        mName.value = nullptr;
                    }
                    if (name != nullptr) {
                        size_t t2 = strlen(name);
                        if (static_cast<unsigned int>(t2) != 0) {
                            void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                            mName.value = static_cast<MtString::STRING*>(t3);
                            mName.value->ref = 1;
                            mName.value->length = static_cast<unsigned int>(t2);
                            strcpy(reinterpret_cast<char*>(mName.value->str), name);
                            mRnoSubMenu = 0;
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mName.value = nullptr;
                        mRnoSubMenu = 0;
                    }
                } else {
                    mRnoSubMenu = 0;
                }
            }
        } else {
            if (sceAtomicAdd32Relaxed(&mUniqueId.value->ref, -1) != 1) {
                mUniqueId.value = nullptr;
                if (id != nullptr) {
                    size_t t0 = strlen(id);
                    if (static_cast<unsigned int>(t0) != 0) {
                        void* t1 = (MtString::mpAllocator)->memAlloc((t0 & 0xFFFFFFFFul) + 12ul, 16u);
                        mUniqueId.value = static_cast<MtString::STRING*>(t1);
                        mUniqueId.value->ref = 1;
                        mUniqueId.value->length = static_cast<unsigned int>(t0);
                        strcpy(reinterpret_cast<char*>(mUniqueId.value->str), id);
                        if (name == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (name != nullptr) {
                                size_t t2 = strlen(name);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t3);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    } else {
                        mUniqueId.value = nullptr;
                        if (name != mName.ptr()) {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (name != nullptr) {
                                size_t t2 = strlen(name);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t3);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mRnoSubMenu = 0;
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    if (name != mName.ptr()) {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (name != nullptr) {
                            size_t t2 = strlen(name);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t3);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mRnoSubMenu = 0;
                    }
                }
            } else {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mUniqueId.value));
                mUniqueId.value = nullptr;
                if (id != nullptr) {
                    size_t t0 = strlen(id);
                    if (static_cast<unsigned int>(t0) != 0) {
                        void* t1 = (MtString::mpAllocator)->memAlloc((t0 & 0xFFFFFFFFul) + 12ul, 16u);
                        mUniqueId.value = static_cast<MtString::STRING*>(t1);
                        mUniqueId.value->ref = 1;
                        mUniqueId.value->length = static_cast<unsigned int>(t0);
                        strcpy(reinterpret_cast<char*>(mUniqueId.value->str), id);
                        if (name == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (name != nullptr) {
                                size_t t2 = strlen(name);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t3);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    } else {
                        mUniqueId.value = nullptr;
                        if (name == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (name != nullptr) {
                                size_t t2 = strlen(name);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t3);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    if (name != mName.ptr()) {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (name != nullptr) {
                            size_t t2 = strlen(name);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t3);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mRnoSubMenu = 0;
                    }
                }
            }
        }
    }
}

bool uGUICaplinkMenuBase::updateLeave() {
    enum {
        RNO_DIALOG = 0,
        RNO_DIALOG_WAIT = 1,
        RNO_REQ = 2,
        RNO_REQ_WAIT = 3,
        RNO_UPDATE_REQ = 4,
        RNO_UPDATE_REQ_WAIT = 5,
        RNO_NOTICE = 6,
        RNO_NOTICE_WAIT = 7,
        RNO_END = 8,
    };
    switch (mRnoSubMenu) {
    case RNO_DIALOG:
        reqDialog(getGMDMsg(111, 0), mName.ptr(), nullptr, 0);
        mRnoSubMenu = RNO_DIALOG_WAIT;
        break;
    case RNO_DIALOG_WAIT:
        switch (updateDialog()) {
        case 0:
            mRnoSubMenu = RNO_REQ;
            break;
        case 1:
            mRnoSubMenu = RNO_END;
            break;
        }
        break;
    case RNO_REQ:
        sCaplinkManager::getInstance()->chatGroupMemberLeave(mUniqueId.ptr());
        mRnoSubMenu = RNO_REQ_WAIT;
        break;
    case RNO_REQ_WAIT:
        switch (sCaplinkManager::getInstance()->mChatGroupMemberLeaveAns.getStatus()) {
        case 2:
            mRnoSubMenu = RNO_UPDATE_REQ;
            break;
        case 0:
        case 3:
            mRnoSubMenu = RNO_END;
            break;
        }
        break;
    case RNO_UPDATE_REQ:
        sCaplinkManager::getInstance()->reqGroupChatListUpdate(true);
        mRnoSubMenu = RNO_UPDATE_REQ_WAIT;
        break;
    case RNO_UPDATE_REQ_WAIT:
        if (sCaplinkManager::getInstance()->isCompleteRequest()) {
            mRnoSubMenu = RNO_NOTICE;
        }
        break;
    case RNO_NOTICE:
        reqNotice(getGMDMsg(110, 0), mName.ptr(), nullptr);
        mRnoSubMenu = RNO_NOTICE_WAIT;
        break;
    case RNO_NOTICE_WAIT:
        if (isEndNotice()) {
            setOwnerChatInfo(mVal[0], mUniqueId.ptr());
            mSubResult = 3;
            mRnoSubMenu = RNO_END;
        }
        break;
    case RNO_END:
    default:
        mUniqueId = nullptr;
        mName = nullptr;
        mMessage = nullptr;
        return false;
    }
    return true;
}

void uGUICaplinkMenuBase::initRename(MT_CTSTR id) {
    mUniqueId = id;
    mRnoSubMenu = 0;
}

bool uGUICaplinkMenuBase::updateRename() {
    enum
    {
        RNO_INPUT = 0,
        RNO_INPUT_WAIT = 1,
        RNO_REQ = 2,
        RNO_REQ_WAIT = 3,
        RNO_UPDATE_REQ = 4,
        RNO_UPDATE_REQ_WAIT = 5,
        RNO_NOTICE = 6,
        RNO_NOTICE_WAIT = 7,
        RNO_END = 8,
    };
    switch (mRnoSubMenu) {
    case RNO_INPUT:
        if (mpGUITextBox != nullptr) {
            mpGUITextBox->exitGUI();
        }
        mpGUITextBox = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
        mpGUITextBox = new (16u) uGUIDialogTextBox;
        if (mpGUITextBox != nullptr) {
            mpGUITextBox->setTitle(getGMDMsg(109, 0));
            mpGUITextBox->setMsgMax(18);
            mpGUITextBox->setKIType(2);
            sUnit* pUnitManager = sUnit::getInstance();
            pUnitManager->addBottom(static_cast<MOVE_LINE>(pUnitManager->getNextMoveLineId(getMoveLine())), mpGUITextBox, getUnitGroup());
            mpGUITextBox->setBasePointerPriority(getNextBasePointerPriority(), 0);
        }
        mRnoSubMenu = RNO_INPUT_WAIT;
        break;
    case RNO_INPUT_WAIT:
        if (mpGUITextBox == nullptr || mpGUITextBox->mResult == RESULT_EXIT) {
            mRnoSubMenu = RNO_END;
            if (mpGUITextBox != nullptr) {
                if (!mpGUITextBox->isCancel()) {
                    MT_CHAR buf[257];
                    cGUIUtility::convSJIStoUTF8(mpGUITextBox->getMsg(), buf, sizeof(buf));
                    mName = buf;
                    if (sCaplinkManager::getInstance()->isEnableMessage(mName.ptr())) {
                        mRnoSubMenu = RNO_REQ;
                    } else {
                        static_cast<sGUIExt*>(sGUI::getInstance())->requestAnnounce(getGMDMsg(197, 0), 1, nullptr, nullptr, 0, 0, true);
                        mRnoSubMenu = RNO_INPUT;
                    }
                }
                if (mpGUITextBox != nullptr) {
                    mpGUITextBox->exitGUI();
                }
                mpGUITextBox = nullptr;
                static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
            }
        }
        break;
    case RNO_REQ:
        sCaplinkManager::getInstance()->chatGroupModify(mUniqueId.ptr(), mName.ptr(), -1);
        mRnoSubMenu = RNO_REQ_WAIT;
        break;
    case RNO_REQ_WAIT:
        switch (sCaplinkManager::getInstance()->getChatGroupModifyAns().getStatus()) {
        case nCaplink::ContextListener::STATUS_FINISH:
            mRnoSubMenu = RNO_UPDATE_REQ;
            break;
        case nCaplink::ContextListener::STATUS_NONE:
        case nCaplink::ContextListener::STATUS_ERROR:
            mRnoSubMenu = RNO_END;
            break;
        }
        break;
    case RNO_UPDATE_REQ:
        sCaplinkManager::getInstance()->reqGroupChatListUpdate(true);
        mRnoSubMenu = RNO_UPDATE_REQ_WAIT;
        break;
    case RNO_UPDATE_REQ_WAIT:
        if (sCaplinkManager::getInstance()->isCompleteRequest()) {
            mRnoSubMenu = RNO_NOTICE;
        }
        break;
    case RNO_NOTICE:
        reqNotice(getGMDMsg(108, 0), mName.ptr(), nullptr);
        mRnoSubMenu = RNO_NOTICE_WAIT;
        break;
    case RNO_NOTICE_WAIT:
        if (isEndNotice()) {
            mSubResult = SUB_RESULT_SUCCESS;
            mRnoSubMenu = RNO_END;
        }
        break;
    default:
        clearString();
        return false;
    }
    return true;
}

void uGUICaplinkMenuBase::initResign(MT_CTSTR id, MT_CTSTR name) {
    if (id == mUniqueId.ptr()) {
        if (name == mName.ptr()) {
            mRnoSubMenu = 0;
        } else {
            if (mName.value != nullptr) {
                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                }
                mName.value = nullptr;
            }
            if (name != nullptr) {
                size_t t2 = strlen(name);
                if (static_cast<unsigned int>(t2) != 0) {
                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                    mName.value = static_cast<MtString::STRING*>(t3);
                    mName.value->ref = 1;
                    mName.value->length = static_cast<unsigned int>(t2);
                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                    mRnoSubMenu = 0;
                } else {
                    mName.value = nullptr;
                    mRnoSubMenu = 0;
                }
            } else {
                mName.value = nullptr;
                mRnoSubMenu = 0;
            }
        }
    } else {
        if (mUniqueId.value == nullptr) {
            if (id != nullptr) {
                size_t t0 = strlen(id);
                if (static_cast<unsigned int>(t0) != 0) {
                    void* t1 = (MtString::mpAllocator)->memAlloc((t0 & 0xFFFFFFFFul) + 12ul, 16u);
                    mUniqueId.value = static_cast<MtString::STRING*>(t1);
                    mUniqueId.value->ref = 1;
                    mUniqueId.value->length = static_cast<unsigned int>(t0);
                    strcpy(reinterpret_cast<char*>(mUniqueId.value->str), id);
                    if (name == mName.ptr()) {
                        mRnoSubMenu = 0;
                    } else {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (name != nullptr) {
                            size_t t2 = strlen(name);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t3);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    if (name == mName.ptr()) {
                        mRnoSubMenu = 0;
                    } else {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (name != nullptr) {
                            size_t t2 = strlen(name);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t3);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    }
                }
            } else {
                mUniqueId.value = nullptr;
                if (name != mName.ptr()) {
                    if (mName.value != nullptr) {
                        if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                            (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                        }
                        mName.value = nullptr;
                    }
                    if (name != nullptr) {
                        size_t t2 = strlen(name);
                        if (static_cast<unsigned int>(t2) != 0) {
                            void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                            mName.value = static_cast<MtString::STRING*>(t3);
                            mName.value->ref = 1;
                            mName.value->length = static_cast<unsigned int>(t2);
                            strcpy(reinterpret_cast<char*>(mName.value->str), name);
                            mRnoSubMenu = 0;
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mName.value = nullptr;
                        mRnoSubMenu = 0;
                    }
                } else {
                    mRnoSubMenu = 0;
                }
            }
        } else {
            if (sceAtomicAdd32Relaxed(&mUniqueId.value->ref, -1) != 1) {
                mUniqueId.value = nullptr;
                if (id != nullptr) {
                    size_t t0 = strlen(id);
                    if (static_cast<unsigned int>(t0) != 0) {
                        void* t1 = (MtString::mpAllocator)->memAlloc((t0 & 0xFFFFFFFFul) + 12ul, 16u);
                        mUniqueId.value = static_cast<MtString::STRING*>(t1);
                        mUniqueId.value->ref = 1;
                        mUniqueId.value->length = static_cast<unsigned int>(t0);
                        strcpy(reinterpret_cast<char*>(mUniqueId.value->str), id);
                        if (name == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (name != nullptr) {
                                size_t t2 = strlen(name);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t3);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    } else {
                        mUniqueId.value = nullptr;
                        if (name != mName.ptr()) {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (name != nullptr) {
                                size_t t2 = strlen(name);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t3);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mRnoSubMenu = 0;
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    if (name != mName.ptr()) {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (name != nullptr) {
                            size_t t2 = strlen(name);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t3);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mRnoSubMenu = 0;
                    }
                }
            } else {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mUniqueId.value));
                mUniqueId.value = nullptr;
                if (id != nullptr) {
                    size_t t0 = strlen(id);
                    if (static_cast<unsigned int>(t0) != 0) {
                        void* t1 = (MtString::mpAllocator)->memAlloc((t0 & 0xFFFFFFFFul) + 12ul, 16u);
                        mUniqueId.value = static_cast<MtString::STRING*>(t1);
                        mUniqueId.value->ref = 1;
                        mUniqueId.value->length = static_cast<unsigned int>(t0);
                        strcpy(reinterpret_cast<char*>(mUniqueId.value->str), id);
                        if (name == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (name != nullptr) {
                                size_t t2 = strlen(name);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t3);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    } else {
                        mUniqueId.value = nullptr;
                        if (name == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (name != nullptr) {
                                size_t t2 = strlen(name);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t3);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    if (name != mName.ptr()) {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (name != nullptr) {
                            size_t t2 = strlen(name);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t3);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mRnoSubMenu = 0;
                    }
                }
            }
        }
    }
}

bool uGUICaplinkMenuBase::updateResign() {
    enum {
        RNO_DIALOG = 0,
        RNO_DIALOG_WAIT = 1,
        RNO_REQ = 2,
        RNO_REQ_WAIT = 3,
        RNO_UPDATE_REQ = 4,
        RNO_UPDATE_REQ_WAIT = 5,
        RNO_NOTICE = 6,
        RNO_NOTICE_WAIT = 7,
        RNO_END = 8,
    };
    switch (mRnoSubMenu) {
    case RNO_DIALOG:
        reqDialog(getGMDMsg(107, 0), mName.ptr(), nullptr, 0);
        mRnoSubMenu = RNO_DIALOG_WAIT;
        break;
    case RNO_DIALOG_WAIT:
        switch (updateDialog()) {
        case 0:
            mRnoSubMenu = RNO_REQ;
            break;
        case 1:
            mRnoSubMenu = RNO_END;
            break;
        }
        break;
    case RNO_REQ:
        sCaplinkManager::getInstance()->chatGroupResign(mUniqueId.ptr());
        mRnoSubMenu = RNO_REQ_WAIT;
        break;
    case RNO_REQ_WAIT:
        switch (sCaplinkManager::getInstance()->mChatGroupResignAns.getStatus()) {
        case 2:
            mRnoSubMenu = RNO_UPDATE_REQ;
            break;
        case 0:
        case 3:
            mRnoSubMenu = RNO_END;
            break;
        }
        break;
    case RNO_UPDATE_REQ:
        sCaplinkManager::getInstance()->reqGroupChatListUpdate(true);
        mRnoSubMenu = RNO_UPDATE_REQ_WAIT;
        break;
    case RNO_UPDATE_REQ_WAIT:
        if (sCaplinkManager::getInstance()->isCompleteRequest()) {
            mRnoSubMenu = RNO_NOTICE;
        }
        break;
    case RNO_NOTICE:
        reqNotice(getGMDMsg(106, 0), mName.ptr(), nullptr);
        mRnoSubMenu = RNO_NOTICE_WAIT;
        break;
    case RNO_NOTICE_WAIT:
        if (isEndNotice()) {
            setOwnerChatInfo(mVal[0], mUniqueId.ptr());
            mSubResult = 3;
            mRnoSubMenu = RNO_END;
        }
        break;
    case RNO_END:
    default:
        mUniqueId = nullptr;
        mName = nullptr;
        mMessage = nullptr;
        return false;
    }
    return true;
}

void uGUICaplinkMenuBase::initDelete(s32 id_type, MT_CTSTR id, MT_CTSTR name) {
    mVal[0] = id_type;
    if (id == mUniqueId.ptr()) {
        if (name == mName.ptr()) {
            mRnoSubMenu = 0;
        } else {
            if (mName.value != nullptr) {
                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                }
                mName.value = nullptr;
            }
            if (name != nullptr) {
                size_t t2 = strlen(name);
                if (static_cast<unsigned int>(t2) != 0) {
                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                    mName.value = static_cast<MtString::STRING*>(t3);
                    mName.value->ref = 1;
                    mName.value->length = static_cast<unsigned int>(t2);
                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                    mRnoSubMenu = 0;
                } else {
                    mName.value = nullptr;
                    mRnoSubMenu = 0;
                }
            } else {
                mName.value = nullptr;
                mRnoSubMenu = 0;
            }
        }
    } else {
        if (mUniqueId.value == nullptr) {
            if (id != nullptr) {
                size_t t0 = strlen(id);
                if (static_cast<unsigned int>(t0) != 0) {
                    void* t1 = (MtString::mpAllocator)->memAlloc((t0 & 0xFFFFFFFFul) + 12ul, 16u);
                    mUniqueId.value = static_cast<MtString::STRING*>(t1);
                    mUniqueId.value->ref = 1;
                    mUniqueId.value->length = static_cast<unsigned int>(t0);
                    strcpy(reinterpret_cast<char*>(mUniqueId.value->str), id);
                    if (name == mName.ptr()) {
                        mRnoSubMenu = 0;
                    } else {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (name != nullptr) {
                            size_t t2 = strlen(name);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t3);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    if (name == mName.ptr()) {
                        mRnoSubMenu = 0;
                    } else {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (name != nullptr) {
                            size_t t2 = strlen(name);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t3);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    }
                }
            } else {
                mUniqueId.value = nullptr;
                if (name != mName.ptr()) {
                    if (mName.value != nullptr) {
                        if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                            (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                        }
                        mName.value = nullptr;
                    }
                    if (name != nullptr) {
                        size_t t2 = strlen(name);
                        if (static_cast<unsigned int>(t2) != 0) {
                            void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                            mName.value = static_cast<MtString::STRING*>(t3);
                            mName.value->ref = 1;
                            mName.value->length = static_cast<unsigned int>(t2);
                            strcpy(reinterpret_cast<char*>(mName.value->str), name);
                            mRnoSubMenu = 0;
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mName.value = nullptr;
                        mRnoSubMenu = 0;
                    }
                } else {
                    mRnoSubMenu = 0;
                }
            }
        } else {
            if (sceAtomicAdd32Relaxed(&mUniqueId.value->ref, -1) != 1) {
                mUniqueId.value = nullptr;
                if (id != nullptr) {
                    size_t t0 = strlen(id);
                    if (static_cast<unsigned int>(t0) != 0) {
                        void* t1 = (MtString::mpAllocator)->memAlloc((t0 & 0xFFFFFFFFul) + 12ul, 16u);
                        mUniqueId.value = static_cast<MtString::STRING*>(t1);
                        mUniqueId.value->ref = 1;
                        mUniqueId.value->length = static_cast<unsigned int>(t0);
                        strcpy(reinterpret_cast<char*>(mUniqueId.value->str), id);
                        if (name == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (name != nullptr) {
                                size_t t2 = strlen(name);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t3);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    } else {
                        mUniqueId.value = nullptr;
                        if (name != mName.ptr()) {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (name != nullptr) {
                                size_t t2 = strlen(name);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t3);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mRnoSubMenu = 0;
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    if (name != mName.ptr()) {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (name != nullptr) {
                            size_t t2 = strlen(name);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t3);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mRnoSubMenu = 0;
                    }
                }
            } else {
                (MtString::mpAllocator)->memFree(static_cast<void*>(mUniqueId.value));
                mUniqueId.value = nullptr;
                if (id != nullptr) {
                    size_t t0 = strlen(id);
                    if (static_cast<unsigned int>(t0) != 0) {
                        void* t1 = (MtString::mpAllocator)->memAlloc((t0 & 0xFFFFFFFFul) + 12ul, 16u);
                        mUniqueId.value = static_cast<MtString::STRING*>(t1);
                        mUniqueId.value->ref = 1;
                        mUniqueId.value->length = static_cast<unsigned int>(t0);
                        strcpy(reinterpret_cast<char*>(mUniqueId.value->str), id);
                        if (name == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (name != nullptr) {
                                size_t t2 = strlen(name);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t3);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    } else {
                        mUniqueId.value = nullptr;
                        if (name == mName.ptr()) {
                            mRnoSubMenu = 0;
                        } else {
                            if (mName.value != nullptr) {
                                if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                    (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                                }
                                mName.value = nullptr;
                            }
                            if (name != nullptr) {
                                size_t t2 = strlen(name);
                                if (static_cast<unsigned int>(t2) != 0) {
                                    void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                    mName.value = static_cast<MtString::STRING*>(t3);
                                    mName.value->ref = 1;
                                    mName.value->length = static_cast<unsigned int>(t2);
                                    strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                    mRnoSubMenu = 0;
                                } else {
                                    mName.value = nullptr;
                                    mRnoSubMenu = 0;
                                }
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        }
                    }
                } else {
                    mUniqueId.value = nullptr;
                    if (name != mName.ptr()) {
                        if (mName.value != nullptr) {
                            if (sceAtomicAdd32Relaxed(&mName.value->ref, -1) == 1) {
                                (MtString::mpAllocator)->memFree(static_cast<void*>(mName.value));
                            }
                            mName.value = nullptr;
                        }
                        if (name != nullptr) {
                            size_t t2 = strlen(name);
                            if (static_cast<unsigned int>(t2) != 0) {
                                void* t3 = (MtString::mpAllocator)->memAlloc((t2 & 0xFFFFFFFFul) + 12ul, 16u);
                                mName.value = static_cast<MtString::STRING*>(t3);
                                mName.value->ref = 1;
                                mName.value->length = static_cast<unsigned int>(t2);
                                strcpy(reinterpret_cast<char*>(mName.value->str), name);
                                mRnoSubMenu = 0;
                            } else {
                                mName.value = nullptr;
                                mRnoSubMenu = 0;
                            }
                        } else {
                            mName.value = nullptr;
                            mRnoSubMenu = 0;
                        }
                    } else {
                        mRnoSubMenu = 0;
                    }
                }
            }
        }
    }
}

bool uGUICaplinkMenuBase::updateDelete() {
    enum {
        RNO_DIALOG = 0,
        RNO_DIALOG_WAIT = 1,
        RNO_REQ = 2,
        RNO_REQ_WAIT = 3,
        RNO_UPDATE_REQ = 4,
        RNO_UPDATE_REQ_WAIT = 5,
        RNO_NOTICE = 6,
        RNO_NOTICE_WAIT = 7,
        RNO_END = 8,
    };
    switch (mRnoSubMenu) {
    case RNO_DIALOG:
        reqDialog(getGMDMsg(190, 0), mName.ptr(), nullptr, 0);
        mRnoSubMenu = RNO_DIALOG_WAIT;
        break;
    case RNO_DIALOG_WAIT:
        switch (updateDialog()) {
        case 0:
            mRnoSubMenu = RNO_REQ;
            break;
        case 1:
            mRnoSubMenu = RNO_END;
            break;
        }
        break;
    case RNO_REQ:
        sCaplinkManager::getInstance()->chatGroupRemove(mVal[0], mUniqueId.ptr());
        mRnoSubMenu = RNO_REQ_WAIT;
        break;
    case RNO_REQ_WAIT:
        switch (sCaplinkManager::getInstance()->mChatGroupRemoveAns.getStatus()) {
        case 2:
            mRnoSubMenu = RNO_UPDATE_REQ;
            break;
        case 0:
        case 3:
            mRnoSubMenu = RNO_END;
            break;
        }
        break;
    case RNO_UPDATE_REQ:
        sCaplinkManager::getInstance()->reqGroupChatListUpdate(true);
        mRnoSubMenu = RNO_UPDATE_REQ_WAIT;
        break;
    case RNO_UPDATE_REQ_WAIT:
        if (sCaplinkManager::getInstance()->isCompleteRequest()) {
            mRnoSubMenu = RNO_NOTICE;
        }
        break;
    case RNO_NOTICE:
        reqNotice(getGMDMsg(192, 0), mName.ptr(), nullptr);
        mRnoSubMenu = RNO_NOTICE_WAIT;
        break;
    case RNO_NOTICE_WAIT:
        if (isEndNotice()) {
            mSubResult = 3;
            mRnoSubMenu = RNO_END;
        }
        break;
    case RNO_END:
    default:
        mUniqueId = nullptr;
        mName = nullptr;
        mMessage = nullptr;
        return false;
    }
    return true;
}

void uGUICaplinkMenuBase::reqNotice(MT_CTSTR msg, MT_CTSTR analyze0, MT_CTSTR analyze1) {
    if (msg == nullptr) {
        return;
    }
    if ((*msg) == 0) {
        return;
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->mEndType = 0;
        mpGUISystemMsg->end();
    }
    mpGUISystemMsg = nullptr;
    static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
    if ((mpGUISystemMsg = new (16u) uGUISystemMsg(0u, 0u, false)) == nullptr) {
        return;
    }
    setSystemMsgText(msg, analyze0, analyze1);
    sUnit* t1 = sUnit::getInstance();
    t1->addBottom(static_cast<MOVE_LINE>(t1->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
    mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
}

void uGUICaplinkMenuBase::setSystemMsgText(MT_CTSTR msg, MT_CTSTR analyze0, MT_CTSTR analyze1) {
    if (mpGUISystemMsg == nullptr) {
        return;
    }
    // workaround
    *reinterpret_cast<bool*>(reinterpret_cast<u8*>(mpGUISystemMsg) + 0x226b) = false;
    if (analyze0 != nullptr && analyze1 != nullptr) {
        MtString temp;
        temp.format(msg, analyze0, analyze1);
        mpGUISystemMsg->setText(temp.ptr(), -1);
    } else if (analyze0 != nullptr) {
        MtString temp;
        temp.format(msg, analyze0);
        mpGUISystemMsg->setText(temp.ptr(), -1);
    } else {
        mpGUISystemMsg->setText(msg, -1);
    }
}

bool uGUICaplinkMenuBase::isEndNotice() {
    if (mpGUISystemMsg != nullptr && mpGUISystemMsg->getResult() == RESULT_EXIT) {
        mpGUISystemMsg->exitGUI();
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(this);
    }
    return mpGUISystemMsg == nullptr;
}

void uGUICaplinkMenuBase::reqDialog(MT_CTSTR msg, MT_CTSTR analyze0, MT_CTSTR analyze1, s32 def_pos) {
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->mEndType = 0;
        mpGUISystemMsg->end();
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        if ((mpGUISystemMsg = t0) != nullptr) {
            t0->mMode = 2;
            setSystemMsgText(msg, analyze0, analyze1);
            uGUISystemMsg* t1 = mpGUISystemMsg;
            t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
            uGUISystemMsg* t2 = mpGUISystemMsg;
            t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
            mpGUISystemMsg->setDefaultChoicePos(def_pos, -1);
            mpGUISystemMsg->setCancelChoicePos(1, -1);
            sUnit* t3 = sUnit::getInstance();
            t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
            mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
        }
    } else {
        mpGUISystemMsg = nullptr;
        static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
        uGUISystemMsg* t0 = new (16u) uGUISystemMsg(0u, 0u, false);
        if ((mpGUISystemMsg = t0) != nullptr) {
            t0->mMode = 2;
            setSystemMsgText(msg, analyze0, analyze1);
            uGUISystemMsg* t1 = mpGUISystemMsg;
            t1->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 1u), 0u, nHuman::JOB_ID_NONE, -1, true);
            uGUISystemMsg* t2 = mpGUISystemMsg;
            t2->addChoiceInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgFromIdxInfo(static_cast<sGUIExt*>(sGUI::getInstance())->getMsgCommonMessage(), 2u), 0u, nHuman::JOB_ID_NONE, -1, true);
            mpGUISystemMsg->setDefaultChoicePos(def_pos, -1);
            mpGUISystemMsg->setCancelChoicePos(1, -1);
            sUnit* t3 = sUnit::getInstance();
            t3->addBottom(static_cast<MOVE_LINE>(t3->getNextMoveLineId(mMoveLine)), static_cast<cUnit*>(mpGUISystemMsg), getUnitGroup());
            mpGUISystemMsg->mBasePointerPrio = mBasePointerPrio - mPointerPrioRange;
        }
    }
}

s32 uGUICaplinkMenuBase::updateDialog() {
    if (mpGUISystemMsg != nullptr) {
        if (mpGUISystemMsg->mResult == RESULT_EXIT) {
            const s32 select = mpGUISystemMsg->getChoicePos(-1);
            if (mpGUISystemMsg != nullptr) {
                mpGUISystemMsg->mEndType = 0;
                mpGUISystemMsg->end();
            }
            mpGUISystemMsg = nullptr;
            static_cast<sGUIExt*>(sGUI::getInstance())->reqWindowActive(static_cast<uGUIBase*>(this));
            return select;
        } else {
            return -1;
        }
    } else {
        return 1;
    }
}

__attribute__((weak)) void uGUICaplinkMenuBase::reqMessageDialog(MT_CTSTR title, MT_CTSTR msg, MT_CTSTR text, MT_CTSTR text_analyze, MT_CTSTR decide, MT_CTSTR cancel, bool isInput) {
    DDON_STUB("uGUICaplinkMenuBase::reqMessageDialog")
    /* stub */
}

__attribute__((weak)) s32 uGUICaplinkMenuBase::updateMessageDialog() {
    DDON_STUB("uGUICaplinkMenuBase::updateMessageDialog")
    return {};
}

void uGUICaplinkMenuBase::createSubMenu() {
    if (mpGUIPopCmd != nullptr) {
        mpGUIPopCmd->kill();
        mpGUIPopCmd = nullptr;
    }
    mpGUIPopCmd = createPopCmd01(false);
    if (mSubMenuPos != MtVector3::Zero) {
        mpGUIPopCmd->setPosReserve(mSubMenuPos);
    }
    mCmdSelect = 0xFFFFFFFF;
    mSubResult = 0;
    mCmdVal.deleteAll(true);
    mSubMenuPos = MtVector3::Zero;
}

void uGUICaplinkMenuBase::addSubMenu(MT_CTSTR pMsg, bool isEnable, u32 index) {
    if (mpGUIPopCmd != nullptr) {
        const uGUIPopBase::MODE mode = isEnable ? uGUIPopBase::MODE_DEFAULT : uGUIPopBase::MODE_DISABLE;
        cCmdVal* pVal = new (16u) cCmdVal(index);
        mCmdVal.add(pVal);
        mpGUIPopCmd->addItem(this, pMsg, &uGUICaplinkMenuBase::callbackCmd, pVal, mode, -1);
    }
}

bool uGUICaplinkMenuBase::isEndSubMenu() {
    // Approximate from the ELF
    unsigned int v3_3;
    if (mpGUIPopCmd != nullptr) {
        v3_3 = 0;
    } else {
        unsigned int v2_3;
        if (mCmdVal.mLength == 0) {
            v2_3 = 0;
        } else {
            u32 v0_0 = mCmdVal.mLength;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (mCmdVal.mpArray[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    delete mCmdVal.mpArray[i0_3];
                    v1_0 = mCmdVal.mLength;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    v2_3 = i0_3 + 1u;
                    break;
                }
            }
        }
        if (mCmdVal.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCmdVal.mpArray));
        }
        mCmdVal.mpArray = nullptr;
        mCmdVal.mBufsiz = 0;
        mCmdVal.mLength = 0;
        v3_3 = (v2_3 & 0xFFFFFF00u) | 1u;
    }
    return static_cast<bool>(static_cast<unsigned char>(v3_3));
}

u32 uGUICaplinkMenuBase::callbackCmd(MtObject* pCaller, MtObject* pVal) {
    if (pVal != nullptr) {
        const MtDTI& t0 = pVal->getDTI();
        MT_CTSTR v0_1 = uGUICaplinkMenuBase::cCmdVal::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 != v0_0->mName) {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            } else {
                mCmdSelect = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pVal) + 8);
                return 0;
            }
        }
    }
    return 0;
}

void uGUICaplinkMenuBase::setOwnerChatInfo(s32 id_type, MT_CTSTR id) {
    if (mpOwner == nullptr) {
        return;
    }
    mpOwner->setChatInfo(id_type, id);
}

void uGUICaplinkMenuBase::callPointer() {
    if (mpInstNullPointer != nullptr) {
        sGUI* spill80 = sGUI::getInstance();
        MtVector2 frame64(uGUIBase::getInstanceScreenPos(static_cast<cGUIInstance*>(mpInstNullPointer), mPos));
        u32 t0 = getBasePointerPriority();
        u32 t1 = static_cast<sGUIExt*>(sGUI::getInstance())->getPrioGrpFromIssueIdx(mPrioIssueIdx);
        static_cast<sGUIExt*>(spill80)->setPointerPosReq(static_cast<uGUIBase*>(this), frame64, t0, t1, static_cast<const MtVector2*>(nullptr));
    } else {
        if (mpObjNullPointer != nullptr) {
            sGUI* t2 = sGUI::getInstance();
            MtVector2 frame72(getObjectScreenPos(static_cast<cGUIObject*>(mpObjNullPointer), mPos));
            u32 t3 = getBasePointerPriority();
            static_cast<sGUIExt*>(t2)->setPointerPosReq(static_cast<uGUIBase*>(this), frame72, t3, static_cast<sGUIExt*>(sGUI::getInstance())->getPrioGrpFromIssueIdx(mPrioIssueIdx), static_cast<const MtVector2*>(nullptr));
        }
    }
}

inline uGUICaplinkMenuBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkMenuBase::MyDTI uGUICaplinkMenuBase::DTI("uGUICaplinkMenuBase", &::uGUIBase::DTI, 2432ul, 0u, 0u);

MtObject* uGUICaplinkMenuBase::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkMenuBase(0u);
}

const MtDTI& uGUICaplinkMenuBase::cCmdVal::getDTI() const {
    return uGUICaplinkMenuBase::cCmdVal::DTI;
}

inline uGUICaplinkMenuBase::cCmdVal::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUICaplinkMenuBase::cCmdVal::MyDTI uGUICaplinkMenuBase::cCmdVal::DTI("uGUICaplinkMenuBase::cCmdVal", &::cUIObject::DTI, 16ul, 0u, 0u);

MtObject* uGUICaplinkMenuBase::cCmdVal::MyDTI::newInstance() const {
    return new (16u) uGUICaplinkMenuBase::cCmdVal;
}

template MtTypedArray<uGUICaplinkMenuBase::cCmdVal>::~MtTypedArray();


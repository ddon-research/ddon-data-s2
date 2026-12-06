// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "uGUIPlace.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "../../XFramework/cGUIInstance.h"
#include "../../XFramework/cGUIObject.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "rArchiveListArray.h"
#include "../../XFramework/rGUI.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sMain.h"
#include "../../XFramework/uGUI.h"
#include "uGUIBase.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uGUIPlace::getDTI() const {
    return uGUIPlace::DTI;
}

void* uGUIPlace::operator new(size_t sz, u32 align) {
    return uGUIPlace::getAllocator()->memAlloc(sz, align, uGUIPlace::DTI.getID());
}

uGUIPlace::~uGUIPlace() {
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

bool uGUIPlace::loadResource() {
    if ((mpGUIRes == nullptr) && ((mpGUIRes = static_cast<rGUI*>(uiCreateResource(getArcTag(0u), rArchiveListArray::convSearchId("RES_ID_PLACE_GUI"), 129u, 1427770698l))) == nullptr)) {
        return false;
    }
    return true;
}

void uGUIPlace::setup() {
    this->uGUIBase::setup();
    if (!mIsEndLoadResource) {
        return;
    }
    setPriority(static_cast<sGUIExt*>(sGUI::getInstance())->issuePriority(0u), true);
    setPlay(true);
    setFlowAndInit(3u, false);
    cGUIInstance* t0 = getInstance(3u, false);
    mpINST_msg_place = static_cast<cGUIInstAnimation*>(t0);
    mpOBJ_test_message_Message = static_cast<cGUIObjMessage*>(getObjectFromId(t0, 2u));
    if (mpINST_msg_place != nullptr) {
        mpINST_msg_place->setVisible(false);
    }
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPlace::updateInit);
}

void uGUIPlace::kill() {
    this->uGUIBase::kill();
    if (mpGUIRes == nullptr) {
        return;
    }
    mpGUIRes->release();
    mpGUIRes = nullptr;
}

void uGUIPlace::setStageName(s32 stageNo) {
    // Approximate from the ELF
    MT_CTSTR t0 = cGUIUtility::GetStageName(stageNo);
    if (t0 != nullptr) {
        if (t0 != (&mStr.mStr[0])) {
            size_t t1 = strlen(t0);
            mStr.mLength = (static_cast<int>(t1) <= 127) ? static_cast<unsigned int>(t1) : 127u;
            if (((static_cast<int>(t1) <= 127) ? static_cast<unsigned int>(t1) : 127u) != 0) {
                memcpy(static_cast<void*>(&mStr.mStr[0]), static_cast<const void*>(t0), static_cast<size_t>((static_cast<int>(t1) <= 127) ? static_cast<unsigned int>(t1) : 127u));
                mStr.mStr[(static_cast<int>(t1) <= 127) ? static_cast<unsigned int>(t1) : 127u] = 0;
            } else {
                mStr.mStr[0] = 0;
            }
        }
    } else {
        mStr.mStr[0] = 0;
        mStr.mLength = 0;
    }
}

void uGUIPlace::setSpotName(u32 spotId) {
    // Approximate from the ELF
    MT_CTSTR t0 = cGUIUtility::GetSpotName(static_cast<s32>(spotId));
    if (t0 != nullptr) {
        if (t0 != (&mStr.mStr[0])) {
            size_t t1 = strlen(t0);
            mStr.mLength = (static_cast<int>(t1) <= 127) ? static_cast<unsigned int>(t1) : 127u;
            if (((static_cast<int>(t1) <= 127) ? static_cast<unsigned int>(t1) : 127u) != 0) {
                memcpy(static_cast<void*>(&mStr.mStr[0]), static_cast<const void*>(t0), static_cast<size_t>((static_cast<int>(t1) <= 127) ? static_cast<unsigned int>(t1) : 127u));
                mStr.mStr[(static_cast<int>(t1) <= 127) ? static_cast<unsigned int>(t1) : 127u] = 0;
            } else {
                mStr.mStr[0] = 0;
            }
        }
    } else {
        mStr.mStr[0] = 0;
        mStr.mLength = 0;
    }
}

bool uGUIPlace::isDisp() const {
    // Approximate from the ELF
    if (mpINST_msg_place != nullptr) {
        return static_cast<bool>((*reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(mpINST_msg_place) + 88)) & 1);
    } else {
        return false;
    }
}

void uGUIPlace::startDisp() {
    mIsOn = true;
}

void uGUIPlace::updateInit() {
    mpCurrentFunc = static_cast<void(uGUIBase::*)()>(&::uGUIPlace::updateWait);
}

void uGUIPlace::updateWait() {
    // Approximate from the ELF
    switch (mStep) {
        case STEP_IDLE:
        {
            if (!sGame::getInstance()->isFadeOut()) {
                if (mIsOn) {
                    mTimer = 0.0f;
                    mStep = STEP_DELAY;
                }
            }
            break;
        }
        case STEP_DELAY:
        {
            if (updateStepDelay()) {
                mStep = STEP_FADE_IN;
            }
            break;
        }
        case STEP_FADE_IN:
        {
            if (mpINST_msg_place != nullptr) {
                if (isEndAnimation(static_cast<cGUIInstance*>(mpINST_msg_place))) {
                    cGUIInstAnimation* t0 = mpINST_msg_place;
                    if (t0 != nullptr) {
                        t0->setSequenceId(1u);
                        t0->setSequenceId(1u);
                        mStep = STEP_WAIT;
                    } else {
                        mStep = STEP_WAIT;
                    }
                }
            }
            break;
        }
        case STEP_WAIT:
        {
            mTimer = getDeltaTime() + mTimer;
            if (mTimer > (sMain::getInstance()->getFps() * 3.0f)) {
                cGUIInstAnimation* t1 = mpINST_msg_place;
                if (t1 != nullptr) {
                    t1->setSequenceId(1u);
                    t1->setSequenceId(3u);
                    mStep = STEP_FADE_OUT;
                } else {
                    mStep = STEP_FADE_OUT;
                }
            }
            break;
        }
        case STEP_FADE_OUT:
        {
            if (mpINST_msg_place != nullptr) {
                if (isEndAnimation(static_cast<cGUIInstance*>(mpINST_msg_place))) {
                    if (mpOBJ_test_message_Message != nullptr) {
                        setObjectMessage(static_cast<cGUIObject*>(mpOBJ_test_message_Message), static_cast<MT_CTSTR>(nullptr), 0u, false);
                        if (mpINST_msg_place != nullptr) {
                            mpINST_msg_place->setVisible(false);
                            if (mpINST_msg_place != nullptr) {
                                mpINST_msg_place->setExecute(false);
                                mStep = STEP_IDLE;
                                mIsOn = false;
                            } else {
                                mStep = STEP_IDLE;
                                mIsOn = false;
                            }
                        } else {
                            mStep = STEP_IDLE;
                            mIsOn = false;
                        }
                    } else {
                        if (mpINST_msg_place != nullptr) {
                            mpINST_msg_place->setVisible(false);
                            if (mpINST_msg_place != nullptr) {
                                mpINST_msg_place->setExecute(false);
                                mStep = STEP_IDLE;
                                mIsOn = false;
                            } else {
                                mStep = STEP_IDLE;
                                mIsOn = false;
                            }
                        } else {
                            mStep = STEP_IDLE;
                            mIsOn = false;
                        }
                    }
                }
            }
            break;
        }
        default:
        {
            break;
        }
    }
}

__attribute__((weak)) bool uGUIPlace::updateStepDelay() {
    // Approximate from the ELF
    mTimer = getDeltaTime() + mTimer;
    if (mTimer > mDelay) {
        if (mpOBJ_test_message_Message != nullptr) {
            setObjectMessage(static_cast<cGUIObject*>(mpOBJ_test_message_Message), &mStr.mStr[0], 0u, false);
            cGUIInstAnimation* t0 = mpINST_msg_place;
            if (t0 != nullptr) {
                t0->setSequenceId(1u);
                t0->setSequenceId(2u);
                if (mpINST_msg_place != nullptr) {
                    mpINST_msg_place->setVisible(true);
                    if (mpINST_msg_place != nullptr) {
                        mpINST_msg_place->setExecute(true);
                    }
                }
            }
            mTimer = 0.0f;
            return true;
        } else {
            cGUIInstAnimation* t0 = mpINST_msg_place;
            if (t0 != nullptr) {
                t0->setSequenceId(1u);
                t0->setSequenceId(2u);
                if (mpINST_msg_place != nullptr) {
                    mpINST_msg_place->setVisible(true);
                    if (mpINST_msg_place != nullptr) {
                        mpINST_msg_place->setExecute(true);
                    }
                }
            }
            mTimer = 0.0f;
            return true;
        }
    } else {
        return false;
    }
}

inline uGUIPlace::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIPlace::MyDTI uGUIPlace::DTI("uGUIPlace", &::uGUIBase::DTI, 2432ul, 0u, 0u);

__attribute__((weak)) MtObject* uGUIPlace::MyDTI::newInstance() const {
    DDON_STUB("uGUIPlace::MyDTI::newInstance")
    return nullptr;
}


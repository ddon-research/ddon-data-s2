// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include "uEditSaveLoadFlow.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cEditParam.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../XFramework/rGUIMessage.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "../../XFramework/sSavedata.h"
#include "sSavedataExt.h"
#include "../../XFramework/sUnit.h"
#include "uCharacterEdit.h"
#include "uGUISaveListComment.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uEditSaveLoadFlow::getDTI() const {
    return uEditSaveLoadFlow::DTI;
}

void* uEditSaveLoadFlow::operator new(size_t sz, u32 align) {
    return uEditSaveLoadFlow::getAllocator()->memAlloc(sz, align, uEditSaveLoadFlow::DTI.getID());
}

uEditSaveLoadFlow::uEditSaveLoadFlow() {
    mSaveLoadMode = nEditSaveLoadFlow::MODE_NONE;
    mSetMode = nEditSaveLoadFlow::SET_CHAR_EDIT;
    mSaveLoadProcess = PROCESS_NONE;
    mProcessRno = 0;
    mIsBusy = false;
    mpEditParam = nullptr;
    mpGUISaveListComment = nullptr;
    mpGUISystemMsg = nullptr;
    mpGmdDialog = nullptr;
    mpCharacterEdit = nullptr;
    mFadeFrame = 30.0f;
}

void uEditSaveLoadFlow::setup() {
    this->cUnit::setup();
    if (mSaveLoadMode != nEditSaveLoadFlow::MODE_LOAD) {
        if (mSaveLoadMode == nEditSaveLoadFlow::MODE_SAVE) {
            mSaveLoadProcess = PROCESS_SAVE;
        } else {
            if (mSaveLoadMode == nEditSaveLoadFlow::MODE_SELECT) {
                mSaveLoadProcess = PROCESS_SELECT;
            } else {
                mSaveLoadProcess = PROCESS_END;
            }
        }
    } else {
        mSaveLoadProcess = PROCESS_LOAD;
    }
}

void uEditSaveLoadFlow::move() {
    // Approximate from the ELF
    switch (static_cast<unsigned int>(mSaveLoadProcess - 1)) {
        case 0:
        {
            processSelect();
            break;
        }
        case 1:
        {
            processSave();
            break;
        }
        case 2:
        {
            processLoad();
            break;
        }
        case 3:
        {
            if (mProcessRno != 2) {
                if (mProcessRno == 1) {
                    if (sGame::getInstance()->isFadeEnd()) {
                        mProcessRno = mProcessRno + 1;
                    }
                } else {
                    if (mProcessRno == 0) {
                        if (sGame::getInstance()->isFadeOut()) {
                            sGame::getInstance()->fadeIn(mFadeFrame, 0u);
                            mProcessRno = mProcessRno + 1;
                        } else {
                            mProcessRno = mProcessRno + 1;
                        }
                    }
                }
            } else {
                mIsBusy = false;
            }
            break;
        }
        default:
        {
            if (mProcessRno != 2) {
                if (mProcessRno == 1) {
                    if (sGame::getInstance()->isFadeEnd()) {
                        mProcessRno = mProcessRno + 1;
                    }
                } else {
                    if (mProcessRno == 0) {
                        if (sGame::getInstance()->isFadeOut()) {
                            sGame::getInstance()->fadeIn(mFadeFrame, 0u);
                            mProcessRno = mProcessRno + 1;
                        } else {
                            mProcessRno = mProcessRno + 1;
                        }
                    }
                }
            } else {
                mIsBusy = false;
            }
            break;
        }
    }
}

void uEditSaveLoadFlow::kill() {
    // Approximate from the ELF
    if ((((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) >> 8) & 32u) == 0) {
        if ((mBeFlag - 1u) <= 1u) {
            *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16) = ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 16)) & 0xFFFFFFF8u) | 3u;
        }
    }
    if (mpGmdDialog != nullptr) {
        mpGmdDialog->release();
        mpGmdDialog = nullptr;
    }
    if (mpGUISystemMsg != nullptr) {
        mpGUISystemMsg->kill();
        mpGUISystemMsg = nullptr;
    }
    if (mpGUISaveListComment != nullptr) {
        mpGUISaveListComment->kill();
        mpGUISaveListComment = nullptr;
    }
    if (mpEditParam != nullptr) {
        delete mpEditParam;
        mpEditParam = nullptr;
    }
    static_cast<sGUIExt*>(sGUI::getInstance())->setSaveIndicatorVisibleOff(false);
}

void uEditSaveLoadFlow::setCharacterEdit(uCharacterEdit* pCharaEdit) {
    mpCharacterEdit = pCharaEdit;
}

__attribute__((weak)) void uEditSaveLoadFlow::setEditParam(cEditParam& editParam) {
    DDON_STUB("uEditSaveLoadFlow::setEditParam")
    /* stub */
}

void uEditSaveLoadFlow::setGmdDialog(rGUIMessage* pGmdDialog) {
    if (pGmdDialog == mpGmdDialog) {
        return;
    }
    if (mpGmdDialog != nullptr) {
        mpGmdDialog->release();
        mpGmdDialog = nullptr;
    }
    mpGmdDialog = pGmdDialog;
    if (pGmdDialog == nullptr) {
        return;
    }
    pGmdDialog->addRef();
}

void uEditSaveLoadFlow::createProperty(MtPropertyList& s) {
    this->cUnit::createProperty(s);
}

void uEditSaveLoadFlow::updatePtr() {
    if (mpCharacterEdit != nullptr) {
        if (!mpCharacterEdit->isEnable()) {
            mpCharacterEdit = nullptr;
        }
    }
    if (mpGUISystemMsg != nullptr) {
        if (!mpGUISystemMsg->isEnable()) {
            mpGUISystemMsg = nullptr;
        }
    }
    if (mpGUISaveListComment == nullptr) {
        return;
    }
    if (mpGUISaveListComment->isEnable()) {
        return;
    }
    mpGUISaveListComment = nullptr;
}

void uEditSaveLoadFlow::startSaveLoad(nEditSaveLoadFlow::SAVE_LOAD_MODE mode) {
    mSaveLoadMode = mode;
    mIsBusy = true;
}

bool uEditSaveLoadFlow::isBusy() const {
    return mIsBusy;
}

void uEditSaveLoadFlow::setCharaInfo(s32 bodyType, MT_CTSTR firstName, MT_CTSTR LastName) {
    mUserHeader.bodyType = static_cast<unsigned char>(bodyType);
    if ((*LastName) != '\0') {
        snprintf(&mUserHeader.playerName[0], 64ul, "%s %s", firstName, LastName);
    } else {
        snprintf(&mUserHeader.playerName[0], 64ul, "%s", firstName);
    }
}

__attribute__((weak)) void uEditSaveLoadFlow::processSelect() {
    // Approximate from the ELF
    if (mProcessRno == 1) {
        if (mpGUISystemMsg != nullptr) {
            if (mpGUISystemMsg->mResult == uGUIBase::RESULT_EXIT) {
                s32 choice = mpGUISystemMsg->getChoicePos(-1);
                if (choice != -2) {
                    if (choice == 1) {
                        mSaveLoadProcess = PROCESS_LOAD;
                    } else {
                        if (choice == 0) {
                            mSaveLoadProcess = PROCESS_SAVE;
                        } else {
                            mSaveLoadProcess = PROCESS_END;
                        }
                    }
                } else {
                    mSaveLoadProcess = PROCESS_END;
                }
                mProcessRno = 0;
                if (mpGUISystemMsg != nullptr) {
                    mpGUISystemMsg->kill();
                    mpGUISystemMsg = nullptr;
                }
            }
        } else {
            mSaveLoadProcess = PROCESS_END;
            mProcessRno = 0;
        }
    } else {
        if (mProcessRno == 0) {
            if (mpGUISystemMsg != nullptr) {
                mpGUISystemMsg->kill();
                mpGUISystemMsg = nullptr;
            }
            if (mpGmdDialog != nullptr) {
                MT_CTSTR mainMsg = mpGmdDialog->getMessage(16u);
                MT_CTSTR saveMsg = mpGmdDialog->getMessage(9u);
                MT_CTSTR loadMsg = mpGmdDialog->getMessage(10u);
                uGUISystemMsg* t0 = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, mainMsg, 1, saveMsg, loadMsg, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false);
                if ((mpGUISystemMsg = t0) != nullptr) {
                    t0->setCancelChoicePos(-2, -1);
                    mProcessRno = 1;
                } else {
                    mSaveLoadProcess = PROCESS_END;
                    mProcessRno = 0;
                }
            } else {
                mSaveLoadProcess = PROCESS_END;
                mProcessRno = 0;
            }
        }
    }
}

__attribute__((weak)) void uEditSaveLoadFlow::processSave() {
    DDON_STUB("uEditSaveLoadFlow::processSave")
    /* stub */
}

__attribute__((weak)) void uEditSaveLoadFlow::processLoad() {
    DDON_STUB("uEditSaveLoadFlow::processLoad")
    /* stub */
}

inline uEditSaveLoadFlow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEditSaveLoadFlow::MyDTI uEditSaveLoadFlow::DTI("uEditSaveLoadFlow", &::cUnit::DTI, 352ul, 0u, 0u);

MtObject* uEditSaveLoadFlow::MyDTI::newInstance() const {
    return new (16u) uEditSaveLoadFlow;
}


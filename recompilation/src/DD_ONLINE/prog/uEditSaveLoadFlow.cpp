// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <system_error>
#include "uEditSaveLoadFlow.h"
#include "Protocol/PacketData/Character.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cEditParam.h"
#include "cGUIUtility.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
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

using u32 = unsigned int;
namespace nCharacterEdit { bool isRewardRelease(nCharacter::E_EDIT_PALETTE_PARAM_TYPE rewardType, u32 rewardID); }

inline uEditSaveLoadFlow::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEditSaveLoadFlow::MyDTI uEditSaveLoadFlow::DTI("uEditSaveLoadFlow", &::cUnit::DTI, 352ul, 0u, 0u);

MtObject* uEditSaveLoadFlow::MyDTI::newInstance() const {
    return new (16u) uEditSaveLoadFlow;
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

void uEditSaveLoadFlow::processSelect() {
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

void uEditSaveLoadFlow::processSave() {
    if (mSetMode == nEditSaveLoadFlow::SET_CHAR_EDIT && mpCharacterEdit == nullptr) {
        changeProcess(PROCESS_END);
        return;
    }
    switch (mProcessRno) {
    case SAVE_ROUTINE_COMMENT_SETUP: {
        cEditParam* pEditParam;
        if (mSetMode == nEditSaveLoadFlow::SET_CHAR_EDIT) {
            pEditParam = mpCharacterEdit->getEditParam();
        } else {
            pEditParam = mpEditParam;
        }
        if (pEditParam == nullptr) {
            changeProcess(PROCESS_END);
            break;
        }
        if (mpGUISaveListComment != nullptr) {
            mpGUISaveListComment->kill();
            mpGUISaveListComment = nullptr;
        }
        mpGUISaveListComment = new (16) uGUISaveListComment;
        if (mpGUISaveListComment == nullptr) {
            changeProcess(PROCESS_END);
            break;
        }
        mpGUISaveListComment->setUseHeader(mUserHeader);
        sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnit::getInstance()->getNextMoveLineId(getMoveLine())), mpGUISaveListComment, getUnitGroup());
        mProcessRno = SAVE_ROUTINE_COMMENT_WAIT;
        break;
    }
    case SAVE_ROUTINE_COMMENT_WAIT:
        if (mpGUISaveListComment == nullptr) {
            changeProcess(PROCESS_END);
            break;
        }
        if (mpGUISaveListComment->isEnd()) {
            switch (mpGUISaveListComment->getExitType()) {
            case uGUISaveListComment::EXIT_TYPE_NONE:
                changeProcess(PROCESS_END);
                break;
            case uGUISaveListComment::EXIT_TYPE_CANCEL:
                changeProcess(PROCESS_END);
                break;
            case uGUISaveListComment::EXIT_TYPE_SUCCESS:
                setUseHeader(mpGUISaveListComment->getUserHeader());
                sGame::getInstance()->fadeOut(mFadeFrame, 0);
                mProcessRno = SAVE_ROUTINE_FADE_WAIT;
                break;
            }
            if (mpGUISaveListComment != nullptr) {
                mpGUISaveListComment->kill();
                mpGUISaveListComment = nullptr;
            }
        }
        break;
    case SAVE_ROUTINE_FADE_WAIT:
        if (sGame::getInstance()->isFadeEnd()) {
            mProcessRno = SAVE_ROUTINE_SAVE_REQ;
        }
        break;
    case SAVE_ROUTINE_SAVE_REQ: {
        cEditParam* pEditParam;
        if (mSetMode == nEditSaveLoadFlow::SET_CHAR_EDIT) {
            pEditParam = mpCharacterEdit->getEditParam();
        } else {
            pEditParam = mpEditParam;
        }
        if (pEditParam == nullptr) {
            changeProcess(PROCESS_END);
            break;
        }
        MT_CHAR sexStr[32];
        switch (pEditParam->mBodyType) {
        case nCharacterEdit::MALE:
            snprintf(sexStr, sizeof(sexStr), mpGmdDialog->getMessage(52));
            break;
        case nCharacterEdit::FEMALE:
            snprintf(sexStr, sizeof(sexStr), mpGmdDialog->getMessage(51));
            break;
        default:
            snprintf(sexStr, sizeof(sexStr), mpGmdDialog->getMessage(52));
            break;
        }
        sSavedata::getInstance()->setListSaveCanCreateNum(5);
        static_cast<sSavedataExt*>(sSavedata::getInstance())->saveEditData(*pEditParam, mUserHeader.playerName, mUserHeader.comment, sexStr);
        static_cast<sGUIExt*>(sGUI::getInstance())->setSaveIndicatorVisibleOff(true);
        mProcessRno = SAVE_ROUTINE_SAVE_WAIT;
        break;
    }
    case SAVE_ROUTINE_SAVE_WAIT:
        if (!static_cast<sSavedataExt*>(sSavedata::getInstance())->isBusy()) {
            sGame::getInstance()->fadeIn(mFadeFrame, 0);
            mProcessRno = SAVE_ROUTINE_LOAD_FADE_WAIT;
            static_cast<sGUIExt*>(sGUI::getInstance())->setSaveIndicatorVisibleOff(false);
        }
        break;
    case SAVE_ROUTINE_LOAD_FADE_WAIT:
        if (sGame::getInstance()->isFadeEnd()) {
            changeProcess(PROCESS_END);
        }
        break;
    }
}

void uEditSaveLoadFlow::processLoad() {
    if (mpCharacterEdit != nullptr) {
        switch (mProcessRno) {
            case 0:
            {
                mProcessRno = 1;
                sGame::getInstance()->fadeOut(mFadeFrame, 0u);
                break;
            }
            case 1:
            {
                if (sGame::getInstance()->isFadeEnd()) {
                    mProcessRno = 2;
                }
                break;
            }
            case 2:
            {
                static_cast<sSavedataExt*>(sSavedata::getInstance())->loadDataList(SAVEDATA_TYPE_EDIT);
                static_cast<sGUIExt*>(sGUI::getInstance())->setSaveIndicatorVisibleOff(true);
                mProcessRno = 3;
                break;
            }
            case 3:
            {
                if (!static_cast<sSavedataExt*>(sSavedata::getInstance())->isBusy()) {
                    static_cast<sGUIExt*>(sGUI::getInstance())->setSaveIndicatorVisibleOff(false);
                    sSavedata::RESULT result = sSavedata::getInstance()->getResult();
                    if (result == 4) {
                        if (mpGUISystemMsg != nullptr) {
                            mpGUISystemMsg->kill();
                            mpGUISystemMsg = nullptr;
                            if (mpGmdDialog != nullptr) {
                                if ((mpGUISystemMsg = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, mpGmdDialog->getMessage(20u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false)) != nullptr) {
                                    mProcessRno = 11;
                                } else {
                                    mSaveLoadProcess = PROCESS_END;
                                    mProcessRno = 0;
                                }
                            } else {
                                mSaveLoadProcess = PROCESS_END;
                                mProcessRno = 0;
                            }
                        } else {
                            if (mpGmdDialog != nullptr) {
                                if ((mpGUISystemMsg = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, mpGmdDialog->getMessage(20u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false)) != nullptr) {
                                    mProcessRno = 11;
                                } else {
                                    mSaveLoadProcess = PROCESS_END;
                                    mProcessRno = 0;
                                }
                            } else {
                                mSaveLoadProcess = PROCESS_END;
                                mProcessRno = 0;
                            }
                        }
                    } else {
                        if (result == 0) {
                            static_cast<sSavedataExt*>(sSavedata::getInstance())->setLoadData(SAVEDATA_TYPE_EDIT);
                            sGame::getInstance()->fadeIn(mFadeFrame, 0u);
                            mProcessRno = 4;
                        } else {
                            sGame::getInstance()->fadeIn(mFadeFrame, 0u);
                            mSaveLoadProcess = PROCESS_END;
                            mProcessRno = 0;
                        }
                    }
                }
                break;
            }
            case 4:
            {
                if (sGame::getInstance()->isFadeEnd()) {
                    mProcessRno = 5;
                }
                break;
            }
            case 5:
            {
                if (mpGUISystemMsg != nullptr) {
                    mpGUISystemMsg->kill();
                    mpGUISystemMsg = nullptr;
                    if (mpGmdDialog != nullptr) {
                        MT_CTSTR t0 = mpGmdDialog->getMessage(19u);
                        MT_CTSTR decideMsg = mpGmdDialog->getMessage(3u);
                        MT_CTSTR cancelMsg = mpGmdDialog->getMessage(4u);
                        if ((mpGUISystemMsg = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, t0, 0, decideMsg, cancelMsg, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false)) != nullptr) {
                            mProcessRno = 6;
                        } else {
                            mSaveLoadProcess = PROCESS_END;
                            mProcessRno = 0;
                        }
                    } else {
                        mSaveLoadProcess = PROCESS_END;
                        mProcessRno = 0;
                    }
                } else {
                    if (mpGmdDialog != nullptr) {
                        MT_CTSTR t0 = mpGmdDialog->getMessage(19u);
                        MT_CTSTR decideMsg = mpGmdDialog->getMessage(3u);
                        MT_CTSTR cancelMsg = mpGmdDialog->getMessage(4u);
                        if ((mpGUISystemMsg = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, t0, 0, decideMsg, cancelMsg, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false)) != nullptr) {
                            mProcessRno = 6;
                        } else {
                            mSaveLoadProcess = PROCESS_END;
                            mProcessRno = 0;
                        }
                    } else {
                        mSaveLoadProcess = PROCESS_END;
                        mProcessRno = 0;
                    }
                }
                break;
            }
            case 6:
            {
                if (mpGUISystemMsg != nullptr) {
                    if (mpGUISystemMsg->mResult == uGUIBase::RESULT_EXIT) {
                        s32 choice = mpGUISystemMsg->getChoicePos(-1);
                        if (choice == 0) {
                            const cStorageDataEdit& strageData = static_cast<sSavedataExt*>(sSavedata::getInstance())->getStorageDataEdit();
                            const cEditParam* pEditParam = mpCharacterEdit->getEditParam();
                            if (pEditParam != nullptr) {
                                if (pEditParam->mBodyType == strageData.mBodyType) {
                                    if (mpCharacterEdit->isRewardParts(nCharacterEdit::PALETTE_HAIR, static_cast<u32>(strageData.mHair))) {
                                        if (nCharacterEdit::isRewardRelease(nCharacter::EDIT_PALETTE_PARAM_TYPE_HAIR_PARTS, static_cast<u32>(strageData.mHair))) {
                                            mpCharacterEdit->loadEditData(strageData);
                                            mSaveLoadProcess = PROCESS_END;
                                            mProcessRno = 0;
                                            if (mpGUISystemMsg != nullptr) {
                                                mpGUISystemMsg->kill();
                                                mpGUISystemMsg = nullptr;
                                            }
                                        } else {
                                            mProcessRno = 9;
                                            if (mpGUISystemMsg != nullptr) {
                                                mpGUISystemMsg->kill();
                                                mpGUISystemMsg = nullptr;
                                            }
                                        }
                                    } else {
                                        mpCharacterEdit->loadEditData(strageData);
                                        mSaveLoadProcess = PROCESS_END;
                                        mProcessRno = 0;
                                        if (mpGUISystemMsg != nullptr) {
                                            mpGUISystemMsg->kill();
                                            mpGUISystemMsg = nullptr;
                                        }
                                    }
                                } else {
                                    mProcessRno = 7;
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
                            mSaveLoadProcess = PROCESS_END;
                            mProcessRno = 0;
                            if (mpGUISystemMsg != nullptr) {
                                mpGUISystemMsg->kill();
                                mpGUISystemMsg = nullptr;
                            }
                        }
                    }
                } else {
                    mSaveLoadProcess = PROCESS_END;
                    mProcessRno = 0;
                }
                break;
            }
            case 7:
            {
                if (mpGUISystemMsg != nullptr) {
                    mpGUISystemMsg->kill();
                    mpGUISystemMsg = nullptr;
                    if (mpGmdDialog != nullptr) {
                        if ((mpGUISystemMsg = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, mpGmdDialog->getMessage(22u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false)) != nullptr) {
                            mProcessRno = 8;
                        } else {
                            mSaveLoadProcess = PROCESS_END;
                            mProcessRno = 0;
                        }
                    } else {
                        mSaveLoadProcess = PROCESS_END;
                        mProcessRno = 0;
                    }
                } else {
                    if (mpGmdDialog != nullptr) {
                        if ((mpGUISystemMsg = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, mpGmdDialog->getMessage(22u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false)) != nullptr) {
                            mProcessRno = 8;
                        } else {
                            mSaveLoadProcess = PROCESS_END;
                            mProcessRno = 0;
                        }
                    } else {
                        mSaveLoadProcess = PROCESS_END;
                        mProcessRno = 0;
                    }
                }
                break;
            }
            case 8:
            {
                if (mpGUISystemMsg != nullptr) {
                    if (mpGUISystemMsg->mResult == uGUIBase::RESULT_EXIT) {
                        mpGUISystemMsg->kill();
                        mpGUISystemMsg = nullptr;
                        mSaveLoadProcess = PROCESS_END;
                        mProcessRno = 0;
                    }
                } else {
                    mSaveLoadProcess = PROCESS_END;
                    mProcessRno = 0;
                }
                break;
            }
            case 9:
            {
                if (mpGUISystemMsg != nullptr) {
                    mpGUISystemMsg->kill();
                    mpGUISystemMsg = nullptr;
                    if (mpGmdDialog != nullptr) {
                        if ((mpGUISystemMsg = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, mpGmdDialog->getMessage(21u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false)) != nullptr) {
                            mProcessRno = 10;
                        } else {
                            mSaveLoadProcess = PROCESS_END;
                            mProcessRno = 0;
                        }
                    } else {
                        mSaveLoadProcess = PROCESS_END;
                        mProcessRno = 0;
                    }
                } else {
                    if (mpGmdDialog != nullptr) {
                        if ((mpGUISystemMsg = cGUIUtility::reqDialog(nGUIExt::DIALOG_TYPE_NORMAL, mpGmdDialog->getMessage(21u), 0, static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), static_cast<MT_CTSTR>(nullptr), false)) != nullptr) {
                            mProcessRno = 10;
                        } else {
                            mSaveLoadProcess = PROCESS_END;
                            mProcessRno = 0;
                        }
                    } else {
                        mSaveLoadProcess = PROCESS_END;
                        mProcessRno = 0;
                    }
                }
                break;
            }
            case 10:
            {
                if (mpGUISystemMsg != nullptr) {
                    if (mpGUISystemMsg->mResult == uGUIBase::RESULT_EXIT) {
                        mpGUISystemMsg->kill();
                        mpGUISystemMsg = nullptr;
                        mSaveLoadProcess = PROCESS_END;
                        mProcessRno = 0;
                    }
                } else {
                    mSaveLoadProcess = PROCESS_END;
                    mProcessRno = 0;
                }
                break;
            }
            case 11:
            {
                if (mpGUISystemMsg != nullptr) {
                    if (mpGUISystemMsg->mResult == uGUIBase::RESULT_EXIT) {
                        mpGUISystemMsg->kill();
                        mpGUISystemMsg = nullptr;
                        mSaveLoadProcess = PROCESS_END;
                        mProcessRno = 0;
                    }
                } else {
                    mSaveLoadProcess = PROCESS_END;
                    mProcessRno = 0;
                }
                break;
            }
            default:
            {
                break;
            }
        }
    } else {
        mSaveLoadProcess = PROCESS_END;
        mProcessRno = 0;
    }
}

void uEditSaveLoadFlow::kill() {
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

void uEditSaveLoadFlow::setCharacterEdit(uCharacterEdit* pCharaEdit) {
    mpCharacterEdit = pCharaEdit;
}

void uEditSaveLoadFlow::setEditParam(cEditParam& editParam) {
    mSetMode = nEditSaveLoadFlow::SET_EDIT_PARAM;
    mpEditParam = new (16u) cEditParam(editParam);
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

void uEditSaveLoadFlow::setCharaInfo(s32 bodyType, MT_CTSTR firstName, MT_CTSTR LastName) {
    mUserHeader.bodyType = static_cast<unsigned char>(bodyType);
    if ((*LastName) != '\0') {
        snprintf(&mUserHeader.playerName[0], 64ul, "%s %s", firstName, LastName);
    } else {
        snprintf(&mUserHeader.playerName[0], 64ul, "%s", firstName);
    }
}

const MtDTI& uEditSaveLoadFlow::getDTI() const {
    return uEditSaveLoadFlow::DTI;
}


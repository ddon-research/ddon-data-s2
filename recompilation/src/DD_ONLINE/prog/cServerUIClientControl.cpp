// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cServerUIClientControl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "Protocol/UserSession/S2C.h"
#include "cNetGameServer.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sNetwork.h"
#include "sNetworkExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#include "uGUIBase.h"
#include "uGUIServerUIBase.h"
#include "uGUIServerUIDialog.h"
#include "uGUIServerUITimeEvent.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cServerUIClientControl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cServerUIClientControl::MyDTI cServerUIClientControl::DTI("cServerUIClientControl", &::MtObject::DTI, 64ul, 0u, 0u);

MtObject* cServerUIClientControl::MyDTI::newInstance() const {
    return new (16u) cServerUIClientControl;
}

void* cServerUIClientControl::operator new(size_t sz, u32 align) {
    return cServerUIClientControl::getAllocator()->memAlloc(sz, align, cServerUIClientControl::DTI.getID());
}

cServerUIClientControl::cServerUIClientControl() : mState(STATE_NONE), mRequestId(0u), mpCurrentUI(nullptr), mpParentUI(nullptr) {
    mServerUIList.reserve(SERVER_UI_DISP_NUM);
}

cServerUIClientControl::~cServerUIClientControl() {
    for (u8 i = 0; i < mServerUIList.length(); i++) {
        if (mpParentUI == mServerUIList[i]) {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
            mpParentUI = nullptr;
        }
    }
    mServerUIList.clear(true);
}

void cServerUIClientControl::move() {
    switch (mState) {
    case STATE_REQUEST:
        if (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_SERVER_UI_COMMAND) != sNetworkExt::NET_STAT_REQ) {
            static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->reqServerUICommand(mRequestId, 0, 0, 0);
            mState = STATE_WAIT;
        }
        break;
    case STATE_WAIT:
        switch (static_cast<sNetworkExt*>(sNetwork::getInstance())->getGameServer()->getStatus(cNetGameServer::COM_SERVER_UI_COMMAND)) {
        case sNetworkExt::NET_STAT_REQ:
            break;
        case sNetworkExt::NET_STAT_SUCCESS:
            mState = STATE_NONE;
            break;
        default:
            closeServerUIAll();
            mState = STATE_NONE;
            break;
        }
        break;
    default:
        break;
    }
    
    for (u8 i = 0; i < mServerUIList.length(); i++) {
        if (!mServerUIList[i]->isEnable()) {
            if (mpCurrentUI == mServerUIList[i]) {
                mpCurrentUI = nullptr;
            }
            if (mpParentUI == mServerUIList[i]) {
                static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
                mpParentUI = nullptr;
            }
            mServerUIList.erase(i);
            i--;
        } else if (mServerUIList[i]->mResult != uGUIBase::RESULT_NONE) {
            if (mpCurrentUI == mServerUIList[i]) {
                mpCurrentUI = nullptr;
            }
            if (mpParentUI == mServerUIList[i]) {
                static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
                mpParentUI = nullptr;
            } else {
                mServerUIList[i]->kill();
            }
            mServerUIList.erase(i);
            i--;
        }
    }
    
    if (mpCurrentUI == nullptr && mServerUIList.length() != 0) {
        mpCurrentUI = mServerUIList[mServerUIList.length() - 1];
        mpCurrentUI->enableControl();
    }
    if (mpParentUI == nullptr && static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu == nullptr && mServerUIList.length() != 0) {
        mpParentUI = mServerUIList[0];
        static_cast<sGUIExt*>(sGUI::getInstance())->setSingletonMenu(mpParentUI);
    }
}

void cServerUIClientControl::closeServerUIAll() {
    for (u8 i = 0; i < mServerUIList.length(); i++) {
        mServerUIList[i]->end();
    }
}

void cServerUIClientControl::openServerUI(u32 UIId) {
    if (mServerUIList.mLength <= 4u) {
        mRequestId = UIId;
        mState = 1;
    }
}

void cServerUIClientControl::catchServerUINtc(nUserSession::CPacket_S2C_OPEN_UI_NTC* packet) {
    if (mServerUIList.mLength <= 4u) {
        switch (static_cast<unsigned int>(packet->m_usType - 1)) {
            case 0:
            {
                uGUIServerUIDialog* t0 = new (16u) uGUIServerUIDialog(0u);
                if (t0 != nullptr) {
                    t0->initServerUI(this, packet);
                    if (mpCurrentUI != nullptr) {
                        mpCurrentUI->disableControl();
                        mpCurrentUI = static_cast<uGUIServerUIBase*>(t0);
                        t0->enableControl();
                        u32 t4 = mServerUIList.mLength;
                        u32 t5 = mServerUIList.mBufsiz;
                        if (t4 < t5) {
                            mServerUIList.mLength = t4 + 1u;
                            mServerUIList.mpArray[t4] = static_cast<MtObject*>(t0);
                            if (mpParentUI == nullptr) {
                                if (static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu != nullptr) {
                                    sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t0), sUnitExt::GPT_UI_SUB);
                                } else {
                                    mpParentUI = static_cast<uGUIServerUIBase*>(t0);
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setSingletonMenu(static_cast<uGUIBase*>(t0));
                                }
                            } else {
                                sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t0), sUnitExt::GPT_UI_SUB);
                            }
                        } else {
                            void* t6 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t5 + 32u) * 8, 16u);
                            memset(t6, 0, static_cast<size_t>(t5 + 32u) * 8);
                            memcpy(t6, static_cast<const void*>(mServerUIList.mpArray), static_cast<size_t>(mServerUIList.mLength) * 8);
                            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mServerUIList.mpArray));
                            mServerUIList.mpArray = static_cast<MtObject* *>(t6);
                            mServerUIList.mBufsiz = t5 + 32u;
                            u32 t7 = mServerUIList.mLength;
                            mServerUIList.mLength = t7 + 1u;
                            mServerUIList.mpArray[t7] = static_cast<MtObject*>(t0);
                            if (mpParentUI == nullptr) {
                                if (static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu != nullptr) {
                                    sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t0), sUnitExt::GPT_UI_SUB);
                                } else {
                                    mpParentUI = static_cast<uGUIServerUIBase*>(t0);
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setSingletonMenu(static_cast<uGUIBase*>(t0));
                                }
                            } else {
                                sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t0), sUnitExt::GPT_UI_SUB);
                            }
                        }
                    } else {
                        mpCurrentUI = static_cast<uGUIServerUIBase*>(t0);
                        t0->enableControl();
                        u32 t4 = mServerUIList.mLength;
                        u32 t5 = mServerUIList.mBufsiz;
                        if (t4 < t5) {
                            mServerUIList.mLength = t4 + 1u;
                            mServerUIList.mpArray[t4] = static_cast<MtObject*>(t0);
                            if (mpParentUI == nullptr) {
                                if (static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu != nullptr) {
                                    sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t0), sUnitExt::GPT_UI_SUB);
                                } else {
                                    mpParentUI = static_cast<uGUIServerUIBase*>(t0);
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setSingletonMenu(static_cast<uGUIBase*>(t0));
                                }
                            } else {
                                sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t0), sUnitExt::GPT_UI_SUB);
                            }
                        } else {
                            void* t6 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t5 + 32u) * 8, 16u);
                            memset(t6, 0, static_cast<size_t>(t5 + 32u) * 8);
                            memcpy(t6, static_cast<const void*>(mServerUIList.mpArray), static_cast<size_t>(mServerUIList.mLength) * 8);
                            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mServerUIList.mpArray));
                            mServerUIList.mpArray = static_cast<MtObject* *>(t6);
                            mServerUIList.mBufsiz = t5 + 32u;
                            u32 t7 = mServerUIList.mLength;
                            mServerUIList.mLength = t7 + 1u;
                            mServerUIList.mpArray[t7] = static_cast<MtObject*>(t0);
                            if (mpParentUI == nullptr) {
                                if (static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu != nullptr) {
                                    sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t0), sUnitExt::GPT_UI_SUB);
                                } else {
                                    mpParentUI = static_cast<uGUIServerUIBase*>(t0);
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setSingletonMenu(static_cast<uGUIBase*>(t0));
                                }
                            } else {
                                sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t0), sUnitExt::GPT_UI_SUB);
                            }
                        }
                    }
                }
                break;
            }
            case 1:
            {
                uGUIServerUIDialog* t1 = new (16u) uGUIServerUIDialog(2u);
                if (t1 != nullptr) {
                    t1->initServerUI(this, packet);
                    if (mpCurrentUI != nullptr) {
                        mpCurrentUI->disableControl();
                        mpCurrentUI = static_cast<uGUIServerUIBase*>(t1);
                        t1->enableControl();
                        u32 t4 = mServerUIList.mLength;
                        u32 t5 = mServerUIList.mBufsiz;
                        if (t4 < t5) {
                            mServerUIList.mLength = t4 + 1u;
                            mServerUIList.mpArray[t4] = static_cast<MtObject*>(t1);
                            if (mpParentUI == nullptr) {
                                if (static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu != nullptr) {
                                    sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t1), sUnitExt::GPT_UI_SUB);
                                } else {
                                    mpParentUI = static_cast<uGUIServerUIBase*>(t1);
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setSingletonMenu(static_cast<uGUIBase*>(t1));
                                }
                            } else {
                                sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t1), sUnitExt::GPT_UI_SUB);
                            }
                        } else {
                            void* t6 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t5 + 32u) * 8, 16u);
                            memset(t6, 0, static_cast<size_t>(t5 + 32u) * 8);
                            memcpy(t6, static_cast<const void*>(mServerUIList.mpArray), static_cast<size_t>(mServerUIList.mLength) * 8);
                            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mServerUIList.mpArray));
                            mServerUIList.mpArray = static_cast<MtObject* *>(t6);
                            mServerUIList.mBufsiz = t5 + 32u;
                            u32 t7 = mServerUIList.mLength;
                            mServerUIList.mLength = t7 + 1u;
                            mServerUIList.mpArray[t7] = static_cast<MtObject*>(t1);
                            if (mpParentUI == nullptr) {
                                if (static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu != nullptr) {
                                    sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t1), sUnitExt::GPT_UI_SUB);
                                } else {
                                    mpParentUI = static_cast<uGUIServerUIBase*>(t1);
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setSingletonMenu(static_cast<uGUIBase*>(t1));
                                }
                            } else {
                                sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t1), sUnitExt::GPT_UI_SUB);
                            }
                        }
                    } else {
                        mpCurrentUI = static_cast<uGUIServerUIBase*>(t1);
                        t1->enableControl();
                        u32 t4 = mServerUIList.mLength;
                        u32 t5 = mServerUIList.mBufsiz;
                        if (t4 < t5) {
                            mServerUIList.mLength = t4 + 1u;
                            mServerUIList.mpArray[t4] = static_cast<MtObject*>(t1);
                            if (mpParentUI == nullptr) {
                                if (static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu != nullptr) {
                                    sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t1), sUnitExt::GPT_UI_SUB);
                                } else {
                                    mpParentUI = static_cast<uGUIServerUIBase*>(t1);
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setSingletonMenu(static_cast<uGUIBase*>(t1));
                                }
                            } else {
                                sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t1), sUnitExt::GPT_UI_SUB);
                            }
                        } else {
                            void* t6 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t5 + 32u) * 8, 16u);
                            memset(t6, 0, static_cast<size_t>(t5 + 32u) * 8);
                            memcpy(t6, static_cast<const void*>(mServerUIList.mpArray), static_cast<size_t>(mServerUIList.mLength) * 8);
                            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mServerUIList.mpArray));
                            mServerUIList.mpArray = static_cast<MtObject* *>(t6);
                            mServerUIList.mBufsiz = t5 + 32u;
                            u32 t7 = mServerUIList.mLength;
                            mServerUIList.mLength = t7 + 1u;
                            mServerUIList.mpArray[t7] = static_cast<MtObject*>(t1);
                            if (mpParentUI == nullptr) {
                                if (static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu != nullptr) {
                                    sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t1), sUnitExt::GPT_UI_SUB);
                                } else {
                                    mpParentUI = static_cast<uGUIServerUIBase*>(t1);
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setSingletonMenu(static_cast<uGUIBase*>(t1));
                                }
                            } else {
                                sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t1), sUnitExt::GPT_UI_SUB);
                            }
                        }
                    }
                }
                break;
            }
            case 2:
            {
                uGUIServerUIDialog* t2 = new (16u) uGUIServerUIDialog(1u);
                if (t2 != nullptr) {
                    t2->initServerUI(this, packet);
                    if (mpCurrentUI != nullptr) {
                        mpCurrentUI->disableControl();
                        mpCurrentUI = static_cast<uGUIServerUIBase*>(t2);
                        t2->enableControl();
                        u32 t4 = mServerUIList.mLength;
                        u32 t5 = mServerUIList.mBufsiz;
                        if (t4 < t5) {
                            mServerUIList.mLength = t4 + 1u;
                            mServerUIList.mpArray[t4] = static_cast<MtObject*>(t2);
                            if (mpParentUI == nullptr) {
                                if (static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu != nullptr) {
                                    sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t2), sUnitExt::GPT_UI_SUB);
                                } else {
                                    mpParentUI = static_cast<uGUIServerUIBase*>(t2);
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setSingletonMenu(static_cast<uGUIBase*>(t2));
                                }
                            } else {
                                sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t2), sUnitExt::GPT_UI_SUB);
                            }
                        } else {
                            void* t6 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t5 + 32u) * 8, 16u);
                            memset(t6, 0, static_cast<size_t>(t5 + 32u) * 8);
                            memcpy(t6, static_cast<const void*>(mServerUIList.mpArray), static_cast<size_t>(mServerUIList.mLength) * 8);
                            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mServerUIList.mpArray));
                            mServerUIList.mpArray = static_cast<MtObject* *>(t6);
                            mServerUIList.mBufsiz = t5 + 32u;
                            u32 t7 = mServerUIList.mLength;
                            mServerUIList.mLength = t7 + 1u;
                            mServerUIList.mpArray[t7] = static_cast<MtObject*>(t2);
                            if (mpParentUI == nullptr) {
                                if (static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu != nullptr) {
                                    sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t2), sUnitExt::GPT_UI_SUB);
                                } else {
                                    mpParentUI = static_cast<uGUIServerUIBase*>(t2);
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setSingletonMenu(static_cast<uGUIBase*>(t2));
                                }
                            } else {
                                sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t2), sUnitExt::GPT_UI_SUB);
                            }
                        }
                    } else {
                        mpCurrentUI = static_cast<uGUIServerUIBase*>(t2);
                        t2->enableControl();
                        u32 t4 = mServerUIList.mLength;
                        u32 t5 = mServerUIList.mBufsiz;
                        if (t4 < t5) {
                            mServerUIList.mLength = t4 + 1u;
                            mServerUIList.mpArray[t4] = static_cast<MtObject*>(t2);
                            if (mpParentUI == nullptr) {
                                if (static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu != nullptr) {
                                    sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t2), sUnitExt::GPT_UI_SUB);
                                } else {
                                    mpParentUI = static_cast<uGUIServerUIBase*>(t2);
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setSingletonMenu(static_cast<uGUIBase*>(t2));
                                }
                            } else {
                                sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t2), sUnitExt::GPT_UI_SUB);
                            }
                        } else {
                            void* t6 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t5 + 32u) * 8, 16u);
                            memset(t6, 0, static_cast<size_t>(t5 + 32u) * 8);
                            memcpy(t6, static_cast<const void*>(mServerUIList.mpArray), static_cast<size_t>(mServerUIList.mLength) * 8);
                            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mServerUIList.mpArray));
                            mServerUIList.mpArray = static_cast<MtObject* *>(t6);
                            mServerUIList.mBufsiz = t5 + 32u;
                            u32 t7 = mServerUIList.mLength;
                            mServerUIList.mLength = t7 + 1u;
                            mServerUIList.mpArray[t7] = static_cast<MtObject*>(t2);
                            if (mpParentUI == nullptr) {
                                if (static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu != nullptr) {
                                    sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t2), sUnitExt::GPT_UI_SUB);
                                } else {
                                    mpParentUI = static_cast<uGUIServerUIBase*>(t2);
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setSingletonMenu(static_cast<uGUIBase*>(t2));
                                }
                            } else {
                                sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t2), sUnitExt::GPT_UI_SUB);
                            }
                        }
                    }
                }
                break;
            }
            case 5:
            {
                uGUIServerUITimeEvent* t3 = new (16u) uGUIServerUITimeEvent;
                if (t3 != nullptr) {
                    t3->initServerUI(this, packet);
                    if (mpCurrentUI != nullptr) {
                        mpCurrentUI->disableControl();
                        mpCurrentUI = static_cast<uGUIServerUIBase*>(t3);
                        t3->enableControl();
                        u32 t4 = mServerUIList.mLength;
                        u32 t5 = mServerUIList.mBufsiz;
                        if (t4 < t5) {
                            mServerUIList.mLength = t4 + 1u;
                            mServerUIList.mpArray[t4] = static_cast<MtObject*>(t3);
                            if (mpParentUI == nullptr) {
                                if (static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu != nullptr) {
                                    sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t3), sUnitExt::GPT_UI_SUB);
                                } else {
                                    mpParentUI = static_cast<uGUIServerUIBase*>(t3);
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setSingletonMenu(static_cast<uGUIBase*>(t3));
                                }
                            } else {
                                sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t3), sUnitExt::GPT_UI_SUB);
                            }
                        } else {
                            void* t6 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t5 + 32u) * 8, 16u);
                            memset(t6, 0, static_cast<size_t>(t5 + 32u) * 8);
                            memcpy(t6, static_cast<const void*>(mServerUIList.mpArray), static_cast<size_t>(mServerUIList.mLength) * 8);
                            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mServerUIList.mpArray));
                            mServerUIList.mpArray = static_cast<MtObject* *>(t6);
                            mServerUIList.mBufsiz = t5 + 32u;
                            u32 t7 = mServerUIList.mLength;
                            mServerUIList.mLength = t7 + 1u;
                            mServerUIList.mpArray[t7] = static_cast<MtObject*>(t3);
                            if (mpParentUI == nullptr) {
                                if (static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu != nullptr) {
                                    sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t3), sUnitExt::GPT_UI_SUB);
                                } else {
                                    mpParentUI = static_cast<uGUIServerUIBase*>(t3);
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setSingletonMenu(static_cast<uGUIBase*>(t3));
                                }
                            } else {
                                sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t3), sUnitExt::GPT_UI_SUB);
                            }
                        }
                    } else {
                        mpCurrentUI = static_cast<uGUIServerUIBase*>(t3);
                        t3->enableControl();
                        u32 t4 = mServerUIList.mLength;
                        u32 t5 = mServerUIList.mBufsiz;
                        if (t4 < t5) {
                            mServerUIList.mLength = t4 + 1u;
                            mServerUIList.mpArray[t4] = static_cast<MtObject*>(t3);
                            if (mpParentUI == nullptr) {
                                if (static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu != nullptr) {
                                    sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t3), sUnitExt::GPT_UI_SUB);
                                } else {
                                    mpParentUI = static_cast<uGUIServerUIBase*>(t3);
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setSingletonMenu(static_cast<uGUIBase*>(t3));
                                }
                            } else {
                                sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t3), sUnitExt::GPT_UI_SUB);
                            }
                        } else {
                            void* t6 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t5 + 32u) * 8, 16u);
                            memset(t6, 0, static_cast<size_t>(t5 + 32u) * 8);
                            memcpy(t6, static_cast<const void*>(mServerUIList.mpArray), static_cast<size_t>(mServerUIList.mLength) * 8);
                            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mServerUIList.mpArray));
                            mServerUIList.mpArray = static_cast<MtObject* *>(t6);
                            mServerUIList.mBufsiz = t5 + 32u;
                            u32 t7 = mServerUIList.mLength;
                            mServerUIList.mLength = t7 + 1u;
                            mServerUIList.mpArray[t7] = static_cast<MtObject*>(t3);
                            if (mpParentUI == nullptr) {
                                if (static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu != nullptr) {
                                    sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t3), sUnitExt::GPT_UI_SUB);
                                } else {
                                    mpParentUI = static_cast<uGUIServerUIBase*>(t3);
                                    static_cast<sGUIExt*>(sGUI::getInstance())->setSingletonMenu(static_cast<uGUIBase*>(t3));
                                }
                            } else {
                                sUnit::getInstance()->addBottom(LINE_19, static_cast<cUnit*>(t3), sUnitExt::GPT_UI_SUB);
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
}

void cServerUIClientControl::closeServerUI(uGUIServerUIBase* pUI) {
    pUI->end();
}

void cServerUIClientControl::closeServerUIChild() {
    for (u8 i = 1; i < mServerUIList.length(); i++) {
        mServerUIList[i]->end();
    }
}

const MtDTI& cServerUIClientControl::getDTI() const {
    return cServerUIClientControl::DTI;
}

template MtTypedArray<uGUIServerUIBase>::~MtTypedArray();


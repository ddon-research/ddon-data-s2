// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <stdlib.h>
#include <string.h>
#include <system_error>
#include "sScenario.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "../../MT/MtSynchronize.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cAreaHit.h"
#include "../../XFramework/cResource.h"
#include "cScenario.h"
#include "../../XFramework/cSystem.h"
#include "cTalkMsgData.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nFlag.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rScenario.h"
#include "../../XFramework/sArea.h"
#include "sFlag.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "sGame.h"
#include "sScreenShot.h"
#include "sWorldOffset.h"
#include "uGUIBase.h"
#include "uGUISystemMsg.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

sScenario* sScenario::mpInstance;

MtObject* sScenario::MyDTI::newInstance() const {
    return new (16u) sScenario;
}

void* sScenario::operator new(size_t sz, u32 align) {
    return sScenario::getAllocator()->memAlloc(sz, align, sScenario::DTI.getID());
}

MtObject* SCE_AH_LIST::MyDTI::newInstance() const {
    return new (16u) SCE_AH_LIST;
}

sScenario::sScenario() {
    sScenario::mpInstance = this;
    for (u32 i = 0; i < 9; i++) {
        mArray[i].clear(true);
    }
    mpGUISystemMsg = nullptr;
    for (u32 i = 0; i < 4; i++) {
        mAccessList[i] = nullptr;
    }
}

sScenario::~sScenario() {
    final();
    sScenario::mpInstance = nullptr;
}

void sScenario::final() {
    unsigned int i0_8 = 0;
    u32 v1_0;
    unsigned int i1_7;
    u32 v2_0;
    for (;;) {
        if (mArray[i0_8].mLength != 0) {
            v1_0 = mArray[i0_8].mLength;
            i1_7 = 0;
            for (;;) {
                if (mArray[i0_8].mpArray[i1_7] == nullptr) {
                    v2_0 = v1_0;
                } else {
                    delete mArray[i0_8].mpArray[i1_7];
                    v2_0 = mArray[i0_8].mLength;
                }
                if ((i1_7 + 1u) < v2_0) {
                    v1_0 = v2_0;
                    i1_7 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mArray[i0_8].mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mArray[i0_8].mpArray));
        }
        mArray[i0_8].mpArray = nullptr;
        mArray[i0_8].mBufsiz = 0;
        mArray[i0_8].mLength = 0;
        if ((i0_8 + 1u) != 9) {
            i0_8 = i0_8 + 1u;
        } else {
            break;
        }
    }
    if (mAccessList[0] != nullptr) {
        delete mAccessList[0];
        mAccessList[0] = nullptr;
    }
    if (mAccessList[1] != nullptr) {
        delete mAccessList[1];
        mAccessList[1] = nullptr;
    }
    if (mAccessList[2] != nullptr) {
        delete mAccessList[2];
        mAccessList[2] = nullptr;
    }
    if (mAccessList[3] != nullptr) {
        delete mAccessList[3];
        mAccessList[3] = nullptr;
    }
    if (mpGUISystemMsg != nullptr) {
        if (mpGUISystemMsg != static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            mpGUISystemMsg->kill();
        } else {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
        mpGUISystemMsg = nullptr;
    }
}

void sScenario::init() {
    for (u32 i = 0;;) {
        if (mArray[i].mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mArray[i].mpArray));
        }
        mArray[i].mpArray = nullptr;
        mArray[i].mLength = 0;
        mArray[i].mBufsiz = 0;
        if (i != 8) {
            i = i + 1u;
        } else {
            break;
        }
    }
    mpGUISystemMsg = nullptr;
    mAccessList[3] = nullptr;
    mAccessList[2] = nullptr;
    mAccessList[1] = nullptr;
    mAccessList[0] = nullptr;
}

void sScenario::reset() {
    final();
    for (unsigned int i0_3 = 0;;) {
        if (mArray[i0_3].mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mArray[i0_3].mpArray));
        }
        mArray[i0_3].mpArray = nullptr;
        mArray[i0_3].mLength = 0;
        mArray[i0_3].mBufsiz = 0;
        if (i0_3 != 8) {
            i0_3 = i0_3 + 1u;
        } else {
            break;
        }
    }
    mpGUISystemMsg = nullptr;
    mAccessList[3] = nullptr;
    mAccessList[2] = nullptr;
    mAccessList[1] = nullptr;
    mAccessList[0] = nullptr;
}

void sScenario::move() {
    for (u32 prio = 0; prio < SCENARIO_PRIO_NUM; prio++) {
        for (u32 i = 0; i < mArray[prio].length(); i++) {
            cScenario* p = static_cast<cScenario*>(mArray[prio][i]->cast(cScenario::DTI));
            if (p == nullptr) {
                continue;
            }
            if (p->isDead()) {
                if (p->checkStatus(0x20)) {
                    release(p);
                    i--;
                } else if (p->checkStatus(0x2)) {
                    p->setStatus(0x20, true);
                    p->reqActionEnd();
                }
                continue;
            }
            if (sFlag::getInstance()->chkFlag_SystemFix(nFlag::SYSTEM_FIX_EVENT) || sFlag::getInstance()->chkFlag_SystemFix(nFlag::SYSTEM_FIX_EVENT_FSM)) {
                continue;
            }
            if (sScreenShot::getInstance()->mIsSShotReq) {
                continue;
            }
            if (static_cast<aStage*>(sArea::getInstance()->getArea(2))->isRequestJump()) {
                continue;
            }
            if (p->getTaskType() == SCENARIO_TASK_DOOR) {
                if (sFlag::getInstance()->chkFlag_Status(0)
                    || sFlag::getInstance()->chkFlag_SystemFix(nFlag::SYSTEM_FIX_WARP)
                    || sGame::getInstance()->isFadeIn()) {
                    continue;
                }
            }
            p->move();
        }
    }
    nDDOUtility::updateUnitPtr(&mpGUISystemMsg);
    if (mpGUISystemMsg != nullptr) {
        bool isEnd = false;
        if (mpGUISystemMsg != static_cast<sGUIExt*>(sGUI::getInstance())->getSingletonMenu()) {
            isEnd = true;
        }
        if (mpGUISystemMsg->getResult() == uGUIBase::RESULT_EXIT || isEnd) {
            deleteSystemMsg();
        }
    }
}

void sScenario::release(cScenario* p) {
    if (p == nullptr) {
        return;
    }
    lock();
    bool find = false;
    for (u32 i = 0; i < SCENARIO_PRIO_NUM; i++) {
        if (mArray[i].find(p) != -1) {
            mArray[i].erase(p);
            find = true;
            break;
        }
    }
    unlock();
    if (find) {
        releaseAccess(p);
        delete p;
    }
}

void sScenario::deleteSystemMsg() {
    if (mpGUISystemMsg == nullptr) {
        return;
    }
    if (mpGUISystemMsg != static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
        mpGUISystemMsg->kill();
    } else {
        static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
    }
    mpGUISystemMsg = nullptr;
}

cScenario* sScenario::create(SCENARIO_PRIO_ENUM prio) {
    cScenario* pSce = new (16u) cScenario(prio);
    lock();
    mArray[prio].add(pSce);
    unlock();
    return pSce;
}

SCE_AH_LIST* sScenario::addResource(rScenario* pr) {
    if (pr == nullptr) {
        return nullptr;
    }
    u32 task = SCENARIO_TASK_ERROR;
    MT_CTSTR fname = pr->getPath();
    for (u32 t = 0; t < SCENARIO_TASK_MAX; t++) {
        if (MtString::strstr(fname, rScenario::mSubExt[t]) != nullptr) {
            task = t;
            break;
        }
    }
    if (task == SCENARIO_TASK_ERROR) {
        return nullptr;
    }
    if (mAccessList[task] != nullptr) {
        return nullptr;
    }
    lock();
    SCE_AH_LIST* pResList = new (16u) SCE_AH_LIST();
    for (u32 i = 0; i < pr->mArray.length(); i++) {
        cScenario* pNew = nullptr;
        if (pr->mArray[i] != nullptr) {
            cScenarioData* pDat = static_cast<cScenarioData*>(pr->mArray[i]->cast(cScenarioData::DTI));
            if (pDat != nullptr) {
                pNew = addData(pDat);
            }
        }
        pResList->add(pNew);
    }
    mAccessList[task] = pResList;
    unlock();
    return pResList;
}

__attribute__((weak)) SCE_AH_LIST* sScenario::addResourceField(rScenario* pr, MtArray& ar) {
    DDON_STUB("sScenario::addResourceField")
    return nullptr;
}

SCE_AH_LIST* sScenario::getAreaHitList(SCENARIO_TASK_ENUM tasktype) {
    return mAccessList[tasktype];
}

void sScenario::evEventStart() {
    unsigned int i0_11 = 0;
    unsigned int i1_9;
    for (;;) {
        u32 v1_8 = mArray[i0_11].mLength;
        if (v1_8 != 0) {
            i1_9 = 0;
            for (;;) {
                MtObject* t0 = mArray[i0_11].mpArray[i1_9];
                if (t0 != nullptr) {
                    if (static_cast<cScenario*>(t0)->checkStatus(64u)) {
                        static_cast<cScenario*>(t0)->kill();
                    }
                }
                if (v1_8 != (i1_9 + 1u)) {
                    i1_9 = i1_9 + 1u;
                } else {
                    break;
                }
            }
        }
        if ((i0_11 + 1u) != 9) {
            i0_11 = i0_11 + 1u;
        } else {
            break;
        }
    }
}

void sScenario::evEventFinish() {
    unsigned int i0_11 = 0;
    unsigned int i1_9;
    for (;;) {
        u32 v1_8 = mArray[i0_11].mLength;
        if (v1_8 != 0) {
            i1_9 = 0;
            for (;;) {
                MtObject* t0 = mArray[i0_11].mpArray[i1_9];
                if (t0 != nullptr) {
                    if (static_cast<cScenario*>(t0)->checkStatus(64u)) {
                        static_cast<cScenario*>(t0)->kill();
                    }
                }
                if (v1_8 != (i1_9 + 1u)) {
                    i1_9 = i1_9 + 1u;
                } else {
                    break;
                }
            }
        }
        if ((i0_11 + 1u) != 9) {
            i0_11 = i0_11 + 1u;
        } else {
            break;
        }
    }
}

cScenario* sScenario::getScenario(u32 type, u32 no) {
    if (sScenario::getInstance()->mAccessList[type] != nullptr) {
        if (no < sScenario::getInstance()->mAccessList[type]->mArray.mLength) {
            return static_cast<cScenario*>(sScenario::getInstance()->mAccessList[type]->mArray.mpArray[no]);
        }
    }
    return nullptr;
}

cScenario* SCE_AH_LIST::getScenario(u32 no) {
    if (no < mArray.mLength) {
        return static_cast<cScenario*>(mArray.mpArray[no]);
    } else {
        return nullptr;
    }
}

void sScenario::createSystemMsg(u32 textNo) {
    if (mpGUISystemMsg != nullptr) {
        if (mpGUISystemMsg != static_cast<sGUIExt*>(sGUI::getInstance())->mpSingletonMenu) {
            mpGUISystemMsg->kill();
        } else {
            static_cast<sGUIExt*>(sGUI::getInstance())->killSingletonMenu();
        }
        mpGUISystemMsg = nullptr;
    }
    cTalkMsgData* pMsgData = sGame::getInstance()->getExmineMsgData();
    if (pMsgData != nullptr) {
        pMsgData->setDispGrpSerialNo(textNo);
        if ((mpGUISystemMsg = static_cast<uGUISystemMsg*>(static_cast<sGUIExt*>(sGUI::getInstance())->newSingletonMenu(static_cast<const MtDTI*>(&uGUISystemMsg::DTI)))) == nullptr) {
            mpGUISystemMsg;
        } else {
            if (pMsgData->getDispPageNum() != 0) {
                for (unsigned int i0_3 = 0;;) {
                    if (pMsgData->getMessage() != nullptr) {
                        uGUISystemMsg* t0 = mpGUISystemMsg;
                        MT_CTSTR t1 = pMsgData->getMessage();
                        if (i0_3 != 0) {
                            t0->addPageInfo(t1);
                        } else {
                            t0->setText(t1, -1);
                        }
                    }
                    pMsgData->addDispPageNo();
                    if ((i0_3 + 1u) < pMsgData->getDispPageNum()) {
                        i0_3 += 1u;
                    } else {
                        break;
                    }
                }
            }
            mpGUISystemMsg->mSkipType = 0;
        }
    }
}

SCE_AH_LIST::~SCE_AH_LIST() {
}

void SCE_AH_LIST::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mArray", static_cast<MtObject*>(&mArray), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mFileName", &mFileName, 1u, 0u);
}

MtUI* SCE_AH_LIST::createUI(MtProperty& prop) {
    return this->MtObject::createUI(prop);
}

const MtDTI& sScenario::getDTI() const {
    return sScenario::DTI;
}

const MtDTI& SCE_AH_LIST::getDTI() const {
    return SCE_AH_LIST::DTI;
}

inline sScenario::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sScenario::MyDTI sScenario::DTI("sScenario", &::cSystem::DTI, 352ul, 0u, 0u);

inline SCE_AH_LIST::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

SCE_AH_LIST::MyDTI SCE_AH_LIST::DTI("SCE_AH_LIST", &::MtObject::DTI, 48ul, 0u, 0u);


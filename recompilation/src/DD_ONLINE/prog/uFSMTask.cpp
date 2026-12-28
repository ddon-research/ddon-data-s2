// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uFSMTask.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtFilePath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProfiler.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cAIFSM.h"
#include "../../XFramework/cArea.h"
#include "cFSMBase.h"
#include "cFSMCamEv.h"
#include "cFSMCore.h"
#include "cFSMEvent.h"
#include "cFSMOrder.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/rAIFSM.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sUnit.h"
#include "sUnitExt.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cFSMTaskCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cFSMTaskCtrl::MyDTI cFSMTaskCtrl::DTI("cFSMTaskCtrl", &::MtObject::DTI, 56ul, 0u, 0u);

inline uFSMTask::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uFSMTask::MyDTI uFSMTask::DTI("uFSMTask", &::cUnit::DTI, 88ul, 0u, 0u);

MtObject* cFSMTaskCtrl::MyDTI::newInstance() const {
    return new (16u) cFSMTaskCtrl;
}

void* cFSMTaskCtrl::operator new(size_t sz, u32 align) {
    return cFSMTaskCtrl::getAllocator()->memAlloc(sz, align, cFSMTaskCtrl::DTI.getID());
}

uFSMTask* cFSMTaskCtrl::getFSMTask(MT_CTSTR name) const {
    const u32 size = mFSMTaskList.size();
    for (u32 i = 0; i < size; i++) {
        if (mFSMTaskList[i] == nullptr) {
            continue;
        }
        uFSMTask* pTask = static_cast<uFSMTask*>(mFSMTaskList[i]);
        if (!pTask->isEnable()) {
            continue;
        }
        if (pTask->getFSMCore() == nullptr) {
            continue;
        }
        MtString fsmName(pTask->getFSMName());
        if (fsmName.compare(name) == 0) {
            return pTask;
        }
    }
    return nullptr;
}

uFSMTask* cFSMTaskCtrl::getFSMTask(u32 no) const {
    if (no < mFSMTaskList.mLength) {
        return static_cast<uFSMTask*>(mFSMTaskList.mpArray[no]);
    } else {
        return nullptr;
    }
}

bool cFSMTaskCtrl::addFSMTaskOrderFromName(MT_CTSTR filePath, u32 starter) {
    if (filePath == nullptr) {
        return false;
    }
    if (mpStage == nullptr) {
        return false;
    }
    MT_CTSTR fileName = MtFilePath(filePath).getFileName();
    if (getFSMTask(fileName) != nullptr) {
        return false;
    }
    uFSMTask* pTask = createFSMTask();
    cFSMOrder* pOrder = new (16u) cFSMOrder;
    pOrder->setOwner(pTask);
    if (!pOrder->setupFSM(filePath)) {
        delete pOrder;
        return false;
    }
    pOrder->setAHStarter(starter);
    pTask->setFSMOrder(pOrder, 0);
    return true;
}

uFSMTask* cFSMTaskCtrl::createFSMTask() {
    uFSMTask* t1 = new (16) uFSMTask();
    mFSMTaskList.add(t1);
    sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(sUnitExt::ML_PREPROCESS), t1, sUnitExt::GPT_PREPROCESS);
    return t1;
}

bool cFSMTaskCtrl::addFSMTaskEventFromName(MT_CTSTR filePath) {
    if (filePath == nullptr) {
        return false;
    }
    if (mpStage == nullptr) {
        return false;
    }
    MT_CTSTR fileName = MtFilePath(filePath).getFileName();
    if (getFSMTask(fileName) != nullptr) {
        return false;
    }
    uFSMTask* pTask = createFSMTask();
    cFSMOrder* pOrder = new (16u) cFSMEvent;
    pOrder->setOwner(pTask);
    pOrder->setupFSM(filePath);
    pOrder->setAHStarter(0);
    pTask->setFSMOrder(pOrder, uFSMTask::TYPE_EVENT);
    return true;
}

bool cFSMTaskCtrl::addFSMTaskCamEvFromName(MT_CTSTR filePath) {
    if (filePath == nullptr) {
        return false;
    }
    if (mpStage == nullptr) {
        return false;
    }
    MT_CTSTR fileName = MtFilePath(filePath).getFileName();
    if (getFSMTask(fileName) != nullptr) {
        return false;
    }
    uFSMTask* pTask = createFSMTask();
    cFSMCore* pOrder = new (16u) cFSMCamEv;
    pOrder->setOwner(pTask);
    pOrder->setupFSM(filePath);
    pTask->setFSMOrder(pOrder, uFSMTask::TYPE_EVENT);
    return true;
}

cFSMTaskCtrl::cFSMTaskCtrl() {
    mIsStopFSM = false;
    mIsStopFSM_mix = false;
    mpStage = nullptr;
}

cFSMTaskCtrl::~cFSMTaskCtrl() {
    deleteAllFSMTask();
}

void cFSMTaskCtrl::move() {
    if (mpStage == nullptr) {
        return;
    }
    u32 size = mFSMTaskList.size();
    for (u32 i = 0; i < size; i++) {
        uFSMTask* pTask = static_cast<uFSMTask*>(mFSMTaskList[i]);
        if (pTask == nullptr) {
            continue;
        }
        if (!pTask->isEnable()) {
            mFSMTaskList.erase(pTask);
            size--;
            i--;
            continue;
        }
        cFSMCore* pCore = pTask->getFSMCore();
        if (pCore == nullptr) {
            pTask->kill();
            continue;
        }
        if (!pCore->isEnable()) {
            pTask->kill();
            continue;
        }
        cUnit* pOwner = static_cast<cUnit*>(pCore->getOwner());
        if (pOwner != nullptr && !pOwner->isEnable()) {
            pTask->kill();
        }
    }
    bool isStop = false;
    if (mIsStopFSM) {
        isStop = true;
    }
    mIsStopFSM_mix = isStop;
}

MtObject* uFSMTask::MyDTI::newInstance() const {
    return new (16u) uFSMTask;
}

void uFSMTask::forcedTermination() {
    if (mpCore == nullptr) {
        return;
    }
    mpCore->mIsEnable = false;
}

MT_CTSTR uFSMTask::getFSMName() {
    cFSMCore* t0 = getFSMCore();
    if (t0 != nullptr) {
        if (t0->mFSM.getResource(0u) != nullptr) {
            return t0->mFSM.getResource(0u)->getName();
        } else {
            return "";
        }
    } else {
        return "_NO ORDER_";
    }
}

uFSMTask::~uFSMTask() {
    if (mpCore == nullptr) {
        return;
    }
    delete mpCore;
    mpCore = nullptr;
}

MT_CTSTR uFSMTask::getName() {
    if (mpCore != nullptr) {
        MT_CTSTR filePath = mpCore->getFSMName();
        if (filePath != nullptr) {
            s32 i = 0;
            s32 p = 0;
            while (filePath[i] != '\0') {
                if (filePath[i] == '\\') {
                    p = i + 1;
                }
                ++i;
            }
            return &filePath[p];
        }
    }
    return cUnit::getName();
}

void uFSMTask::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpCore", reinterpret_cast<MtObject* *>(&mpCore), 0u, 0u);
    this->cUnit::createProperty(s);
}

void uFSMTask::move() {
    aStage* t0 = static_cast<sAreaExt*>(sArea::getInstance())->getCurrentStage();
    if (t0 != nullptr) {
        if (t0->isInit()) {
            if (mpCore != nullptr) {
                MtObject* v0_3 = mpCore->getOwner();
                const MtDTI& t1 = v0_3->getDTI();
                MT_CTSTR v0_1 = cUnit::DTI.mName;
                for (const MtDTI* v0_0 = &t1;;) {
                    if (v0_1 != v0_0->mName) {
                        if (v0_0->mpParent != nullptr) {
                            v0_0 = v0_0->mpParent;
                        } else {
                            break;
                        }
                    } else {
                        if (v0_3 == nullptr) {
                            break;
                        } else {
                            cUnit* pOwner = static_cast<cUnit*>(v0_3);
                            if (pOwner->isEnable()) {
                                break;
                            } else {
                                if (mpCore != nullptr) {
                                    delete mpCore;
                                    mpCore = nullptr;
                                }
                                return;
                            }
                        }
                    }
                }
                if (mpCore != nullptr) {
                    if (mpCore->isEnable()) {
                        mpCore->move();
                        return;
                    }
                }
            }
        }
    }
}

const MtDTI& uFSMTask::getDTI() const {
    return uFSMTask::DTI;
}

const MtDTI& cFSMTaskCtrl::getDTI() const {
    return cFSMTaskCtrl::DTI;
}


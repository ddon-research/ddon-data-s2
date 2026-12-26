// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include <ymath.h>
#include "cQuestUnitManager.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cOmControl.h"
#include "../../XFramework/cResource.h"
#include "cSetInfoCoord.h"
#include "cSetInfoNpc.h"
#include "cSetInfoOm.h"
#include "../../XFramework/cUnit.h"
#include "cpLayout.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "nQuest.h"
#include "../../generated/shared/nSound.constants.h"
#include "rOmParam.h"
#include "rQuestList.h"
#include "sContextManager.h"
#include "sControlManager.h"
#include "sGame.h"
#include "sNpcManager.h"
#include "sOmManager.h"
#include "sQuestManagerExt.h"
#include "sSetManager.h"
#include "sWorldOffset.h"
#include "uControl.h"
#include "uControlNpc.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cQuestUnitGroup::getDTI() const {
    return cQuestUnitGroup::DTI;
}

cQuestUnitGroup::~cQuestUnitGroup() {
    release();
}

void cQuestUnitGroup::move() {
    if (mpGroup == nullptr) {
        return;
    }
    for (u32 i = 0; i < mCtrlListOm.length(); i++) {
        cOmControl* pOm = mCtrlListOm[i];
        if (pOm != nullptr && !pOm->isEnableCtrl()) {
            mCtrlListOm.erase(pOm);
            i--;
        }
    }
    for (u32 i = 0; i < mCtrlListNpc.length(); i++) {
        uControlNpc* pNpc = mCtrlListNpc[i];
        if (pNpc != nullptr && !pNpc->isEnable()) {
            mCtrlListNpc.erase(pNpc);
            i--;
        }
    }
    for (u32 i = 0; i < mpGroup->mQusetSet.length(); i++) {
        cQuestSet* pSet = mpGroup->mQusetSet[i];
        if (pSet == nullptr) {
            continue;
        }
        if (pSet->mpSetInfo == nullptr) {
            continue;
        }
        switch (pSet->mKind) {
        case nLayout::U_OM:
            updateOm(pSet, i);
            break;
        case nLayout::U_NPC:
            updateNpc(pSet, i);
            break;
        }
    }
}

void cQuestUnitGroup::release() {
    if (mpGroup != nullptr) {
        if (mCtrlListOm.mLength != 0) {
            for (unsigned int i0_3 = 0;;) {
                MtObject* t0 = mCtrlListOm.getBuffer()[static_cast<int>(i0_3)];
                if (t0 != nullptr) {
                    if (static_cast<cOmControl*>(t0)->isEnableCtrl()) {
                        sOmManager::getInstance()->releaseOmCtrl(static_cast<cOmControl*>(t0));
                    }
                }
                mCtrlListOm.getBuffer()[static_cast<int>(i0_3)] = nullptr;
                if ((i0_3 + 1u) < mCtrlListOm.mLength) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mCtrlListNpc.mLength != 0) {
            u32 v3_0 = mCtrlListNpc.mLength;
            unsigned int i3_3 = 0;
            u32 v4_0;
            MtObject* * v4_1;
            for (;;) {
                if (mCtrlListNpc.getBuffer()[static_cast<int>(i3_3)] == nullptr) {
                    v4_0 = v3_0;
                } else {
                    if (!static_cast<uControlNpc*>(mCtrlListNpc.getBuffer()[static_cast<int>(i3_3)])->isEnable()) {
                        v4_0 = v3_0;
                    } else {
                        sControlManager::getInstance()->releaseUnit(static_cast<uControl*>(mCtrlListNpc.getBuffer()[static_cast<int>(i3_3)]));
                        v4_0 = mCtrlListNpc.mLength;
                    }
                }
                v4_1 = mCtrlListNpc.getBuffer();
                v4_1[static_cast<int>(i3_3)] = nullptr;
                if ((i3_3 + 1u) < v4_0) {
                    v3_0 = v4_0;
                    i3_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mCtrlListOm.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCtrlListOm.mpArray));
        }
        mCtrlListOm.mpArray = nullptr;
        mCtrlListOm.mBufsiz = 0;
        mCtrlListOm.mLength = 0;
        if (mCtrlListNpc.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mCtrlListNpc.mpArray));
        }
        mCtrlListNpc.mpArray = nullptr;
        mCtrlListNpc.mBufsiz = 0;
        mCtrlListNpc.mLength = 0;
    }
}

void cQuestUnitGroup::updateOm(cQuestSet* pSet, u32 idx) {
    if (mpGroup == nullptr) {
        return;
    }
    u32 uniqueId = nLayout::createUniqueIDQuestSet(mQuestId, sGame::getInstance()->getStageNo(), mpGroup->mGroupNo, pSet->mUnitNo);
    cOmControl* pOm = sOmManager::getInstance()->getOmCtrl(uniqueId);
    if (mpGroup->getEraseCondition() != 0 && !sQuestManagerExt::getInstance()->isQuestLayoutFlag(mpGroup->getEraseCondition(), nQuest::QUEST_ID(mQuestId))) {
        if (pOm != nullptr) {
            sOmManager::getInstance()->releaseOmCtrl(pOm);
            mCtrlListOm.erase(pOm);
        }
        return;
    }
    if (mpGroup->getCondition() == 0 || sQuestManagerExt::getInstance()->isQuestLayoutFlag(mpGroup->getCondition(), nQuest::QUEST_ID(mQuestId))) {
        if (pOm == nullptr) {
            pOm = createOm(pSet);
            if (pOm != nullptr) {
                mCtrlListOm.add(pOm);
            }
        }
    }
}

void cQuestUnitGroup::updateNpc(cQuestSet* pSet, u32 idx) {
    if (mpGroup == nullptr) {
        return;
    }
    u32 uniqueId = nLayout::createUniqueIDQuestSet(mQuestId, sGame::getInstance()->getStageNo(), mpGroup->mGroupNo, pSet->mUnitNo);
    uControlNpc* pNpc = static_cast<uControlNpc*>(sControlManager::getInstance()->getUnitFromUniqueId(uniqueId));
    if (mpGroup->getEraseCondition() != 0 && !sQuestManagerExt::getInstance()->isQuestLayoutFlag(mpGroup->getEraseCondition(), nQuest::QUEST_ID(mQuestId))) {
        if (pNpc != nullptr) {
            sControlManager::getInstance()->releaseUnit(pNpc);
            mCtrlListNpc.erase(pNpc);
        }
        return;
    }
    if (mpGroup->getCondition() == 0 || sQuestManagerExt::getInstance()->isQuestLayoutFlag(mpGroup->getCondition(), nQuest::QUEST_ID(mQuestId))) {
        if (pNpc == nullptr) {
            pNpc = createNpc(pSet);
            if (pNpc != nullptr) {
                mCtrlListNpc.add(pNpc);
            }
        }
    }
}

__attribute__((weak)) cOmControl* cQuestUnitGroup::createOm(cQuestSet* pSet) {
    DDON_STUB("cQuestUnitGroup::createOm")
    return nullptr;
}

__attribute__((weak)) uControlNpc* cQuestUnitGroup::createNpc(cQuestSet* pSet) {
    DDON_STUB("cQuestUnitGroup::createNpc")
    return nullptr;
}

inline cQuestUnitGroup::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestUnitGroup::MyDTI cQuestUnitGroup::DTI("cQuestUnitGroup", &::MtObject::DTI, 88ul, 0u, 0u);

MtObject* cQuestUnitGroup::MyDTI::newInstance() const {
    return new (16u) cQuestUnitGroup;
}

const MtDTI& cQuestUnitManager::getDTI() const {
    return cQuestUnitManager::DTI;
}

void* cQuestUnitManager::operator new(size_t sz, u32 align) {
    return cQuestUnitManager::getAllocator()->memAlloc(sz, align, cQuestUnitManager::DTI.getID());
}

cQuestUnitManager::cQuestUnitManager() : mQuestId(0u), mStageNo(-1), mpQuestList(static_cast<rQuestList*>(nullptr)) {
}

cQuestUnitManager::~cQuestUnitManager() {
    release();
}

void cQuestUnitManager::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mQuestId", &mQuestId, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mStageNo", &mStageNo, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mpQuestList", "resource", static_cast<void*>(&mpQuestList), 0u, 0u);
}

__attribute__((weak)) void cQuestUnitManager::init(u32 questId, s32 stageNo, rQuestList* pRes) {
    DDON_STUB("cQuestUnitManager::init")
    /* stub */
}

void cQuestUnitManager::move() {
    u32 i = 0;
    if (mGroupList.mLength != 0) {
        do {
            if (mGroupList.getBuffer()[static_cast<int>(i)] != nullptr) {
                static_cast<cQuestUnitGroup*>(mGroupList.getBuffer()[static_cast<int>(i)])->move();
            }
            i += 1u;
        } while (i < mGroupList.mLength);
    }
}

void cQuestUnitManager::release() {
    mQuestId = 0;
    mStageNo = 0;
    for (u32 i = 0; i < mGroupList.length(); i++) {
        cQuestUnitGroup* group = mGroupList[i];
        if (group != nullptr) {
            group->release();
        }
    }
    mGroupList.deleteAll(true);
    if (mpQuestList != nullptr) {
        mpQuestList->release();
        mpQuestList = nullptr;
    }
}

inline cQuestUnitManager::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cQuestUnitManager::MyDTI cQuestUnitManager::DTI("cQuestUnitManager", &::MtObject::DTI, 56ul, 0u, 0u);

MtObject* cQuestUnitManager::MyDTI::newInstance() const {
    return new (16u) cQuestUnitManager;
}

template MtTypedArray<cOmControl>::~MtTypedArray();

template MtTypedArray<cQuestUnitGroup>::~MtTypedArray();

template MtTypedArray<uControlNpc>::~MtTypedArray();


// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <system_error>
#include "cSplitBase.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "cLayoutSet.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rArchiveListArray.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sMain.h"
#include "sSetManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cSplitBase::MyDTI::newInstance() const {
    return new (16u) cSplitBase;
}

void cSplitBase::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mStatus", &mStatus, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "M(z)", &mIdZ, 1u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "N(x)", &mIdX, 1u, 0u);
}

MtObject* cSplitLot::MyDTI::newInstance() const {
    return new (16u) cSplitLot;
}

void* cSplitLot::operator new(size_t sz, u32 align) {
    return cSplitLot::getAllocator()->memAlloc(sz, align, cSplitLot::DTI.getID());
}

cSplitLot::cSplitLot() {
    mEraseTimer = 1.0f;
}

cSplitLot::~cSplitLot() {
    mLotSet.kill();
    if (getX() != 0) {
        if (getZ() != 0) {
            sSetManager::getInstance()->releaseSplitUnitSet(rLayout::TYPE_ENEMY, static_cast<u32>(getX()), static_cast<u32>(getZ()));
            sSetManager::getInstance()->releaseSplitUnitSet(rLayout::TYPE_NPC, static_cast<u32>(getX()), static_cast<u32>(getZ()));
            sSetManager::getInstance()->releaseSplitUnitSet(rLayout::TYPE_SCR, static_cast<u32>(getX()), static_cast<u32>(getZ()));
            sSetManager::getInstance()->releaseSplitUnitSet(rLayout::TYPE_PLAN, static_cast<u32>(getX()), static_cast<u32>(getZ()));
            sSetManager::getInstance()->releaseSplitUnitSet(rLayout::TYPE_TARGET, static_cast<u32>(getX()), static_cast<u32>(getZ()));
        }
    }
    if (!static_cast<sAreaExt*>(sArea::getInstance())->isPartsStage()) {
        return;
    }
    sSetManager::getInstance()->releaseSplitPartsSet(rLayout::TYPE_SCR, static_cast<u32>(getZ()));
    sSetManager::getInstance()->releaseSplitPartsSet(rLayout::TYPE_PLAN, static_cast<u32>(getZ()));
    sSetManager::getInstance()->releaseSplitPartsSet(rLayout::TYPE_ENEMY, static_cast<u32>(getZ()));
}

void cSplitLot::createProperty(MtPropertyList& s) {
    this->cSplitBase::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "LotSet(XSI)", static_cast<MtObject*>(&mLotSet), 0u, 0u);
}

void cSplitLot::eraseWait() {
    mEraseTimer = mEraseTimer + (sMain::getInstance()->mDeltaTime * -0.2f);
    if (0.0f >= mEraseTimer) {
        mStatus = 6;
    }
}

void cSplitLot::updatePtr() {
    mLotSet.update();
}

void cSplitLot::eraseInsListUnit() {
}

void cSplitLot::setLotResource() {
    if (mStatus == STATUS_USAGE) {
        if (static_cast<sAreaExt*>(sArea::getInstance())->isStage()) {
            MT_CHAR path[1024];
            s32 stageNo = static_cast<aStage*>(sArea::getInstance()->mpArea[2])->mTrueStageNo;
            cLayoutSet* t0 = &mLotSet;
            sprintf(path, "scr\\st%04d\\etc\\st%04d_%02dm%02dn_s00", stageNo, stageNo, mIdZ, mIdX);
            t0->init(path, true);
        }
        setStatus(STATUS_COMPLETE);
    }
}

bool cSplitLot::updateLotSbcResourceUsage() {
    if (mStatus == 1) {
        mStatus = 2;
        return true;
    } else {
        return false;
    }
}

MtObject* cSplitArc::MyDTI::newInstance() const {
    return new (16u) cSplitArc;
}

void* cSplitArc::operator new(size_t sz, u32 align) {
    return cSplitArc::getAllocator()->memAlloc(sz, align, cSplitArc::DTI.getID());
}

cSplitArc::cSplitArc() {
    mArcTicket = sArchiveManager::INVALID_TICKET;
    mFno = 0xFF;
}

cSplitArc::~cSplitArc() {
    if (mArcTicket == (sArchiveManager::INVALID_TICKET)) {
        return;
    }
    sArchiveManager::getInstance()->returnTicket(mArcTicket);
}

bool cSplitArc::setArcTicket(s32 stageNo, s32 x, s32 z, MT_CTSTR parts, s32 areaNo) {
    if (stageNo < 0) {
        return false;
    }
    setXZ(x, z);
    MT_CHAR path[64];
    mArcTicket = sArchiveManager::getInstance()->IssueTicket();
    if (x >= 0 && z >= 0) {
        snprintf(path, sizeof(path), "st%04d_%02dm%02dn", stageNo, z, x);
        sArchiveManager::getInstance()->addTagEx(mArcTicket, rArchiveListArray::convTagId(path));
    }
    if (parts != nullptr && areaNo >= 0) {
        snprintf(path, sizeof(path), "%s_%02d", parts, areaNo);
        sArchiveManager::getInstance()->addTagEx(mArcTicket, rArchiveListArray::convTagId(path));
    }
    sArchiveManager::getInstance()->attestationTicket(mArcTicket);
    return true;
}

const MtDTI& cSplitBase::getDTI() const {
    return cSplitBase::DTI;
}

const MtDTI& cSplitLot::getDTI() const {
    return cSplitLot::DTI;
}

const MtDTI& cSplitArc::getDTI() const {
    return cSplitArc::DTI;
}

inline cSplitBase::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSplitBase::MyDTI cSplitBase::DTI("cSplitBase", &::MtObject::DTI, 24ul, 0u, 0u);

inline cSplitLot::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSplitLot::MyDTI cSplitLot::DTI("cSplitLot", &::cSplitBase::DTI, 168ul, 0u, 0u);

inline cSplitArc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSplitArc::MyDTI cSplitArc::DTI("cSplitArc", &::cSplitBase::DTI, 40ul, 0u, 0u);


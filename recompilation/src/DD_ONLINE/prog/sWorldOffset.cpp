// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "sWorldOffset.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "../../XFramework/cSystem.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nNetMsgData.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sGUI.h"
#include "sGUIExt.h"
#include "../../XFramework/sMain.h"
#include "sPlayerManager.h"
#include "sSoundManager.h"
#include "../../XFramework/uCoord.h"
#include "uHuman.h"
#include "uPlayer.h"
#include "uStageField.h"
#include "uStageJoint.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& sWorldOffset::getDTI() const {
    return sWorldOffset::DTI;
}

void* sWorldOffset::operator new(size_t sz, u32 align) {
    return sWorldOffset::getAllocator()->memAlloc(sz, align, sWorldOffset::DTI.getID());
}

sWorldOffset::sWorldOffset() {
    mpInstance = this;
    clear();
}

sWorldOffset::~sWorldOffset() {
    sWorldOffset::mpInstance = nullptr;
}

void sWorldOffset::createProperty(MtPropertyList& s) {
}

__attribute__((weak)) void sWorldOffset::move() {
    DDON_STUB("sWorldOffset::move")
    /* stub */
}

void sWorldOffset::Init(const MtVector3& targetPos) {
    mIdX = -1;
    mIdZ = -1;
    mWorldOffset = MtVector3::Zero;
    mWorldAbsoluteOffset = MtVector3::Zero;
}

void sWorldOffset::clear() {
    mRno = 0;
    mIdZ = -1;
    mIdX = -1;
    mEnabelWorldOffset = false;
    mStatus = 1;
    mWorldOffset = MtVector3::Zero;
    mWorldAbsoluteOffset = MtVector3::Zero;
    mUpdate = false;
}

void sWorldOffset::InitEdit(const MtVector3& targetPos) {
    f32 startX = 300000.0f;
    f32 startZ = 500000.0f;
    f32 lengthX = 10000.0f;
    f32 lengthZ = 10000.0f;
    s32 nowX = (s32)((targetPos.x + startX) / lengthX);
    s32 nowZ = (s32)((targetPos.z + startZ) / lengthZ);
    MtVector3 offset(startX - (f32)nowX * lengthX, 0.0f, startZ - (f32)nowZ * lengthZ);
    mWorldOffset = offset;
    mWorldAbsoluteOffset = offset;
    mIdX = nowX;
    mIdZ = nowZ;
    mEnabelWorldOffset = true;
    sMain::getInstance()->applyWorldOffset(MtVector3(offset), MtVector3(offset));
    mStatus = 2;
}

void sWorldOffset::clearEdit() {
    const f32 t0 = MtVector3::Zero.x;
    const f32 t1 = MtVector3::Zero.y;
    const f32 t2 = MtVector3::Zero.z;
    mWorldOffset.x = t0 - mWorldAbsoluteOffset.x;
    mWorldOffset.y = t1 - mWorldAbsoluteOffset.y;
    mWorldOffset.z = t2 - mWorldAbsoluteOffset.z;
    mWorldOffset.pad_ = 0.0f;
    mWorldAbsoluteOffset.x = mWorldAbsoluteOffset.x + (t0 - mWorldAbsoluteOffset.x);
    mWorldAbsoluteOffset.y = mWorldAbsoluteOffset.y + (t1 - mWorldAbsoluteOffset.y);
    mWorldAbsoluteOffset.z = mWorldAbsoluteOffset.z + (t2 - mWorldAbsoluteOffset.z);
    mEnabelWorldOffset = false;
    mStatus = 1;
}

MtVector3 sWorldOffset::getRealPos(const MtVector3& worldPos) const {
    MtVector3 realPos = worldPos;
    if (this->isWorldOffset()) {
        realPos -= this->mWorldAbsoluteOffset;
    }
    return realPos;
}

nNetMsgData::stNetPos sWorldOffset::getRealNetPos(const MtVector3& worldPos) const {
    nNetMsgData::stNetPos realPos;
    const f32 t0 = worldPos.x;
    realPos.x = static_cast<double>(t0);
    const f32 t1 = worldPos.y;
    realPos.y = t1;
    const f32 t2 = worldPos.z;
    realPos.z = static_cast<double>(t2);
    if (isWorldOffset()) {
        realPos.x = static_cast<double>(t0) - static_cast<double>(mWorldAbsoluteOffset.x);
        realPos.y = t1 - mWorldAbsoluteOffset.y;
        realPos.z = static_cast<double>(t2) - static_cast<double>(mWorldAbsoluteOffset.z);
    }
    return realPos;
}

MtVector3 sWorldOffset::getRealOffset(s32 splitN, s32 splitM) {
    MtVector3 offset;
    offset.x = MtVector3::Zero.x;
    offset.y = MtVector3::Zero.y;
    offset.z = MtVector3::Zero.z;
    offset.pad_ = 0.0f;
    if (sArea::getInstance()->mpArea[2] != nullptr) {
        if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageJointCtrl() != nullptr) {
            offset.x = static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageJointCtrl()->mSplitData.mStartPosX + (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageJointCtrl()->mSplitData.mLengthX * static_cast<float>(splitN));
            offset.z = static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageJointCtrl()->mSplitData.mStartPosZ + (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageJointCtrl()->mSplitData.mLengthZ * static_cast<float>(splitM));
        } else {
            if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageFieldCtrl() != nullptr) {
                offset.x = static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageFieldCtrl()->mSplitData.mStartPosX + (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageFieldCtrl()->mSplitData.mLengthX * static_cast<float>(splitN));
                offset.z = static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageFieldCtrl()->mSplitData.mStartPosZ + (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageFieldCtrl()->mSplitData.mLengthZ * static_cast<float>(splitM));
            }
        }
    }
    return offset;
}

MtVector3 sWorldOffset::getOffsetPos(const MtVector3& RealPos) const {
    MtVector3 world_pos = RealPos;
    if (this->isWorldOffset()) {
        world_pos += this->mWorldAbsoluteOffset;
    }
    return world_pos;
}

MtVector3 sWorldOffset::getOffsetNetPos(const nNetMsgData::stNetPos& RealPos) const {
    MtVector3 world_pos;
    world_pos.pad_ = 0.0f;
    if (isWorldOffset()) {
        world_pos.x = static_cast<float>(RealPos.x + static_cast<double>(mWorldAbsoluteOffset.x));
        world_pos.y = RealPos.y + mWorldAbsoluteOffset.y;
        world_pos.z = static_cast<float>(RealPos.z + static_cast<double>(mWorldAbsoluteOffset.z));
    } else {
        world_pos.x = static_cast<float>(RealPos.x);
        world_pos.y = RealPos.y;
        world_pos.z = static_cast<float>(RealPos.z);
    }
    return world_pos;
}

__attribute__((weak)) bool sWorldOffset::calcOffset(const MtVector3& targetPos) {
    DDON_STUB("sWorldOffset::calcOffset")
    return {};
}

__attribute__((weak)) bool sWorldOffset::calcOffsetEx(const MtVector3& targetPos) {
    DDON_STUB("sWorldOffset::calcOffsetEx")
    return {};
}

inline sWorldOffset::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

sWorldOffset::MyDTI sWorldOffset::DTI("sWorldOffset", &::cSystem::DTI, 96ul, 0u, 0u);

sWorldOffset* sWorldOffset::mpInstance;

MtObject* sWorldOffset::MyDTI::newInstance() const {
    return new (16u) sWorldOffset;
}


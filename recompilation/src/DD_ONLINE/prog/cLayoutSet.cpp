// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "cLayoutSet.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"
#include "aStage.h"
#include "../../XFramework/cArea.h"
#include "../../XFramework/cResource.h"
#include "cSetInfo.h"
#include "cSetInfoCoord.h"
#include "../../XFramework/cUnit.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "../../generated/shared/nSound.constants.h"
#include "rLayout.h"
#include "rLayoutGroupParam.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sFlag.h"
#include "sGame.h"
#include "sSetManager.h"
#include "uDDOModel.h"
#include "uStageField.h"
#include "uStageJoint.h"
#include "uStageParts.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cLayoutSet::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cLayoutSet::MyDTI cLayoutSet::DTI("cLayoutSet", &::MtObject::DTI, 136ul, 0u, 0u);

inline cLayoutSet::cUnitData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cLayoutSet::cUnitData::MyDTI cLayoutSet::cUnitData::DTI("cLayoutSet::cUnitData", &::MtObject::DTI, 56ul, 0u, 0u);

MtObject* cLayoutSet::MyDTI::newInstance() const {
    return new (16u) cLayoutSet;
}

cLayoutSet::cLayoutSet() {
    mUnitArray.setAutoDelete(false);
    mUnitDataArray.setAutoDelete(true);
    mpRsrc = nullptr;
    mIsRsrcUsage = false;
    mIsSetup = false;
    mAreaNo = -1;
    mIsNoSet = false;
    mAppearBit = 0;
    mAreaHitBit = 0;
    mSubGroupBit = 0;
    mpGroupParam = nullptr;
    mIsAutoSet = true;
    mIsAutoSetComplete = false;
    mIsDeleted = false;
    mUnitScrollSbcComplete = false;
    mUnitSetResourceComplete = false;
    mIsBlocking = true;
}

cLayoutSet::~cLayoutSet() {
    kill();
}

void cLayoutSet::kill() {
    finish();
    if (isUseUnitData()) {
        if (mUnitDataArray.mLength != 0) {
            u32 v0_0 = mUnitDataArray.mLength;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (mUnitDataArray.mpArray[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    delete mUnitDataArray.mpArray[i0_3];
                    v1_0 = mUnitDataArray.mLength;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
        if (mUnitDataArray.mpArray != nullptr) {
            MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mUnitDataArray.mpArray));
        }
        mUnitDataArray.mpArray = nullptr;
        mUnitDataArray.mBufsiz = 0;
        mUnitDataArray.mLength = 0;
    }
    if (mpRsrc != nullptr) {
        mpRsrc->release();
        mpRsrc = nullptr;
    }
    mUnitSetResourceComplete = false;
    mUnitScrollSbcComplete = false;
}

void cLayoutSet::init(MT_CTSTR path, bool isBlocking) {
    if (mpRsrc != nullptr) {
        mpRsrc->release();
        mpRsrc = nullptr;
    }
    u32 mode = 129;
    mpRsrc = static_cast<rLayout*>(sArchiveManager::getInstance()->createRes(rLayout::DTI, path, mode, false));
    if (mpRsrc != nullptr && !mIsRsrcUsage) {
        if (mpRsrc->isUsage()) {
            getUnitArray().resize(mpRsrc->getSetInfoNum());
            if (isUseUnitData()) {
                mUnitDataArray.deleteAll(true);
                for (u32 i = 0; i < mpRsrc->getSetInfoNum(); i++) {
                    cUnitData* pUnitData = new (16u) cUnitData();
                    mUnitDataArray.add(pUnitData);
                }
            }
            mIsRsrcUsage = true;
            mUnitSetResourceComplete = false;
            mUnitScrollSbcComplete = false;
            setup();
        }
    } else {
        mUnitSetResourceComplete = true;
        mUnitScrollSbcComplete = true;
    }
    mIsBlocking = isBlocking;
    mIsRsrcUsage = false;
    mIsAutoSetComplete = false;
}

void cLayoutSet::update() {
    if (mIsNoSet) {
        return;
    }
    if (mpRsrc != nullptr && !mIsRsrcUsage) {
        if (!mpRsrc->isUsage()) {
            return;
        }
        getUnitArray().resize(mpRsrc->getSetInfoNum());
        if (isUseUnitData()) {
            mUnitDataArray.deleteAll(true);
            for (u32 i = 0; i < mpRsrc->getSetInfoNum(); i++) {
                cUnitData* pUnitData = new (16u) cUnitData();
                mUnitDataArray.add(pUnitData);
            }
        }
        mIsRsrcUsage = true;
    }
    if (mIsRsrcUsage) {
        if (mpRsrc != nullptr) {
            if (!mIsSetup) {
                setup();
            }
            if (isUseUnitData()) {
                for (u32 i = 0; i < mUnitDataArray.length(); i++) {
                    mUnitDataArray[i]->update();
                }
            }
            move();
            mAreaHitBit = 0;
        }
        updateUnitPtrArray(false);
    }
}

void cLayoutSet::setup() {
    mIsSetup = true;
}

__attribute__((weak)) void cLayoutSet::move() {
    DDON_STUB("cLayoutSet::move")
    /* stub */
}

bool cLayoutSet::isUnitDataEmpty(u32 no) {
    if (isUseUnitData()) {
        return static_cast<cUnitData*>(mUnitDataArray.getBuffer()[static_cast<int>(no)])->mState == STATE_EMPTY;
    } else {
        return true;
    }
}

void cLayoutSet::moveSetUnit() {
    if (mpRsrc != nullptr) {
        if (mpRsrc->isUsage()) {
            if (canSetUnit()) {
                if (mUnitArray.mLength != 0) {
                    for (unsigned int i0_3 = 0;;) {
                        if (mUnitArray.mpArray[i0_3] == nullptr) {
                            if (isUseUnitData()) {
                                if (static_cast<cUnitData*>(mUnitDataArray.getBuffer()[static_cast<int>(i0_3)])->mState == STATE_EMPTY) {
                                    rLayout::SetInfo* t0 = mpRsrc->getSetInfo(i0_3);
                                    if (t0 != nullptr) {
                                        if (t0->mpInfo != nullptr) {
                                            if (static_cast<cSetInfoCoord*>(t0->mpInfo)->getAreaHitNo() > -1) {
                                                if (((getAreaHitBit() >> (static_cast<cSetInfoCoord*>(t0->mpInfo)->getAreaHitNo() & 31)) & 1u) != 0) {
                                                    MtObject* t1 = setLayoutUnit(mpRsrc, i0_3, false, 2u);
                                                    mUnitArray.mpArray[i0_3] = t1;
                                                }
                                            } else {
                                                MtObject* t1 = setLayoutUnit(mpRsrc, i0_3, false, 2u);
                                                mUnitArray.mpArray[i0_3] = t1;
                                            }
                                            if (mUnitArray.mpArray[i0_3] != nullptr) {
                                                mIsDeleted = false;
                                            }
                                        }
                                    }
                                }
                            } else {
                                rLayout::SetInfo* t0 = mpRsrc->getSetInfo(i0_3);
                                if (t0 != nullptr) {
                                    if (t0->mpInfo != nullptr) {
                                        if (static_cast<cSetInfoCoord*>(t0->mpInfo)->getAreaHitNo() > -1) {
                                            if (((getAreaHitBit() >> (static_cast<cSetInfoCoord*>(t0->mpInfo)->getAreaHitNo() & 31)) & 1u) != 0) {
                                                MtObject* t1 = setLayoutUnit(mpRsrc, i0_3, false, 2u);
                                                mUnitArray.mpArray[i0_3] = t1;
                                            }
                                        } else {
                                            MtObject* t1 = setLayoutUnit(mpRsrc, i0_3, false, 2u);
                                            mUnitArray.mpArray[i0_3] = t1;
                                        }
                                        if (mUnitArray.mpArray[i0_3] != nullptr) {
                                            mIsDeleted = false;
                                        }
                                    }
                                }
                            }
                        }
                        if ((i0_3 + 1u) < mUnitArray.mLength) {
                            i0_3 += 1u;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
    }
}

void cLayoutSet::setRequest() {
    if (mIsNoSet) {
        return;
    }
    if (!mIsSetup) {
        return;
    }
    moveSetUnit();
}

__attribute__((weak)) bool cLayoutSet::canSetUnit() const {
    DDON_STUB("cLayoutSet::canSetUnit")
    return {};
}

bool cLayoutSet::isSplitSbc(s32 areaNo) {
    if (areaNo > -1) {
        if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageJointCtrl() != nullptr) {
            return static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageJointCtrl()->isSbc(areaNo);
        } else {
            if (static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageFieldCtrl() != nullptr) {
                return static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageFieldCtrl()->isSetup();
            } else {
                return true;
            }
        }
    } else {
        return true;
    }
}

bool cLayoutSet::isUpdateArea() {
    s32 old_area = mAreaNo;
    uStageJointCtrl* pjnt = static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStageJointCtrl();
    if (pjnt != nullptr) {
        s32 t0 = pjnt->getPlayerCurrentAreaNo();
        mAreaNo = t0;
        return old_area != t0;
    } else {
        uStagePartsCtrl* ppts = static_cast<aStage*>(sArea::getInstance()->mpArea[2])->getStagePartsCtrl();
        if (ppts != nullptr) {
            s32 t1 = ppts->getNowZ();
            mAreaNo = t1;
            return old_area != t1;
        } else {
            return false;
        }
    }
}

void cLayoutSet::updateUnitPtrArray(bool isErase) {
    u32 i = 0;
    cUnit* pUnit = nullptr;
    while (i < mUnitArray.length()) {
        pUnit = static_cast<cUnit*>(mUnitArray[i]);
        if (pUnit != nullptr) {
            nDDOUtility::updateUnitPtr<cUnit>(&pUnit);
            if (pUnit == nullptr) {
                mUnitArray[i] = nullptr;
                if (isUseUnitData()) {
                    if (mUnitDataArray[i]->isReserve()) {
                        sSetManager::getInstance()->reserveCancelUnitDataEnemy(
                            mUnitDataArray[i]->getUnitID(),
                            getLayoutID(),
                            mUnitDataArray[i]->getSetInfo()->mID);
                    }
                    mUnitDataArray.at(i)->empty();
                }
            }
        }
        if (isErase && mUnitArray[i] == nullptr) {
            mUnitArray.erase(i);
            continue;
        }
        i++;
    }
}

MtObject* cLayoutSet::getUnit(u32 id) {
    u32 i = 0;
    if (mUnitArray.mLength != 0) {
        do {
            uDDOModel* pCB = static_cast<uDDOModel*>(mUnitArray.mpArray[i]);
            if (pCB != nullptr) {
                if (id == static_cast<unsigned int>(pCB->getSetNo())) {
                    return pCB;
                }
            }
            i += 1u;
        } while (i < mUnitArray.mLength);
    }
    return nullptr;
}

bool cLayoutSet::isValid() const {
    if (mpRsrc != nullptr) {
        return (mpRsrc->mState & 16u) == 0;
    }
    if (mUnitArray.mLength == 0) {
        return false;
    }
    u32 i = 0;
    do {
        if (mUnitArray.mpArray[i] != nullptr) {
            return true;
        }
        i += 1u;
    } while (i < mUnitArray.mLength);
    return false;
}

MtObject* cLayoutSet::cUnitData::MyDTI::newInstance() const {
    return new (16u) cLayoutSet::cUnitData;
}

const MtDTI& cLayoutSet::getDTI() const {
    return cLayoutSet::DTI;
}

bool cLayoutSet::deleteAllUnit() {
    return true;
}

bool cLayoutSet::isUseUnitData() const {
    return true;
}

bool cLayoutSet::isLoadAreaChangeSet() const {
    return false;
}

MtObject* cLayoutSet::setLayoutUnit(rLayout* pLayout, u32 no, bool isFroceSet, u32 mode) {
    return nullptr;
}

const MtDTI& cLayoutSet::cUnitData::getDTI() const {
    return cLayoutSet::cUnitData::DTI;
}

template MtTypedArray<cLayoutSet::cUnitData>::~MtTypedArray();


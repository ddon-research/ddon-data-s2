// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "cPartsGroupList.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cAreaHit.h"
#include "../../XFramework/cResource.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "rLayout.h"
#include "rLayoutGroupParam.h"
#include "sArchiveManager.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "sSetManager.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cPartsGroupList::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cPartsGroupList::MyDTI cPartsGroupList::DTI("cPartsGroupList", &::MtObject::DTI, 96ul, 0u, 0u);

MtObject* cPartsGroupList::MyDTI::newInstance() const {
    return new (16u) cPartsGroupList;
}

void* cPartsGroupList::operator new(size_t sz, u32 align) {
    return cPartsGroupList::getAllocator()->memAlloc(sz, align, cPartsGroupList::DTI.getID());
}

cPartsGroupList::cPartsGroupList() : mPartsGroup(0), mAreaNo(0), mLotType(), mGroupTop(0), mOffset(MtVector3::Zero), mpGroupParamList(nullptr) {
}

cPartsGroupList::~cPartsGroupList() {
    if (mpGroupParamList != nullptr) {
        mpGroupParamList->release();
        mpGroupParamList = nullptr;
    }
    if (mGroupList.mLength != 0) {
        u32 v0_0 = mGroupList.mLength;
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            if (mGroupList.mpArray[i0_3] == nullptr) {
                v1_0 = v0_0;
            } else {
                delete mGroupList.mpArray[i0_3];
                v1_0 = mGroupList.mLength;
            }
            if ((i0_3 + 1u) < v1_0) {
                v0_0 = v1_0;
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    if (mGroupList.mpArray != nullptr) {
        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mGroupList.mpArray));
    }
    mGroupList.mpArray = nullptr;
    mGroupList.mBufsiz = 0;
    mGroupList.mLength = 0;
}

void cPartsGroupList::init(u32 partsGroup, u32 layerNo, u32 areaNo, rLayout::TYPE lotType) {
    u32 mode = 129;
    
    if (mpGroupParamList != nullptr) {
        mpGroupParamList->release();
        mpGroupParamList = nullptr;
    }
    mGroupList.deleteAll(true);
    
    mPartsGroup = partsGroup;
    mAreaNo = areaNo;
    mLotType = lotType;
    
    MT_CHAR path[64];
    snprintf(path, sizeof(path), "scr\\pd\\pd%03d\\etc\\pd%03d_%02d%s", partsGroup, partsGroup, areaNo, rLayout::typeKeyWord[lotType]);
    mpGroupParamList = static_cast<rLayoutGroupParamList*>(sArchiveManager::getInstance()->createRes(rLayoutGroupParamList::DTI, path, mode, false));
    
    if (mpGroupParamList != nullptr) {
        mGroupList.reserve(mpGroupParamList->getGroupParamNum());
    
        for (u32 i = 0; i < mpGroupParamList->getGroupParamNum(); i++) {
            cGroupParam* pParam = mpGroupParamList->getGroupParam(i);
            if (pParam == nullptr) {
                continue;
            }
    
            if (pParam->isLoadRandomOnly()) {
                if (!static_cast<sAreaExt*>(sArea::getInstance())->isRandomStage()) {
                    continue;
                }
            }
    
            cGroupParam* pNewParam = new (16u) cGroupParam();
            if (pNewParam == nullptr) {
                continue;
            }
            pNewParam->copy(*pParam);
    
            pNewParam->setGroup(pParam->getGroup() + mGroupTop);
            pNewParam->setPartsOffset(mOffset);
            pNewParam->setIsDisableSplit(false);
            pNewParam->mIsParts = 1;
            pNewParam->setAreaOffset(mOffset);
    
            sSetManager::getInstance()->addPartsGroup(pNewParam, lotType);
            mGroupList.add(pNewParam);
        }
    }
}

const MtDTI& cPartsGroupList::getDTI() const {
    return cPartsGroupList::DTI;
}

template MtTypedArray<cGroupParam>::~MtTypedArray();

template MtTypedArray<AreaHitShape>::~MtTypedArray();


// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rCraftRecipe.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/cResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* rCraftRecipe::cMaterialData::MyDTI::newInstance() const {
    return new (16u) rCraftRecipe::cMaterialData;
}

void* rCraftRecipe::cMaterialData::operator new(size_t sz, u32 align) {
    return rCraftRecipe::cMaterialData::getAllocator()->memAlloc(sz, align, rCraftRecipe::cMaterialData::DTI.getID());
}

rCraftRecipe::cMaterialData::cMaterialData() {
    mItemId = 0;
    mNum = 1;
    mIsSp = false;
}

MtObject* rCraftRecipe::cCraftRecipe::MyDTI::newInstance() const {
    return new (16u) rCraftRecipe::cCraftRecipe;
}

void* rCraftRecipe::cCraftRecipe::operator new(size_t sz, u32 align) {
    return rCraftRecipe::cCraftRecipe::getAllocator()->memAlloc(sz, align, rCraftRecipe::cCraftRecipe::DTI.getID());
}

rCraftRecipe::cCraftRecipe::cCraftRecipe() {
    mRecipeId = 0;
    mItemId = 0;
    mCreateTime = 0;
    mCreateNum = 1;
    mpArrayData = nullptr;
    mIsBaggage = false;
    mRank = 0;
    mNpcAction = rCraftRecipe::NPC_ACTION_NONE;
    mGold = 0;
    mExp = 0;
    mMaterialDataList.mAutoDelete = true;
    mMaterialDataListNum = 0;
}

rCraftRecipe::cCraftRecipe::~cCraftRecipe() {
    releaseWork();
}

void rCraftRecipe::cCraftRecipe::releaseWork() {
    mMaterialDataList.deleteAll(true);
    if (mpArrayData != nullptr) {
        for (u32 i = 0; i < mMaterialDataListNum; i++) {
            mpArrayData[i].~cMaterialData();
        }
        getAllocator()->memFree(mpArrayData);
    }
    mpArrayData = nullptr;
    mMaterialDataListNum = 0;
}

rCraftRecipe::cMaterialData* rCraftRecipe::cCraftRecipe::getMaterialData(u32 index) {
    if (index < mMaterialDataList.mLength) {
        return static_cast<cMaterialData*>(mMaterialDataList.mpArray[index]);
    } else {
        return nullptr;
    }
}

MtObject* rCraftRecipe::MyDTI::newInstance() const {
    return new (16u) rCraftRecipe;
}

rCraftRecipe::~rCraftRecipe() {
}

const MtDTI& rCraftRecipe::cCraftRecipe::getDTI() const {
    return rCraftRecipe::cCraftRecipe::DTI;
}

const MtDTI& rCraftRecipe::getDTI() const {
    return rCraftRecipe::DTI;
}

const MtDTI& rCraftRecipe::cMaterialData::getDTI() const {
    return rCraftRecipe::cMaterialData::DTI;
}

inline rCraftRecipe::cMaterialData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rCraftRecipe::cMaterialData::MyDTI rCraftRecipe::cMaterialData::DTI("rCraftRecipe::cMaterialData", &::MtObject::DTI, 24ul, 0u, 0u);

inline rCraftRecipe::cCraftRecipe::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rCraftRecipe::cCraftRecipe::MyDTI rCraftRecipe::cCraftRecipe::DTI("rCraftRecipe::cCraftRecipe", &::MtObject::DTI, 96ul, 0u, 0u);

inline rCraftRecipe::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rCraftRecipe::MyDTI rCraftRecipe::DTI("rCraftRecipe", &::cResource::DTI, 128ul, 0u, 0u);

template MtTypedArray<rCraftRecipe::cMaterialData>::~MtTypedArray();


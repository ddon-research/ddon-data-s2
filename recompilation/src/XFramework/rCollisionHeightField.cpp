// Reconstructed from the game's DWARF debug information.
#include <new>
#include <_pthread.h>
#include <string.h>
#include "rCollisionHeightField.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtGeometry3D.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtStream.h"
#include "cGridCollision.h"
#include "cResource.h"
#include "nCollision.h"
#include "nPhysicsThread.h"
#include "sMain.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline rCollisionHeightField::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rCollisionHeightField::MyDTI rCollisionHeightField::DTI("rCollisionHeightField", &::cResource::DTI, 184ul, 0u, 0u);

MtObject* rCollisionHeightField::MyDTI::newInstance() const {
    return new (16u) rCollisionHeightField;
}

rCollisionHeightField::~rCollisionHeightField() {
    this->rCollisionHeightField::clear();
}

bool rCollisionHeightField::load(MtStream& r) {
    clear();
    MtDataReader fin(r, 4096);
    fin.read(&mMagic, sizeof(mMagic));
    fin.read(&mVersion, sizeof(mVersion));
    if (mMagic != 0x48434253u) {
        return false;
    }
    if (mVersion != 0x77cf9564u) {
        return false;
    }
    fin.read(&mCellGroupNum, sizeof(mCellGroupNum));
    fin.read(&mMaterialNum, sizeof(mMaterialNum));
    fin.read(&mVertexNum, sizeof(mVertexNum));
    mpGridCollision = new (16) cGridCollision();
    allocateNativeMemoryCell(mCellGroupNum);
    allocateNativeMemoryMaterial(mMaterialNum);
    allocateNativeMemoryVertexHeight(mVertexNum);
    if (mpGridCollision == nullptr || mpCellGroupArray == nullptr || mpMaterialArray == nullptr || mpVertexHeightArray == nullptr) {
        clear();
        return false;
    }
    if (!mpGridCollision->load(fin, nullptr)) {
        return false;
    }
    for (u32 i = 0; i < mCellGroupNum; ++i) {
        mpCellGroupArray[i].load(fin);
    }
    fin.read(mpMaterialArray, sizeof(nCollision::ScrMaterialInfo) * mMaterialNum);
    fin.read(mpVertexHeightArray, sizeof(f32) * mVertexNum);
    return true;
}

void rCollisionHeightField::allocateNativeMemoryCell(u32 CelllNum) {
    if (mpCellGroupArray != nullptr) {
        delete[] mpCellGroupArray;
        mpCellGroupArray = nullptr;
    }
    mpCellGroupArray = new cCellGroup[CelllNum];
    mCellGroupNum = CelllNum;
}

bool rCollisionHeightField::save(MtStream& w) {
    if (!mpGridCollision || !mpCellGroupArray || !mpMaterialArray || !mpVertexHeightArray) {
        return false;
    }
    MtDataWriter fout(w, 0x1000, 0x1000);
    fout.write(&mMagic, sizeof(mMagic));
    fout.write(&mVersion, sizeof(mVersion));
    fout.write(&mCellGroupNum, sizeof(mCellGroupNum));
    fout.write(&mMaterialNum, sizeof(mMaterialNum));
    fout.write(&mVertexNum, sizeof(mVertexNum));
    mpGridCollision->save(fout);
    for (u32 i = 0; i < mCellGroupNum; i++) {
        mpCellGroupArray[i].save(fout);
    }
    fout.write(mpMaterialArray, sizeof(*mpMaterialArray) * mMaterialNum);
    fout.write(mpVertexHeightArray, sizeof(*mpVertexHeightArray) * mVertexNum);
    return true;
}

void rCollisionHeightField::clear() {
    if (mpGridCollision != nullptr) {
        delete mpGridCollision;
        mpGridCollision = nullptr;
    }
    if (mpCellGroupArray != nullptr) {
        delete[] mpCellGroupArray;
        mpCellGroupArray = nullptr;
    }
    if (mpVertexHeightArray != nullptr) {
        memFree(mpVertexHeightArray);
        mpVertexHeightArray = nullptr;
    }
    if (mpMaterialArray != nullptr) {
        memFree(mpMaterialArray);
        mpMaterialArray = nullptr;
    }
    mCellGroupNum = 0;
    mMaterialNum = 0;
    mVertexNum = 0;
}

MT_CTSTR rCollisionHeightField::getExt() const {
    return "sbch";
}

u32 rCollisionHeightField::traverse(const MtGeometry& TraverseGeometry, MtObject* pCallbackOwner, cGridCollision::TRAVERSE_CALLBACK pCallbackFunction, uintptr CallbackParam, u32 ThreadIndex) {
    TraverseInfoForScr info;
    info.pCallbackOwner = pCallbackOwner;
    info.pCallbackFunction = pCallbackFunction;
    info.UserParam = static_cast<u32>(CallbackParam);
    if (ThreadIndex == 0xffffffff) {
        ThreadIndex = sMain::getInstance()->getJobThreadIndex();
        if (ThreadIndex == 0xffffffff) {
            ThreadIndex = sMain::getInstance()->getDelayJobThreadIndex();
            if (ThreadIndex != 0xffffffff) {
                ThreadIndex += 6;
            } else {
                ThreadIndex = nPhysics::Thread::getIndex(reinterpret_cast<uintptr>(scePthreadSelf()));
                ThreadIndex = ThreadIndex != 0xffffffff ? ThreadIndex + 12 : 18;
            }
        }
    }
    if (mpGridCollision == nullptr) {
        return 0;
    }
    return mpGridCollision->traverseAdvance(TraverseGeometry, this, reinterpret_cast<cGridCollision::TRAVERSE_CALLBACK>(&rCollisionHeightField::callbackGridForTraverseScrCollision), reinterpret_cast<uintptr>(&info), ThreadIndex);
}

u32 rCollisionHeightField::callbackGridForTraverseScrCollision(u32 x, u32 z, u32 LeafID, u32 UserParam, u32 SystemParam) {
    const TraverseInfoForScr& info = *reinterpret_cast<const TraverseInfoForScr*>(static_cast<uintptr>(UserParam));
    const cGridCollision::TraverseSystemParam& GridSystemParam = *reinterpret_cast<const cGridCollision::TraverseSystemParam*>(static_cast<uintptr>(SystemParam));
    const u32 NowCellGroupIndex = LeafID;
    cCellGroup& NowCellGroup = mpCellGroupArray[NowCellGroupIndex];
    if (NowCellGroup.mGridRegistInfo.isEqualRefCount(GridSystemParam)) {
        return 0;
    }
    NowCellGroup.mGridRegistInfo.updateRefCount(GridSystemParam);
    return (info.pCallbackOwner->*info.pCallbackFunction)(x, z, LeafID, info.UserParam, SystemParam);
}

bool rCollisionHeightField::isEqualRefCountTargetGrid(u32 GridIndexX, u32 GridIndexZ, uintptr TraverseCallback_SytemParam) {
    cCellGroup& TargetCellGroup = getCellGroupForInside(GridIndexX, GridIndexZ);
    cGridCollision::TraverseSystemParam& GridSystemParam = *reinterpret_cast<cGridCollision::TraverseSystemParam*>(TraverseCallback_SytemParam);
    if (TargetCellGroup.mGridRegistInfo.getTraverseRefCount(GridSystemParam.mNowThreadIndex, GridSystemParam.mNowNest)
        == GridSystemParam.mNowTraverseCount) {
        return false;
    }
    return true;
}

u32 rCollisionHeightField::getGridInCellGroupIndex(u32 GridIndexX, u32 GridIndexZ) const {
    const cGridCollision::StaticGridInfo* pCellStaticGridInfo = mpGridCollision->getGridStaticInfoConst(GridIndexX, GridIndexZ);
    return mpGridCollision->getGridStaticInfoLeafIndex(*pCellStaticGridInfo, 0);
}

const MtVector3& rCollisionHeightField::getGridTriangleNormal(u32 GridIndexX, u32 GridIndexZ, u32 TriangleIndex) {
    const u32 CellGroupIndex = getGridInCellGroupIndex(GridIndexX, GridIndexZ);
    return getCellGroupTriangleNormal(CellGroupIndex, TriangleIndex);
}

nCollision::ScrMaterialInfo& rCollisionHeightField::getGridMaterial(u32 GridIndexX, u32 GridIndexZ, u32 TriangleIndex) {
    const u32 CellGroupIndex = getGridInCellGroupIndex(GridIndexX, GridIndexZ);
    return getCellGroupMaterial(CellGroupIndex, TriangleIndex);
}

MtTriangle rCollisionHeightField::getCellGroupTriangle(u32 CellGroupIndex, u32 TriangleIndex) {
    const cCellGroup& NowCellGroup = getCellGroup(CellGroupIndex);
    const s32 t1 = NowCellGroup.mVertexIndex[CELL_VERTEX_INDEX_L];
    const s32 t2 = NowCellGroup.mVertexIndex[CELL_VERTEX_INDEX_T];
    const s32 t3 = NowCellGroup.mVertexIndex[CELL_VERTEX_INDEX_R];
    const s32 t4 = NowCellGroup.mVertexIndex[CELL_VERTEX_INDEX_B];
    const MtVector3& t5 = mpGridCollision->getGridSize();
    const MtVector3& t6 = mpGridCollision->getOffset();
    const MtVector3 RectLT(t1 * t5.x + t6.x, mpVertexHeightArray[getVertexID(t1, t2)], t2 * t5.z + t6.z);
    const MtVector3 RectLB(t1 * t5.x + t6.x, mpVertexHeightArray[getVertexID(t1, t4)], t4 * t5.z + t6.z);
    const MtVector3 RectRT(t3 * t5.x + t6.x, mpVertexHeightArray[getVertexID(t3, t2)], t2 * t5.z + t6.z);
    const MtVector3 RectRB(t3 * t5.x + t6.x, mpVertexHeightArray[getVertexID(t3, t4)], t4 * t5.z + t6.z);
    if (NowCellGroup.mFlgSplitDefault) {
        if (TriangleIndex == 0) {
            return MtTriangle(RectLB, RectRT, RectLT);
        } else {
            return MtTriangle(RectLB, RectRB, RectRT);
        }
    } else {
        if (TriangleIndex == 0) {
            return MtTriangle(RectLT, RectRB, RectRT);
        } else {
            return MtTriangle(RectLT, RectLB, RectRB);
        }
    }
}

__attribute__((weak)) void rCollisionHeightField::getCellGroupTriangleAndRect(MtTriangle& triA, MtTriangle& triB, MtVector3& RectLT, MtVector3& RectLB, MtVector3& RectRT, MtVector3& RectRB, u32 CellGroupIndex) {
    DDON_STUB("rCollisionHeightField::getCellGroupTriangleAndRect")
    /* stub */
}

const rCollisionHeightField::cCellGroup& rCollisionHeightField::getCellGroup(u32 CellGroupIndex) const {
    return mpCellGroupArray[CellGroupIndex];
}

const MtDTI& rCollisionHeightField::getDTI() const {
    return rCollisionHeightField::DTI;
}

inline void rCollisionHeightField::allocateNativeMemoryMaterial(u32 MaterialNum) {
    if (mpMaterialArray != nullptr) {
        memFree(mpMaterialArray);
        mpMaterialArray = nullptr;
    }
    mpMaterialArray = static_cast<nCollision::ScrMaterialInfo*>(memAlloc(sizeof(nCollision::ScrMaterialInfo) * MaterialNum));
    mMaterialNum = MaterialNum;
}

inline void rCollisionHeightField::allocateNativeMemoryVertexHeight(u32 VertexNum) {
    if (mpVertexHeightArray != nullptr) {
        memFree(mpVertexHeightArray);
        mpVertexHeightArray = nullptr;
    }
    mpVertexHeightArray = static_cast<f32*>(memAlloc(sizeof(f32) * VertexNum));
    mVertexNum = VertexNum;
}

inline rCollisionHeightField::cCellGroup& rCollisionHeightField::getCellGroupForInside(u32 GridIndexX, u32 GridIndexZ) {
    return getCellGroupForInside(getGridInCellGroupIndex(GridIndexX, GridIndexZ));
}

inline rCollisionHeightField::cCellGroup& rCollisionHeightField::getCellGroupForInside(u32 CellGroupIndex) {
    return mpCellGroupArray[CellGroupIndex];
}

inline nCollision::ScrMaterialInfo& rCollisionHeightField::getCellGroupMaterial(u32 CellGrpupIndex, u32 TriangleIndex) {
    return getGridMaterial(mpCellGroupArray[CellGrpupIndex].mMaterialIndex[TriangleIndex]);
}

inline const MtVector3& rCollisionHeightField::getCellGroupTriangleNormal(u32 CellGroupIndex, u32 TriangleIndex) {
    return mpCellGroupArray[CellGroupIndex].getPolygonNormal(TriangleIndex);
}

inline u32 rCollisionHeightField::getVertexID(u32 VertexIndexX, u32 VertexIndexZ) const {
    // unproven
    return VertexIndexZ * (mpGridCollision->getGridNumX() + 1) + VertexIndexX;
}

inline rCollisionHeightField::cCellGroup::cCellGroup() {
    mPolygonNormal0 = MtVector3::Zero;
    mMaterialIndex[0] = 0;
    mMaterialIndex[1] = 0;
    mPolygonNormal1 = MtVector3::Zero;
    mVertexIndex[CELL_VERTEX_INDEX_L] = 0;
    mVertexIndex[CELL_VERTEX_INDEX_T] = 0;
    mVertexIndex[CELL_VERTEX_INDEX_R] = 0;
    mVertexIndex[CELL_VERTEX_INDEX_B] = 0;
    mFlgActive[0] = true;
    mFlgActive[1] = true;
    mFlgFlat = false;
    mFlgFlatAndPlaneXZ = false;
}

inline bool rCollisionHeightField::cCellGroup::load(MtDataReader& fin) {
    fin.read(&mPolygonNormal0, sizeof(mPolygonNormal0));
    fin.read(mMaterialIndex, sizeof(mMaterialIndex));
    fin.read(&mPolygonNormal1, sizeof(mPolygonNormal1));
    fin.read(mFlgActive, sizeof(mFlgActive));
    fin.read(&mFlgFlat, sizeof(mFlgFlat));
    fin.read(&mFlgFlatAndPlaneXZ, sizeof(mFlgFlatAndPlaneXZ));
    mGridRegistInfo.load(fin);
    fin.read(mVertexIndex, sizeof(mVertexIndex));
    fin.read(&mFlgSplitDefault, sizeof(mFlgSplitDefault));
    return true;
}

inline bool rCollisionHeightField::cCellGroup::save(MtDataWriter& fout) {
    fout.write(&mPolygonNormal0, sizeof(mPolygonNormal0));
    fout.write(mMaterialIndex, sizeof(mMaterialIndex));
    fout.write(&mPolygonNormal1, sizeof(mPolygonNormal1));
    fout.write(mFlgActive, sizeof(mFlgActive));
    fout.write(&mFlgFlat, sizeof(mFlgFlat));
    fout.write(&mFlgFlatAndPlaneXZ, sizeof(mFlgFlatAndPlaneXZ));
    mGridRegistInfo.save(fout);
    fout.write(mVertexIndex, sizeof(mVertexIndex));
    fout.write(&mFlgSplitDefault, sizeof(mFlgSplitDefault));
    return true;
}

inline rCollisionHeightField::cCellGroup::~cCellGroup() {
    // unproven
}


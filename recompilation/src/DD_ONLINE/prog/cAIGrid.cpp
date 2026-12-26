// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cAIGrid.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemory.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive2D.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../MT/MtProfiler.h"
#include "../../XFramework/cAIObject.h"
#include "../../generated/shared/nDDOMath.h"
#include "nPawn.h"
#include "sWorldOffset.h"
#include "uDDOModel.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

using s32 = int;
void addFuncS32(void* pDst, s32 val);
using s32 = int;
void setFuncS32(void* pDst, s32 val);
using s32 = int;
void orFuncU32(void* pDst, s32 val);

const MtDTI& cAIGrid::getDTI() const {
    return cAIGrid::DTI;
}

void* cAIGrid::operator new(size_t sz, u32 align) {
    return cAIGrid::getAllocator()->memAlloc(sz, align, cAIGrid::DTI.getID());
}

cAIGrid::cAIGrid() {
    mGridXNum = 0;
    mGridZNum = 0;
    mGridZeroRealPos = MtVector3::Zero;
    mpGridValue = nullptr;
    mGridEnableYMin = -50.0f;
    mGridEnableYMax = 300.0f;
}

cAIGrid::cAIGrid(f32 x, f32 z) {
    mGridXNum = 0;
    mGridZNum = 0;
    const f32 t0 = MtVector3::Zero.x;
    mGridZeroRealPos.x = t0;
    const f32 t1 = MtVector3::Zero.y;
    mGridZeroRealPos.y = t1;
    const f32 t2 = MtVector3::Zero.z;
    mGridZeroRealPos.z = t2;
    mGridZeroRealPos.pad_ = 0.0f;
    mpGridValue = nullptr;
    mGridEnableYMin = -50.0f;
    mGridEnableYMax = 300.0f;
    float t3 = 150.0f;
    if ((static_cast<int>(x / t3) | static_cast<int>(z / t3)) > -1) {
        if (((static_cast<int>(x / t3) + 1) * (static_cast<int>(z / t3) + 1)) <= 1500) {
            MtAllocator* t4 = MtMemoryAllocator::getAllocator(cAIGrid::DTI);
            unsigned long t6 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t4) + 0);
            void* t7 = t4->memAlloc(static_cast<size_t>(static_cast<long>((static_cast<int>(x / t3) + 1) * (static_cast<int>(z / t3) + 1)) * 4), 16u);
            if ((mpGridValue = static_cast<s32*>(t7)) != nullptr) {
                mGridZNum = static_cast<int>(z / t3) + 1;
                mGridXNum = static_cast<int>(x / t3) + 1;
                void* t9 = memset(t7, 0, static_cast<size_t>((static_cast<long>(static_cast<int>(x / t3) + 1) * (static_cast<int>(z / t3) + 1)) * 4l));
            } else {
                mGridXNum = 0;
                mGridZNum = 0;
            }
        }
    }
}

cAIGrid::~cAIGrid() {
    if (mpGridValue == nullptr) {
        return;
    }
    MtMemoryAllocator::getAllocator(cAIGrid::DTI)->memFree(static_cast<void*>(mpGridValue));
    mpGridValue = nullptr;
    mGridXNum = 0;
    mGridZNum = 0;
}

void cAIGrid::initGridLen(f32 x, f32 z) {
    float t0 = 150.0f;
    s32* t1 = mpGridValue;
    if (t1 != nullptr) {
        MtAllocator* t2 = MtMemoryAllocator::getAllocator(cAIGrid::DTI);
        unsigned long t4 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t2) + 0);
        s32* t5 = mpGridValue;
        t2->memFree(static_cast<void*>(t5));
        mpGridValue = nullptr;
        mGridXNum = 0;
        mGridZNum = 0;
        if ((static_cast<int>(x / t0) | static_cast<int>(z / t0)) > -1) {
            if (((static_cast<int>(x / t0) + 1) * (static_cast<int>(z / t0) + 1)) <= 1500) {
                MtAllocator* t7 = MtMemoryAllocator::getAllocator(cAIGrid::DTI);
                unsigned long t9 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t7) + 0);
                void* t10 = t7->memAlloc(static_cast<size_t>(static_cast<long>((static_cast<int>(x / t0) + 1) * (static_cast<int>(z / t0) + 1)) * 4), 16u);
                if ((mpGridValue = static_cast<s32*>(t10)) != nullptr) {
                    mGridZNum = static_cast<int>(z / t0) + 1;
                    mGridXNum = static_cast<int>(x / t0) + 1;
                    void* t12 = memset(t10, 0, static_cast<size_t>((static_cast<long>(static_cast<int>(x / t0) + 1) * (static_cast<int>(z / t0) + 1)) * 4l));
                } else {
                    mGridXNum = 0;
                    mGridZNum = 0;
                }
            }
        }
    } else {
        if ((static_cast<int>(x / t0) | static_cast<int>(z / t0)) > -1) {
            if (((static_cast<int>(x / t0) + 1) * (static_cast<int>(z / t0) + 1)) <= 1500) {
                MtAllocator* t7 = MtMemoryAllocator::getAllocator(cAIGrid::DTI);
                unsigned long t9 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t7) + 0);
                void* t10 = t7->memAlloc(static_cast<size_t>(static_cast<long>((static_cast<int>(x / t0) + 1) * (static_cast<int>(z / t0) + 1)) * 4), 16u);
                if ((mpGridValue = static_cast<s32*>(t10)) != nullptr) {
                    mGridZNum = static_cast<int>(z / t0) + 1;
                    mGridXNum = static_cast<int>(x / t0) + 1;
                    void* t12 = memset(t10, 0, static_cast<size_t>((static_cast<long>(static_cast<int>(x / t0) + 1) * (static_cast<int>(z / t0) + 1)) * 4l));
                } else {
                    mGridXNum = 0;
                    mGridZNum = 0;
                }
            }
        }
    }
}

void cAIGrid::clearGrid() {
    if (mpGridValue == nullptr) {
        return;
    }
    memset(static_cast<void*>(mpGridValue), 0, static_cast<size_t>((static_cast<long>(mGridXNum) * mGridZNum) * 4l));
}

void cAIGrid::moveGridCenter(const MtVector3& centerOfsPos, bool shift) {
    if (isNoUse()) {
        return;
    }
    MtVector3 pos = sWorldOffset::getInstance()->getRealPos(centerOfsPos);
    f32 x = pos.x - static_cast<f32>(mGridXNum / 2) * 150.0f;
    f32 z = pos.z - static_cast<f32>(mGridZNum / 2) * 150.0f;
    mGridZeroRealPos.y = pos.y;
    mGridZeroRealPos.x = static_cast<f32>(static_cast<s32>(x / 150.0f)) * 150.0f;
    mGridZeroRealPos.z = static_cast<f32>(static_cast<s32>(z / 150.0f)) * 150.0f;
}

__attribute__((weak)) void cAIGrid::setGridValue(s32 val, f32 decreaseRatio, f32 maxRadius, f32 minRadius, const MtVector3& pos, u32 flag) {
    DDON_STUB("cAIGrid::setGridValue")
    /* stub */
}

void cAIGrid::setGridValue(s32 val, f32 decreaseRatio, const MtSphere& shape, u32 flag) {
    MtVector3 frame40;
    frame40.x = shape.pos.x;
    frame40.y = shape.pos.y;
    frame40.z = shape.pos.z;
    frame40.pad_ = 0.0f;
    setGridValue(val, shape.pos.z, shape.r, 0.0f, frame40, flag);
}

__attribute__((weak)) void cAIGrid::setGridValue(s32 val, f32 decreaseRatio, const MtCapsule& shape, u32 flag) {
    DDON_STUB("cAIGrid::setGridValue")
    /* stub */
}

void cAIGrid::setGridValue(s32 val, f32 decreaseRatio, const cPawnEnableArea& area, f32 angle, const MtVector3& pos, u32 flag) {
    setGridValue(val, angle, area.mMaxXZ, area.mMinXZ, area.mRadius, angle, pos, flag);
}

__attribute__((weak)) void cAIGrid::setGridValue(s32 val, f32 decreaseRatio, f32 maxRadius, f32 minRadius, f32 angleRadius, f32 angle, const MtVector3& pos, u32 flag) {
    DDON_STUB("cAIGrid::setGridValue")
    /* stub */
}

void cAIGrid::onGrid(const cAIGrid& src, s32 val) {
    if (isNoUse()) {
        return;
    }
    MtVector3 dst_zero_pos = sWorldOffset::getInstance()->getOffsetPos(mGridZeroRealPos);
    MtVector3 src_zero_pos = sWorldOffset::getInstance()->getOffsetPos(src.mGridZeroRealPos);
    MtVector3 zero_pos;
    MtVector3 max_pos;
    zero_pos.x = dst_zero_pos.x > src_zero_pos.x ? dst_zero_pos.x : src_zero_pos.x;
    zero_pos.y = 0.0f;
    zero_pos.z = dst_zero_pos.z > src_zero_pos.z ? dst_zero_pos.z : src_zero_pos.z;
    max_pos.x = dst_zero_pos.x + mGridXNum * 150.0f < src_zero_pos.x + src.mGridXNum * 150.0f ? dst_zero_pos.x + mGridXNum * 150.0f : src_zero_pos.x + src.mGridXNum * 150.0f;
    max_pos.y = 0.0f;
    max_pos.z = dst_zero_pos.z + mGridZNum * 150.0f < src_zero_pos.z + src.mGridZNum * 150.0f ? dst_zero_pos.z + mGridZNum * 150.0f : src_zero_pos.z + src.mGridZNum * 150.0f;
    s32 dst_begin_idx = getGridIndex(zero_pos);
    s32 src_begin_idx = src.getGridIndex(zero_pos);
    s32 x_num = static_cast<s32>((max_pos.x - zero_pos.x) / 150.0f);
    s32 z_num = static_cast<s32>((max_pos.z - zero_pos.z) / 150.0f);
    s32* p_dst = mpGridValue;
    s32* p_src = src.mpGridValue;
    for (s32 z = 0; z < z_num; z++) {
        s32 dst_idx = dst_begin_idx + z * mGridXNum;
        s32 src_idx = src_begin_idx + z * src.mGridXNum;
        for (s32 x = 0; x < x_num; x++) {
            if (p_src[src_idx] != 0) {
                p_dst[dst_idx] = val;
            }
            dst_idx++;
            src_idx++;
        }
    }
}

__attribute__((weak)) bool cAIGrid::createWayGrid(MtVector3* pDst, const MtVector3& startPos, const MtVector3& targetPos, const cAIGrid& disable, bool disableSlant) {
    DDON_STUB("cAIGrid::createWayGrid")
    return {};
}

__attribute__((weak)) bool cAIGrid::judgeCanUseHealingArrow(const MtVector3& startPos, const MtVector3& targetPos, const cAIGrid& disable) {
    DDON_STUB("cAIGrid::judgeCanUseHealingArrow")
    return {};
}

void cAIGrid::createWayGridSubSetDisable(const cAIGrid& disable) {
    MtVector3 dst_zero_pos = sWorldOffset::getInstance()->getOffsetPos(mGridZeroRealPos);
    MtVector3 src_zero_pos = sWorldOffset::getInstance()->getOffsetPos(disable.mGridZeroRealPos);
    MtVector3 zero_pos;
    MtVector3 max_pos;
    zero_pos.x = dst_zero_pos.x > src_zero_pos.x ? dst_zero_pos.x : src_zero_pos.x;
    zero_pos.y = 0.0f;
    zero_pos.z = dst_zero_pos.z > src_zero_pos.z ? dst_zero_pos.z : src_zero_pos.z;
    max_pos.x = dst_zero_pos.x + mGridXNum * 150.0f < src_zero_pos.x + disable.mGridXNum * 150.0f ? dst_zero_pos.x + mGridXNum * 150.0f : src_zero_pos.x + disable.mGridXNum * 150.0f;
    max_pos.y = 0.0f;
    max_pos.z = dst_zero_pos.z + mGridZNum * 150.0f < src_zero_pos.z + disable.mGridZNum * 150.0f ? dst_zero_pos.z + mGridZNum * 150.0f : src_zero_pos.z + disable.mGridZNum * 150.0f;
    s32 dst_begin_idx = getGridIndex(zero_pos);
    if (dst_begin_idx < 0) {
        return;
    }
    s32 src_begin_idx = disable.getGridIndex(zero_pos);
    if (src_begin_idx < 0) {
        return;
    }
    s32 x_num = static_cast<s32>((max_pos.x - zero_pos.x) / 150.0f);
    s32 z_num = static_cast<s32>((max_pos.z - zero_pos.z) / 150.0f);
    s32* p_dst = mpGridValue;
    s32* p_src = disable.mpGridValue;
    for (s32 z = 0; z < z_num; z++) {
        s32 dst_idx = dst_begin_idx + z * mGridXNum;
        s32 src_idx = src_begin_idx + z * disable.mGridXNum;
        for (s32 x = 0; x < x_num; x++) {
            if (p_src[src_idx] != 0) {
                p_dst[dst_idx] = -1;
            }
            dst_idx++;
            src_idx++;
        }
    }
}

__attribute__((weak)) void cAIGrid::createWayGridSubSetEnable(const MtVector3& pos) {
    DDON_STUB("cAIGrid::createWayGridSubSetEnable")
    /* stub */
}

__attribute__((weak)) bool cAIGrid::createWayGridSubTrace(const MtVector3& startPos, const MtVector3& targetPos, bool disableSlant) {
    DDON_STUB("cAIGrid::createWayGridSubTrace")
    return {};
}

bool cAIGrid::createWayGridSubEnableWay(u32 targetGridX, u32 targetGridZ, u32 srcGridX, u32 srcGridZ) {
    s32 x_len = MtMath::absi(targetGridX - srcGridX);
    s32 z_len = MtMath::absi(targetGridZ - srcGridZ);
    if (x_len > z_len) {
        s32 add_x = targetGridX > srcGridX ? 1 : -1;
        f32 z = srcGridZ;
        f32 add_z = static_cast<f32>(static_cast<s32>(targetGridZ - srcGridZ)) / x_len;
        s32 tmp_z;
        const s32* p_val;
        for (s32 x = srcGridX; x != targetGridX; x += add_x) {
            tmp_z = static_cast<s32>(z + 0.5f);
            p_val = getGridValue(x, tmp_z);
            if (p_val == nullptr) {
                return false;
            }
            if (*p_val < 0) {
                return false;
            }
            z += add_z;
        }
    } else {
        s32 add_z = targetGridZ > srcGridZ ? 1 : -1;
        f32 x = srcGridX;
        f32 add_x = static_cast<f32>(static_cast<s32>(targetGridX - srcGridX)) / z_len;
        s32 tmp_x;
        const s32* p_val;
        for (s32 z = srcGridZ; z != targetGridZ; z += add_z) {
            tmp_x = static_cast<s32>(x + 0.5f);
            p_val = getGridValue(tmp_x, z);
            if (p_val == nullptr) {
                return false;
            }
            if (*p_val < 0) {
                return false;
            }
            x += add_x;
        }
    }
    return true;
}

bool cAIGrid::createWayGridSubEnableWayDisableSlant(u32 targetGridX, u32 targetGridZ, u32 srcGridX, u32 srcGridZ) {
    u32 v0_4 = (srcGridZ < targetGridZ) ? srcGridZ : targetGridZ;
    u32 v1_4;
    s32* v2_0;
    bool b3_0;
    for (;;) {
        v1_4 = (srcGridX < targetGridX) ? srcGridX : targetGridX;
        for (;;) {
            if (static_cast<int>(v1_4) > -1) {
                if (static_cast<int>(v1_4) < mGridXNum) {
                    if (static_cast<int>(v0_4) > -1) {
                        if (static_cast<int>(v0_4) < mGridZNum) {
                            if (static_cast<int>(v1_4 + (v0_4 * mGridXNum)) > -1) {
                                if (static_cast<int>(v1_4 + (v0_4 * mGridXNum)) < (mGridXNum * mGridZNum)) {
                                    if ((&mpGridValue[static_cast<int>(v1_4 + (v0_4 * mGridXNum))]) != nullptr) {
                                        if (mpGridValue[static_cast<int>(v1_4 + (v0_4 * mGridXNum))] <= -1) {
                                            return false;
                                        } else {
                                            if (((srcGridX < targetGridX) ? targetGridX : srcGridX) >= (v1_4 + 1u)) {
                                                v1_4 += 1u;
                                            } else {
                                                v2_0 = &mpGridValue[static_cast<int>(v1_4 + (v0_4 * mGridXNum))];
                                                break;
                                            }
                                        }
                                    } else {
                                        return false;
                                    }
                                } else {
                                    return false;
                                }
                            } else {
                                return false;
                            }
                        } else {
                            return false;
                        }
                    } else {
                        return false;
                    }
                } else {
                    return false;
                }
            } else {
                return false;
            }
        }
        if (((srcGridZ < targetGridZ) ? targetGridZ : srcGridZ) >= (v0_4 + 1u)) {
            v0_4 += 1u;
        } else {
            b3_0 = true;
            break;
        }
    }
    return b3_0;
}

const s32* cAIGrid::getGridValue(const MtVector3& pos) const {
    MtVector3 frame56(sWorldOffset::getInstance()->getOffsetPos(mGridZeroRealPos));
    if (static_cast<int>((pos.x - frame56.x) / 150.0f) > -1) {
        if (static_cast<int>((pos.x - frame56.x) / 150.0f) < mGridXNum) {
            if (static_cast<int>((pos.z - frame56.z) / 150.0f) > -1) {
                if (static_cast<int>((pos.z - frame56.z) / 150.0f) < mGridZNum) {
                    if (((mGridXNum * static_cast<int>((pos.z - frame56.z) / 150.0f)) + static_cast<int>((pos.x - frame56.x) / 150.0f)) > -1) {
                        if (((mGridXNum * static_cast<int>((pos.z - frame56.z) / 150.0f)) + static_cast<int>((pos.x - frame56.x) / 150.0f)) < (mGridXNum * mGridZNum)) {
                            return &mpGridValue[(mGridXNum * static_cast<int>((pos.z - frame56.z) / 150.0f)) + static_cast<int>((pos.x - frame56.x) / 150.0f)];
                        }
                    }
                }
            }
        }
    }
    return nullptr;
}

const s32* cAIGrid::getGridValue(s32 x, s32 z) const {
    if (x > -1) {
        if (x < mGridXNum) {
            if (z > -1) {
                if (z < mGridZNum) {
                    if ((x + (z * mGridXNum)) > -1) {
                        if ((x + (z * mGridXNum)) < (mGridXNum * mGridZNum)) {
                            return &mpGridValue[x + (z * mGridXNum)];
                        }
                    }
                }
            }
        }
    }
    return nullptr;
}

const s32* cAIGrid::getGridValue(s32 index) const {
    if (index > -1) {
        if (index < (mGridZNum * mGridXNum)) {
            return &mpGridValue[index];
        }
    }
    return nullptr;
}

bool cAIGrid::getGridPos(MtPoint* pDst, const MtVector3& pos) const {
    // Approximate from the ELF
    MtVector3 frame72(sWorldOffset::getInstance()->getOffsetPos(mGridZeroRealPos));
    pDst->x = static_cast<int>((pos.x - frame72.x) / 150.0f);
    pDst->y = static_cast<int>((pos.z - frame72.z) / 150.0f);
    if (pDst->x > -1) {
        if (pDst->x < mGridXNum) {
            if (pDst->y > -1) {
                return static_cast<int>((pos.z - frame72.z) / 150.0f) < mGridZNum;
            }
        }
    }
    return false;
}

__attribute__((weak)) bool cAIGrid::getGridNearPos(MtVector3* pDst, const MtVector3& pos, s32 minVal, s32 maxVal, uDDOModel& owner, cAIGrid::NearCheckFunc func, void* pParam) {
    DDON_STUB("cAIGrid::getGridNearPos")
    return {};
}

__attribute__((weak)) bool cAIGrid::checkSafePos(const MtVector3& pos, s32 minVal, s32 maxVal, uDDOModel& owner, cAIGrid::NearCheckFunc func, void* pParam) {
    DDON_STUB("cAIGrid::checkSafePos")
    return {};
}

bool cAIGrid::isGridNearPosNone(cAIGrid* pGrid, s32 gridIdx, s32 gridVal, const MtVector3& aimPos, void* pParam) {
    return true;
}

inline cAIGrid::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIGrid::MyDTI cAIGrid::DTI("cAIGrid", &::cAIObject::DTI, 64ul, 0u, 0u);

MtObject* cAIGrid::MyDTI::newInstance() const {
    return new (16u) cAIGrid;
}

void setFuncS32(void* pDst, s32 val) {
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pDst) + 0) = static_cast<unsigned int>(val);
}

void addFuncS32(void* pDst, s32 val) {
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pDst) + 0) = val + (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pDst) + 0));
}

void orFuncU32(void* pDst, s32 val) {
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pDst) + 0) = val | (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pDst) + 0));
}


// Reconstructed from the game's DWARF debug information.
#include <new>
#include <float.h>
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

inline cAIGrid::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIGrid::MyDTI cAIGrid::DTI("cAIGrid", &::cAIObject::DTI, 64ul, 0u, 0u);

MtObject* cAIGrid::MyDTI::newInstance() const {
    return new (16u) cAIGrid;
}

void* cAIGrid::operator new(size_t sz, u32 align) {
    return cAIGrid::getAllocator()->memAlloc(sz, align, cAIGrid::DTI.getID());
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

cAIGrid::~cAIGrid() {
    if (mpGridValue == nullptr) {
        return;
    }
    MtMemoryAllocator::getAllocator(cAIGrid::DTI)->memFree(static_cast<void*>(mpGridValue));
    mpGridValue = nullptr;
    mGridXNum = 0;
    mGridZNum = 0;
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

void cAIGrid::setGridValue(s32 val, f32 decreaseRatio, f32 maxRadius, f32 minRadius, const MtVector3& pos, u32 flag) {
    if (isNoUse()) {
        return;
    }
    MtVector3 zero_pos = sWorldOffset::getInstance()->getOffsetPos(mGridZeroRealPos);
    f32 min_y = zero_pos.y + mGridEnableYMin;
    f32 pos_y_add = pos.y + maxRadius;
    if (min_y > pos_y_add) {
        return;
    }
    f32 max_y = zero_pos.y + mGridEnableYMax;
    f32 pos_y_sub = pos.y - maxRadius;
    if (pos_y_sub > max_y) {
        return;
    }
    f32 max_r = maxRadius + 106.066017f;
    f32 min_r = minRadius - 106.066017f;
    s32 z_begin = 0;
    s32 z_end = mGridZNum;
    s32 x_begin = 0;
    s32 x_end = mGridXNum;
    s32* p_dst = mpGridValue;
    // workaround
    extern void setFuncS32(void*, s32);
    extern void addFuncS32(void*, s32);
    extern void orFuncU32(void*, s32);
    void (*set_func)(void*, s32);
    if (flag & 4) {
        set_func = orFuncU32;
    } else if (flag & 2) {
        set_func = addFuncS32;
    } else {
        set_func = setFuncS32;
    }
    MtVector3 pt_pos;
    f32 pos_x_begin = x_begin * 150.0f + zero_pos.x + 75.0f;
    pt_pos.x = pos_x_begin;
    pt_pos.z = z_begin * 150.0f + zero_pos.z + 75.0f;
    pt_pos.y = zero_pos.y;
    if (pt_pos.z > pos.z + max_r) {
        return;
    }
    if (pos_x_begin > pos.x + max_r) {
        return;
    }
    if (z_end * 150.0f + pt_pos.z < pos.z - max_r) {
        return;
    }
    if (x_end * 150.0f + pos_x_begin < pos.x - max_r) {
        return;
    }
    for (s32 z = z_begin; z < z_end; z++) {
        pt_pos.x = pos_x_begin;
        for (s32 x = x_begin; x < x_end; x++) {
            if (nDDOMath::isInSideXZ(pt_pos, pos, max_r, min_r)) {
                s32 idx = z * mGridXNum + x;
                set_func(&p_dst[idx], val);
            }
            pt_pos.x += 150.0f;
        }
        pt_pos.z += 150.0f;
    }
}

void cAIGrid::setGridValue(s32 val, f32 decreaseRatio, const MtSphere& shape, u32 flag) {
    MtVector3 frame40;
    frame40.x = shape.pos.x;
    frame40.y = shape.pos.y;
    frame40.z = shape.pos.z;
    frame40.pad_ = 0.0f;
    setGridValue(val, shape.pos.z, shape.r, 0.0f, frame40, flag);
}

void cAIGrid::setGridValue(s32 val, f32 decreaseRatio, const MtCapsule& shape, u32 flag) {
    if (isNoUse()) {
        return;
    }
    MtVector3 sphere_sub = shape.p1 - shape.p0;
    f32 sphere_length = sphere_sub.length();
    u32 sphere_num;
    f32 node_radius = shape.r;
    if (node_radius <= FLT_EPSILON) {
        return;
    }
    sphere_length += node_radius;
    sphere_num = static_cast<u32>(sphere_length / node_radius);
    if (sphere_num == 0 || sphere_num >= 100) {
        return;
    }
    MtVector3 add_pos;
    add_pos.x = sphere_sub.x / sphere_num;
    add_pos.y = sphere_sub.y / sphere_num;
    add_pos.z = sphere_sub.z / sphere_num;
    MtSphere sphere(shape.p0, node_radius);
    for (u32 k = 0; k < sphere_num; k++) {
        setGridValue(val, decreaseRatio, sphere, flag);
        MtVector3 sphere_pos = MtVector3(sphere.pos) + add_pos;
        sphere.pos = sphere_pos;
    }
}

void cAIGrid::setGridValue(s32 val, f32 decreaseRatio, const cPawnEnableArea& area, f32 angle, const MtVector3& pos, u32 flag) {
    setGridValue(val, angle, area.mMaxXZ, area.mMinXZ, area.mRadius, angle, pos, flag);
}

void cAIGrid::setGridValue(s32 val, f32 decreaseRatio, f32 maxRadius, f32 minRadius, f32 angleRadius, f32 angle, const MtVector3& pos, u32 flag) {
    if (isNoUse()) {
        return;
    }
    MtVector3 zero_pos = sWorldOffset::getInstance()->getOffsetPos(mGridZeroRealPos);
    f32 min_y = zero_pos.y + mGridEnableYMin;
    f32 pos_y_add = pos.y + maxRadius;
    if (min_y > pos_y_add) {
        return;
    }
    f32 max_y = zero_pos.y + mGridEnableYMax;
    f32 pos_y_sub = pos.y - maxRadius;
    if (pos_y_sub > max_y) {
        return;
    }
    f32 max_r = maxRadius + 106.066017f;
    f32 min_r = minRadius - 106.066017f;
    s32 z_begin = 0;
    s32 z_end = mGridZNum;
    s32 x_begin = 0;
    s32 x_end = mGridXNum;
    s32* p_dst = mpGridValue;
    // workaround
    extern void setFuncS32(void*, s32);
    extern void addFuncS32(void*, s32);
    extern void orFuncU32(void*, s32);
    void (*set_func)(void*, s32);
    if (flag & 4) {
        set_func = orFuncU32;
    } else if (flag & 2) {
        set_func = addFuncS32;
    } else {
        set_func = setFuncS32;
    }
    MtVector3 pt_pos;
    f32 pos_x_begin = x_begin * 150.0f + zero_pos.x + 75.0f;
    pt_pos.x = pos_x_begin;
    pt_pos.z = z_begin * 150.0f + zero_pos.z + 75.0f;
    pt_pos.y = zero_pos.y;
    if (pt_pos.z > pos.z + max_r) {
        return;
    }
    if (pos_x_begin > pos.x + max_r) {
        return;
    }
    if (z_end * 150.0f + pt_pos.z < pos.z - max_r) {
        return;
    }
    if (x_end * 150.0f + pos_x_begin < pos.x - max_r) {
        return;
    }
    for (s32 z = z_begin; z < z_end; z++) {
        pt_pos.x = pos_x_begin;
        for (s32 x = x_begin; x < x_end; x++) {
        if (nDDOMath::isInSideXZ(pt_pos, pos, max_r, min_r)) {
            if (angleRadius <= FLT_EPSILON) {
                s32 idx = z * mGridXNum + x;
                set_func(&p_dst[idx], val);
            } else if (nDDOMath::isFront(pos, pt_pos, angle, angleRadius)) {
                s32 idx = z * mGridXNum + x;
                set_func(&p_dst[idx], val);
            }
        }
        pt_pos.x += 150.0f;
        }
        pt_pos.z += 150.0f;
    }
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

bool cAIGrid::createWayGridSubTrace(const MtVector3& startPos, const MtVector3& targetPos, bool disableSlant) {
    s32 begin_idx = getGridIndex(targetPos);
    if (begin_idx < 0) {
        return false;
    }
    s32 end_idx = getGridIndex(startPos);
    if (end_idx < 0) {
        return false;
    }
    MtPoint end_pos;
    getGridPointDirect(&end_pos, end_idx);
    cAIGridArrayResultPoint tmp;
    MtPoint xz_pos;
    bool ret = false;
    getGridPointDirect(&xz_pos, begin_idx);
    tmp.init(mGridXNum * mGridZNum);
    tmp.addResultOnly(xz_pos);
    mpGridValue[begin_idx] = 100;
    for (s32 tmp_idx = 0; tmp_idx < tmp.getResultNum(); tmp_idx++) {
        const MtPoint& val_xz = tmp.mpGridRet[tmp_idx];
        if (val_xz == end_pos) {
            ret = true;
            break;
        }
        s32* p_val = getGridValuePtr(val_xz.x, val_xz.y);
        if (p_val == nullptr) {
            continue;
        }
        s32 val = *p_val;
        createWayGridSubTraceSub(tmp, val_xz.x - 1, val_xz.y, val, 100);
        createWayGridSubTraceSub(tmp, val_xz.x + 1, val_xz.y, val, 100);
        createWayGridSubTraceSub(tmp, val_xz.x, val_xz.y - 1, val, 100);
        createWayGridSubTraceSub(tmp, val_xz.x, val_xz.y + 1, val, 100);
        if (!disableSlant) {
            createWayGridSubTraceSub(tmp, val_xz.x - 1, val_xz.y - 1, val, 150);
            createWayGridSubTraceSub(tmp, val_xz.x + 1, val_xz.y - 1, val, 150);
            createWayGridSubTraceSub(tmp, val_xz.x - 1, val_xz.y + 1, val, 150);
            createWayGridSubTraceSub(tmp, val_xz.x + 1, val_xz.y + 1, val, 150);
        }
    }
    return ret;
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

__attribute__((weak)) bool cAIGrid::judgeCanUseHealingArrow(const MtVector3& startPos, const MtVector3& targetPos, const cAIGrid& disable) {
    DDON_STUB("cAIGrid::judgeCanUseHealingArrow")
    return {};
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

const s32* cAIGrid::getGridValue(s32 index) const {
    if (index > -1) {
        if (index < (mGridZNum * mGridXNum)) {
            return &mpGridValue[index];
        }
    }
    return nullptr;
}

bool cAIGrid::getGridPos(MtPoint* pDst, const MtVector3& pos) const {
    const MtVector3 zero_pos = sWorldOffset::getInstance()->getOffsetPos(mGridZeroRealPos);
    MtVector3 ofs_pos = pos - zero_pos;
    pDst->x = static_cast<s32>(ofs_pos.x / 150.0f);
    pDst->y = static_cast<s32>(ofs_pos.z / 150.0f);
    return pDst->x >= 0 && pDst->x < mGridXNum && pDst->y >= 0 && pDst->y < mGridZNum;
}

bool cAIGrid::getGridNearPos(MtVector3* pDst, const MtVector3& pos, s32 minVal, s32 maxVal, uDDOModel& owner, cAIGrid::NearCheckFunc func, void* pParam) {
    extern bool calcTargetPosAimScr(MtVector3*, const MtVector3&, uDDOModel&, u32);
    if (pDst == nullptr) {
        return false;
    }
    s32 num = mGridXNum * mGridZNum;
    if (num <= 0) {
        return false;
    }
    s32 near_idx = getGridIndex(pos);
    if (near_idx < 0) {
        return false;
    }
    cAIGridArrayResultPoint tmp;
    if (!tmp.init(num)) {
        return false;
    }
    MtPoint xz_pos;
    getGridPointDirect(&xz_pos, near_idx);
    tmp.addResult(xz_pos);
    if (func == nullptr) {
        func = isGridNearPosNone;
        pParam = nullptr;
    }
    bool ret = false;
    s32 step_idx = 0;
    while (step_idx < tmp.getResultNum()) {
        const MtPoint& cur_xz = tmp.mpGridRet[step_idx];
        const s32* p_val = getGridValue(cur_xz.x, cur_xz.y);
        if (p_val != nullptr) {
            s32 val = *p_val;
            if (val >= minVal && val <= maxVal) {
                MtVector3 grid_pos;
                s32 idx = cur_xz.y * mGridXNum + cur_xz.x;
                getGridPosDirect(&grid_pos, idx);
                MtVector3 aim_pos;
                if (calcTargetPosAimScr(&aim_pos, grid_pos, owner, 0)) {
                    if (func(this, idx, val, aim_pos, pParam)) {
                        *pDst = aim_pos;
                        ret = true;
                        break;
                    }
                }
            }
            tmp.addResultOnly(MtPoint(cur_xz.x - 1, cur_xz.y));
            tmp.addResultOnly(MtPoint(cur_xz.x + 1, cur_xz.y));
            tmp.addResultOnly(MtPoint(cur_xz.x, cur_xz.y - 1));
            tmp.addResultOnly(MtPoint(cur_xz.x, cur_xz.y + 1));
        }
        step_idx++;
    }
    return ret;
}

bool cAIGrid::isGridNearPosNone(cAIGrid* pGrid, s32 gridIdx, s32 gridVal, const MtVector3& aimPos, void* pParam) {
    return true;
}

__attribute__((weak)) bool cAIGrid::checkSafePos(const MtVector3& pos, s32 minVal, s32 maxVal, uDDOModel& owner, cAIGrid::NearCheckFunc func, void* pParam) {
    DDON_STUB("cAIGrid::checkSafePos")
    return {};
}

const MtDTI& cAIGrid::getDTI() const {
    return cAIGrid::DTI;
}


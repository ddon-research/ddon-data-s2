// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "cAIRouteInfo.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtCollision.h"
#include "../../MT/MtCollisionDefine.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPrimitive3D.h"
#include "../../XFramework/cAIObject.h"
#include "../../XFramework/cAIPathTrace.h"
#include "../../XFramework/cAISvPathFinding.h"
#include "../../generated/shared/nDDOMath.h"
#include "sWorldOffset.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* cAIRouteInfoParts::MyDTI::newInstance() const {
    return new (16u) cAIRouteInfoParts;
}

cAIRouteInfoParts::~cAIRouteInfoParts() {
}

MtObject* cAIRouteInfo::MyDTI::newInstance() const {
    return new (16u) cAIRouteInfo;
}

cAIRouteInfo::cAIRouteInfo() {
    mPartsInfo.mAutoDelete = true;
}

cAIRouteInfo::~cAIRouteInfo() {
}

void cAIRouteInfo::clearRouteInfo() {
    if (mPartsInfo.mAutoDelete) {
        u32 v3_0;
        if (mPartsInfo.mLength != 0) {
            u32 v0_0 = mPartsInfo.mLength;
            unsigned int i0_3 = 0;
            u32 v1_0;
            for (;;) {
                if (mPartsInfo.mpArray[i0_3] == nullptr) {
                    v1_0 = v0_0;
                } else {
                    delete mPartsInfo.mpArray[i0_3];
                    v1_0 = mPartsInfo.mLength;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
            v3_0 = v1_0;
        } else {
            v3_0 = 0;
        }
        memset(static_cast<void*>(mPartsInfo.mpArray), 0, static_cast<size_t>(v3_0) * 8);
    }
    mPartsInfo.mLength = 0;
}

__attribute__((weak)) void cAIRouteInfo::addRouteInfo(cAINavPathTrace* pNavPath, u32 startAttr, u32 endAttr, u32 routeInfoID, bool isDistance) {
    DDON_STUB("cAIRouteInfo::addRouteInfo")
    /* stub */
}

void cAIRouteInfo::endAddRouteInfo() {
    struct stLocalFunc {
        static bool sortParts(const cAIRouteInfoParts* a, const cAIRouteInfoParts* b, u32) {
            return a->mNodeIndexBegin > b->mNodeIndexBegin;
        }
    };
    mPartsInfo.MtArray::sort(reinterpret_cast<bool (*)(const MtObject*, const MtObject*, u32)>(&stLocalFunc::sortParts), 0);
}

u32 cAIRouteInfo::getRouteInfoTiming(MtVector3* pDstOfsPos, f32* pDstDir, const MtVector3& ownerOfsPos, f32 distance, f32 climbHeight) const {
    u32 result = 0;
    const MtVector3 own_pos_real = sWorldOffset::getInstance()->getRealPos(ownerOfsPos);
    const u32 num = mPartsInfo.length();
    for (u32 i = 0; i < num; i++) {
        const cAIRouteInfoParts* p_parts = mPartsInfo[i];
        if (p_parts == nullptr) {
            continue;
        }
        f32 dis_sq = distance * distance;
        if (p_parts->mRouteInfoID == 3) {
            dis_sq = dis_sq * 2.0f * 2.0f;
        }
        const f32 edge_dis_sq = MtCollision::sqrDistance(own_pos_real, p_parts->mNodeEdgeBegin, nullptr);
        if (dis_sq > edge_dis_sq) {
            result = p_parts->mRouteInfoID;
        }
        if (result == 0) {
            const f32 target_pos_y = p_parts->mNodeRealPosEnd.y;
            if (target_pos_y > own_pos_real.y && target_pos_y - own_pos_real.y > climbHeight) {
                break;
            }
            const bool is_warp = p_parts->mRouteInfoID == 6;
            if (!is_warp) {
                if (own_pos_real.x >= p_parts->mMinX && p_parts->mMaxX >= own_pos_real.x && own_pos_real.z >= p_parts->mMinZ && p_parts->mMaxZ >= own_pos_real.z) {
                    result = p_parts->mRouteInfoID;
                }
            }
        }
        if (result != 0) {
            if (pDstDir != nullptr) {
                *pDstDir = nDDOMath::calcXZAngle(own_pos_real, p_parts->mNodeRealPosEnd);
            }
            if (pDstOfsPos != nullptr) {
                *pDstOfsPos = sWorldOffset::getInstance()->getOffsetPos(p_parts->mNodeRealPosEnd);
            }
            break;
        }
    }
    return result;
}

const cAIRouteInfoParts* cAIRouteInfo::searchTargetRoteInfo(u32 routeInfoID, u32 startNodeIdx) {
    if (mPartsInfo.mLength != 0) {
        u32 i = 0;
        do {
            const cAIRouteInfoParts* p_parts = static_cast<const cAIRouteInfoParts*>(mPartsInfo.getBuffer()[static_cast<int>(i)]);
            if (p_parts != nullptr) {
                if (p_parts->mRouteInfoID == routeInfoID) {
                    if (p_parts->mNodeIndexBegin >= startNodeIdx) {
                        return p_parts;
                    }
                }
            }
            i += 1u;
        } while (i < mPartsInfo.mLength);
    }
    return nullptr;
}

const MtDTI& cAIRouteInfoParts::getDTI() const {
    return cAIRouteInfoParts::DTI;
}

const MtDTI& cAIRouteInfo::getDTI() const {
    return cAIRouteInfo::DTI;
}

inline cAIRouteInfoParts::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIRouteInfoParts::MyDTI cAIRouteInfoParts::DTI("cAIRouteInfoParts", &::cAIObject::DTI, 96ul, 0u, 0u);

inline cAIRouteInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cAIRouteInfo::MyDTI cAIRouteInfo::DTI("cAIRouteInfo", &::cAIObject::DTI, 40ul, 0u, 0u);

template MtTypedArray<cAIRouteInfoParts>::~MtTypedArray();


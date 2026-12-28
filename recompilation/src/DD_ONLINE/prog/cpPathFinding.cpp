// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <system_error>
#include "cpPathFinding.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "aStage.h"
#include "../../XFramework/cAI.h"
#include "../../XFramework/cAIPathTrace.h"
#include "cAIRouteInfo.h"
#include "../../XFramework/cAISvPathFinding.h"
#include "../../XFramework/cUnit.h"
#include "cpComponent.h"
#include "../../generated/shared/nDDOMath.h"
#include "nDDOUtility.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "../../XFramework/sAI.h"
#include "sAIExt.h"
#include "../../XFramework/sArea.h"
#include "sAreaExt.h"
#include "../../XFramework/sCollision.h"
#include "sCollisionExt.h"
#include "../../XFramework/sMain.h"
#include "sWorldOffset.h"
#include "../../XFramework/uCoord.h"
#include "uDDOModel.h"
#include "uStageParts.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpPathFinding::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpPathFinding::MyDTI cpPathFinding::DTI("cpPathFinding", &::cpComponent::DTI, 256ul, 0u, 0u);

MtObject* cpPathFinding::MyDTI::newInstance() const {
    return new (16u) cpPathFinding;
}

void* cpPathFinding::operator new(size_t sz, u32 align) {
    return cpPathFinding::getAllocator()->memAlloc(sz, align, cpPathFinding::DTI.getID());
}

cpPathFinding::cpPathFinding() : mpModel(nullptr), mpNavTrace(nullptr), mMeshUpdateFrame(0.0f), mTraceRange(100.0f), mTraceEndRange(100.0f), mTimer(0.0f), mClimbHeight(220.0f), mDismountHeight(200.0f), mJumpDistance(700.0f) {
    mTraceResult = 0u;
    mOldResult = 0u;
    mOldTargetRealPos = MtVector3::Zero;
    mOldOwnerRealPos = MtVector3::Zero;
    mTraceTargetRealPos = MtVector3::Zero;
    mOldNextRealPos = MtVector3::Zero;
    mOldDir = 0.0f;
    mOldLength = 0.0f;
    mOnAimGrand = false;
    mOnFloatEnemy = false;
    mForceUpdate = true;
    mAutoBackCheck = false;
    mCheckRouteInfoID.set(1u);
    mCheckRouteInfoID.set(2u);
    mCheckRouteInfoID.set(3u);
    mUseMeshUID = 0u;
}

cpPathFinding::~cpPathFinding() {
    if (mpNavTrace == nullptr) {
        return;
    }
    delete mpNavTrace;
    mpNavTrace = nullptr;
}

void cpPathFinding::setup() {
    cpComponent::setup();
    mpModel = static_cast<uDDOModel*>(mpOwner);
    cAISvNavPathFinding* p_sv = static_cast<sAIExt*>(sAI::getInstance())->getNavigationMeshService();
    if (p_sv == nullptr) {
        return;
    }
    
    cAINavPathTrace* p_nav = mpNavTrace;
    if (p_nav == nullptr) {
        p_nav = new (16u) cAINavPathTrace;
        if (p_nav != nullptr) {
            p_nav->mpPath = p_sv;
            p_nav->mMatrixIndex = 0;
            p_nav->mSizeEnable = true;
            p_nav->mPathRevision = true;
            // workaround
            *reinterpret_cast<bool*>(reinterpret_cast<u8*>(p_nav) + 0x321) = true;
            p_nav->mBackCheck = false;
            p_nav->mSecurityCost = 400.0f;
            p_nav->mInterruption = true;
            p_nav->mInterruptionAttribute = cAIPathTrace::INTERRUPTION_LINK;
            p_nav->mOffset = 50.0f;
            // workaround
            *reinterpret_cast<f32*>(reinterpret_cast<u8*>(p_nav) + 0x2ec) = 100.0f;
        }
    }
    mpNavTrace = p_nav;
}

void cpPathFinding::move() {
    sAI* t0 = sAI::getInstance();
    MtVector3 frame72(sWorldOffset::getInstance()->getOffsetPos(mOldOwnerRealPos));
    MtVector3 frame88(sWorldOffset::getInstance()->getOffsetPos(mOldTargetRealPos));
    cAISvNavPathFinding* p_nav_path = static_cast<sAIExt*>(t0)->getNavigationMeshService(frame72, frame88);
    if (p_nav_path == nullptr) {
        return;
    }
    u32 now_uid = static_cast<sAIExt*>(sAI::getInstance())->getNavigationMeshUID(p_nav_path);
    if (mUseMeshUID == now_uid) {
        return;
    }
    mForceUpdate = true;
    mUseMeshUID = now_uid;
    mpNavTrace->reset(false);
}

void cpPathFinding::kill() {
}

void cpPathFinding::updatePtr() {
    this->cpComponent::updatePtr();
    if (mpModel == nullptr) {
        return;
    }
    if (mpModel->isEnable()) {
        return;
    }
    mpModel = nullptr;
}

void cpPathFinding::setTraceRange(f32 range) {
    mTraceRange = !(range > 50.0f) ? 50.0f : range;
    mTraceEndRange = mTraceRange;
}

u32 cpPathFinding::trace(const MtVector3& TargetPos, MtVector3& NextPos, f32& NextDir) {
    mTraceResult = traceCore(TargetPos, NextPos, NextDir);
    return mTraceResult;
}

__attribute__((weak)) u32 cpPathFinding::traceCore(const MtVector3& TargetPos, MtVector3& NextPos, f32& NextDir) {
    DDON_STUB("cpPathFinding::traceCore")
    return {};
}

bool cpPathFinding::isTraceLink(const MtVector3& pos) {
    uDDOModel* p_owner = mpModel;
    if (!p_owner) {
        return false;
    }
    cAISvNavPathFinding* p_nav_path = static_cast<sAIExt*>(sAI::getInstance())->getNavigationMeshService(p_owner->getWorldPos());
    if (!p_nav_path) {
        return false;
    }
    cAIGraph::Node* p_node = p_nav_path->getNode(true, pos, false);
    if (!p_node) {
        return false;
    }
    cAIGraph::Link* p_link = p_node->mpLink;
    if (!p_link) {
        return false;
    }
    return p_link->mEnable;
}

u32 cpPathFinding::getRouteInfo(MtVector3* pDstOfsPos, f32* pDstDir, f32 dis) const {
    if (mpModel != nullptr) {
        return mRouteInfo.getRouteInfoTiming(pDstOfsPos, pDstDir, mpModel->getWorldPos(), dis, mClimbHeight);
    } else {
        return 0;
    }
}

const cAIRouteInfoParts* cpPathFinding::searchTargetRoteInfo(u32 routeInfoID) {
    if (mpNavTrace != nullptr) {
        if (mpNavTrace->mSearchState == 2) {
            return mRouteInfo.searchTargetRoteInfo(routeInfoID, mpNavTrace->getCurrentNode());
        } else {
            return mRouteInfo.searchTargetRoteInfo(routeInfoID, 0u);
        }
    } else {
        return nullptr;
    }
}

bool cpPathFinding::isRouteInfo() const {
    return mRouteInfo.mPartsInfo.mLength != 0;
}

const MtDTI& cpPathFinding::getDTI() const {
    return cpPathFinding::DTI;
}

void cpPathFinding::setOwner(MtObject* pOwner) {
    mpOwner = pOwner;
    mpModel = static_cast<uDDOModel*>(pOwner);
}


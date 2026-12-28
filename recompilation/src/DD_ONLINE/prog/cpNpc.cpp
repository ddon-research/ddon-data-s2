// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpNpc.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "cComponentManager.h"
#include "cpComponent.h"
#include "cpEnemyThink.h"
#include "cpRootComponent.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cpNpc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpNpc::MyDTI cpNpc::DTI("cpNpc", &::cpComponent::DTI, 88ul, 0u, 0u);

MtObject* cpNpc::MyDTI::newInstance() const {
    return new (16u) cpNpc;
}

void* cpNpc::operator new(size_t sz, u32 align) {
    return cpNpc::getAllocator()->memAlloc(sz, align, cpNpc::DTI.getID());
}

void cpNpc::move() {
    MtObject* pOwner = getOwner();
    if (pOwner != nullptr) {
        const MtDTI& t0 = pOwner->getDTI();
        MT_CTSTR v0_1 = uEnemy::DTI.mName;
        for (const MtDTI* v0_0 = &t0;;) {
            if (v0_1 == v0_0->mName) {
                uEnemy* pEnemy = static_cast<uEnemy*>(pOwner);
                if (pEnemy->mComponentMgr.mpRootComponent != nullptr) {
                    cpComponent* t1 = pEnemy->mComponentMgr.mpRootComponent->find(cpEnemyThink::DTI, true, true);
                    if (t1 != nullptr) {
                        cpEnemyThink* pThink = static_cast<cpEnemyThink*>(t1);
                        pThink->mIsThinkStop = true;
                        static_cast<uDDOModel*>(pOwner)->setGpCategory(5);
                    }
                }
                return;
            } else {
                if (v0_0->mpParent != nullptr) {
                    v0_0 = v0_0->mpParent;
                } else {
                    break;
                }
            }
        }
    }
}

cpNpc::cpNpc() {
    mNpcId = 0;
}

cpNpc::cpNpc(u32 npcId) {
    mNpcId = npcId;
}

cpNpc::~cpNpc() {
}

void cpNpc::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mNpcId", &mNpcId, 0u, 0u);
}

const MtDTI& cpNpc::getDTI() const {
    return cpNpc::DTI;
}


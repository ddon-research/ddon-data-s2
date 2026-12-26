// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cLayoutSetNpc.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "cContextInstance.h"
#include "cContextInterface.h"
#include "cLayoutSet.h"
#include "cSetInfoNpc.h"
#include "../../XFramework/cUnit.h"
#include "cpLayout.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nLayout.h"
#include "../../generated/shared/nSound.constants.h"
#include "rLayout.h"
#include "rLayoutGroupParam.h"
#include "sContextManager.h"
#include "sControlManager.h"
#include "sGame.h"
#include "sNpcManager.h"
#include "../../XFramework/sRemoteProcedure.h"
#include "sSetManager.h"
#include "sTalkManager.h"
#include "sWorldOffset.h"
#include "uControl.h"
#include "uControlNpc.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cLayoutSetNpc::getDTI() const {
    return cLayoutSetNpc::DTI;
}

void* cLayoutSetNpc::operator new(size_t sz, u32 align) {
    return cLayoutSetNpc::getAllocator()->memAlloc(sz, align, cLayoutSetNpc::DTI.getID());
}

cLayoutSetNpc::cLayoutSetNpc() {
}

cLayoutSetNpc::~cLayoutSetNpc() {
    kill();
}

void cLayoutSetNpc::setup() {
    this->cLayoutSet::setup();
}

void cLayoutSetNpc::move() {
    this->cLayoutSet::move();
}

void cLayoutSetNpc::finish() {
    deleteAllUnit();
}

void cLayoutSetNpc::createProperty(MtPropertyList& s) {
}

__attribute__((weak)) MtObject* cLayoutSetNpc::setLayoutUnit(rLayout* pLayout, u32 no, bool isFroceSet, u32 mode) {
    DDON_STUB("cLayoutSetNpc::setLayoutUnit")
    return nullptr;
}

bool cLayoutSetNpc::deleteAllUnit() {
    bool ret = false;
    for (u32 i = 0; i < mUnitArray.length(); i++) {
        uControlNpc* pUnit = static_cast<uControlNpc*>(mUnitArray[i]);
        if (pUnit == nullptr) {
            continue;
        }
        if (pUnit->getObjModel() != nullptr && sTalkManager::getInstance()->getTalkTarget() == pUnit->getObjModel()) {
            continue;
        }
        sControlManager::getInstance()->releaseUnit(pUnit);
        ret = true;
    }
    return ret;
}

MtObject* cLayoutSetNpc::getUnit(u32 id) {
    if (mUnitArray.mLength != 0) {
        u32 i = 0;
        do {
            uControlNpc* pCB = static_cast<uControlNpc*>(mUnitArray.mpArray[i]);
            if (pCB != nullptr) {
                if (pCB->mLayout.mSetNo == static_cast<int>(id)) {
                    return pCB;
                }
            }
            i += 1u;
        } while (i < mUnitArray.mLength);
    }
    return nullptr;
}

__attribute__((weak)) uControlNpc* cLayoutSetNpc::createUnitNpc(const rLayout::SetInfo* psi) {
    DDON_STUB("cLayoutSetNpc::createUnitNpc")
    return nullptr;
}

__attribute__((weak)) uControlNpc* cLayoutSetNpc::createControl(nLayout::stUniqueID* pUniqueId, cSetInfoNpc* pSetInfoNpc, cContextInstNpc* pContext) {
    DDON_STUB("cLayoutSetNpc::createControl")
    return nullptr;
}

bool cLayoutSetNpc::isUseUnitData() const {
    return false;
}

inline cLayoutSetNpc::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cLayoutSetNpc::MyDTI cLayoutSetNpc::DTI("cLayoutSetNpc", &::cLayoutSet::DTI, 136ul, 0u, 0u);

MtObject* cLayoutSetNpc::MyDTI::newInstance() const {
    return new (16u) cLayoutSetNpc;
}


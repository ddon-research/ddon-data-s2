// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cpContentsEnemy.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cpActionManager.h"
#include "cpComponent.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "sQuestManagerExt.h"
#include "uDDOModel.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cpContentsEnemy::getDTI() const {
    return cpContentsEnemy::DTI;
}

void* cpContentsEnemy::operator new(size_t sz, u32 align) {
    return cpContentsEnemy::getAllocator()->memAlloc(sz, align, cpContentsEnemy::DTI.getID());
}

__attribute__((weak)) void cpContentsEnemy::move() {
    DDON_STUB("cpContentsEnemy::move")
    /* stub */
}

cpContentsEnemy::cpContentsEnemy() {
    mOldBuffLevel = 0;
    mFlgBaphometFoundationAction = false;
    mIsDivideSetupOld = false;
}

cpContentsEnemy::~cpContentsEnemy() {
}

inline cpContentsEnemy::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cpContentsEnemy::MyDTI cpContentsEnemy::DTI("cpContentsEnemy", &::cpComponent::DTI, 88ul, 0u, 0u);

MtObject* cpContentsEnemy::MyDTI::newInstance() const {
    return new (16u) cpContentsEnemy;
}


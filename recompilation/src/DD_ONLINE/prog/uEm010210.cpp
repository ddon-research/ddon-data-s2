// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEm010210.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cContextInstance.h"
#include "cThinkMgr.h"
#include "cpActionManager.h"
#include "cpActionRequest.h"
#include "cpEnemyThink.h"
#include "cpOcdCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "sEnemyManager.h"
#include "../../XFramework/sMain.h"
#include "sUnitManager.h"
#include "../../XFramework/uBaseModel.h"
#include "uCharacter.h"
#include "uDDOModel.h"
#include "uEm4Leg.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& uEm010210::getDTI() const {
    return uEm010210::DTI;
}

void uEm010210::setup() {
    this->uEnemy::setup();
    cContextInstance* pCon = getContextInst();
    if (pCon == nullptr) {
        return;
    }
    if (!this->uDDOModel::mIsEnemy) {
        return;
    }
    reinterpret_cast<cContextInstEm*>(pCon)->mBellowTimer = 0.0f;
}

__attribute__((weak)) void uEm010210::move() {
    DDON_STUB("uEm010210::move")
    /* stub */
}

inline uEm010210::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEm010210::MyDTI uEm010210::DTI("uEm010210", &::uEm4Leg::DTI, 23744ul, 0u, 0u);

MtObject* uEm010210::MyDTI::newInstance() const {
    return new (16u) uEm010210;
}


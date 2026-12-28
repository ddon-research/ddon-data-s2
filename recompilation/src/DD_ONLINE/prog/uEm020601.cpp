// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEm020601.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cpActionManager.h"
#include "../../generated/shared/nErosionEnemyBase.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uDDOModel.h"
#include "uEm2LegFlyL.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uEm020601::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEm020601::MyDTI uEm020601::DTI("uEm020601", &::uEm2LegFlyL::DTI, 23744ul, 0u, 0u);

MtObject* uEm020601::MyDTI::newInstance() const {
    return new (16u) uEm020601;
}

void uEm020601::setupActionList() {
    // workaround
    enum {
        ACT_BANK_PERSONAL = 4,
    };
    // workaround
    extern const cActList Enemy020601ActionList[6] __asm__("_ZN18nEnemyAction02060121Enemy020601ActionListE");
    uEm2LegFlyL::setupActionList();
    if (getActMgrPtr() != nullptr) {
        getActMgrPtr()->setActionList(ACT_BANK_PERSONAL, Enemy020601ActionList, nullptr);
    }
}

void uEm020601::callbackChangeErosionRealLevel(nErosionEnemyBase::EROSION_LEVEL level, nErosionEnemyBase::EROSION_LEVEL oldLevel) {
    this->uEnemy::callbackChangeErosionRealLevel(level, oldLevel);
}

const MtDTI& uEm020601::getDTI() const {
    return uEm020601::DTI;
}


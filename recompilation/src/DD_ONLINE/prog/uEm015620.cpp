// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "uEm015620.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "cOcdInfo.h"
#include "cpOcdCtrl.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uDDOModel.h"
#include "uEmFloat.h"
#include "uEnemy.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

namespace nEnemy { extern cOcdInfo FloatEnemyOcdEnemyList[3]; }

inline uEm015620::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uEm015620::MyDTI uEm015620::DTI("uEm015620", &::uEmFloat::DTI, 23744ul, 0u, 0u);

MtObject* uEm015620::MyDTI::newInstance() const {
    return new (16u) uEm015620;
}

void uEm015620::registOcdList(bool initSet) {
    uEmFloat::registOcdList(initSet);
    getOcdCtrlPtr()->setOcdList(nObjCondition::OCD_BANK_ENEMY, ::nEnemy::FloatEnemyOcdEnemyList, 3);
}

const MtDTI& uEm015620::getDTI() const {
    return uEm015620::DTI;
}


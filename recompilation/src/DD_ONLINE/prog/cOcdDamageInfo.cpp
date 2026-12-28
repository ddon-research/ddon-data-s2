// Reconstructed from the game's DWARF debug information.
#include <new>
#include <stdio.h>
#include <string.h>
#include <system_error>
#include "cOcdDamageInfo.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cHitInfoAfter.h"
#include "../../generated/shared/nDDOGame.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "nObjCollision.h"
#include "../../generated/shared/nSound.constants.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cOcdDamageInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cOcdDamageInfo::MyDTI cOcdDamageInfo::DTI("cOcdDamageInfo", &::MtObject::DTI, 1648ul, 0u, 0u);

MtObject* cOcdDamageInfo::MyDTI::newInstance() const {
    return new (16u) cOcdDamageInfo;
}

cOcdDamageInfo::cOcdDamageInfo() {
    clear();
}

void cOcdDamageInfo::getInfoFromCM(const cHitInfoAfterCommon& info) {
}

cOcdDamageInfo::stDamageData* cOcdDamageInfo::getOcdDataFromUID(u32 OcdUID) {
    u32 bank = OcdUID & 0xf000;
    if (bank != 0x1000) {
        MT_CHAR str[256];
        sprintf(str, " %s : 状態異常へのダメージはバットステータスのみ想定しています。", __FUNCTION__);
        return nullptr;
    }
    u32 index = (OcdUID & 0xffff0fff) - 1;
    return getOcdDataFromIndex(index);
}

cOcdDamageInfo::stDamageData* cOcdDamageInfo::getOcdDataFromIndex(u32 index) {
    return &mOcdBadData[index];
}

cOcdDamageInfo::stDamageData* cOcdDamageInfo::getOcdDataEnchantTarget(nDDOGame::ELEMENT_TYPE type) {
    switch (static_cast<unsigned int>(type - 2)) {
        case 0:
        {
            return &mOcdBadData[11];
        }
        case 1:
        {
            return &mOcdBadData[12];
        }
        case 2:
        {
            return &mOcdBadData[13];
        }
        case 3:
        {
            return &mOcdBadData[14];
        }
        case 4:
        {
            return &mOcdBadData[15];
        }
        default:
        {
            return nullptr;
        }
    }
}

const MtDTI& cOcdDamageInfo::getDTI() const {
    return cOcdDamageInfo::DTI;
}


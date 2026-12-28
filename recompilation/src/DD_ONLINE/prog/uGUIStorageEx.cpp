// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include <system_error>
#include "uGUIStorageEx.h"
#include "Protocol/PacketData/Item.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uGUIItem01.h"
#include "uGUIItemBaggageEx.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline uGUIStorageEx::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

uGUIStorageEx::MyDTI uGUIStorageEx::DTI("uGUIStorageEx", &::uGUIItemBaggageEx::DTI, 6720ul, 0u, 0u);

MtObject* uGUIStorageEx::MyDTI::newInstance() const {
    return new (16u) uGUIStorageEx;
}

void* uGUIStorageEx::operator new(size_t sz, u32 align) {
    return uGUIStorageEx::getAllocator()->memAlloc(sz, align, uGUIStorageEx::DTI.getID());
}

uGUIStorageEx::uGUIStorageEx(const uGUIItemBaggageEx::START_STORAGE_DATA* pStorage) : uGUIItemBaggageEx(pStorage) {
}

uGUIStorageEx::~uGUIStorageEx() {
}

uGUIItemBase01* uGUIStorageEx::createShareUnit() {
    uGUIStorageEx* pUnit = nullptr;
    if (mpShareUnit == nullptr) {
        pUnit = new (16u) uGUIStorageEx(mShareUnitStartStorage);
        mpShareUnit = pUnit;
        if (pUnit != nullptr) {
            pUnit->mIsShareSameUnit = true;
        }
    }
    return pUnit;
}

__attribute__((weak)) void uGUIStorageEx::createStorageListCore(nItem::E_STORAGE_TYPE exclusionStorage) {
    DDON_STUB("uGUIStorageEx::createStorageListCore")
    /* stub */
}

const MtDTI& uGUIStorageEx::getDTI() const {
    return uGUIStorageEx::DTI;
}

bool uGUIStorageEx::isUseBaggage() {
    return false;
}


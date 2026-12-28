// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cBitCtrl.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtProperty.h"
#include "../../MT/MtPropertyList.h"
#include "../../XFramework/cResource.h"
#include "rBitTable.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cBitCtrl::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cBitCtrl::MyDTI cBitCtrl::DTI("cBitCtrl", &::MtObject::DTI, 32ul, 0u, 0u);

MtObject* cBitCtrl::MyDTI::newInstance() const {
    return new (16u) cBitCtrl;
}

void* cBitCtrl::operator new(size_t sz, u32 align) {
    return cBitCtrl::getAllocator()->memAlloc(sz, align, cBitCtrl::DTI.getID());
}

cBitCtrl::cBitCtrl() {
    mpBitTableRes = nullptr;
    mOldBitData = 0;
    mCurrentBitData = 0;
}

cBitCtrl::~cBitCtrl() {
    if (mpBitTableRes == nullptr) {
        return;
    }
    mpBitTableRes->release();
    mpBitTableRes = nullptr;
}

void cBitCtrl::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mpBitTableRes", "resource", reinterpret_cast<MT_MFUNC>(&::cBitCtrl::getResource), reinterpret_cast<MT_MFUNC>(&::cBitCtrl::setResource), 0u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mCurrentBitData", &mCurrentBitData, 0u, 0u);
}

static auto ddon_emit_0x01951250 __attribute__((used)) = &cBitCtrl::getResource;

void cBitCtrl::setResource(rBitTable* pRes) {
    if (pRes == nullptr) {
        return;
    }
    if (mpBitTableRes != nullptr) {
        mpBitTableRes->release();
        mpBitTableRes = nullptr;
    }
    mpBitTableRes = pRes;
    pRes->addRef();
}

BitData cBitCtrl::changeBitDataMaskOr(BitData mask) {
    mCurrentBitData = mask | mCurrentBitData;
    return mCurrentBitData;
}

BitData cBitCtrl::doBitCommand(u32 index, u32 commandSet) {
    u32 command = getBitCommandFromRes(index);
    if (commandSet != 0xffffffff && commandSet != 4) {
        command = commandSet;
    }
    BitData data = 0;
    switch (command) {
    case 0:
        data = setBitDataWithRes(index);
        break;
    case 1:
        data = changeBitDataWithResOr(index);
        break;
    case 3:
        data = changeBitDataWithResAnd(index);
        break;
    case 2:
        data = changeBitDataWithResCut(index);
        break;
    }
    return data;
}

const MtDTI& cBitCtrl::getDTI() const {
    return cBitCtrl::DTI;
}


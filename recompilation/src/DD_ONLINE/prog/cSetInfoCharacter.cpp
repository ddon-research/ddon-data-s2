// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cSetInfoCharacter.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "cSetInfo.h"
#include "cSetInfoCoord.h"
#include "../../XFramework/cUnit.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#include "uCharacter.h"
#include "uControl.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cSetInfoCharacter::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cSetInfoCharacter::MyDTI cSetInfoCharacter::DTI("cSetInfoCharacter", &::cSetInfoCoord::DTI, 72ul, 0u, 0u);

MtObject* cSetInfoCharacter::MyDTI::newInstance() const {
    return new (16u) cSetInfoCharacter;
}

cSetInfoCharacter::cSetInfoCharacter() {
}

cSetInfoCharacter::~cSetInfoCharacter() {
}

void cSetInfoCharacter::createProperty(MtPropertyList& s) {
    this->cSetInfoCoord::createProperty(s);
}

void cSetInfoCharacter::createToolProperty(MtPropertyList& s) {
}

bool cSetInfoCharacter::load(MtDataReader& r) {
    return this->cSetInfoCoord::load(r);
}

bool cSetInfoCharacter::save(MtDataWriter& w) {
    return this->cSetInfoCoord::save(w);
}

MtUI* cSetInfoCharacter::createUI(MtProperty& prop) {
    return this->cSetInfoCoord::createUI(prop);
}

bool cSetInfoCharacter::applyInfo(cUnit* pu) const {
    bool isValidUnitToApplyInfo = cSetInfoCoord::applyInfo(pu);
    if (!isValidUnitToApplyInfo) {
        return false;
    }
    return pu->isKindOf(uControl::DTI) || pu->isKindOf(uCharacter::DTI);
}

void cSetInfoCharacter::copy(cSetInfo* p) {
    this->cSetInfoCoord::copy(p);
    const MtDTI& t0 = p->getDTI();
    MT_CTSTR v0_1 = cSetInfoCharacter::DTI.mName;
    for (const MtDTI* v0_0 = &t0;;) {
        if (v0_1 == v0_0->mName) {
            break;
        } else {
            if (v0_0->mpParent != nullptr) {
                v0_0 = v0_0->mpParent;
            } else {
                break;
            }
        }
    }
}

const MtDTI& cSetInfoCharacter::getDTI() const {
    return cSetInfoCharacter::DTI;
}


// Reconstructed from the game's DWARF debug information.
#include <new>
#include <system_error>
#include "cDDOParam.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtPropertyList.h"
#include "../../generated/shared/nGUIExt.constants.h"
#include "../../generated/shared/nGUIItem.constants.h"
#include "../../generated/shared/nSound.constants.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cDDOParam::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cDDOParam::MyDTI cDDOParam::DTI("cDDOParam", &::MtObject::DTI, 8ul, 0u, 0u);

MtObject* cDDOParam::MyDTI::newInstance() const {
    return new (16u) cDDOParam;
}

void cDDOParam::createProperty(MtPropertyList& s) {
}

const MtDTI& cDDOParam::getDTI() const {
    return cDDOParam::DTI;
}


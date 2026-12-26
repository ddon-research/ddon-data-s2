// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cUnitTest.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline cUnitTest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cUnitTest::MyDTI cUnitTest::DTI("cUnitTest", &::MtObject::DTI, 8ul, 0u, 1u);

MtObject* cUnitTest::MyDTI::newInstance() const {
    return nullptr;
}


// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cBlendState.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cBlendState::getDTI() const {
    return cBlendState::DTI;
}

cBlendState::cBlendState() {
    const SO_HANDLE bs_handle[34] = {
        0x805701edu, 0x0f09b1eeu, 0xe74f31efu, 0x681181f0u, 0x205221f1u, 0x9861a1f2u, 0x8150b1f3u, 0xff7991f4u, 0xe64881f5u, 0x2fc8a1f6u, 0xb52991f7u, 0xbfd781f8u,
        0xb444c206u, 0xcf066207u, 0xb444c206u, 0xa81e5208u, 0x3e2921f9u, 0x627fb1fau, 0x257fb1fbu, 0x3dc9a1fcu, 0x7ac9a1fdu, 0xc24951feu, 0x3d3771ffu, 0xa50c0200u,
        0x62816201u, 0xfaba1202u, 0xdb05d203u, 0xcb412204u, 0x1cf1d205u, 0x05598209u, 0xb293520au, 0x05598209u, 0xed25420bu, 0x6ceb820cu,
    };
    for (u32 ui = 0; ui < 34; ui++) {
        mBSHandle[ui] = bs_handle[ui];
    }
}

cBlendState::~cBlendState() {
}

inline cBlendState::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cBlendState::MyDTI cBlendState::DTI("cBlendState", &::MtObject::DTI, 144ul, 0u, 0u);

MtObject* cBlendState::MyDTI::newInstance() const {
    return new (16u) cBlendState;
}

inline void* cBlendState::operator new(size_t sz, u32 align) {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::cBlendState::DTI)->memAlloc(sz, align, ::cBlendState::DTI.getID());
}


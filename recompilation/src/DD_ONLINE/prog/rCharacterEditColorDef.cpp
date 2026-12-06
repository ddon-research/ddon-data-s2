// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rCharacterEditColorDef.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtColor.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtDataReader.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../MT/MtObject.h"
#include "cCharacterEditPaletteBase.h"
#include "rTbl2.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

const MtDTI& cCharacterEditColorDef::getDTI() const {
    return cCharacterEditColorDef::DTI;
}

inline cCharacterEditColorDef::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

cCharacterEditColorDef::MyDTI cCharacterEditColorDef::DTI("cCharacterEditColorDef", &::cCharacterEditPaletteBase::DTI, 64ul, 0u, 0u);

__attribute__((weak)) MtObject* cCharacterEditColorDef::MyDTI::newInstance() const {
    return new (16u) cCharacterEditColorDef;
}

const MtDTI& rCharacterEditColorDef::getDTI() const {
    return rCharacterEditColorDef::DTI;
}

bool rCharacterEditColorDef::loadData(MtDataReader& r, cCharacterEditColorDef* pData) {
    // Approximate from the ELF
    pData->loadData(r);
    u32 t1 = r.mSeekPt;
    u32 t2 = r.mBufsiz;
    if (t1 >= t2) {
        if (r.refill()) {
            u32 t4 = r.mSeekPt;
            u8* t5 = r.mBuffer;
            u8 t6 = t5[r.mSeekPt];
            r.mSeekPt = t4 + 1u;
            pData->mUse = t6 != 0;
            f32 t7 = r.readF32();
            f32 t8 = r.readF32();
            f32 t9 = r.readF32();
            f32 t10 = r.readF32();
            u32 r32 = r.readU32();
            u32 g32 = r.readU32();
            u32 b32 = r.readU32();
            u32 a32 = r.readU32();
            pData->mColor.x = t7;
            pData->mColor.y = t8;
            pData->mColor.z = t9;
            pData->mColor.w = t10;
            pData->mUIColor.rgba = static_cast<unsigned int>(((static_cast<unsigned long>(a32 * 0x1000000u) | static_cast<unsigned long>((b32 * 0x10000u) & 0xFF0000u)) | static_cast<unsigned long>(static_cast<unsigned char>(r32))) | static_cast<unsigned long>(static_cast<unsigned short>(g32 * 256u)));
            return true;
        } else {
            pData->mUse = false;
            f32 t7 = r.readF32();
            f32 t8 = r.readF32();
            f32 t9 = r.readF32();
            f32 t10 = r.readF32();
            u32 r32 = r.readU32();
            u32 g32 = r.readU32();
            u32 b32 = r.readU32();
            u32 a32 = r.readU32();
            pData->mColor.x = t7;
            pData->mColor.y = t8;
            pData->mColor.z = t9;
            pData->mColor.w = t10;
            pData->mUIColor.rgba = static_cast<unsigned int>(((static_cast<unsigned long>(a32 * 0x1000000u) | static_cast<unsigned long>((b32 * 0x10000u) & 0xFF0000u)) | static_cast<unsigned long>(static_cast<unsigned char>(r32))) | static_cast<unsigned long>(static_cast<unsigned short>(g32 * 256u)));
            return true;
        }
    } else {
        u8* t5 = r.mBuffer;
        u8 t6 = t5[r.mSeekPt];
        r.mSeekPt = t1 + 1u;
        pData->mUse = t6 != 0;
        f32 t7 = r.readF32();
        f32 t8 = r.readF32();
        f32 t9 = r.readF32();
        f32 t10 = r.readF32();
        u32 r32 = r.readU32();
        u32 g32 = r.readU32();
        u32 b32 = r.readU32();
        u32 a32 = r.readU32();
        pData->mColor.x = t7;
        pData->mColor.y = t8;
        pData->mColor.z = t9;
        pData->mColor.w = t10;
        pData->mUIColor.rgba = static_cast<unsigned int>(((static_cast<unsigned long>(a32 * 0x1000000u) | static_cast<unsigned long>((b32 * 0x10000u) & 0xFF0000u)) | static_cast<unsigned long>(static_cast<unsigned char>(r32))) | static_cast<unsigned long>(static_cast<unsigned short>(g32 * 256u)));
        return true;
    }
}

MT_CTSTR rCharacterEditColorDef::getExt() const {
    return "edt_color_def";
}

u32 rCharacterEditColorDef::getDataVersion() const {
    return 34;
}

inline rCharacterEditColorDef::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rCharacterEditColorDef::MyDTI rCharacterEditColorDef::DTI("rCharacterEditColorDef", &::rTbl2Base::DTI, 128ul, 0u, 0u);

MtObject* rCharacterEditColorDef::MyDTI::newInstance() const {
    return new (16u) rCharacterEditColorDef;
}

template cCharacterEditColorDef* rTbl2<cCharacterEditColorDef>::getData(unsigned int);

template bool rTbl2<cCharacterEditColorDef>::load(MtStream&);

// Approximate from the ELF
template bool rTbl2<cCharacterEditColorDef>::loadCore(MtDataReader&);

template const cCharacterEditColorDef* rTbl2<cCharacterEditColorDef>::getData(unsigned int) const;

template unsigned int rTbl2<cCharacterEditColorDef>::getDataNum() const;

// Approximate from the ELF
template rTbl2<cCharacterEditColorDef>::~rTbl2();


// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rEffectAnim.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtMath.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtStream.h"
#include "cResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

__attribute__((weak)) void rEffectAnim::usage() {
}

const MtDTI& rEffectAnim::getDTI() const {
    return rEffectAnim::DTI;
}

MT_CTSTR rEffectAnim::getExt() const {
    return "ean";
}

bool rEffectAnim::load(MtStream& in) {
    // Approximate from the ELF
    u32 fileSize = in.getLength();
    if (fileSize != 0) {
        u8* pTempBuff = static_cast<u8*>(MtMemory::mpAllocatorType[7]->memAlloc(fileSize, 16u));
        if (pTempBuff != nullptr) {
            u32 readSize = in.read(static_cast<void*>(pTempBuff), fileSize);
            if (fileSize == readSize) {
                if (reinterpret_cast<EAN_HEADER*>(pTempBuff)->Magic == 0x4E4145) {
                    if (reinterpret_cast<EAN_HEADER*>(pTempBuff)->Version == 0x20120224) {
                        u32 t0 = reinterpret_cast<EAN_HEADER*>(pTempBuff)->ParamBuffSize;
                        if (t0 != 0) {
                            if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 120)) != 0) {
                                MtMemoryAllocator::getAllocator(rEffectAnim::DTI)->memFree(reinterpret_cast<void*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 120)));
                                *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 120) = 0;
                                mParamBuffSize = 0;
                                void* t1 = MtMemoryAllocator::getAllocator(rEffectAnim::DTI)->memAlloc(t0, 16u);
                                if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 120) = reinterpret_cast<unsigned long>(t1)) != 0) {
                                    memset(t1, 0, t0);
                                    mParamBuffSize = t0;
                                    unsigned int t2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(reinterpret_cast<EAN_HEADER*>(pTempBuff)) + 12);
                                    mSeqNum = t2;
                                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 116) = static_cast<unsigned int>(static_cast<unsigned long>((reinterpret_cast<EAN_HEADER*>(pTempBuff)->OptionFlag > 0u) * 16777216) | static_cast<unsigned long>(t2 & 0xFFFFFFu));
                                    memcpy(reinterpret_cast<void*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 120)), static_cast<const void*>(&pTempBuff[16]), t0);
                                    MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(pTempBuff));
                                    return true;
                                } else {
                                    MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(pTempBuff));
                                    return false;
                                }
                            } else {
                                mParamBuffSize = 0;
                                void* t1 = MtMemoryAllocator::getAllocator(rEffectAnim::DTI)->memAlloc(t0, 16u);
                                if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 120) = reinterpret_cast<unsigned long>(t1)) != 0) {
                                    memset(t1, 0, t0);
                                    mParamBuffSize = t0;
                                    unsigned int t2 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(reinterpret_cast<EAN_HEADER*>(pTempBuff)) + 12);
                                    mSeqNum = t2;
                                    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 116) = static_cast<unsigned int>(static_cast<unsigned long>((reinterpret_cast<EAN_HEADER*>(pTempBuff)->OptionFlag > 0u) * 16777216) | static_cast<unsigned long>(t2 & 0xFFFFFFu));
                                    memcpy(reinterpret_cast<void*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 120)), static_cast<const void*>(&pTempBuff[16]), t0);
                                    MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(pTempBuff));
                                    return true;
                                } else {
                                    MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(pTempBuff));
                                    return false;
                                }
                            }
                        } else {
                            MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(pTempBuff));
                            return false;
                        }
                    } else {
                        return false;
                    }
                } else {
                    return false;
                }
            } else {
                MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(pTempBuff));
                return false;
            }
        } else {
            return false;
        }
    } else {
        return false;
    }
}

bool rEffectAnim::save(MtStream& out) {
    // Approximate from the ELF
    MtDataWriter w(out, 4096u, 4096u);
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 120)) != 0) {
        u32 t0 = mParamBuffSize;
        u8* pTempBuff = static_cast<u8*>(MtMemory::mpAllocatorType[7]->memAlloc(t0 + 16u, 16u));
        if (pTempBuff != nullptr) {
            reinterpret_cast<EAN_HEADER*>(pTempBuff)->Magic = 0x4E4145;
            reinterpret_cast<EAN_HEADER*>(pTempBuff)->Version = 0x20120224;
            reinterpret_cast<EAN_HEADER*>(pTempBuff)->ParamBuffSize = mParamBuffSize;
            unsigned int t1 = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 116);
            reinterpret_cast<EAN_HEADER*>(pTempBuff)->SeqNum = t1;
            reinterpret_cast<EAN_HEADER*>(pTempBuff)->OptionFlag = mOptionFlag;
            memcpy(static_cast<void*>(&pTempBuff[16]), reinterpret_cast<const void*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 120)), mParamBuffSize);
            u32 writeSize = out.write(static_cast<const void*>(pTempBuff), t0 + 16u);
            MtMemory::mpAllocatorType[7]->memFree(static_cast<void*>(pTempBuff));
            return writeSize == (t0 + 16u);
        } else {
            return false;
        }
    } else {
        return false;
    }
}

__attribute__((weak)) void rEffectAnim::clear() {
    if (mpParamBuff != nullptr) {
        MtMemoryAllocator::getAllocator(rEffectAnim::DTI)->memFree(static_cast<void*>(mpParamBuff));
        mpParamBuff = nullptr;
    }
    mSeqIndexArray = nullptr;
    mParamBuffSize = 0;
    mSeqNum = 0;
    mOptionFlag = 0;
    setAttribute(ATTR_SAVEABLE | ATTR_CREATABLE | ATTR_NATIVE);
}

void rEffectAnim::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
}

MtUI* rEffectAnim::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

rEffectAnim::~rEffectAnim() {
    // Approximate from the ELF
    if ((*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 120)) == 0) {
        return;
    }
    MtMemoryAllocator::getAllocator(rEffectAnim::DTI)->memFree(reinterpret_cast<void*>(*reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 120)));
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(this) + 120) = 0;
}

inline rEffectAnim::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rEffectAnim::MyDTI rEffectAnim::DTI("rEffectAnim", &::cResource::DTI, 128ul, 0u, 0u);

MtObject* rEffectAnim::MyDTI::newInstance() const {
    // Approximate from the ELF
    return new (16u) rEffectAnim;
}


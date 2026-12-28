// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rSoundRequest.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtStream.h"
#include "cResource.h"
#include "../generated/shared/nSound.constants.h"
#include "rSoundBank.h"
#include "rSoundSpeakerSet.h"
#include "sResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline void* rSoundRequest::operator new(size_t sz, u32 align) {
    return MtMemoryAllocator::getAllocator(rSoundRequest::DTI)->memAlloc(sz, align, rSoundRequest::DTI.mID);
}

inline rSoundRequest::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rSoundRequest::MyDTI rSoundRequest::DTI("rSoundRequest", &::cResource::DTI, 232ul, 0u, 0u);

MtObject* rSoundRequest::MyDTI::newInstance() const {
    return new (16u) rSoundRequest;
}

void rSoundRequest::usage() {
}

rSoundRequest::~rSoundRequest() {
    u16* t0 = mpReqNoToIndexTbl;
    MtMemoryAllocator::getAllocator(rSoundRequest::DTI)->memFree(static_cast<void*>(t0));
    freeMemory();
}

void rSoundRequest::freeMemory() {
    // Approximate from the ELF
    void* v10_3;
    if (mpRawData != nullptr) {
        u8* v3_3;
        if (mElementNum == 0) {
            v3_3 = mpRawData;
        } else {
            u32 v0_0 = mElementNum;
            Element* v0_1 = mpElement;
            unsigned int i0_3 = 0;
            u32 v1_0;
            Element* v1_1;
            for (;;) {
                rSoundBank* t0 = v0_1[i0_3].mpBank;
                if (t0 == nullptr) {
                    v1_0 = v0_0;
                    v1_1 = v0_1;
                } else {
                    t0->release();
                    Element* t1 = mpElement;
                    t1[i0_3].mpBank = nullptr;
                    v1_0 = mElementNum;
                    v1_1 = t1;
                }
                if ((i0_3 + 1u) < v1_0) {
                    v0_0 = v1_0;
                    v0_1 = v1_1;
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
            v3_3 = mpRawData;
        }
        v10_3 = v3_3;
    } else {
        if (mBankList.mLength != 0) {
            u32 v4_0 = mBankList.mLength;
            unsigned int i4_3 = 0;
            u32 v5_0;
            for (;;) {
                MtObject* * t2 = mBankList.mpArray;
                MtObject* t3 = t2[static_cast<int>(i4_3)];
                if (t3 == nullptr) {
                    v5_0 = v4_0;
                } else {
                    static_cast<cResource*>(t3)->release();
                    v5_0 = mBankList.mLength;
                }
                if ((i4_3 + 1u) < v5_0) {
                    v4_0 = v5_0;
                    i4_3 += 1u;
                } else {
                    break;
                }
            }
        }
        MtObject* * t4 = mBankList.mpArray;
        if (t4 != nullptr) {
            MtAllocator* t5 = MtMemoryAllocator::getAllocator(MtArray::DTI);
            unsigned long t7 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t5) + 0);
            MtObject* * t8 = mBankList.mpArray;
            t5->memFree(static_cast<void*>(t8));
        }
        mBankList.mpArray = nullptr;
        mBankList.mBufsiz = 0;
        mBankList.mLength = 0;
        Element* v9_8;
        if (mElementNum == 0) {
            v9_8 = mpElement;
        } else {
            u32 v7_0 = mElementNum;
            unsigned int i7_3 = 0;
            Element* v7_8 = mpElement;
            u32 v8_0;
            Element* v8_7;
            for (;;) {
                rSoundBank* t9 = v7_8[i7_3].mpBank;
                if (t9 == nullptr) {
                    v8_0 = v7_0;
                    v8_7 = v7_8;
                } else {
                    t9->release();
                    Element* t10 = mpElement;
                    t10[i7_3].mpBank = nullptr;
                    v8_0 = mElementNum;
                    v8_7 = t10;
                }
                if ((i7_3 + 1u) < v8_0) {
                    v7_0 = v8_0;
                    i7_3 += 1u;
                    v7_8 = v8_7;
                } else {
                    v9_8 = v8_7;
                    break;
                }
            }
        }
        MtAllocator* t11 = MtMemoryAllocator::getAllocator(rSoundRequest::DTI);
        unsigned long t13 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t11) + 0);
        t11->memFree(static_cast<void*>(v9_8));
        void* t15 = mpSpeakerSets;
        MtAllocator* t16 = MtMemoryAllocator::getAllocator(rSoundRequest::DTI);
        unsigned long t18 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t16) + 0);
        t16->memFree(t15);
        void* t20 = mpSpeakers;
        MtAllocator* t21 = MtMemoryAllocator::getAllocator(rSoundRequest::DTI);
        unsigned long t23 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t21) + 0);
        t21->memFree(t20);
        void* t25 = mpDirectionalCurves;
        MtAllocator* t26 = MtMemoryAllocator::getAllocator(rSoundRequest::DTI);
        unsigned long t28 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t26) + 0);
        t26->memFree(t25);
        v10_3 = mpDirectionalCurveElements;
    }
    MtAllocator* t29 = MtMemoryAllocator::getAllocator(rSoundRequest::DTI);
    unsigned long t31 = *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(t29) + 0);
    t29->memFree(v10_3);
    mpRawData = nullptr;
    mpElement = nullptr;
    mElementNum = 0;
    mpDirectionalCurves = nullptr;
    mpDirectionalCurveElements = nullptr;
    mpSpeakerSets = nullptr;
    mpSpeakers = nullptr;
    mDirectionalCurveNum = 0;
    mDirectionalCurveElementNum = 0;
    mSpeakerSetNum = 0;
    mSpeakerNum = 0;
}

bool rSoundRequest::load(MtStream& in) {
    freeMemory();
    MtDataReader r(in, MtDataReader::DEFAULT_BUFFERSIZE);
    u32 size = r.getLength();
    mpRawData = static_cast<u8*>(memAlloc(size, 16u));
    if (mpRawData == nullptr) {
        return false;
    }
    r.read(mpRawData, size);
    ReadHeader* header = reinterpret_cast<ReadHeader*>(mpRawData);
    if (header->Magic != NativeFileMagic) {
        freeMemory();
        return false;
    }
    if (header->Version != NativeFileVersion) {
        freeMemory();
        return false;
    }
    setup();
    return createReqNoToIndexTbl();
}

void rSoundRequest::setup() {
    ReadHeader* header = reinterpret_cast<ReadHeader*>(mpRawData);
    mElementNum = header->numElement;
    mpElement = reinterpret_cast<Element*>(header + 1);
    for (u32 i = 0; i < mElementNum; i++) {
        if (mpElement[i].mBankFileNameTableIndex != -1) {
            uintptr_t* pOffsetTable = reinterpret_cast<uintptr_t*>(mpRawData + header->FilePathOffset);
            u8* pPath = mpRawData + pOffsetTable[mpElement[i].mBankFileNameTableIndex];
            mpElement[i].mpBank = static_cast<rSoundBank*>(sResource::getInstance()->create(rSoundBank::DTI, reinterpret_cast<MT_CTSTR>(pPath), 1u));
        }
    }
    mDirectionalCurveElementNum = header->numDirectionalCurveElement;
    mpDirectionalCurveElements = mpRawData + header->DirectionalCurveElementOffset;
    mDirectionalCurveNum = header->numDirectionalCurve;
    mpDirectionalCurves = mpRawData + header->DirectionalCurveOffset;
    rSoundSpeakerSetXml::DirectionalCurve* pcurve = static_cast<rSoundSpeakerSetXml::DirectionalCurve*>(mpDirectionalCurves);
    for (u32 i = 0; i < mDirectionalCurveNum; i++) {
        if (reinterpret_cast<intptr>(pcurve[i].mpElement) != -1) {
            pcurve[i].mpElement = &static_cast<rSoundSpeakerSetXml::DirectionalCurveElement*>(mpDirectionalCurveElements)[reinterpret_cast<intptr>(pcurve[i].mpElement)];
        } else {
            pcurve[i].mpElement = nullptr;
        }
    }
    mSpeakerNum = header->numSpeaker;
    mpSpeakers = mpRawData + header->SpeakerOffset;
    rSoundSpeakerSetXml::Speaker* pspk = static_cast<rSoundSpeakerSetXml::Speaker*>(mpSpeakers);
    for (u32 i = 0; i < mSpeakerNum; i++) {
        if (reinterpret_cast<intptr>(pspk[i].mpDirectionalCurve) != -1) {
            pspk[i].mpDirectionalCurve = &pcurve[reinterpret_cast<intptr>(pspk[i].mpDirectionalCurve)];
        } else {
            pspk[i].mpDirectionalCurve = nullptr;
        }
    }
    mSpeakerSetNum = header->numSpeakerSet;
    mpSpeakerSets = mpRawData + header->SpeakerSetOffset;
    rSoundSpeakerSetXml::SpeakerSet* pspk_set = static_cast<rSoundSpeakerSetXml::SpeakerSet*>(mpSpeakerSets);
    for (u32 i = 0; i < mSpeakerSetNum; i++) {
        if (reinterpret_cast<intptr>(pspk_set[i].mpSpeaker) != -1) {
            pspk_set[i].mpSpeaker = &pspk[reinterpret_cast<intptr>(pspk_set[i].mpSpeaker)];
        } else {
            pspk_set[i].mpSpeaker = nullptr;
        }
    }
    for (u32 i = 0; i < mElementNum; i++) {
        if (mpElement[i].mSpeakerSetIndex == -1) {
            mpElement[i].mpSpeakerSet = nullptr;
        } else {
            mpElement[i].mpSpeakerSet = &pspk_set[mpElement[i].mSpeakerSetIndex];
        }
    }
}

bool rSoundRequest::createReqNoToIndexTbl() {
    u32 maxReqNo = 0;
    for (u32 i = 0; i < mElementNum; i++) {
        if (maxReqNo < mpElement[i].mReqNo) {
            maxReqNo = mpElement[i].mReqNo;
        }
    }
    mReqNoToIndexTblNum = maxReqNo + 1;
    memFree(mpReqNoToIndexTbl);
    mpReqNoToIndexTbl = static_cast<u16*>(memAlloc(mReqNoToIndexTblNum * sizeof(u16), 16u));
    if (mpReqNoToIndexTbl == nullptr) {
        return false;
    }
    memset(mpReqNoToIndexTbl, 0xFF, mReqNoToIndexTblNum * sizeof(u16));
    for (u32 i = 0; i < mElementNum; i++) {
        if (mpElement[i].mReqNo != 0xFFFF) {
            mpReqNoToIndexTbl[mpElement[i].mReqNo] = i;
        }
    }
    return true;
}

bool rSoundRequest::save(MtStream& out) {
    if (mElementNum != 0) {
        MtDataWriter w(out, MtDataWriter::DEFAULT_BUFFERSIZE, MtDataWriter::DEFAULT_LABELSIZE);
        WriteHeader header;
        header.Magic = NativeFileMagic;
        header.Version = NativeFileVersion;
        header.numElement = mElementNum;
        header.padding = 0;
        header.numSpeakerSet = mSpeakerSetNum;
        header.numSpeaker = mSpeakerNum;
        header.numDirectionalCurve = mDirectionalCurveNum;
        header.numDirectionalCurveElement = mDirectionalCurveElementNum;
        w.write(&header, sizeof(header));
        w.writeLabel(mpElement);
        if (mpSpeakerSets != nullptr) {
            w.writeLabel(mpSpeakerSets);
        } else {
            w.writeSPtr(-1);
        }
        if (mpSpeakers != nullptr) {
            w.writeLabel(mpSpeakers);
        } else {
            w.writeSPtr(-1);
        }
        if (mpDirectionalCurves != nullptr) {
            w.writeLabel(mpDirectionalCurves);
        } else {
            w.writeSPtr(-1);
        }
        if (mpDirectionalCurveElements != nullptr) {
            w.writeLabel(mpDirectionalCurveElements);
        } else {
            w.writeSPtr(-1);
        }
        for (u32 i = 0; i < mElementNum; i++) {
            Element elm = mpElement[i];
            elm.mpBank = nullptr;
            elm.mpSpeakerSet = nullptr;
            elm.mpPackage = nullptr;
            w.write(&elm, sizeof(elm));
        }
        w.addLabel(mpElement);
        for (u32 i = 0; i < mBankList.size(); i++) {
            rSoundBank* pBnk = static_cast<rSoundBank*>(mBankList.mpArray[static_cast<s32>(i)]);
            w.writeLabel(pBnk);
        }
        for (u32 i = 0; i < mBankList.size(); i++) {
            rSoundBank* pBnk = static_cast<rSoundBank*>(mBankList.mpArray[static_cast<s32>(i)]);
            w.addLabel(pBnk);
            w.write(pBnk->getPath(), strlen(pBnk->getPath()) + 1);
        }
        w.align(16u);
        if (mpSpeakerSets != nullptr) {
            w.addLabel(mpSpeakerSets);
            rSoundSpeakerSetXml::SpeakerSet* pspk_set = static_cast<rSoundSpeakerSetXml::SpeakerSet*>(mpSpeakerSets);
            for (u32 i = 0; i < mSpeakerSetNum; i++, pspk_set++) {
                w.writeU32(pspk_set->mCoordinate);
                w.writeU32(pspk_set->mSpeakerNum);
                if (pspk_set->mpSpeaker != nullptr) {
                    w.writeSPtr(pspk_set->mpSpeaker - static_cast<rSoundSpeakerSetXml::Speaker*>(mpSpeakers));
                } else {
                    w.writeSPtr(-1);
                }
            }
        }
        if (mpSpeakers != nullptr) {
            w.addLabel(mpSpeakers);
            rSoundSpeakerSetXml::Speaker* pspk = static_cast<rSoundSpeakerSetXml::Speaker*>(mpSpeakers);
            for (u32 i = 0; i < mSpeakerNum; i++, pspk++) {
                w.write(&pspk->mPosition, sizeof(pspk->mPosition));
                w.write(&pspk->mOrientation, sizeof(pspk->mOrientation));
                if (pspk->mpDirectionalCurve != nullptr) {
                    w.writeSPtr(pspk->mpDirectionalCurve - static_cast<rSoundSpeakerSetXml::DirectionalCurve*>(mpDirectionalCurves));
                } else {
                    w.writeSPtr(-1);
                }
            }
        }
        if (mpDirectionalCurves != nullptr) {
            w.addLabel(mpDirectionalCurves);
            rSoundSpeakerSetXml::DirectionalCurve* pcurve = static_cast<rSoundSpeakerSetXml::DirectionalCurve*>(mpDirectionalCurves);
            for (u32 i = 0; i < mDirectionalCurveNum; i++, pcurve++) {
                w.writeU32(pcurve->mElementNum);
                w.writeF32(pcurve->mZeroRadianValue);
                w.writeF32(pcurve->mPiRadianValue);
                if (pcurve->mpElement != nullptr) {
                    w.writeSPtr(pcurve->mpElement - static_cast<rSoundSpeakerSetXml::DirectionalCurveElement*>(mpDirectionalCurveElements));
                } else {
                    w.writeSPtr(-1);
                }
            }
        }
        if (mpDirectionalCurveElements != nullptr) {
            w.addLabel(mpDirectionalCurveElements);
            rSoundSpeakerSetXml::DirectionalCurveElement* pcurve_elm = static_cast<rSoundSpeakerSetXml::DirectionalCurveElement*>(mpDirectionalCurveElements);
            for (u32 i = 0; i < mDirectionalCurveElementNum; i++, pcurve_elm++) {
                w.addLabel(pcurve_elm);
                w.writeF32(pcurve_elm->mAngle);
                w.writeF32(pcurve_elm->mValue);
            }
        }
    }
    return true;
}

rSoundRequest::Element* rSoundRequest::getElement(u32 reqNo) const {
    if (mpReqNoToIndexTbl != nullptr) {
        if (reqNo < mReqNoToIndexTblNum) {
            if (mpReqNoToIndexTbl[reqNo] != 0xFFFF) {
                return &mpElement[mpReqNoToIndexTbl[reqNo]];
            }
        }
        return nullptr;
    }
    if (mElementNum == 0) {
        return nullptr;
    }
    u32 i = 0;
    Element* p2 = mpElement;
    do {
        if (p2->mReqNo == reqNo) {
            return p2;
        }
        i += 1u;
        p2 += static_cast<int>(1);
    } while (i < mElementNum);
    return nullptr;
}

const MtDTI& rSoundRequest::getDTI() const {
    return rSoundRequest::DTI;
}

MT_CTSTR rSoundRequest::getExt() const {
    return "srqr";
}

template MtTypedArray<rSoundBank>::~MtTypedArray();


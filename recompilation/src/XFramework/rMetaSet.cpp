// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rMetaSet.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtCRC.h"
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtDataReader.h"
#include "../MT/MtDataWriter.h"
#include "../MT/MtMemory.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtProperty.h"
#include "../MT/MtPropertyList.h"
#include "../MT/MtSerializer.h"
#include "../MT/MtStream.h"
#include "../MT/MtString.h"
#include "cMetaSet.h"
#include "cResource.h"
#include "cUnit.h"
#include "sUnit.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

rMetaSetXml::~rMetaSetXml() {
    DDON_STUB("rMetaSetXml::~rMetaSetXml")
    /* stub */
}

const MtDTI& rMetaSet::getDTI() const {
    return rMetaSet::DTI;
}

rMetaSet::~rMetaSet() {
    MtMemoryAllocator::getAllocator(rMetaSet::DTI)->memFree(mpRawData);
}

bool rMetaSet::load(MtStream& in) {
    // Approximate from the ELF
    if (mpRawData != nullptr) {
        MtMemoryAllocator::getAllocator(rMetaSet::DTI)->memFree(mpRawData);
        MtDataReader r(in, 4096u);
        mDataSize = r.mStream.getLength();
        void* t1 = MtMemoryAllocator::getAllocator(rMetaSet::DTI)->memAlloc(mDataSize, 16u);
        mpRawData = t1;
        r.MtDataReader::read(t1, mDataSize);
        Header* pheader = static_cast<Header*>(mpRawData);
        if (pheader->mVersion == 0) {
            if (pheader->mMagic == 542397261) {
                mObjectNum = pheader->mObjectNum;
                return true;
            }
        }
        MtMemoryAllocator::getAllocator(rMetaSet::DTI)->memFree(mpRawData);
        mpRawData = nullptr;
        mObjectNum = 0;
        return false;
    } else {
        MtDataReader r(in, 4096u);
        mDataSize = r.mStream.getLength();
        void* t1 = MtMemoryAllocator::getAllocator(rMetaSet::DTI)->memAlloc(mDataSize, 16u);
        mpRawData = t1;
        r.MtDataReader::read(t1, mDataSize);
        Header* pheader = static_cast<Header*>(mpRawData);
        if (pheader->mVersion == 0) {
            if (pheader->mMagic == 542397261) {
                mObjectNum = pheader->mObjectNum;
                return true;
            }
        }
        MtMemoryAllocator::getAllocator(rMetaSet::DTI)->memFree(mpRawData);
        mpRawData = nullptr;
        mObjectNum = 0;
        return false;
    }
}

bool rMetaSet::save(MtStream& out) {
    if (mpRawData != nullptr) {
        MtDataWriter w(out, 4096u, 4096u);
        w.MtDataWriter::write(mpRawData, mDataSize);
        return true;
    } else {
        return false;
    }
}

MT_CTSTR rMetaSet::getExt() const {
    return "mst";
}

__attribute__((weak)) void rMetaSet::createAllObject(MtArray* ppool) {
    DDON_STUB("rMetaSet::createAllObject")
    /* stub */
}

__attribute__((weak)) MtObject* rMetaSet::createObjectByID(u32 id, bool add_sunit) {
    DDON_STUB("rMetaSet::createObjectByID")
    return nullptr;
}

__attribute__((weak)) void rMetaSet::createObjectByGroup(MtArray* parray, u32 group, bool add_sunit) {
    DDON_STUB("rMetaSet::createObjectByGroup")
    /* stub */
}

__attribute__((weak)) void rMetaSet::initObject(MtObject* pobj, rMetaSet::NativeObjectData* pod, MtArray* ppool) {
    DDON_STUB("rMetaSet::initObject")
    /* stub */
}

__attribute__((weak)) void rMetaSet::initProperty(MtPropertyList* plist, rMetaSet::NativePropertyData* ppd, MtArray* ppool) {
    DDON_STUB("rMetaSet::initProperty")
    /* stub */
}

MtObject* rMetaSet::MyDTI::newInstance() const {
    return new (16u) rMetaSet;
}

const MtDTI& rMetaSetXml::getDTI() const {
    return rMetaSetXml::DTI;
}

MtUI* rMetaSetXml::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

void rMetaSetXml::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mObjectArray", static_cast<MtObject*>(&mObjectArray), 0u, 0u);
}

bool rMetaSetXml::load(MtStream& in) {
    // Approximate from the ELF
    MtSerializer sz(65536);
    u32 v3_11;
    if (sz.deserializeXML(in, "MetaSet", static_cast<MtObject*>(this), MtSerializer::MODE_STATE, MtSerializer::ENCODING_AUTO) == nullptr) {
        v3_11 = 0;
    } else {
        u32 v2_11;
        if (mObjectArray.mLength == 0) {
            v2_11 = 0;
        } else {
            u32 v0_0 = mObjectList.mLength;
            u32 v0_4 = mObjectList.mBufsiz;
            unsigned int i0_10 = 0;
            u32 v0_11 = mObjectArray.mLength;
            u32 v1_0;
            u32 v1_4;
            u32 v1_10;
            for (;;) {
                ObjectData* pd = static_cast<ObjectData*>(mObjectArray.mpArray[i0_10]);
                pd->mManagementNo = i0_10;
                if (v0_0 < v0_4) {
                    mObjectList.mLength = v0_0 + 1u;
                    mObjectList.mpArray[v0_0] = static_cast<MtObject*>(pd);
                    v1_0 = v0_0 + 1u;
                    v1_4 = v0_4;
                    v1_10 = v0_11;
                } else {
                    ObjectData* spill952 = pd;
                    const u32 spill944 = v0_4 + 32u;
                    void* t0 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(spill944 * 8u), 16u);
                    memset(t0, 0, static_cast<size_t>(spill944 * 8u));
                    memcpy(t0, static_cast<const void*>(mObjectList.mpArray), static_cast<size_t>(mObjectList.mLength) * 8);
                    MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(mObjectList.mpArray));
                    mObjectList.mpArray = static_cast<MtObject* *>(t0);
                    mObjectList.mBufsiz = spill944;
                    u32 t1 = mObjectList.mLength;
                    mObjectList.mLength = t1 + 1u;
                    mObjectList.mpArray[t1] = static_cast<MtObject*>(spill952);
                    v1_0 = t1 + 1u;
                    v1_4 = spill944;
                    v1_10 = mObjectArray.mLength;
                }
                if ((i0_10 + 1u) < v1_10) {
                    v0_0 = v1_0;
                    v0_4 = v1_4;
                    i0_10 += 1u;
                    v0_11 = v1_10;
                } else {
                    v2_11 = v1_10;
                    break;
                }
            }
        }
        mObjectDataCount = v2_11;
        v3_11 = (v2_11 & 0xFFFFFF00u) | 1u;
    }
    return static_cast<bool>(static_cast<unsigned char>(v3_11));
}

__attribute__((weak)) bool rMetaSetXml::save(MtStream& out) {
    DDON_STUB("rMetaSetXml::save")
    return {};
}

bool rMetaSetXml::convert(MtStream& out) {
    MtDataWriter w(out, 4096u, 0x100000u);
    Header header;
    header.mMagic = 542397261;
    header.mVersion = 0;
    header.mObjectNum = mObjectArray.mLength;
    w.MtDataWriter::write(static_cast<const void*>(&header), 12u);
    if (mObjectArray.mLength != 0) {
        unsigned int i0_3 = 0;
        u32 v1_0;
        for (;;) {
            w.MtDataWriter::writeLabel(static_cast<const void*>(mObjectArray.mpArray[i0_3]));
            v1_0 = mObjectArray.mLength;
            if ((i0_3 + 1u) < v1_0) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
        if (v1_0 != 0) {
            for (unsigned int i2_3 = 0;;) {
                MtObject* t0 = mObjectArray.mpArray[i2_3];
                w.MtDataWriter::addLabel(static_cast<const void*>(t0));
                convertObject(w, static_cast<ObjectData*>(t0), true);
                if ((i2_3 + 1u) < mObjectArray.mLength) {
                    i2_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    return true;
}

MT_CTSTR rMetaSetXml::getExt() const {
    return "mst.xml";
}

void rMetaSetXml::createAllObject(MtArray* ppool) {
    if (mObjectArray.mLength != 0) {
        unsigned int i0_9 = 0;
        const MtDTI* v1_0;
        u32 v4_0;
        for (;;) {
            ObjectData* pod = static_cast<ObjectData*>(mObjectArray.mpArray[i0_9]);
            if (pod->mAutoCreation) {
                MtObject* pobj = MtDTI::from(pod->mDTI)->newInstance();
                const MtDTI& t0 = pobj->getDTI();
                MT_CTSTR v1_1 = cUnit::DTI.mName;
                v1_0 = &t0;
                for (;;) {
                    if (v1_1 != v1_0->mName) {
                        if (v1_0->mpParent != nullptr) {
                            v1_0 = v1_0->mpParent;
                        } else {
                            break;
                        }
                    } else {
                        if (pobj != nullptr) {
                            (sUnit::mpInstance)->sUnit::addBottom(static_cast<MOVE_LINE>(pod->mMoveLine), static_cast<cUnit*>(pobj), u64(0));
                        }
                        break;
                    }
                }
                u32 t1 = ppool->mLength;
                u32 t2 = ppool->mBufsiz;
                if (t1 < t2) {
                    ppool->mLength = t1 + 1u;
                    ppool->mpArray[t1] = pobj;
                } else {
                    void* t3 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t2 + 32u) * 8, 16u);
                    memset(t3, 0, static_cast<size_t>(t2 + 32u) * 8);
                    memcpy(t3, static_cast<const void*>(ppool->mpArray), static_cast<size_t>(ppool->mLength) * 8);
                    MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(ppool->mpArray));
                    ppool->mpArray = static_cast<MtObject* *>(t3);
                    ppool->mBufsiz = t2 + 32u;
                    u32 t4 = ppool->mLength;
                    ppool->mLength = t4 + 1u;
                    ppool->mpArray[t4] = pobj;
                }
            }
            v4_0 = mObjectArray.mLength;
            if ((i0_9 + 1u) < v4_0) {
                i0_9 += 1u;
            } else {
                break;
            }
        }
        if (v4_0 != 0) {
            u32 v5_0 = v4_0;
            unsigned int i5_3 = 0;
            unsigned int i5_7 = 0;
            u32 v6_0;
            unsigned int v6_6;
            for (;;) {
                MtObject* t5 = mObjectArray.mpArray[i5_3];
                ObjectData* pod = static_cast<ObjectData*>(t5);
                if (!pod->mAutoCreation) {
                    v6_0 = v5_0;
                    v6_6 = i5_7;
                } else {
                    pod->setObjectPool(ppool);
                    pod->apply(ppool->mpArray[i5_7]);
                    pod->setObject(ppool->mpArray[i5_7]);
                    pod->initPropertyID();
                    v6_0 = mObjectArray.mLength;
                    v6_6 = i5_7 + 1u;
                }
                if ((i5_3 + 1u) < v6_0) {
                    v5_0 = v6_0;
                    i5_3 += 1u;
                    i5_7 = v6_6;
                } else {
                    break;
                }
            }
        }
    }
}

MtObject* rMetaSetXml::createObjectByID(u32 id, bool add_sunit) {
    u32 v0_0 = mObjectArray.mLength;
    MtObject* v4_8;
    if (v0_0 == 0) {
        v4_8 = nullptr;
    } else {
        MtObject* * v0_1 = mObjectArray.mpArray;
        u32 i = 0;
        const MtDTI* v2_0;
        for (;;) {
            MtObject* v2_3 = v0_1[i];
            if ((*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v2_3) + 16)) != id) {
                if ((i + 1u) < v0_0) {
                    i = i + 1u;
                } else {
                    v4_8 = nullptr;
                    break;
                }
            } else {
                ObjectData* pod = static_cast<ObjectData*>(v2_3);
                MtObject* v2_10 = MtDTI::from(pod->mDTI)->newInstance();
                pod->apply(v2_10);
                const MtDTI& t0 = v2_10->getDTI();
                MT_CTSTR v2_1 = cUnit::DTI.mName;
                v2_0 = &t0;
                for (;;) {
                    if (v2_1 != v2_0->mName) {
                        if (v2_0->mpParent != nullptr) {
                            v2_0 = v2_0->mpParent;
                        } else {
                            break;
                        }
                    } else {
                        if (add_sunit) {
                            (sUnit::mpInstance)->sUnit::addBottom(static_cast<MOVE_LINE>(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(v2_3) + 28)), static_cast<cUnit*>(v2_10), u64(0));
                        }
                        v4_8 = v2_10;
                        goto loop_11d7000_end;
                    }
                }
                v4_8 = v2_10;
                break;
            }
        }
        loop_11d7000_end:;
    }
    return v4_8;
}

void rMetaSetXml::createObjectByGroup(MtArray* parray, u32 group, bool add_sunit) {
    if (mObjectArray.mLength != 0) {
        unsigned int i0_6 = 0;
        const MtDTI* v1_0;
        for (;;) {
            ObjectData* pod = static_cast<ObjectData*>(mObjectArray.mpArray[i0_6]);
            if (pod->mGroup == group) {
                MtObject* pobj = MtDTI::from(pod->mDTI)->newInstance();
                pod->apply(pobj);
                const MtDTI& t0 = pobj->getDTI();
                MT_CTSTR v1_1 = cUnit::DTI.mName;
                v1_0 = &t0;
                for (;;) {
                    if (v1_1 != v1_0->mName) {
                        if (v1_0->mpParent != nullptr) {
                            v1_0 = v1_0->mpParent;
                        } else {
                            break;
                        }
                    } else {
                        if (add_sunit) {
                            (sUnit::mpInstance)->sUnit::addBottom(static_cast<MOVE_LINE>(pod->mMoveLine), static_cast<cUnit*>(pobj), u64(0));
                        }
                        break;
                    }
                }
                if (parray != nullptr) {
                    u32 t1 = parray->mLength;
                    u32 t2 = parray->mBufsiz;
                    if (t1 < t2) {
                        parray->mLength = t1 + 1u;
                        parray->mpArray[t1] = pobj;
                    } else {
                        void* t3 = MtMemoryAllocator::getAllocator(MtArray::DTI)->memAlloc(static_cast<size_t>(t2 + 32u) * 8, 16u);
                        memset(t3, 0, static_cast<size_t>(t2 + 32u) * 8);
                        memcpy(t3, static_cast<const void*>(parray->mpArray), static_cast<size_t>(parray->mLength) * 8);
                        MtMemoryAllocator::getAllocator(MtArray::DTI)->memFree(static_cast<void*>(parray->mpArray));
                        parray->mpArray = static_cast<MtObject* *>(t3);
                        parray->mBufsiz = t2 + 32u;
                        u32 t4 = parray->mLength;
                        parray->mLength = t4 + 1u;
                        parray->mpArray[t4] = pobj;
                    }
                }
            }
            if ((i0_6 + 1u) < mObjectArray.mLength) {
                i0_6 += 1u;
            } else {
                break;
            }
        }
    }
}

__attribute__((weak)) void rMetaSetXml::convertObject(MtDataWriter& w, rMetaSetXml::ObjectData* pobj, bool root_class) {
    DDON_STUB("rMetaSetXml::convertObject")
    /* stub */
}

__attribute__((weak)) MtObject* rMetaSetXml::MyDTI::newInstance() const {
    DDON_STUB("rMetaSetXml::MyDTI::newInstance")
    return nullptr;
}

const MtDTI& rMetaSetXml::ObjectData::getDTI() const {
    return rMetaSetXml::ObjectData::DTI;
}

rMetaSetXml::ObjectData::~ObjectData() {
}

__attribute__((weak)) void rMetaSetXml::ObjectData::initPropertyID() {
    DDON_STUB("rMetaSetXml::ObjectData::initPropertyID")
    /* stub */
}

void rMetaSetXml::ObjectData::createProperty(MtPropertyList& s) {
    s << MtProperty(static_cast<MtObject*>(this), "mAutoCreation", &mAutoCreation, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mID", &mID, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mGroup", &mGroup, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mDTI", &mDTI, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), MtProperty::TYPE_STRING, "DTIName", reinterpret_cast<MT_MFUNC>(&::rMetaSetXml::ObjectData::getDTIName), reinterpret_cast<MT_MFUNC>(&::rMetaSetXml::ObjectData::setDTIName), 131u, static_cast<MT_MFUNC>(0), static_cast<MT_MFUNC>(0));
    s << MtProperty(static_cast<MtObject*>(this), "mInitPropertyList", static_cast<MtObject*>(&mInitPropertyList), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mMoveLine", &mMoveLine, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mComment", &mComment, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mInnerClass", static_cast<MtObject*>(&mInnerClass), 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mClassName", &mClassName, 0u, 0u);
    s << MtProperty(static_cast<MtObject*>(this), "mClassIndex", &mClassIndex, 0u, 0u);
}

__attribute__((weak)) void rMetaSetXml::ObjectData::setObject(MtObject* pobj) {
    DDON_STUB("rMetaSetXml::ObjectData::setObject")
    /* stub */
}

void rMetaSetXml::ObjectData::syncObject() {
    if (mpObject != nullptr) {
        if (mInitPropertyList.mLength != 0) {
            for (unsigned int i0_3 = 0;;) {
                static_cast<cMetaSetPropertyData*>(mInitPropertyList.mpArray[i0_3])->syncReferenceObject();
                if ((i0_3 + 1u) < mInitPropertyList.mLength) {
                    i0_3 += 1u;
                } else {
                    break;
                }
            }
        }
    }
    if (mInnerClass.mLength != 0) {
        for (unsigned int i2_3 = 0;;) {
            static_cast<rMetaSetXml::ObjectData*>(mInnerClass.mpArray[i2_3])->syncObject();
            if ((i2_3 + 1u) < mInnerClass.mLength) {
                i2_3 += 1u;
            } else {
                break;
            }
        }
    }
}

void rMetaSetXml::ObjectData::setObjectPool(MtArray* ppool) {
    // Approximate from the ELF
    mpObjectPool = ppool;
    if (mInitPropertyList.mLength != 0) {
        unsigned int i0_3 = 1;
        for (MtArray* v0_4 = ppool;;) {
            static_cast<cMetaSetPropertyData*>(mInitPropertyList.mpArray[i0_3 - 1u])->setObjectPool(v0_4);
            if (i0_3 >= mInitPropertyList.mLength) {
                break;
            } else {
                i0_3 += 1u;
                v0_4 = mpObjectPool;
            }
        }
    }
    if (mInnerClass.mLength != 0) {
        for (unsigned int i2_3 = 0;;) {
            static_cast<rMetaSetXml::ObjectData*>(mInnerClass.mpArray[i2_3])->setObjectPool(mpObjectPool);
            if ((i2_3 + 1u) < mInnerClass.mLength) {
                i2_3 += 1u;
            } else {
                break;
            }
        }
    }
}

__attribute__((weak)) void rMetaSetXml::ObjectData::apply(MtObject* pobj) {
    DDON_STUB("rMetaSetXml::ObjectData::apply")
    /* stub */
}

MT_CTSTR rMetaSetXml::ObjectData::getDTIName() const {
    const MtDTI* pdti = MtDTI::from(mDTI);
    if (pdti != nullptr) {
        return pdti->mName;
    } else {
        return nullptr;
    }
}

void rMetaSetXml::ObjectData::setDTIName(const MtString&) {
}

__attribute__((weak)) MtObject* rMetaSetXml::ObjectData::MyDTI::newInstance() const {
    DDON_STUB("rMetaSetXml::ObjectData::MyDTI::newInstance")
    return nullptr;
}

rMetaSetXml::ObjectData::PropertyID::~PropertyID() {
}

inline rMetaSet::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rMetaSet::MyDTI rMetaSet::DTI("rMetaSet", &::cResource::DTI, 128ul, 0u, 0u);

inline rMetaSetXml::ObjectData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rMetaSetXml::ObjectData::MyDTI rMetaSetXml::ObjectData::DTI("rMetaSetXml::ObjectData", &::MtObject::DTI, 168ul, 0u, 0u);

inline rMetaSetXml::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rMetaSetXml::MyDTI rMetaSetXml::DTI("rMetaSetXml", &::rMetaSet::DTI, 208ul, 0u, 0u);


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

MtObject* rMetaSet::MyDTI::newInstance() const {
    return new (16u) rMetaSet;
}

rMetaSetXml::~rMetaSetXml() {
    DDON_STUB("rMetaSetXml::~rMetaSetXml")
    /* stub */
}

rMetaSet::~rMetaSet() {
    MtMemoryAllocator::getAllocator(rMetaSet::DTI)->memFree(mpRawData);
}

bool rMetaSet::load(MtStream& in) {
    if (mpRawData != nullptr) {
        ::MtMemoryAllocator::getAllocator(::rMetaSet::DTI)->memFree(mpRawData);
    }
    MtDataReader r(in, MtDataReader::DEFAULT_BUFFERSIZE);
    mDataSize = r.getLength();
    mpRawData = ::MtMemoryAllocator::getAllocator(::rMetaSet::DTI)->memAlloc(mDataSize, 16u);
    r.read(mpRawData, mDataSize);
    Header* pheader = static_cast<Header*>(mpRawData);
    if (pheader->mVersion != NativeFileVersion || pheader->mMagic != NativeFileMagic) {
        ::MtMemoryAllocator::getAllocator(::rMetaSet::DTI)->memFree(mpRawData);
        mpRawData = nullptr;
        mObjectNum = 0;
        return false;
    }
    mObjectNum = pheader->mObjectNum;
    return true;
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

void rMetaSet::createAllObject(MtArray* ppool) {
    if (mpRawData == nullptr) {
        return;
    }
    NativeObjectData** podt = reinterpret_cast<NativeObjectData**>(static_cast<Header*>(mpRawData) + 1);
    ppool->reserve(mObjectNum);
    for (u32 i = 0; i < mObjectNum; i++) {
        NativeObjectData* pod = reinterpret_cast<NativeObjectData*>(reinterpret_cast<uintptr>(podt[i]) + static_cast<char*>(mpRawData));
        if (pod->mAutoCreation) {
            const MtDTI* pdti = MtDTI::from(pod->mDTI);
            ppool->add(pdti ? pdti->newInstance() : nullptr);
        } else {
            ppool->add(nullptr);
        }
    }
    for (u32 i = 0; i < mObjectNum; i++) {
        NativeObjectData* pod = reinterpret_cast<NativeObjectData*>(static_cast<char*>(mpRawData) + reinterpret_cast<uintptr>(podt[i]));
        if (pod->mAutoCreation) {
            MtObject* pobj = ppool->at(i);
            initObject(pobj, pod, ppool);
            if (pobj->isKindOf(cUnit::DTI)) {
                sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(pod->mMoveLine), static_cast<cUnit*>(pobj), u64(0));
            }
        }
    }
}

void rMetaSet::initObject(MtObject* pobj, rMetaSet::NativeObjectData* pod, MtArray* ppool) {
    MtPropertyList plist;
    pobj->createProperty(plist);
    NativePropertyData** ppt = reinterpret_cast<NativePropertyData**>(pod + 1);
    for (u32 i = 0; i < pod->mPropertyNum; i++) {
        NativePropertyData* pp = ppt[i] != nullptr ? reinterpret_cast<NativePropertyData*>(static_cast<u8*>(mpRawData) + reinterpret_cast<uintptr_t>(ppt[i])) : nullptr;
        initProperty(&plist, pp, ppool);
    }
    NativeObjectData** pict = reinterpret_cast<NativeObjectData**>(ppt + pod->mPropertyNum);
    for (u32 i = 0; i < pod->mInnerClassNum; i++) {
        NativeObjectData* pic = pict[i] != nullptr ? reinterpret_cast<NativeObjectData*>(static_cast<u8*>(mpRawData) + reinterpret_cast<uintptr_t>(pict[i])) : nullptr;
        MtObject* pio = nullptr;
        MtPropertyList::Iterator it = plist.begin();
        while (it != nullptr) {
            MtProperty* pprop = it;
            if (pprop->getType() == MtProperty::TYPE_CLASS) {
                u32 code = MtCRC::getCRC(pprop->getName(), 0xffffffff);
                if (code == pic->mClassName) {
                    pio = pprop->getClass();
                    break;
                }
            }
            it++;
        }
        if (pio != nullptr) {
            initObject(pio, pic, ppool);
        }
    }
}

MtObject* rMetaSet::createObjectByID(u32 id, bool add_sunit) {
    NativeObjectData** podt = reinterpret_cast<NativeObjectData**>(static_cast<Header*>(mpRawData) + 1);
    for (u32 i = 0; i < mObjectNum; i++) {
        NativeObjectData* pod = reinterpret_cast<NativeObjectData*>(podt[i] != nullptr ? reinterpret_cast<uintptr_t>(mpRawData) + reinterpret_cast<uintptr_t>(podt[i]) : 0);
        if (pod->mID == id) {
            MtObject* pobj = createObject(pod);
            if (pobj != nullptr) {
                initObject(pobj, pod, nullptr);
                if (pobj->isKindOf(cUnit::DTI) && add_sunit) {
                    sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(pod->mMoveLine), static_cast<cUnit*>(pobj), u64(0));
                }
            }
            return pobj;
        }
    }
    return nullptr;
}

void rMetaSet::createObjectByGroup(MtArray* parray, u32 group, bool add_sunit) {
    NativeObjectData** podt = reinterpret_cast<NativeObjectData**>(static_cast<char*>(mpRawData) + sizeof(Header));
    for (u32 i = 0; i < mObjectNum; i++) {
        NativeObjectData* pod = podt[i];
        if (pod != nullptr) {
            pod = reinterpret_cast<NativeObjectData*>(reinterpret_cast<uintptr>(pod) + reinterpret_cast<uintptr>(mpRawData));
        }
        if (pod->mGroup == group) {
            const MtDTI* dti = MtDTI::from(pod->mDTI);
            MtObject* pobj = dti ? dti->newInstance() : nullptr;
            if (pobj != nullptr) {
                initObject(pobj, pod, nullptr);
                if (pobj->isKindOf(cUnit::DTI) && add_sunit) {
                    sUnit::getInstance()->addBottom(static_cast<MOVE_LINE>(pod->mMoveLine), static_cast<cUnit*>(pobj), u64(0));
                }
                if (parray != nullptr) {
                    parray->add(pobj);
                }
            }
        }
    }
}

void rMetaSet::initProperty(MtPropertyList* plist, rMetaSet::NativePropertyData* ppd, MtArray* ppool) {
    MtPropertyList::Iterator it = plist->begin();
    while (it != nullptr) {
        MtProperty* pp = it;
        if (pp->getType() == static_cast<MtProperty::TYPE>(ppd->mType)) {
            if ((pp->isArray() && pp->getCount() == ppd->mCount) || (!pp->isArray() && ppd->mCount == 1)) {
                if (MtCRC::getCRC(pp->getName(), 0xffffffff) == ppd->mNameHashCode) {
                    cMetaSetPropertyData mspd(nullptr, static_cast<MtProperty::TYPE>(ppd->mType), ppd->mCount, ppd + 1, ppd->mDataSize);
                    mspd.setObjectPool(ppool);
                    mspd.pasteProperty(pp);
                    break;
                }
            }
        }
        it++;
    }
}

MtObject* rMetaSetXml::ObjectData::MyDTI::newInstance() const {
    return new (16u) rMetaSetXml::ObjectData;
}

rMetaSetXml::ObjectData::~ObjectData() {
}

void rMetaSetXml::ObjectData::initPropertyID() {
    if (mPropertyID.length() != 0) {
        return;
    }
    MtPropertyList s;
    mpObject->createProperty(s);
    for (MtPropertyList::Iterator it = s.begin(); it; it++) {
        MtProperty* pp = it;
        if (cMetaSetPropertyData::isValid(*pp)) {
            mPropertyID.add(new PropertyID(this, pp->getType(), pp->getName()));
        }
    }
    for (u32 i = 0; i < mInnerClass.length(); i++) {
        rMetaSetXml::ObjectData* pobj = static_cast<rMetaSetXml::ObjectData*>(mInnerClass[i]);
        pobj->initPropertyID();
    }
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

void rMetaSetXml::ObjectData::setObject(MtObject* pobj) {
    mpObject = pobj;
    for (u32 i = 0; i < mInitPropertyList.length(); i++) {
        static_cast<cMetaSetPropertyData*>(mInitPropertyList[i])->setReferenceObject(mpObject);
    }
    if (mpObject != nullptr) {
        MtPropertyList all;
        mpObject->createProperty(all);
        for (u32 i = 0; i < mInnerClass.length(); i++) {
            ObjectData* pod = static_cast<ObjectData*>(mInnerClass[i]);
            MtProperty* pp = all.find(MtProperty::TYPE_CLASS, pod->mClassName);
            if (pp != nullptr) {
                pod->setObject(pp->getClass());
            }
        }
    } else {
        for (u32 i = 0; i < mInnerClass.length(); i++) {
            static_cast<ObjectData*>(mInnerClass[i])->setObject(nullptr);
        }
    }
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
    mpObjectPool = ppool;
    for (u32 i = 0; i < mInitPropertyList.length(); i++) {
        cMetaSetPropertyData* ppd = static_cast<cMetaSetPropertyData*>(mInitPropertyList[i]);
        ppd->setObjectPool(mpObjectPool);
    }
    for (u32 i = 0; i < mInnerClass.length(); i++) {
        ObjectData* pod = static_cast<ObjectData*>(mInnerClass[i]);
        pod->setObjectPool(mpObjectPool);
    }
}

void rMetaSetXml::ObjectData::apply(MtObject* pobj) {
    if (pobj->getDTI().getID() == mDTI) {
        MtPropertyList pl;
        pobj->createProperty(pl);
        for (u32 i = 0; i < mInitPropertyList.length(); i++) {
            cMetaSetPropertyData* ppd = static_cast<cMetaSetPropertyData*>(mInitPropertyList[i]);
            MtProperty* pp = pl.find(ppd->getType(), ppd->getName());
            if (pp != nullptr) {
                ppd->pasteProperty(pp);
            }
        }
    }
    MtPropertyList all;
    pobj->createProperty(all);
    for (u32 i = 0; i < mInnerClass.length(); i++) {
        ObjectData* pod = static_cast<ObjectData*>(mInnerClass[i]);
        MtProperty* pp = all.find(MtProperty::TYPE_CLASS, pod->mClassName);
        if (pp != nullptr) {
            pp->setIndex(mClassIndex);
            pod->apply(pp->getClass());
        }
    }
}

MtObject* rMetaSetXml::MyDTI::newInstance() const {
    return new (16u) rMetaSetXml;
}

void rMetaSetXml::createProperty(MtPropertyList& s) {
    this->cResource::createProperty(s);
    s << MtProperty(static_cast<MtObject*>(this), "mObjectArray", static_cast<MtObject*>(&mObjectArray), 0u, 0u);
}

MtUI* rMetaSetXml::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

bool rMetaSetXml::load(MtStream& in) {
    MtSerializer sz(0x10000);
    if (sz.deserializeXML(in, "MetaSet", this, MtSerializer::MODE_STATE, MtSerializer::ENCODING_AUTO) == nullptr) {
        return false;
    }
    for (u32 i = 0; i < mObjectArray.length(); i++) {
        ObjectData* pd = static_cast<ObjectData*>(mObjectArray[i]);
        pd->setManagementNo(i);
        mObjectList.add(pd);
    }
    mObjectDataCount = mObjectArray.length();
    return true;
}

bool rMetaSetXml::save(MtStream& out) {
    for (u32 i = 0; i < mObjectArray.length(); i++) {
        ObjectData* pd = static_cast<ObjectData*>(mObjectArray[i]);
        pd->syncObject();
    }
    MtSerializer sz(0x10000);
    return sz.serializeXML(out, "MetaSet", this, MtSerializer::MODE_STATE, MtSerializer::ENCODING_AUTO);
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

void rMetaSetXml::convertObject(MtDataWriter& w, rMetaSetXml::ObjectData* pobj, bool root_class) {
    MtArray& ip = pobj->mInitPropertyList;
    MtArray* pic = &pobj->mInnerClass;
    NativeObjectData od;
    if (root_class) {
        od.mAutoCreation = pobj->mAutoCreation;
    } else {
        od.mClassName = MtCRC::getCRC(pobj->mClassName.ptr(), 0xffffffff);
    }
    od.mID = pobj->mID;
    od.mGroup = pobj->mGroup;
    od.mDTI = MtDTI::from(pobj->mDTI)->getID();
    od.mMoveLine = pobj->mMoveLine;
    od.mPropertyNum = ip.length();
    od.mInnerClassNum = pic->length();
    w.write(&od, sizeof(od));
    for (u32 i = 0; i < ip.length(); i++) {
        cMetaSetPropertyData* ppd = static_cast<cMetaSetPropertyData*>(ip[i]);
        w.writeLabel(ppd);
    }
    for (u32 i = 0; i < pic->length(); i++) {
        ObjectData* po = static_cast<ObjectData*>((*pic)[i]);
        w.writeLabel(po);
    }
    for (u32 i = 0; i < ip.length(); i++) {
        w.align(16);
        cMetaSetPropertyData* ppd = static_cast<cMetaSetPropertyData*>(ip[i]);
        NativePropertyData pd;
        pd.mNameHashCode = MtCRC::getCRC(ppd->getName(), 0xffffffff);
        pd.mType = ppd->getType();
        pd.mCount = ppd->getCount();
        pd.mDataSize = ppd->getDataSize();
        w.addLabel(ppd);
        w.write(&pd, sizeof(pd));
        w.write(ppd->getData(), pd.mDataSize);
    }
    w.align(4);
    for (u32 i = 0; i < pic->length(); i++) {
        ObjectData* po = static_cast<ObjectData*>((*pic)[i]);
        w.addLabel(po);
        convertObject(w, po, false);
    }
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

const MtDTI& rMetaSet::getDTI() const {
    return rMetaSet::DTI;
}

MT_CTSTR rMetaSet::getExt() const {
    return "mst";
}

const MtDTI& rMetaSetXml::ObjectData::getDTI() const {
    return rMetaSetXml::ObjectData::DTI;
}

const MtDTI& rMetaSetXml::getDTI() const {
    return rMetaSetXml::DTI;
}

MT_CTSTR rMetaSetXml::getExt() const {
    return "mst.xml";
}

rMetaSetXml::ObjectData::PropertyID::~PropertyID() {
}

inline rMetaSet::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rMetaSet::MyDTI rMetaSet::DTI("rMetaSet", &::cResource::DTI, 128ul, 0u, 0u);

inline rMetaSetXml::ObjectData::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rMetaSetXml::ObjectData::MyDTI rMetaSetXml::ObjectData::DTI("rMetaSetXml::ObjectData", &::MtObject::DTI, 168ul, 0u, 0u);

inline rMetaSetXml::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rMetaSetXml::MyDTI rMetaSetXml::DTI("rMetaSetXml", &::rMetaSet::DTI, 208ul, 0u, 0u);

inline MtObject* rMetaSet::createObject(rMetaSet::NativeObjectData* pod) {
    const MtDTI* pdti = MtDTI::from(pod->mDTI);
    if (pdti == nullptr) {
        return nullptr;
    }
    return pdti->newInstance();
}

inline void* rMetaSetXml::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::rMetaSetXml::DTI.::MtDTI::getID());
}

inline rMetaSetXml::rMetaSetXml() {
    setAttribute(ATTR_INTERMEDIATE | ATTR_CREATABLE | ATTR_SAVEABLE);
    mObjectArray.setAutoDelete(true);
    mObjectDataCount = 0;
}

inline rMetaSetXml::ObjectData::ObjectData() {
    mAutoCreation = true;
    mManagementNo = 0xffffffff;
    mID = 0xffffffff;
    mGroup = 0xffffffff;
    mMoveLine = 0;
    mDTI = 0xffffffff;
    mInitPropertyList.setAutoDelete(true);
    mpObjectPool = nullptr;
    mpObject = nullptr;
    mInnerClass.setAutoDelete(true);
    mClassIndex = 0;
    mPropertyID.setAutoDelete(true);
}

inline void* rMetaSetXml::ObjectData::operator new(size_t sz, u32 align) {
    // unproven
    return getAllocator()->memAlloc(sz, align, ::rMetaSetXml::ObjectData::DTI.::MtDTI::getID());
}

inline void rMetaSetXml::ObjectData::setManagementNo(u32 no) {
    mManagementNo = no;
}


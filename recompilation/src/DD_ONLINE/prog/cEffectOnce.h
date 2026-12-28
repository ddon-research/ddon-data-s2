#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class uEffectExt;
class uEnemy;

// Declarations
class cOnceRequestEffectType;
class cOnceRequestEffectTypeData;
class cOnceRequestEffectTypeSuperErosionCam;
class cOnceRequestEffectTypeSuperErosionCamData;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class cOnceRequestEffectTypeData : public MtObject
{
    friend class cOnceRequestEffectTypeSuperErosionCam;
    friend class cOnceRequestEffectTypeSuperErosionCamData;
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    virtual void init();  // vtable slot 6
    void setEffect(uEffectExt* set);
    void setPriority(u32 set);
    void setIsDraw(bool set);
    uEffectExt* getEffect();
    u32 getPriority();
    bool getIsDraw();
private:
    uEffectExt* mpEffect;  // offset: 0x8
    u32 mPriority;  // offset: 0x10
    bool mIsDraw;  // offset: 0x14
public:
    static MyDTI DTI;
};

class cOnceRequestEffectTypeSuperErosionCamData : public cOnceRequestEffectTypeData
{
    friend class cOnceRequestEffectTypeSuperErosionCam;
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    virtual void init();  // vtable slot 6
    void setEnemy(uEnemy* set);
    uEnemy* getEnemy();
    void convDistToPrio();
private:
    uEnemy* mpEnemy;  // offset: 0x18
public:
    static MyDTI DTI;
};

class cOnceRequestEffectType : public MtObject
{
    friend class cOnceRequestEffectTypeSuperErosionCam;
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cOnceRequestEffectType();
    virtual ~cOnceRequestEffectType();
    virtual void init();  // vtable slot 6
    virtual void release();  // vtable slot 7
    virtual void release(u32 Idx);  // vtable slot 8
    virtual void update();  // vtable slot 9
    u32 getDataNum();
    void addData(cOnceRequestEffectTypeData* add);
    void addData(uEffectExt* pEffect);
    void relData(uEffectExt* pEffect);
    cOnceRequestEffectTypeData* getData(u32 idx);
private:
    MtTypedArray<cOnceRequestEffectTypeData> mORETD;  // offset: 0x8
public:
    static MyDTI DTI;
};

class cOnceRequestEffectTypeSuperErosionCam : public cOnceRequestEffectType
{
public:
    class MyDTI;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    static MtDTI* getMyDTIPtr();
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void setAllocator(u32);
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    virtual void update();  // vtable slot 9
    void addData(cOnceRequestEffectTypeSuperErosionCamData* add);
    void addData(uEffectExt* pEffect, uEnemy* pEnemy);
    void relData(uEffectExt* pEffect, uEnemy* pEnemy);
    bool isDraw(uEffectExt* pEffect);
    cOnceRequestEffectTypeSuperErosionCamData* getData(u32 idx);
public:
    static MyDTI DTI;
};

inline void* cOnceRequestEffectType::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cOnceRequestEffectType::getDataNum() {
    return this->mORETD.::MtArray::length();
}

inline void* cOnceRequestEffectTypeData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline bool cOnceRequestEffectTypeData::getIsDraw() {
    return this->mIsDraw;
}

inline void* cOnceRequestEffectTypeSuperErosionCam::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cOnceRequestEffectTypeSuperErosionCamData::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void cOnceRequestEffectType::addData(cOnceRequestEffectTypeData* add) {
    mORETD.add(add);
}

inline cOnceRequestEffectType::cOnceRequestEffectType() {
    init();
}

inline cOnceRequestEffectTypeData* cOnceRequestEffectType::getData(u32 idx) {
    return static_cast<cOnceRequestEffectTypeData*>(mORETD.MtArray::operator[](idx));
}

inline uEffectExt* cOnceRequestEffectTypeData::getEffect() {
    return mpEffect;
}

inline u32 cOnceRequestEffectTypeData::getPriority() {
    return mPriority;
}

inline void cOnceRequestEffectTypeData::setEffect(uEffectExt* set) {
    mpEffect = set;
}

inline void cOnceRequestEffectTypeData::setIsDraw(bool set) {
    mIsDraw = set;
}

inline void cOnceRequestEffectTypeData::setPriority(u32 set) {
    mPriority = set;
}

inline void cOnceRequestEffectTypeSuperErosionCam::addData(cOnceRequestEffectTypeSuperErosionCamData* add) {
    cOnceRequestEffectType::addData(add);
}

inline cOnceRequestEffectTypeSuperErosionCamData* cOnceRequestEffectTypeSuperErosionCam::getData(u32 idx) {
    return static_cast<cOnceRequestEffectTypeSuperErosionCamData*>(cOnceRequestEffectType::getData(idx));
}

inline void* cOnceRequestEffectTypeSuperErosionCam::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOnceRequestEffectTypeSuperErosionCam::DTI)->memAlloc(sz, align, ::cOnceRequestEffectTypeSuperErosionCam::DTI.::MtDTI::getID());
}

inline MtAllocator* cOnceRequestEffectTypeSuperErosionCamData::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cOnceRequestEffectTypeSuperErosionCamData::DTI);
}

inline void* cOnceRequestEffectTypeSuperErosionCamData::operator new(size_t sz, u32 align) {
    return ::cOnceRequestEffectTypeSuperErosionCamData::getAllocator()->memAlloc(sz, align, ::cOnceRequestEffectTypeSuperErosionCamData::DTI.getID());
}

inline void cOnceRequestEffectTypeSuperErosionCamData::setEnemy(uEnemy* set) {
    mpEnemy = set;
}

inline void* cOnceRequestEffectType::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cOnceRequestEffectType::DTI)->memAlloc(sz, align, ::cOnceRequestEffectType::DTI.::MtDTI::getID());
}

inline void cOnceRequestEffectType::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOnceRequestEffectType::DTI)->memFree(p_addr);
}

inline void cOnceRequestEffectTypeData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOnceRequestEffectTypeData::DTI)->memFree(p_addr);
}

inline void cOnceRequestEffectTypeSuperErosionCam::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOnceRequestEffectTypeSuperErosionCam::DTI)->memFree(p_addr);
}

inline void cOnceRequestEffectTypeSuperErosionCamData::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cOnceRequestEffectTypeSuperErosionCamData::DTI)->memFree(p_addr);
}

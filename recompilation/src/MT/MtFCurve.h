#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "MtCollection.h"
#include "MtDTI.h"
#include "MtObject.h"

// Forward declarations
class MtAllocator;
class MtArray;
class MtDTI;
class MtPropertyList;
class MtVector4;

// Declarations
class MtFCurve;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class MtFCurve : public MtObject
{
public:
    enum INTERPOLATION_TYPE
    {
        INTERPOLATION_DEFAULT = 0,
        INTERPOLATION_CONSTANT = 1,
        INTERPOLATION_LINEAR = 2,
        INTERPOLATION_CUBIC = 3,
        INTERPOLATION_HERMITE = 4,
    };
public:
    class MyDTI;
    struct DescKey;
    class Key;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct DescKey
    {
    public:
        DescKey();
        DescKey(const MtFCurve::Key&);
        const MtFCurve::DescKey& operator=(const MtFCurve::Key& src);
    public:
        s32 frame;  // offset: 0x0
        u32 interpolation;  // offset: 0x4
        f32 value;  // offset: 0x8
        f32 rtany;  // offset: 0xc
        f32 ltany;  // offset: 0x10
        f32 right;  // offset: 0x14
        f32 left;  // offset: 0x18
        f32 rtanx;  // offset: 0x1c
        f32 ltanx;  // offset: 0x20
    };
public:
    class Key : public MtObject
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
        Key();
        Key(const MtFCurve::DescKey& k);
        virtual ~Key();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        s32 getFrame() const;
        void setFrame(s32);
    public:
        s32 frame;  // offset: 0x8
        u32 interpolation;  // offset: 0xc
        f32 value;  // offset: 0x10
        f32 rtany;  // offset: 0x14
        f32 ltany;  // offset: 0x18
        f32 right;  // offset: 0x1c
        f32 left;  // offset: 0x20
        f32 rtanx;  // offset: 0x24
        f32 ltanx;  // offset: 0x28
        static MyDTI DTI;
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
    static f32 CalcCubic(const MtVector4& vp, f32 t);
    static void CalcBezierParam(MtVector4& vout, const MtVector4& vin);
    static void CalcHermiteParam(MtVector4& vout, const MtVector4& vin);
    MtFCurve();
    MtFCurve(const MtFCurve& s);
    virtual ~MtFCurve();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    f32 getValue(f32 frame) const;
    f32 getValue(f32 frame, s32 iKey, s32 iKeyNext) const;
    static f32 getValue(f32 frame, DescKey* pKey, DescKey* pKeyNext, f32 DefaultValue);
    const MtArray& getKeys() const;
    MtArray& getKeys();
    Key* getPlaybackKey(s32 frame);
    s32 getPlaybackKeyIndex(s32 frame) const;
    s32 getKeyIndexFromFrame(s32 TargetFrame);
    Key* getKeyFromFrame(s32 TargetFrame);
    s32 getKeyIndex(Key& TargetKey);
    Key* getKeyFromIndex(s32 TargetKeyIndex);
    u32 getKeyNum() const;
    Key* addKeyLiner(s32 frame, f32 value);
    Key* addKey(s32 frame, INTERPOLATION_TYPE interpolation, f32 value, f32 rtany, f32 ltany, f32 right, f32 left, f32 rtanx, f32 ltanx);
    void runSmoothing(u32 SmoothingAreaBack, u32 SmoothingAreaNext, u32 StartFrame, u32 EndFrame);
    void runOptimize(s32 StartFrame, s32 EndFrame);
    void sortKey();
protected:
    static bool callbackSortKeyFunc(const MtObject* a, const MtObject* b, u32);
    static bool callbackFindForGetKeyFromFrame(const MtObject* pobj, u32 TargetFrame);
public:
    f32 mDefaultValue;  // offset: 0x8
protected:
    MtArray mKeys;  // offset: 0x10
public:
    static MyDTI DTI;
};

inline void* MtFCurve::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MtFCurve::DescKey::DescKey() {
}

inline void* MtFCurve::Key::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline MtFCurve::Key::Key() {
    this->frame = 0;
    this->interpolation = 2;
    this->ltanx = 0.0f;
    this->left = 0.0f;
    this->rtanx = 0.0f;
    this->ltany = 0.0f;
    this->right = 0.0f;
    this->value = 0.0f;
    this->rtany = 0.0f;
}

// Included after the classes: the generic bodies below need these complete.
#include "MtAllocator.h"
#include "MtMemoryAllocator.h"

inline void* MtFCurve::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::MtFCurve::DTI)->memAlloc(sz, align, ::MtFCurve::DTI.::MtDTI::mID);
}

inline void MtFCurve::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::MtFCurve::DTI)->memFree(p_addr);
}

inline void* MtFCurve::Key::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::MtFCurve::Key::DTI)->memAlloc(sz, align, ::MtFCurve::Key::DTI.::MtDTI::mID);
}

inline void MtFCurve::Key::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::MtFCurve::Key::DTI)->memFree(p_addr);
}

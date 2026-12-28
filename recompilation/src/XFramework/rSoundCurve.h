#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "cResource.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtStream;
class MtUI;

// Declarations
class rSoundCurveXml;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class rSoundCurveXml : public cResource
{
public:
    class MyDTI;
    class Curve;
    class Element;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class Element : public MtObject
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
        Element();
        virtual ~Element();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    public:
        f32 mDistance;  // offset: 0x8
        f32 mValue;  // offset: 0xc
        static MyDTI DTI;
    };
public:
    class Curve : public MtObject
    {
    public:
        class MyDTI;
        struct CurveParam;
    public:
        class MyDTI : public MtDTI
        {
        public:
            MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
            virtual MtObject* newInstance() const;  // vtable slot 2
        };
    public:
        struct CurveParam
        {
        public:
            f32 zeroDistValue;  // offset: 0x0
            f32 maxDistValue;  // offset: 0x4
            MtTypedArray<rSoundCurveXml::Element> points;  // offset: 0x8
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
        Curve();
        virtual ~Curve();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    public:
        f32 mMaxDistance;  // offset: 0x8
        CurveParam mElements[1];  // offset: 0x10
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
    rSoundCurveXml();
    virtual ~rSoundCurveXml();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual bool load(MtStream& in);  // vtable slot 11
    virtual bool save(MtStream& out);  // vtable slot 12
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    void add();
    void add(Element* pElem);
    void erase(u32 index);
    void erase(Element* pElem);
    virtual void clear();  // vtable slot 15
    Element* getElement(u32 index) const;
    u32 getElementNum() const;
    void sort();
    f32 getMaxDistance() const;
    void setMaxDistance(f32 dist);
    f32 getZeroDistValue() const;
    void setZeroDistValue(f32 v);
    f32 getMaxDistValue() const;
    void setMaxDistValue(f32 v);
    bool getEnable() const;
    void setEnable(bool);
private:
    static bool sortFunction(const Element* a, const Element* b, u32 param);
private:
    Curve mCurve;  // offset: 0x70
    bool mEnable;  // offset: 0xa8
public:
    static const u32 mMaxElementNum = 32;
    static MyDTI DTI;
};

inline void* rSoundCurveXml::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rSoundCurveXml::Curve::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rSoundCurveXml::Element::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rSoundCurveXml::Element::Element() {
    this->mDistance = 0.0f;
    this->mValue = 0.0f;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* rSoundCurveXml::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rSoundCurveXml::DTI);
}

inline MtAllocator* rSoundCurveXml::Curve::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::rSoundCurveXml::Curve::DTI);
}

inline void rSoundCurveXml::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rSoundCurveXml::DTI)->memFree(p_addr);
}

inline void rSoundCurveXml::Curve::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rSoundCurveXml::Curve::DTI)->memFree(p_addr);
}

inline void* rSoundCurveXml::Element::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rSoundCurveXml::Element::DTI)->memAlloc(sz, align, ::rSoundCurveXml::Element::DTI.::MtDTI::mID);
}

inline void rSoundCurveXml::Element::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rSoundCurveXml::Element::DTI)->memFree(p_addr);
}

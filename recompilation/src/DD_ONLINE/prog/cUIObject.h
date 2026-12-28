#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"
#include "../../MT/MtString.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class rTexturePNG;

// Declarations
class cTexturePNG;
class cUIObject;
class cUIResource;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cUIObject : public MtObject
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
    cUIObject();
    virtual ~cUIObject() {}
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    static MyDTI DTI;
};

class cUIResource : public MtObject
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
    cUIResource();
    virtual ~cUIResource() {}
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
public:
    static MyDTI DTI;
};

class cTexturePNG : public cUIObject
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
    cTexturePNG();
    virtual ~cTexturePNG();
    void set(void* ppng, size_t size);
    void setURL(MT_CTSTR url, s32 id);
    MT_CTSTR getURL();
    s32 getId();
    bool isEmpty();
    bool isSameURL(MT_CTSTR);
    rTexturePNG* getTexture();
    void releaseTexture();
private:
    MtStringEx<257> mURL;  // offset: 0x8
    rTexturePNG* mpTex;  // offset: 0x110
    s32 mId;  // offset: 0x118
public:
    static MyDTI DTI;
};

inline void* cTexturePNG::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cTexturePNG::cTexturePNG() {
    this->mpTex = nullptr;
    this->mId = 0;
}

inline void* cUIObject::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cUIObject::cUIObject() {
}

inline void* cUIResource::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cUIResource::cUIResource() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../XFramework/cResource.h"
#include "../../XFramework/rTexture.h"

inline s32 cTexturePNG::getId() {
    return this->mId;
}

inline rTexturePNG* cTexturePNG::getTexture() {
    return this->mpTex;
}

inline void cTexturePNG::setURL(MT_CTSTR url, s32 id) {
    this->mURL = url;
    this->mId = id;
}

inline MtAllocator* cTexturePNG::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTexturePNG::DTI);
}

inline void cTexturePNG::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTexturePNG::DTI)->memFree(p_addr);
}

inline void cTexturePNG::releaseTexture() {
    if (this->mpTex == nullptr) {
        return;
    }
    this->mpTex->::cResource::release();
    this->mpTex = nullptr;
}

inline MtAllocator* cUIObject::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cUIObject::DTI);
}

inline void* cUIResource::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cUIResource::DTI)->memAlloc(sz, align, ::cUIResource::DTI.::MtDTI::getID());
}

inline void cUIResource::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cUIResource::DTI)->memFree(p_addr);
}

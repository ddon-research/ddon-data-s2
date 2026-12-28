#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../XFramework/cGUIObject.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class rSoundRequest;

// Declarations
class cGUIObjSoundReq;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cGUIObjSoundReq : public cGUIObjNull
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
    cGUIObjSoundReq();
    virtual ~cGUIObjSoundReq();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual bool isDrawableStatic() const;  // vtable slot 6
    virtual void play(f32 delta);  // vtable slot 11
    s32 getReqType();
    void setReqType(s32 sReqType);
    s32 getReqNo();
    void setReqNo(s32 sReqNo);
    void setResourceId(u32 uId);
    u32 getResourceId() const;
private:
    s32 mReqType;  // offset: 0xe0
    s32 mReqNo;  // offset: 0xe4
    s32 mReqTypeOld;  // offset: 0xe8
    s32 mReqNoOld;  // offset: 0xec
    rSoundRequest* mpSndReq;  // offset: 0xf0
    u32 mResourceId;  // offset: 0xf8
public:
    static MyDTI DTI;
};

inline void* cGUIObjSoundReq::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline s32 cGUIObjSoundReq::getReqType() {
    return this->mReqType;
}

inline void cGUIObjSoundReq::setReqType(s32 sReqType) {
    this->mReqType = sReqType;
}

inline s32 cGUIObjSoundReq::getReqNo() {
    return this->mReqNo;
}

inline void cGUIObjSoundReq::setReqNo(s32 sReqNo) {
    this->mReqNo = sReqNo;
}

inline u32 cGUIObjSoundReq::getResourceId() const {
    return this->mResourceId;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline cGUIObjSoundReq::cGUIObjSoundReq() {
    mReqType = -1;
    mReqNo = -1;
    mReqTypeOld = -1;
    mReqNoOld = -1;
    mpSndReq = nullptr;
    mResourceId = 0xffffffff;
    setPlayable(true);
    setDrawable(true);
}

inline MtAllocator* cGUIObjSoundReq::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cGUIObjSoundReq::DTI);
}

inline void* cGUIObjSoundReq::operator new(size_t sz, u32 align) {
    return getAllocator()->memAlloc(sz, align, ::cGUIObjSoundReq::DTI.::MtDTI::getID());
}

inline void cGUIObjSoundReq::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cGUIObjSoundReq::DTI)->memFree(p_addr);
}

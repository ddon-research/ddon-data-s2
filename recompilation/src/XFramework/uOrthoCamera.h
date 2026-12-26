#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "uCamera.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtMatrix;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;

// Declarations
class uOrthoCamera;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class uOrthoCamera : public uCamera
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
    uOrthoCamera();
    virtual ~uOrthoCamera();
    virtual MtMatrix getViewMat();  // vtable slot 25
    virtual MtMatrix getProjMat();  // vtable slot 26
    f32 getViewHeight() const;
    void setViewHeight(f32);
    f32 getScale() const;
    void setScale(f32);
    virtual void move();  // vtable slot 9
    virtual void createProperty(MtPropertyList& prop_list);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
protected:
    f32 mViewHeight;  // offset: 0xb0
    f32 mScale;  // offset: 0xb4
public:
    static MyDTI DTI;
};

inline void* uOrthoCamera::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uOrthoCamera::uOrthoCamera() {
    this->mViewHeight = 500.0f;
    this->mScale = 1.0f;
    this->::uCamera::mCameraPos.x = 0.0f;
    this->::uCamera::mCameraPos.y = 0.0f;
    this->::uCamera::mCameraPos.z = -700.0f;
    this->::uCamera::mCameraPos.pad_ = 0.0f;
    this->::uCamera::mTargetPos.z = 0.0f;
    this->::uCamera::mTargetPos.pad_ = 0.0f;
    this->::uCamera::mTargetPos.x = 0.0f;
    this->::uCamera::mTargetPos.y = 0.0f;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void* uOrthoCamera::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uOrthoCamera::DTI)->memAlloc(sz, align, ::uOrthoCamera::DTI.::MtDTI::mID);
}

inline void uOrthoCamera::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uOrthoCamera::DTI)->memFree(p_addr);
}

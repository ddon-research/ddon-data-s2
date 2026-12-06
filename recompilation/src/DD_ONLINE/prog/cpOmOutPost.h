#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cAction.h"
#include "cpOmComponent.h"
#include "../../generated/shared/nDDOModel.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class uDDOModel;
class uGUIRimWarp;
class uOmModel;

// Declarations
class cpOmOutPost;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cpOmOutPost : public cpOmBase
{
public:
    enum
    {
        ACT_INVALID = 0,
        ACT_WAIT = 1,
        ACT_RELEASE = 2,
        ACT_TOUCH = 3,
        ACT_WARP = 4,
        ACT_NUM = 5,
    };
public:
    class MyDTI;
    class ActWait;
    class ActRelease;
    class ActTouch;
    class ActWarp;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class ActWait : public cAction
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
        ActWait();
        virtual ~ActWait() {}
        virtual void init();  // vtable slot 7
        virtual void move();  // vtable slot 8
        virtual void final();  // vtable slot 9
    public:
        static MyDTI DTI;
    };
public:
    class ActRelease : public cAction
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
        ActRelease();
        virtual ~ActRelease() {}
        virtual void init();  // vtable slot 7
        virtual void move();  // vtable slot 8
        virtual void final();  // vtable slot 9
    public:
        static MyDTI DTI;
    };
public:
    class ActTouch : public cAction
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
        ActTouch();
        virtual ~ActTouch() {}
        virtual void init();  // vtable slot 7
        virtual void move();  // vtable slot 8
        virtual void final();  // vtable slot 9
    public:
        static MyDTI DTI;
    };
public:
    class ActWarp : public cAction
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
        ActWarp();
        virtual ~ActWarp() {}
        virtual void init();  // vtable slot 7
        virtual void move();  // vtable slot 8
        virtual void final();  // vtable slot 9
    public:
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
    cpOmOutPost();
    virtual ~cpOmOutPost();
    virtual void move();  // vtable slot 7
    virtual void setTouch(uDDOModel* pUnit);  // vtable slot 15
    virtual void finishTouch(nDDOModel::TOUCH_RELEASE_TYPE type);  // vtable slot 16
    virtual void cancelTouch();  // vtable slot 17
    virtual void updatePtr();  // vtable slot 9
    void stageJump();
    void createGUI();
    void releaseGUI();
    bool isReleasedWarpPoint(u32 warpPointId);
    void setAnimFrame(f32 frame);
    virtual void initAction(uOmModel* puom);  // vtable slot 18
public:
    f32 mAnimFrame;  // offset: 0xf0
private:
    uGUIRimWarp* mpGUIRimWarp;  // offset: 0xf8
public:
    static MyDTI DTI;
};

inline void* cpOmOutPost::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cpOmOutPost::ActWait::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpOmOutPost::ActWait::ActWait() {
}

inline void* cpOmOutPost::ActRelease::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpOmOutPost::ActRelease::ActRelease() {
}

inline void* cpOmOutPost::ActTouch::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpOmOutPost::ActTouch::ActTouch() {
}

inline void* cpOmOutPost::ActWarp::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cpOmOutPost::ActWarp::ActWarp() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* cpOmOutPost::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpOmOutPost::DTI);
}

inline void cpOmOutPost::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmOutPost::DTI)->memFree(p_addr);
}

inline void* cpOmOutPost::ActWait::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpOmOutPost::ActWait::DTI)->memAlloc(sz, align, ::cpOmOutPost::ActWait::DTI.::MtDTI::getID());
}

inline void cpOmOutPost::ActWait::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmOutPost::ActWait::DTI)->memFree(p_addr);
}

inline void* cpOmOutPost::ActRelease::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpOmOutPost::ActRelease::DTI)->memAlloc(sz, align, ::cpOmOutPost::ActRelease::DTI.::MtDTI::getID());
}

inline void cpOmOutPost::ActRelease::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmOutPost::ActRelease::DTI)->memFree(p_addr);
}

inline void* cpOmOutPost::ActTouch::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpOmOutPost::ActTouch::DTI)->memAlloc(sz, align, ::cpOmOutPost::ActTouch::DTI.::MtDTI::getID());
}

inline void cpOmOutPost::ActTouch::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmOutPost::ActTouch::DTI)->memFree(p_addr);
}

inline void* cpOmOutPost::ActWarp::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cpOmOutPost::ActWarp::DTI)->memAlloc(sz, align, ::cpOmOutPost::ActWarp::DTI.::MtDTI::getID());
}

inline void cpOmOutPost::ActWarp::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpOmOutPost::ActWarp::DTI)->memFree(p_addr);
}

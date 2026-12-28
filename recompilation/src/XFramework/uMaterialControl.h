#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "../MT/MtString.h"
#include "cUnit.h"

// Forward declarations
class MtAllocator;
class MtDTI;
struct MtFloat2;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtString;
class MtUI;
class MtVector2;
class MtVector4;
namespace nDraw { class Material; }
class uBaseModel;

// Declarations
class uMaterialControl;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uMaterialControl : public cUnit
{
public:
    class MyDTI;
    class Controller;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class Controller : public MtObject
    {
        friend class uMaterialControl;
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
        Controller();
        virtual ~Controller();
        void update();
        void setControlID(s32);
        s32 getControlID();
        MtVector4 getBaseMapFactor();
        void setBaseMapFactor(const MtVector4& factor);
        void setBaseUVOffset(const MtVector2& v);
        MtVector2 getBaseUVOffset();
        void setBaseUVScale(const MtVector2& v);
        MtVector2 getBaseUVScale();
        void setAnimation(MT_CTSTR);
        MT_CTSTR getAnimation();
        void setFrame(f32 v);
        f32 getFrame();
        u32 getSlot();
        void setSlot(u32 slot);
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        void setUVOffset0(const MtFloat2& v);
        void setUVOffset1(const MtFloat2& v);
        void setUVOffset2(const MtFloat2& v);
        MtFloat2 getUVOffset0();
        MtFloat2 getUVOffset1();
        MtFloat2 getUVOffset2();
    protected:
        uMaterialControl* mpParent;  // offset: 0x8
        s32 mControlID;  // offset: 0x10
        MtString mAnimation;  // offset: 0x18
        f32 mFrame;  // offset: 0x20
        u32 mSlot;  // offset: 0x24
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
    uMaterialControl();
    virtual ~uMaterialControl();
    Controller* getController(u32);
    void setTarget(uBaseModel*);
    uBaseModel* getTarget();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void move();  // vtable slot 9
    Controller* getController();
    Controller* getController(s32);
    nDraw::Material* getMaterial(u32 index);
    u32 getMaterialNum();
    bool isControlAllSlot();
    void setControlAllSlot(bool v);
protected:
    uBaseModel* mpTarget;  // offset: 0x48
    bool mControlAllSlot;  // offset: 0x50
    Controller mController[32];  // offset: 0x58
public:
    static MyDTI DTI;
protected:
    static const u32 MAX_CONTROLLER = 32;
};

inline void* uMaterialControl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline bool uMaterialControl::isControlAllSlot() {
    return this->mControlAllSlot;
}

inline void* uMaterialControl::Controller::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uMaterialControl::Controller::Controller() {
    this->mpParent = nullptr;
    this->mControlID = -1;
    this->mFrame = 0.0f;
    this->mSlot = 0;
}

inline void uMaterialControl::Controller::setFrame(f32 v) {
    this->mFrame = v;
}

inline f32 uMaterialControl::Controller::getFrame() {
    return this->mFrame;
}

inline u32 uMaterialControl::Controller::getSlot() {
    return this->mSlot;
}

inline void uMaterialControl::Controller::setSlot(u32 slot) {
    this->mSlot = slot;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* uMaterialControl::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uMaterialControl::DTI);
}

inline uBaseModel* uMaterialControl::getTarget() {
    return mpTarget;
}

inline void uMaterialControl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uMaterialControl::DTI)->memFree(p_addr);
}

inline void* uMaterialControl::Controller::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uMaterialControl::Controller::DTI)->memAlloc(sz, align, ::uMaterialControl::Controller::DTI.::MtDTI::mID);
}

inline void uMaterialControl::Controller::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uMaterialControl::Controller::DTI)->memFree(p_addr);
}

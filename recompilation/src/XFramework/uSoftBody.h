#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "uModel.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class MtVector3;
class cDraw;
namespace nDraw { class Material; }
class rDeformWeightMap;
class rModel;
class uSimSoftBody;

// Declarations
class uSoftBody;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uSoftBody : public uModel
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
    uSoftBody();
    virtual ~uSoftBody();
    virtual void move();  // vtable slot 9
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    void drawSkinModel(cDraw* pdraw, rModel* pmod, nDraw::Material* * pmaterials, const MtVector3& cpos, s32 basecullmask, s32 shadow_cullmask);
    uSimSoftBody* getSoftBody();
    void setSoftBody(uSimSoftBody* pSB);
    void setDeformWeightMap(rDeformWeightMap* p);
public:
    uSimSoftBody* mpSimSoftBody;  // offset: 0x1f60
    rDeformWeightMap* mpDWM;  // offset: 0x1f68
    MtVector3 mBlowSpPos;  // offset: 0x1f70
    f32 mBlowSpRad;  // offset: 0x1f80
    bool mColMode;  // offset: 0x1f84
    bool mColTest;  // offset: 0x1f85
    f32 mMaxForce;  // offset: 0x1f88
    static MyDTI DTI;
};

inline void* uSoftBody::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uSoftBody::uSoftBody() {
    this->mpSimSoftBody = nullptr;
    this->mBlowSpPos.z = 0.0f;
    this->mBlowSpPos.pad_ = 0.0f;
    this->mBlowSpPos.x = 0.0f;
    this->mBlowSpPos.y = 0.0f;
    this->mBlowSpRad = 100.0f;
    this->mMaxForce = 100.0f;
    this->mColMode = false;
    this->mColTest = false;
}

inline uSimSoftBody* uSoftBody::getSoftBody() {
    return this->mpSimSoftBody;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void* uSoftBody::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uSoftBody::DTI)->memAlloc(sz, align, ::uSoftBody::DTI.::MtDTI::mID);
}

inline void uSoftBody::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uSoftBody::DTI)->memFree(p_addr);
}

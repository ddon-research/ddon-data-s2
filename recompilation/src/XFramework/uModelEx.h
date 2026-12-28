#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "uBaseModel.h"
#include "uModel.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class MtVector3;
class MtVector4;
class cDraw;
namespace nDraw { class Material; }
class rModel;
class rModelMontage;
class rTexture;

// Declarations
class uActorModel;
class uModelPlaneClip;
class uModelSky;
class uModelSymmetry;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uActorModel : public uModel
{
public:
    class MyDTI;
    class Constraint;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class Constraint : public uModel::Constraint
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
        Constraint();
        virtual void adjust(uModel::Joint* pjnt, uModel* pmod);  // vtable slot 6
        void setJointNo(u32 no);
        u32 getJointNo();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    public:
        uModel* mpModel;  // offset: 0x8
        u32 mParentJntNo;  // offset: 0x10
        u32 mJntNo;  // offset: 0x14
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
    uActorModel();
    virtual ~uActorModel();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void kill();  // vtable slot 16
    virtual void move();  // vtable slot 9
    void setMontage(rModelMontage* pmontage);
    rModelMontage* getMontage();
    void setMontageNo(u32);
    void setLegacyMotionAttribute();
protected:
    Constraint mConstraint[64];  // offset: 0x1f60
    rModelMontage* mpMontage;  // offset: 0x2560
    u32 mMontageNo;  // offset: 0x2568
    MtVector3 mOffsetPos;  // offset: 0x2570
    MtVector3 mOffsetAngle;  // offset: 0x2580
public:
    static MyDTI DTI;
protected:
    static const s32 MAX_CONSTRAINT = 64;
};

class uModelPlaneClip : public uModel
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
    uModelPlaneClip();
    virtual ~uModelPlaneClip();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void move();  // vtable slot 9
    MtVector3 getPlaneNormal();
    void setPlaneNormal(MtVector3& v);
    MtVector3 getPlaneOffset();
    void setPlaneOffset(MtVector3& v);
    void setEnableClip(bool);
    bool getEnableClip();
protected:
    bool mEnableClip;  // offset: 0x1f60
    MtVector3 mPlaneOffset;  // offset: 0x1f70
    MtVector4 mPlaneVector;  // offset: 0x1f80
public:
    static MyDTI DTI;
};

class uModelSky : public uBaseModel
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
    uModelSky();
    virtual ~uModelSky();
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    void setBaseMap0(rTexture* pTex);
    void setBaseMap1(rTexture* pTex);
    rTexture* getBaseMap0();
    rTexture* getBaseMap1();
    void setLerp(f32);
    f32 getLerp() const;
    virtual void updateWorldMatrix();  // vtable slot 26
protected:
    rTexture* mpBaseMap[2];  // offset: 0x11b0
    f32 mLerp;  // offset: 0x11c0
    f32 mFogMulRate;  // offset: 0x11c4
    f32 mFogAddRate;  // offset: 0x11c8
public:
    static MyDTI DTI;
};

class uModelSymmetry : public uBaseModel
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
    uModelSymmetry();
    virtual ~uModelSymmetry() {}
protected:
    virtual void drawModel(cDraw* pdraw, rModel* pmod, nDraw::Material* * pmaterials, const MtVector3& cpos, s32 basecullmask, s32 shadow_cullmask);  // vtable slot 33
public:
    static MyDTI DTI;
};

inline void* uActorModel::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uActorModel::Constraint::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uActorModel::Constraint::Constraint() {
    this->mParentJntNo = 255;
    this->mJntNo = 255;
}

inline u32 uActorModel::Constraint::getJointNo() {
    return this->mJntNo;
}

inline void* uModelPlaneClip::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* uModelSky::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uModelSky::uModelSky() {
    this->mLerp = 0.0f;
    this->mpBaseMap[1] = nullptr;
    this->mpBaseMap[0] = nullptr;
    this->mFogMulRate = 1.0f;
    this->mFogAddRate = 1.0f;
}

inline void* uModelSymmetry::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uModelSymmetry::uModelSymmetry() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* uModelPlaneClip::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uModelPlaneClip::DTI);
}

inline void uActorModel::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uActorModel::DTI)->memFree(p_addr);
}

inline void* uActorModel::Constraint::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uActorModel::Constraint::DTI)->memAlloc(sz, align, ::uActorModel::Constraint::DTI.::MtDTI::mID);
}

inline void uActorModel::Constraint::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uActorModel::Constraint::DTI)->memFree(p_addr);
}

inline void uModelPlaneClip::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uModelPlaneClip::DTI)->memFree(p_addr);
}

inline void* uModelSky::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uModelSky::DTI)->memAlloc(sz, align, ::uModelSky::DTI.::MtDTI::mID);
}

inline void uModelSky::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uModelSky::DTI)->memFree(p_addr);
}

inline void* uModelSymmetry::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uModelSymmetry::DTI)->memAlloc(sz, align, ::uModelSymmetry::DTI.::MtDTI::mID);
}

inline void uModelSymmetry::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uModelSymmetry::DTI)->memFree(p_addr);
}

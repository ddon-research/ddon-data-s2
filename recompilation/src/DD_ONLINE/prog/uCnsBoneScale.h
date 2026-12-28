#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"
#include "../../XFramework/uConstraint.h"
#include "../../XFramework/uModel.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class MtVector3;
class cDraw;
class cResource;
class uEnemy;
class uModel;

// Declarations
class cCnsBoneScaleCtrl;
class uCnsBoneScale;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cCnsBoneScaleCtrl : public MtObject
{
    friend class uEnemy;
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
    cCnsBoneScaleCtrl();
    virtual ~cCnsBoneScaleCtrl();
    void updatePtr();
    bool setScaleCtrl(u32 no, uModel* pModel, u32 JntNo, f32 scaleX, f32 scaleY, f32 scaleZ, f32 frame, u32 pri);
    bool setScaleCtrl(u32 no, uModel* pModel, u32 JntNo, const MtVector3& initScale, const MtVector3& endScale, f32 frame, u32 pri);
    void update(f32 deltatime);
    u32 getCnsJointNo();
    bool isEnable();
    bool CheckScaleEnd();
    bool isNo(u32 no);
public:
    uCnsBoneScale* mpCnsBoneScale;  // offset: 0x8
protected:
    u32 mNo;  // offset: 0x10
    bool mbEnable;  // offset: 0x14
    u32 mJointNo;  // offset: 0x18
    MtVector3 mScale;  // offset: 0x20
    MtVector3 mStartScale;  // offset: 0x30
    f32 mFrame;  // offset: 0x40
    f32 mFrameMax;  // offset: 0x44
public:
    static MyDTI DTI;
};

class uCnsBoneScale : public uConstraint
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
    uCnsBoneScale();
    virtual ~uCnsBoneScale();
    void init();
    virtual void setResource(cResource* pRes);  // vtable slot 32
    virtual cResource* getResource();  // vtable slot 33
    virtual void adjust(uModel::Joint* pJnt, uModel* pModel);  // vtable slot 29
    virtual void remove();  // vtable slot 31
    virtual void update();  // vtable slot 30
    virtual void evSetJoints(uModel::Joint* * pJnts, u32 Num);  // vtable slot 37
    bool setJoint(u32 JntNo);
    u32 getJoint();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void draw(cDraw* pDraw);  // vtable slot 12
    void set(uModel* pModel, u32 JntNo, u32 Pri);
public:
    MtVector3 mScl;  // offset: 0xa0
protected:
    u32 mJoint;  // offset: 0xb0
public:
    static MyDTI DTI;
};

inline void* cCnsBoneScaleCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline bool cCnsBoneScaleCtrl::isEnable() {
    return this->mbEnable;
}

inline void* uCnsBoneScale::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline MtAllocator* uCnsBoneScale::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(uCnsBoneScale::DTI);
}

inline void uCnsBoneScale::set(uModel* pModel, u32 JntNo, u32 Pri) {
    setModel(pModel);
    setPri(Pri);
    setJoint(JntNo);
}

inline bool uCnsBoneScale::setJoint(u32 JntNo) {
    mJoint = JntNo;
    if (getModel() != nullptr) {
        setConstraint(getModel(), static_cast<s32>(mJoint));
    }
    return true;
}

inline void* cCnsBoneScaleCtrl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCnsBoneScaleCtrl::DTI)->memAlloc(sz, align, ::cCnsBoneScaleCtrl::DTI.::MtDTI::getID());
}

inline void cCnsBoneScaleCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCnsBoneScaleCtrl::DTI)->memFree(p_addr);
}

inline void* uCnsBoneScale::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uCnsBoneScale::DTI)->memAlloc(sz, align, ::uCnsBoneScale::DTI.::MtDTI::getID());
}

inline void uCnsBoneScale::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uCnsBoneScale::DTI)->memFree(p_addr);
}

inline uCnsBoneScale::uCnsBoneScale() {
    this->mJoint = 0;
    this->mScl = ::MtVector3::One;
}

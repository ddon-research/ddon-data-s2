#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "uConstraint.h"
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
class cResource;
class rCnsRotateLimit;
class uModel;

// Declarations
class uCnsRotateLimit;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

class uCnsRotateLimit : public uConstraint
{
public:
    enum ORDER
    {
        ORDER_XYZ = 0,
        ORDER_XZY = 1,
        ORDER_YXZ = 2,
        ORDER_YZX = 3,
        ORDER_ZXY = 4,
        ORDER_ZYX = 5,
    };
    enum AXIS
    {
        AXIS_X = 1,
        AXIS_Y = 2,
        AXIS_Z = 4,
        AXIS_ALL = 7,
    };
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
    uCnsRotateLimit();
    virtual ~uCnsRotateLimit();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void draw(cDraw* pDraw);  // vtable slot 12
    virtual void setResource(cResource* pRes);  // vtable slot 32
    virtual cResource* getResource();  // vtable slot 33
    virtual void adjust(uModel::Joint* pJnt, uModel* pModel);  // vtable slot 29
    virtual void remove();  // vtable slot 31
    virtual void update();  // vtable slot 30
    virtual void evSetJoints(uModel::Joint* * pJnts, u32 Num);  // vtable slot 37
protected:
    virtual void solveLimitRot(MtVector3& dest_rot);  // vtable slot 39
public:
    void set(uModel* pModel, u32 JntNo, u32 Pri);
    void set(uModel* pModel, rCnsRotateLimit* pRes);
    rCnsRotateLimit* getCnsRotateLimitRes();
    void setCnsRotateLimitRes(rCnsRotateLimit* pRes);
    u32 getJointNo();
    bool setJointNo(u32 JntNo);
    u32 getOrder();
    void setOrder(u32 order);
    u32 getAxis();
    void setAxis(u32 axis);
    MtVector3 getRotMax();
    void setRotMax(const MtVector3& max_limit);
    MtVector3 getRotMin();
    void setRotMin(const MtVector3& min_limit);
private:
    void setJointNoForProperty(u32 JntNo);
protected:
    rCnsRotateLimit* mpResource;  // offset: 0x98
    MtVector3 mRotMax;  // offset: 0xa0
    MtVector3 mRotMin;  // offset: 0xb0
    u32 mJointNo : 8;  // offset: 0xc0
    u32 mOrder : 4;  // offset: 0xc0
    u32 mAxis : 4;  // offset: 0xc0
    u32 mReserved : 16;  // offset: 0xc0
public:
    static MyDTI DTI;
};

inline void* uCnsRotateLimit::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 uCnsRotateLimit::getJointNo() {
    return this->mJointNo;
}

inline u32 uCnsRotateLimit::getOrder() {
    return this->mOrder;
}

inline void uCnsRotateLimit::setOrder(u32 order) {
    this->mOrder = order;
}

inline u32 uCnsRotateLimit::getAxis() {
    return this->mAxis;
}

inline void uCnsRotateLimit::setAxis(u32 axis) {
    this->mAxis = axis;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline MtAllocator* uCnsRotateLimit::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uCnsRotateLimit::DTI);
}

inline void uCnsRotateLimit::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uCnsRotateLimit::DTI)->memFree(p_addr);
}

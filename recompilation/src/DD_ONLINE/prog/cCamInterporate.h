#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtMath.h"
#include "../../MT/MtObject.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtMatrix;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class MtVector3;
class cCamImpAnimTar;
class cCamImpLock;
class cCamImpMotTar;
class cCamImpTarget;
class uCamera;
class uCameraGame;

// Declarations
class cCamInterAll;
class cCamInterporateAng;
class cCamInterporateAng3Time;
class cCamInterporateRange;
class cCamInterporateRangeAng;
class cCamInterporateRangeF32;
class cCamInterporateVec3;
template <typename Type> class cCamInterporate;
template <typename Type> class cCamInterporateTime;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using cCamInterporateF32 = cCamInterporate<float>;
using cCamInterporateVec3Time = cCamInterporateTime<MtVector3>;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

template <>
class cCamInterporate<MtVector3> : public MtObject
{
    friend class cCamImpAnimTar;
    friend class cCamImpLock;
    friend class cCamImpMotTar;
    friend class cCamImpTarget;
    friend class cCamInterAll;
    friend class uCameraGame;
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
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cCamInterporate();
    virtual ~cCamInterporate();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    cCamInterporate<MtVector3>& operator=(const cCamInterporate<MtVector3>& r);
    virtual void copy(const cCamInterporate<MtVector3>* pParam);  // vtable slot 6
    void initialize(const MtVector3& pos, const MtVector3& velocity, f32 spring);
    const MtVector3& interporate(const MtVector3& targetPos, f32 rate);
    const MtVector3& interporate(const MtVector3& nowPos, const MtVector3& targetPos, f32 rate);
    void setNow(const MtVector3& vec);
    void setVelocity(const MtVector3& vec);
    void setSpring(f32 spring);
    const MtVector3& getNow() const;
    f32 getSpring() const;
    void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);
protected:
    void calcAngle(f32& outX, f32& outY, const MtVector3& vec) const;
private:
    virtual MtVector3 calcDisplace(const MtVector3& now, const MtVector3& end);  // vtable slot 7
    virtual MtVector3 calcAccel(const MtVector3& displace, const MtVector3& velocity);  // vtable slot 8
    virtual void updateVelocity(const MtVector3& accel);  // vtable slot 9
    virtual void updatePosition(const MtVector3& velocity);  // vtable slot 10
protected:
    MtVector3 mNow;  // offset: 0x10
    MtVector3 mVelocity;  // offset: 0x20
    f32 mSpring;  // offset: 0x30
    f32 mDamping;  // offset: 0x34
public:
    static MyDTI DTI;
};

template <>
class cCamInterporate<float> : public MtObject
{
    friend class cCamImpAnimTar;
    friend class cCamImpLock;
    friend class cCamImpMotTar;
    friend class cCamImpTarget;
    friend class cCamInterAll;
    friend class uCameraGame;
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
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cCamInterporate();
    virtual ~cCamInterporate();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    cCamInterporate<float>& operator=(const cCamInterporate<float>& r);
    virtual void copy(const cCamInterporate<float>* pParam);  // vtable slot 6
    void initialize(const float& pos, const float& velocity, f32 spring);
    const float& interporate(const float& targetPos, f32 rate);
    void setNow(const float& vec);
    void setVelocity(const float& vec);
    void setSpring(f32 spring);
    const float& getNow() const;
private:
    virtual float calcDisplace(const float& now, const float& end);  // vtable slot 7
    virtual float calcAccel(const float& displace, const float& velocity);  // vtable slot 8
    virtual void updateVelocity(const float& accel);  // vtable slot 9
    virtual void updatePosition(const float& velocity);  // vtable slot 10
protected:
    float mNow;  // offset: 0x8
    float mVelocity;  // offset: 0xc
    f32 mSpring;  // offset: 0x10
    f32 mDamping;  // offset: 0x14
public:
    static MyDTI DTI;
};

template <>
class cCamInterporateTime<MtVector3> : public cCamInterporate<MtVector3>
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
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cCamInterporateTime();
    virtual ~cCamInterporateTime();
    void initializeTime(const MtVector3& pos, const MtVector3& velocity, f32 spring, f32 time, f32 nearlyZero);
    const MtVector3& interporateTime(const MtVector3& targetPos, f32 time);
    virtual void copy(const cCamInterporate<MtVector3>* pParam);  // vtable slot 6
    bool endCheck();
    void end();
    bool isEnd() const;
private:
    bool mIsEnd;  // offset: 0x38
    f32 mTime;  // offset: 0x3c
    f32 mTimeMax;  // offset: 0x40
    f32 mStartSpring;  // offset: 0x44
    f32 mNearlyZero;  // offset: 0x48
    MtVector3 mDisplace;  // offset: 0x50
public:
    static MyDTI DTI;
};

template <>
class cCamInterporateTime<float> : public cCamInterporate<float>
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
    static void usage();
    virtual const MtDTI& getDTI() const;  // vtable slot 5
    static MtAllocator* getAllocator();
    static void* operator new(size_t sz, u32 align);
    static void* operator new[](size_t sz, u32 align);
    static void* operator new(size_t sz, void* p_addr);
    static void* operator new[](size_t sz, void* p_addr);
    static void operator delete(void* p_addr);
    static void operator delete[](void* p_addr);
    static void operator delete(void* p_addr, u32 align);
    static void operator delete[](void* p_addr, u32 align);
    cCamInterporateTime();
    virtual ~cCamInterporateTime();
    virtual void copy(const cCamInterporate<float>* pParam);  // vtable slot 6
    bool endCheck();
private:
    bool mIsEnd;  // offset: 0x18
    f32 mTime;  // offset: 0x1c
    f32 mTimeMax;  // offset: 0x20
    f32 mStartSpring;  // offset: 0x24
    f32 mNearlyZero;  // offset: 0x28
    float mDisplace;  // offset: 0x2c
public:
    static MyDTI DTI;
};

class cCamInterporateAng : public cCamInterporateF32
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
    cCamInterporateAng();
    virtual ~cCamInterporateAng() {}
    virtual f32 calcDisplace(const f32& now, const f32& end);  // vtable slot 7
    virtual f32 calcAccel(const f32& displace, const f32& velocity);  // vtable slot 8
    virtual void updateVelocity(const f32& accel);  // vtable slot 9
    virtual void updatePosition(const f32& velocity);  // vtable slot 10
public:
    static MyDTI DTI;
};

class cCamInterporateAng3Time : public cCamInterporateVec3Time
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
    cCamInterporateAng3Time();
    virtual ~cCamInterporateAng3Time() {}
private:
    virtual MtVector3 calcDisplace(const MtVector3& now, const MtVector3& end);  // vtable slot 7
    virtual MtVector3 calcAccel(const MtVector3& displace, const MtVector3& velocity);  // vtable slot 8
    virtual void updateVelocity(const MtVector3& accel);  // vtable slot 9
    virtual void updatePosition(const MtVector3& velocity);  // vtable slot 10
    MtVector3 getRadianDifferenceVec3(const MtVector3& v0, const MtVector3& v1);
    void clampRadianVec3(MtVector3& vec);
public:
    static MyDTI DTI;
};

class cCamInterporateRange : public cCamInterporate<MtVector3>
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
    cCamInterporateRange();
    virtual ~cCamInterporateRange() {}
    const MtVector3& interporateSph(const MtVector3&, f32, f32);
    const MtVector3& interporateTransform(const MtVector3& targetPos, const MtMatrix& m, const MtVector3& vec, f32 rate);
private:
    bool calcAdjustElem(f32& target, f32 now, f32 range) const;
public:
    static MyDTI DTI;
};

class cCamInterporateRangeAng : public cCamInterporateAng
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
    cCamInterporateRangeAng();
    virtual ~cCamInterporateRangeAng() {}
    f32 interporateRangeAng(f32 targetPos, f32 radius, f32 rate);
public:
    static MyDTI DTI;
};

class cCamInterporateRangeF32 : public cCamInterporateF32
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
    cCamInterporateRangeF32();
    virtual ~cCamInterporateRangeF32() {}
    f32 interporateRange(f32 targetPos, f32 radius, f32 rate);
public:
    static MyDTI DTI;
};

class cCamInterporateVec3 : public cCamInterporate<MtVector3>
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
    cCamInterporateVec3();
    virtual ~cCamInterporateVec3() {}
    const MtVector3& interporateRot(const MtVector3& targetPos, const MtVector3& center, f32 rate);
    const MtVector3& interporateRot(f32 iX, f32 iY, f32 iD, const MtVector3& center, f32 rate);
    const MtVector3& interporateForTarget(const MtVector3& targetPos, f32 rate);
public:
    static MyDTI DTI;
};

class cCamInterAll : public MtObject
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
    cCamInterAll();
    virtual ~cCamInterAll() {}
private:
    void interporateAllInit(f32 time);
public:
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    cCamInterAll& operator=(const cCamInterAll& r);
    void copy(const cCamInterAll* pParam);
    void initializeAll(uCamera* pCam, f32 frame, f32 startSpring);
    void initializeAll(const MtVector3& eye, const MtVector3& look, const MtVector3& up, f32 fov, f32 frame, f32 startSpring);
    bool interporateAllRR(const MtVector3&, const MtVector3&, const MtVector3&, const MtVector3&, const MtVector3&, f32, f32);
    bool interporateAllXR(const MtVector3& eye, const MtVector3& look, const MtVector3& lookCenter, const MtVector3& up, f32 fov, f32 time);
    bool interporateAllRX(const MtVector3&, const MtVector3&, const MtVector3&, const MtVector3&, f32, f32);
    bool interporateAllXX(const MtVector3& eye, const MtVector3& look, const MtVector3& up, f32 fov, f32 time);
    void reset();
    const MtVector3& getEyePos() const;
    const MtVector3& getLookPos() const;
    const MtVector3& getUpVec() const;
    f32 getFov() const;
    void end();
    bool IsEnd() const;
    void setInterFrame(f32 frame);
    void setSprintC(f32);
    void setSprintT(f32);
    void setSprintU(f32);
    void setSprintF(f32);
private:
    bool mIsEnd;  // offset: 0x8
    f32 mInterFrameNow;  // offset: 0xc
    f32 mInterFrame;  // offset: 0x10
    cCamInterporateVec3 mInterC;  // offset: 0x20
    cCamInterporateVec3 mInterT;  // offset: 0x60
    cCamInterporateVec3 mInterU;  // offset: 0xa0
    cCamInterporateF32 mInterF;  // offset: 0xe0
    MtVector3 mInitC;  // offset: 0x100
    MtVector3 mInitT;  // offset: 0x110
    MtVector3 mInitU;  // offset: 0x120
    f32 mInitF;  // offset: 0x130
public:
    static MyDTI DTI;
};

#include <math.h>
inline void* cCamInterAll::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cCamInterporateAng::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cCamInterporateAng::cCamInterporateAng() {
}

inline void* cCamInterporateAng3Time::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cCamInterporateRange::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cCamInterporateRange::cCamInterporateRange() {
}

inline void* cCamInterporateRangeAng::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cCamInterporateRangeAng::cCamInterporateRangeAng() {
}

inline void* cCamInterporateRangeF32::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cCamInterporateRangeF32::cCamInterporateRangeF32() {
}

inline void* cCamInterporateVec3::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cCamInterporateVec3::cCamInterporateVec3() {
}

inline cCamInterporate<MtVector3>::cCamInterporate() : mNow(0.0f), mVelocity(0.0f), mSpring(0.0f), mDamping(0.0f) {
}

inline void cCamInterporate<MtVector3>::initialize(const MtVector3& pos, const MtVector3& velocity, f32 spring) {
    mNow = pos;
    mVelocity = velocity;
    mSpring = spring;
}

inline const MtVector3& cCamInterporate<MtVector3>::interporate(const MtVector3& nowPos, const MtVector3& targetPos, f32 rate) {
    mNow = nowPos;
    return interporate(targetPos, rate);
}

inline void cCamInterporate<MtVector3>::setNow(const MtVector3& vec) {
    mNow = vec;
}

inline void cCamInterporate<MtVector3>::setVelocity(const MtVector3& vec) {
    mVelocity = vec;
}

inline void cCamInterporate<MtVector3>::setSpring(f32 spring) {
    mSpring = spring;
}

inline const MtVector3& cCamInterporate<MtVector3>::getNow() const {
    // unproven
    return mNow;
}

inline void cCamInterporate<MtVector3>::calcAngle(f32& outX, f32& outY, const MtVector3& vec) const {
    // workaround
    extern f32 clampRadian(f32) __asm__("_ZN8nDDOMath11clampRadianEf");
    f32 dist = vec.length();
    if (dist <= 1.1920929e-07f) {
        outX = 0.0f;
        outY = 0.0f;
    } else {
        outY = clampRadian(atan2f(vec.x, vec.z));
        f32 f = vec.y / dist;
        if (f <= -1.0f) {
            outX = 1.57079637f;
        } else if (f >= 1.0f) {
            outX = -1.57079637f;
        } else {
            outX = clampRadian(acos(f) - 1.57079637f);
        }
    }
}

inline cCamInterporate<MtVector3>::~cCamInterporate() {
}

inline cCamInterporate<float>::cCamInterporate() {
    this->mSpring = 0.0f;
    this->mDamping = 0.0f;
    this->mNow = 0.0f;
    this->mVelocity = 0.0f;
}

inline void cCamInterporate<f32>::initialize(const float& pos, const float& velocity, f32 spring) {
    mNow = pos;
    mVelocity = velocity;
    mSpring = spring;
}

inline const float& cCamInterporate<f32>::interporate(const float& targetPos, f32 rate) {
    if (mSpring > 1.0f) {
        mSpring = 1.0f;
    }
    mDamping = 2.0f * sqrt(mSpring);
    if (mDamping > 1.0f) {
        mDamping = 1.0f;
    }
    if (rate < 0.0f) {
        mNow = targetPos;
    } else {
        while (rate > 0.0f) {
            const f32 step = rate < 1.1f ? rate : 1.1f;
            float vDisplace = calcDisplace(mNow, targetPos);
            float vAccel = calcAccel(vDisplace, mVelocity);
            vAccel *= step;
            mVelocity *= step;
            updateVelocity(vAccel);
            updatePosition(mVelocity);
            rate -= 1.1f;
        }
    }
    return mNow;
}

inline void cCamInterporate<f32>::setNow(const float& vec) {
    mNow = vec;
}

inline void cCamInterporate<f32>::setVelocity(const float& vec) {
    mVelocity = vec;
}

inline void cCamInterporate<f32>::setSpring(f32 spring) {
    mSpring = spring;
}

inline const float& cCamInterporate<f32>::getNow() const {
    // unproven
    return mNow;
}

inline cCamInterporate<float>::~cCamInterporate() {
}

inline cCamInterporateTime<MtVector3>::cCamInterporateTime() {
    this->mIsEnd = true;
    this->mTime = 0.0f;
    this->mTimeMax = 0.0f;
    this->mStartSpring = 0.0f;
    this->mNearlyZero = 0.01f;
}

inline void cCamInterporateTime<MtVector3>::initializeTime(const MtVector3& pos, const MtVector3& velocity, f32 spring, f32 time, f32 nearlyZero) {
    mIsEnd = false;
    mTime = 0.0f;
    mTimeMax = time;
    mStartSpring = spring;
    mNearlyZero = nearlyZero;
    initialize(pos, velocity, spring);
}

inline bool cCamInterporateTime<MtVector3>::isEnd() const {
    return mIsEnd;
}

inline cCamInterporateTime<MtVector3>::~cCamInterporateTime() {
}

inline cCamInterporateTime<f32>::cCamInterporateTime() {
    this->mIsEnd = true;
    this->mTime = 0.0f;
    this->mTimeMax = 0.0f;
    this->mStartSpring = 0.0f;
    this->mNearlyZero = 0.01f;
}

inline cCamInterporateTime<float>::~cCamInterporateTime() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtEaseCurve.h"
#include "../../MT/MtMemoryAllocator.h"
#include "../../generated/shared/nDDOMath.h"

#include <math.h>
inline bool cCamInterAll::IsEnd() const {
    return mIsEnd;
}

inline cCamInterAll::cCamInterAll() : mIsEnd(true), mInterFrameNow(0.0f), mInterFrame(0.0f), mInitC(MtVector3::Zero), mInitT(MtVector3::Zero), mInitU(MtVector3::Zero), mInitF(0.0f) {
}

inline const MtVector3& cCamInterAll::getEyePos() const {
    return mInterC.getNow();
}

inline f32 cCamInterAll::getFov() const {
    return mInterF.getNow();
}

inline const MtVector3& cCamInterAll::getLookPos() const {
    return mInterT.getNow();
}

inline const MtVector3& cCamInterAll::getUpVec() const {
    return mInterU.getNow();
}

inline void cCamInterAll::interporateAllInit(f32 time) {
    f32 rate = 1.0f;
    if (mInterFrame > 0.0f) {
        rate = MtEaseCurve::Smooth.easeIn(mInterFrameNow / mInterFrame);
    }
    mInterC.setSpring(rate);
    mInterT.setSpring(rate);
    mInterU.setSpring(rate);
    mInterF.setSpring(rate);
    mInterFrameNow += time;
    if (mInterFrameNow >= mInterFrame) {
        mInterFrameNow = mInterFrame;
        mIsEnd = true;
    }
}

inline void cCamInterAll::setInterFrame(f32 frame) {
    mInterFrame = frame;
}

inline cCamInterporateAng3Time::cCamInterporateAng3Time() {
    // unproven
}

inline void cCamInterporateAng3Time::clampRadianVec3(MtVector3& vec) {
    vec.x = nDDOMath::clampRadian(vec.x);
    vec.y = nDDOMath::clampRadian(vec.y);
    vec.z = nDDOMath::clampRadian(vec.z);
}

inline MtVector3 cCamInterporateAng3Time::getRadianDifferenceVec3(const MtVector3& v0, const MtVector3& v1) {
    MtVector3 v;
    v.x = nDDOMath::getRadianDifference(v0.x, v1.x);
    v.y = nDDOMath::getRadianDifference(v0.y, v1.y);
    v.z = nDDOMath::getRadianDifference(v0.z, v1.z);
    return v;
}

inline void* cCamInterporateAng3Time::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCamInterporateAng3Time::DTI)->memAlloc(sz, align, ::cCamInterporateAng3Time::DTI.getID());
}

inline bool cCamInterporateRange::calcAdjustElem(f32& target, f32 now, f32 range) const {
    if (range <= 0.0f) {
        return false;
    }
    f32 dist = target - now;
    if (fabsf(dist) > range) {
        if (dist < 0.0f) {
            range = -range;
        }
        range = now + range;
        dist = target - range;
        target = now + dist;
        return true;
    }
    target = now;
    return true;
}

inline f32 cCamInterporateRangeF32::interporateRange(f32 targetPos, f32 radius, f32 rate) {
    f32 dist = targetPos - mNow;
    if (fabs(dist) > radius) {
        if (dist < 0.0f) {
            radius = -radius;
        }
        dist = mNow + radius;
        dist = targetPos - dist;
        targetPos = mNow + dist;
    } else {
        targetPos = mNow;
    }
    return interporate(targetPos, rate);
}

inline void* cCamInterAll::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCamInterAll::DTI)->memAlloc(sz, align, ::cCamInterAll::DTI.::MtDTI::getID());
}

inline void cCamInterAll::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCamInterAll::DTI)->memFree(p_addr);
}

inline MtAllocator* cCamInterporate<MtVector3>::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline void* cCamInterporate<MtVector3>::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCamInterporate<MtVector3>::DTI)->memAlloc(sz, align, ::cCamInterporate<MtVector3>::DTI.::MtDTI::getID());
}

inline void cCamInterporate<MtVector3>::operator delete(void* p_addr) {
    // unproven
    getAllocator()->memFree(p_addr);
}

inline MtAllocator* cCamInterporate<float>::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cCamInterporate<float>::DTI);
}

inline void* cCamInterporate<float>::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCamInterporate<float>::DTI)->memAlloc(sz, align, ::cCamInterporate<float>::DTI.::MtDTI::getID());
}

inline void* cCamInterporateAng::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCamInterporateAng::DTI)->memAlloc(sz, align, ::cCamInterporateAng::DTI.::MtDTI::getID());
}

inline void cCamInterporateAng::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCamInterporateAng::DTI)->memFree(p_addr);
}

inline void cCamInterporateAng3Time::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCamInterporateAng3Time::DTI)->memFree(p_addr);
}

inline MtAllocator* cCamInterporateRange::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cCamInterporateRange::DTI);
}

inline void* cCamInterporateRange::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCamInterporateRange::DTI)->memAlloc(sz, align, ::cCamInterporateRange::DTI.::MtDTI::getID());
}

inline MtAllocator* cCamInterporateRangeAng::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cCamInterporateRangeAng::DTI);
}

inline void* cCamInterporateRangeAng::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCamInterporateRangeAng::DTI)->memAlloc(sz, align, ::cCamInterporateRangeAng::DTI.::MtDTI::getID());
}

inline void* cCamInterporateRangeF32::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCamInterporateRangeF32::DTI)->memAlloc(sz, align, ::cCamInterporateRangeF32::DTI.::MtDTI::getID());
}

inline void cCamInterporateRangeF32::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cCamInterporateRangeF32::DTI)->memFree(p_addr);
}

inline MtAllocator* cCamInterporateTime<MtVector3>::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline void* cCamInterporateTime<MtVector3>::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCamInterporateTime<MtVector3>::DTI)->memAlloc(sz, align, ::cCamInterporateTime<MtVector3>::DTI.::MtDTI::getID());
}

inline void cCamInterporateTime<MtVector3>::operator delete(void* p_addr) {
    // unproven
    getAllocator()->memFree(p_addr);
}

inline MtAllocator* cCamInterporateTime<f32>::getAllocator() {
    // unproven
    return MtMemoryAllocator::getAllocator(DTI);
}

inline void* cCamInterporateTime<float>::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCamInterporateTime<float>::DTI)->memAlloc(sz, align, ::cCamInterporateTime<float>::DTI.::MtDTI::getID());
}

inline MtAllocator* cCamInterporateVec3::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cCamInterporateVec3::DTI);
}

inline void* cCamInterporateVec3::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cCamInterporateVec3::DTI)->memAlloc(sz, align, ::cCamInterporateVec3::DTI.::MtDTI::getID());
}

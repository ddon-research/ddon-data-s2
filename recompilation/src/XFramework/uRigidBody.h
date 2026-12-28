#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "cSoundPhysicsRigidBody.h"
#include "uPhysics.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtQuaternion;
class MtVector3;
class cpRigidBody;
namespace nPhysics { class RigidBody; }
class rRigidBody;
class rSoundPhysicsList;
class uBaseModel;
class uCnsRagdoll;
class uCoord;
class uModel;
class uRagdoll;

// Declarations
class cuSoundPhysicsRigidBody;
class uRigidBody;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
namespace nPhysics { using IS_VALID_MATERIAL_ID = bool(*)(const s32); }
using s8 = signed char;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;

class cuSoundPhysicsRigidBody : public cSoundPhysicsRigidBody
{
public:
    cuSoundPhysicsRigidBody();
    virtual ~cuSoundPhysicsRigidBody();
    static void* operator new(size_t);
    static void* operator new[](size_t size);
    static void operator delete(void* address);
    static void operator delete[](void* address);
};

class uRigidBody : public uPhysics
{
    friend class cpRigidBody;
    friend class uCnsRagdoll;
    friend class uRagdoll;
public:
    enum STATE
    {
        STATE_ENABLE_SCALE = 0,
        STATE_AUTO_SHOW_PART = 1,
        STATE_KEY_FRAME_MOTION = 2,
        STATE_ENABLE_PREVIOUS_RIGID_BODY_POSTURE = 3,
        STATE_DISABLE_UPDATE_WORLD_MATRIX = 4,
        STATE_MAX = 5,
    };
public:
    class MyDTI;
    struct SLEEP_MATERIAL;
    struct RIGID_BODY_POSTURE;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct SLEEP_MATERIAL
    {
    public:
        u16 Num;  // offset: 0x0
        s8 Material1[7];  // offset: 0x2
        s8 Material2[7];  // offset: 0x9
    };
public:
    struct RIGID_BODY_POSTURE
    {
    public:
        const uRigidBody::RIGID_BODY_POSTURE& operator=(const uRigidBody::RIGID_BODY_POSTURE& source);
    public:
        MtVector3 Position;  // offset: 0x0
        MtQuaternion Rotation;  // offset: 0x10
    };
private:
    bool createRigidBody(const u32 level);
protected:
    static bool IsValidMaterialID(const s32);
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
    uRigidBody();
    virtual ~uRigidBody();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    virtual void sync();  // vtable slot 11
    virtual void moveAfter();  // vtable slot 10
    virtual void kill();  // vtable slot 16
    void setModelUnit(uBaseModel* model);
    uBaseModel* getBaseModelUnit();
    uModel* getModelUnit();
    bool setRigidBodyResource(rRigidBody* resource, const f32 scale);
    rRigidBody* getRigidBodyResource();
protected:
    void clearRigidBodyResource();
private:
    void reset_motion_velocity();
    void update_rigid_body_posture(MtVector3* linear_velocity, MtVector3* angular_velocity, bool is_update_world_matrix);
    void set_status_for_property(const u32 status);
    u32 get_status_for_property() const;
    void add_state(const STATE state);
    void remove_state(const STATE state);
    bool check_state(const STATE state) const;
public:
    void relocateToMotionUpdateMatrix();
    void relocateToMotion();
    void setBlendRate(const f32 blend_rate);
    f32 getBlendRate();
    void clearResource();
    void clear();
    void setPosition(const MtVector3& position);
    const MtVector3& getPosition() const;
    void setRotation(const MtQuaternion& rotation);
    const MtQuaternion& getRotation() const;
    void setPosture(const MtVector3& position, const MtQuaternion& rotation);
    void updatePosture();
    void setLinearVelocity(const MtVector3& velocity);
    void setAngularVelocity(const MtVector3& velocity);
    u32 getNumRigidBody() const;
protected:
    void setNumRigidBody(const u32);
    void setRigidBodyResourceForUI(rRigidBody*);
public:
    u32 getRigidBodyIndexFromJointNo(const s32 joint_no);
    nPhysics::RigidBody* getRigidBody(const u32 index);
private:
    void setRigidBody(nPhysics::RigidBody*, const u32);
public:
    const MtVector3& getRigidBodyOffset(const u32 index) const;
    bool incrementLevel();
    void addForce(const MtVector3& force, const MtVector3& position, const f32 time);
    void addForce(const f32 power, const MtVector3& position, const f32 time);
    void enableAutoShowPart();
    void disableAutoShowPart();
    bool isAutoShowPart();
    void enableKeyFrameMotion();
    void disableKeyFrameMotion();
    bool isKeyFramedMotion();
    void enableUpdateWorldMatrix();
    void disableUpdateWorldMatrix();
    bool isUpdateWorldMatrix() const;
    void enable();
    void disable();
    void fix();
    void unfix();
    void setRigidBodySoundResource(rSoundPhysicsList* resource, void* callback_function, void* callback_argument);
    rSoundPhysicsList* getRigidBodySoundResource();
    void setCheckMaterialIDFunction(nPhysics::IS_VALID_MATERIAL_ID);
private:
    void processSoundCallback();
    void requestSound(s32 self_material_no, s32 target_material_no, const u32 contact_keep_count, f32 normal_force, f32 slide_speed, f32 roll_speed, uCoord* coord, s32 joint_no, u32 id);
    void clearRigidBodySoundResource();
protected:
    uBaseModel* mBaseModelUnit;  // offset: 0x48
    uModel* mModelUnit;  // offset: 0x50
    rRigidBody* mRigidBodyResource;  // offset: 0x58
    f32 mScale;  // offset: 0x60
    rSoundPhysicsList* mRigidBodySoundResource;  // offset: 0x68
    cuSoundPhysicsRigidBody* mRigidBodySound;  // offset: 0x70
    nPhysics::IS_VALID_MATERIAL_ID mCheckMaterialIDFunction;  // offset: 0x78
private:
    nPhysics::RigidBody* * mRigidBody;  // offset: 0x80
    u32* mRigidBodyStatus;  // offset: 0x88
    MtVector3* mRigidBodyOffset;  // offset: 0x90
    SLEEP_MATERIAL* mRigidBodySleepMaterial;  // offset: 0x98
    RIGID_BODY_POSTURE* mRigidBodyPosture;  // offset: 0xa0
    RIGID_BODY_POSTURE* mRigidBodyPostureArray[3];  // offset: 0xa8
    f32 mBlendRate;  // offset: 0xc0
    u32 mCurrentLevel;  // offset: 0xc4
    u32 mStatus;  // offset: 0xc8
    s8 mJointTable[255];  // offset: 0xcc
public:
    static MyDTI DTI;
private:
    static const u32 MAX_SLEEP_MATERIAL = 7;
};

inline void* uRigidBody::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline rRigidBody* uRigidBody::getRigidBodyResource() {
    // unproven
    return mRigidBodyResource;
}

inline void uRigidBody::remove_state(const uRigidBody::STATE state) {
    mStatus &= ~(1u << state);
}

inline void uRigidBody::reset_motion_velocity() {
    remove_state(STATE_ENABLE_PREVIOUS_RIGID_BODY_POSTURE);
}

inline void cuSoundPhysicsRigidBody::operator delete(void* address) {
    ::MtMemoryAllocator::getAllocator(::uRigidBody::DTI)->memFree(address);
}

inline void* uRigidBody::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uRigidBody::DTI)->memAlloc(sz, align, ::uRigidBody::DTI.::MtDTI::mID);
}

inline void uRigidBody::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uRigidBody::DTI)->memFree(p_addr);
}

#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "rSoundPhysicsRigidBody.h"

// Forward declarations
class MtPropertyList;
class rSoundPhysicsRigidBody;
class rSoundRequest;
class uCoord;

// Declarations
class cSoundPhysicsRigidBody;

// Type aliases from DWARF
using __uint64_t = long unsigned int;
using __uintptr_t = __uint64_t;
using f32 = float;
using s32 = int;
using s8 = signed char;
using u32 = unsigned int;
using uintptr = __uintptr_t;

class cSoundPhysicsRigidBody
{
private:
    void getSeRequestParam(rSoundPhysicsRigidBody::SOUND_PHYSICAL_TYPE type, s8 matNo, f32 param, rSoundRequest* * pRes, u32* reqNo);
public:
    cSoundPhysicsRigidBody();
    virtual ~cSoundPhysicsRigidBody();
    void setPropertyList(MtPropertyList&);
    void setResource(rSoundPhysicsRigidBody* pRes);
    void setRequestCallback(void* function, void* argument);
    bool isRequestExists(rSoundPhysicsRigidBody::SOUND_PHYSICAL_TYPE type, s8 materialNo, f32 physics_param);
    void requestSe(rSoundPhysicsRigidBody::SOUND_PHYSICAL_TYPE type, s8 materialNo, f32 physics_param, uCoord* pCoord, s32 jointNo, uintptr id);
protected:
    rSoundPhysicsRigidBody* mpRes;  // offset: 0x8
    void* mRequestCallbackFunction;  // offset: 0x10
    void* mRequestCallbackArgument;  // offset: 0x18
};

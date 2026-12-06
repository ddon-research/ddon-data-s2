#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
class MtPropertyList;
class rSoundPhysicsJoint;
class rSoundRequest;
class uCoord;

// Declarations
class cSoundPhysicsJoint;

// Type aliases from DWARF
using __uint64_t = long unsigned int;
using __uintptr_t = __uint64_t;
using f32 = float;
using s32 = int;
using u32 = unsigned int;
using uintptr = __uintptr_t;

class cSoundPhysicsJoint
{
private:
    void getSeRequestParam(u32 jntNo, f32 param, rSoundRequest* * pRes, u32* reqNo, s32* index, u32* soundJointNo);
public:
    cSoundPhysicsJoint();
    virtual ~cSoundPhysicsJoint();
    void setPropertyList(MtPropertyList&);
    void setResource(rSoundPhysicsJoint* pRes);
    void setRequestCallback(void* function, void* argument);
    bool isRequestExists(u32 jointNo, f32 physics_param);
    void requestSe(f32 physics_param, uCoord* pCoord, s32 jointNo, uintptr id);
protected:
    rSoundPhysicsJoint* mpRes;  // offset: 0x8
    void* mRequestCallbackFunction;  // offset: 0x10
    void* mRequestCallbackArgument;  // offset: 0x18
};

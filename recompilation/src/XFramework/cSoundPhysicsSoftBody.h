#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
class MtPropertyList;
class rSoundPhysicsSoftBody;
class uCoord;

// Declarations
class cSoundPhysicsSoftBody;

// Type aliases from DWARF
using __uint64_t = long unsigned int;
using __uintptr_t = __uint64_t;
using f32 = float;
using s32 = int;
using u32 = unsigned int;
using uintptr = __uintptr_t;

class cSoundPhysicsSoftBody
{
public:
    cSoundPhysicsSoftBody();
    virtual ~cSoundPhysicsSoftBody();
    void setPropertyList(MtPropertyList&);
    void setResource(rSoundPhysicsSoftBody* pRes);
    void requestSe(u32 id, f32 physics_param, uCoord* pCoord, s32 jointNo, uintptr thisId);
protected:
    rSoundPhysicsSoftBody* mpRes;  // offset: 0x8
};

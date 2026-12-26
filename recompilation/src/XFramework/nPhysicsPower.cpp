// Reconstructed from the game's DWARF debug information.
#include <new>
#include "nPhysicsPower.h"
#include "nPhysicsMathVector3.h"
#include "nPhysicsMathVector4.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

void nPhysics::POWER::add_force(const nPhysics::Math::Vector4& force) {
    for (u32 i = 0; i < MAX_STACK_OF_FORCE; i++) {
        if (Force[i].getW() == 0.0f) {
            Force[i].load(force);
            break;
        }
    }
}

void nPhysics::POWER::add_torque(const nPhysics::Math::Vector4& torque) {
    for (u32 i = 0; i < MAX_STACK_OF_TORQUE; i++) {
        if (Torque[i].getW() == 0.0f) {
            Torque[i].load(torque);
            break;
        }
    }
}

nPhysics::Math::Vector3 nPhysics::POWER::get_force() {
    nPhysics::Math::Vector3 result;
    result.clear();
    for (u32 i = 0; i < MAX_STACK_OF_FORCE; i++) {
        if (Force[i].getW() > 1.0f) {
            result += nPhysics::Math::Vector3(Force[i].getX(), Force[i].getY(), Force[i].getZ());
            Force[i].setW(Force[i].getW() - 1.0f);
        } else {
            if (Force[i].getW() > 0.0f) {
                result += nPhysics::Math::Vector3(Force[i].getX(), Force[i].getY(), Force[i].getZ()) * Force[i].getW();
            } else {
                result += nPhysics::Math::Vector3(Force[i].getX(), Force[i].getY(), Force[i].getZ());
            }
            Force[i].clear();
        }
    }
    return result;
}

nPhysics::Math::Vector3 nPhysics::POWER::get_torque() {
    nPhysics::Math::Vector3 result;
    result.clear();
    for (u32 i = 0; i < MAX_STACK_OF_TORQUE; i++) {
        if (Torque[i].getW() > 1.0f) {
            result += nPhysics::Math::Vector3(Torque[i].getX(), Torque[i].getY(), Torque[i].getZ());
            Torque[i].setW(Torque[i].getW() - 1.0f);
        } else {
            if (Torque[i].getW() > 0.0f) {
                result += nPhysics::Math::Vector3(Torque[i].getX(), Torque[i].getY(), Torque[i].getZ()) * Torque[i].getW();
            } else {
                result += nPhysics::Math::Vector3(Torque[i].getX(), Torque[i].getY(), Torque[i].getZ());
            }
            Torque[i].clear();
        }
    }
    return result;
}


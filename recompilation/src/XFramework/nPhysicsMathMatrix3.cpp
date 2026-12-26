// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include "nPhysicsMathMatrix3.h"
#include "nPhysicsMathQuaternion.h"
#include "nPhysicsMathVector3.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

nPhysics::Math::Quaternion nPhysics::Math::Matrix3::convert() const {
    f32 element[4];
    element[0] = 1.0f + mInstance[0].getX() - mInstance[1].getY() - mInstance[2].getZ();
    element[1] = 1.0f - mInstance[0].getX() + mInstance[1].getY() - mInstance[2].getZ();
    element[2] = 1.0f - mInstance[0].getX() - mInstance[1].getY() + mInstance[2].getZ();
    element[3] = 1.0f + mInstance[0].getX() + mInstance[1].getY() + mInstance[2].getZ();
    u32 biggest_index = 0;
    for (u32 i = 1; i < 4; i++) {
        if (element[i] > element[biggest_index]) {
            biggest_index = i;
        }
    }
    f32 result[4];
    f32 value = sqrtf(element[biggest_index]) * 0.5f;
    f32 scale = 0.25f / value;
    result[biggest_index] = value;
    switch (biggest_index) {
    case 0:
        result[1] = (mInstance[0].getY() + mInstance[1].getX()) * scale;
        result[2] = (mInstance[2].getX() + mInstance[0].getZ()) * scale;
        result[3] = (mInstance[1].getZ() - mInstance[2].getY()) * scale;
        break;
    case 1:
        result[0] = (mInstance[0].getY() + mInstance[1].getX()) * scale;
        result[2] = (mInstance[1].getZ() + mInstance[2].getY()) * scale;
        result[3] = (mInstance[2].getX() - mInstance[0].getZ()) * scale;
        break;
    case 2:
        result[0] = (mInstance[2].getX() + mInstance[0].getZ()) * scale;
        result[1] = (mInstance[1].getZ() + mInstance[2].getY()) * scale;
        result[3] = (mInstance[0].getY() - mInstance[1].getX()) * scale;
        break;
    case 3:
        result[0] = (mInstance[1].getZ() - mInstance[2].getY()) * scale;
        result[1] = (mInstance[2].getX() - mInstance[0].getZ()) * scale;
        result[2] = (mInstance[0].getY() - mInstance[1].getX()) * scale;
        break;
    }
    return Quaternion(result);
}


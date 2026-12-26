// Reconstructed from the game's DWARF debug information.
#include <new>
#include <math.h>
#include <string.h>
#include <ymath.h>
#include "rSky.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "cResource.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

rSky::rSky() {
    mAttr = 0x10;
    MtVector3 t0;
    t0.x = MtVector3::One.x * 14.0f;
    t0.y = MtVector3::One.y * 14.0f;
    t0.z = MtVector3::One.z * 14.0f;
    mSunColor = t0;
    mObliquity = 23.4f;
    mEclipticLongitude = 0;
    mLatitude = 34.6f;
    mSpinDirection = 0;
    mEarthRadius = 6367.0f;
    mAtmosphereHeight = 100.0f;
    mAtmosphereAverageDensityHeight = 25.0f;
    mAerosolHeight = 10.0f;
    mAerosolAverageDensityHeight = 2.5f;
    mSecondaryScattering = 2.5f;
    f32 r_a = expf(-0.04f);
    mRayleighScatteringBase = logf(0.75f) / ((powf(r_a, mAtmosphereHeight) - 1.0f) / logf(r_a) * -12.566371f);
    MtVector3 t2;
    t2.x = 700.0f;
    t2.y = 546.1f;
    t2.z = 435.8f;
    mRamda = t2;
    mpSunTexture = nullptr;
    mSunBodySize = 0.1f;
    mSunRadius = 1392000.0f;
    mSunDistance = 149597872.0f;
    mSunMultiplier = 1.0f;
    mStarryAmbientColor = MtVector3::Zero;
    memset(mStarrySkyColor, 0, sizeof(mStarrySkyColor));
    mStarrySkyColorT1 = 0.8660254f;
    mStarrySkyColorT2 = 0.49999997f;
    mpMoonTexture = nullptr;
    mMoonBodySize = 0.1f;
    mMoonRadius = 1737.15f;
    mMoonDistance = 384400.0f;
    mMoonColor = MtVector3::One;
    mMoonMultiplier = 1.0f;
    mMoonAge = 0.0f;
    mMoonFluctuationAmplitude = 5.1454f;
    mMoonFluctuationPhase = 0.0f;
    mEarthShine = 0.01f;
}


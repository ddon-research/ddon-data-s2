#pragma once

#include <cstdint>
#include <cstddef>

// Forward declarations
class MtArray;
struct MtFloat2;
struct MtFloat3;
class aBase;
class cFSMBase;
class cOcdGoldHuman;
class cPawnAIAction;
class cPawnActInterActBindAnchor;
class cPawnActInterActNo;
class cPawnActInterAutoMotion;
class cPawnActInterDamage;
class cPawnActInterEnemyClimbAttack;
class cPawnActInterEscapeNotice;
class cPawnActInterReload;
class cpChain;
class cpChantCommand;
class cpPartnerPawn;
class cpPawnThink;
class cpTalk;
class cpTalkPawn;
namespace nNet { struct stPawnFeedback; }
class sAIPawnTalkMgr;
class sAreaExt;
class sEffect;
class sNpcManager;
class sSoundManager;
class uAnimal;
class uBlinkPointLight;
class uBlinkSpotLight;
class uCloudControl;
class uGUIDamage;
class uOmShell;
class uShadow;
class uShlHoming;
class uStageMyRoom;
class uTVNoiseFilter;

// Declarations
class MtRandom;

// Type aliases from DWARF
using f32 = float;
using f64 = double;
using s32 = int;
using u32 = unsigned int;

// Functions the classes below befriend, declared first
namespace nDDOMath { f32 random(f32 min, f32 max); }
namespace nDDOUtility { void arraySuffle(MtArray& dst, s32 begin, s32 end); }
namespace nNet { void resetPawnFeedback(stPawnFeedback& feedback); }

class MtRandom
{
    friend class aBase;
    friend class cFSMBase;
    friend class cOcdGoldHuman;
    friend class cPawnAIAction;
    friend class cPawnActInterActBindAnchor;
    friend class cPawnActInterActNo;
    friend class cPawnActInterAutoMotion;
    friend class cPawnActInterDamage;
    friend class cPawnActInterEnemyClimbAttack;
    friend class cPawnActInterEscapeNotice;
    friend class cPawnActInterReload;
    friend class cpChain;
    friend class cpChantCommand;
    friend class cpPartnerPawn;
    friend class cpPawnThink;
    friend class cpTalk;
    friend class cpTalkPawn;
    friend f32 nDDOMath::random(f32 min, f32 max);
    friend void nDDOUtility::arraySuffle(MtArray& dst, s32 begin, s32 end);
    friend void nNet::resetPawnFeedback(nNet::stPawnFeedback& feedback);
    friend class sAIPawnTalkMgr;
    friend class sAreaExt;
    friend class sEffect;
    friend class sNpcManager;
    friend class sSoundManager;
    friend class uAnimal;
    friend class uBlinkPointLight;
    friend class uBlinkSpotLight;
    friend class uCloudControl;
    friend class uGUIDamage;
    friend class uOmShell;
    friend class uShadow;
    friend class uShlHoming;
    friend class uStageMyRoom;
    friend class uTVNoiseFilter;
public:
    MtRandom();
    MtRandom(u32 seed);
    void init(u32 seed);
    f32 randomF32();
    f64 randomF64();
    u32 randomU32();
    MtFloat2 random2D();
    MtFloat2 randomDisc();
    MtFloat3 randomHemisphericalSurface();
    MtFloat3 randomSphericalSurface();
    MtFloat3 randomSphericalBody();
    f32 randomNormBM(f32 sigma, f32 median);
    f32 randomNorm();
    static MtRandom& getInstance();
private:
    u32 nrand();
private:
    u32 mRandomX;  // offset: 0x0
    u32 mRandomY;  // offset: 0x4
    u32 mRandomZ;  // offset: 0x8
    u32 mRandomW;  // offset: 0xc
    static MtRandom instance;
};

inline MtRandom& MtRandom::getInstance() {
    // unproven
    return ::MtRandom::instance;
}

inline f32 MtRandom::randomF32() {
    return static_cast<f32>(this->randomU32()) * 2.3283064e-10f;
}

inline u32 MtRandom::randomU32() {
    return this->nrand();
}

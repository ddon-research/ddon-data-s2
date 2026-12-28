#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cTalkState.h"
#include "nTalk.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class cEfcHandle;
class rEffectProvider;
class rSoundRequest;
class uImagePlaneFilter;

// Declarations
class cTalkStateOrbPlPowerUp;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;

class cTalkStateOrbPlPowerUp : public cTalkState
{
public:
    enum
    {
        POWER_UP_EFC_HANDLE_BACK = 0,
        POWER_UP_EFC_HANDLE_AURA = 1,
        POWER_UP_EFC_HANDLE_LIGHT = 2,
        POWER_UP_EFC_NUM = 3,
    };
    enum
    {
        R0_CREATE = 0,
        R0_GET_LIST = 1,
        R0_SELECT_INIT = 2,
        R0_SELECT = 3,
        R0_EFFECT_START = 4,
        R0_EFFECT_MOVE = 5,
        R0_EFFECT_WAIT = 6,
        R0_INIT = 7,
        R0_MAIN = 8,
        R0_FADE = 9,
        R0_FADE_WAIT = 10,
        R0_FADE_WAIT_EFF = 11,
        R0_FINISH = 12,
        R0_ERROR = 13,
        R0_EXIT = 14,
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
    virtual nTalk::TALK_STATE getState() const;  // vtable slot 6
    virtual void initialize();  // vtable slot 7
    virtual void finalize();  // vtable slot 8
    virtual void update();  // vtable slot 9
    virtual void updateUnitPtr();  // vtable slot 10
protected:
    void requestPowerUpCamera();
    void routineCreate();
    void routineGetList();
    void routineSelectInit();
    void routineSelect();
    void routineEffectStart();
    void routineEffectMove();
    void routineEffectWait();
    void routineInit();
    void routineMain();
    void routineFade();
    void routineFadeWait();
    void routineFinish();
    void routineError();
    void routineExit();
public:
    cTalkStateOrbPlPowerUp();
    virtual ~cTalkStateOrbPlPowerUp();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    rEffectProvider* mpPowerUpEfcPvd;  // offset: 0x10
    cEfcHandle* mpPowerUpEfcHandle[3];  // offset: 0x18
    rSoundRequest* mpSoundRes;  // offset: 0x30
    uImagePlaneFilter* mpWhiteFilter;  // offset: 0x38
    f32 mPowerUpEfcTimer;  // offset: 0x40
    f32 mFadeTimer;  // offset: 0x44
public:
    static MyDTI DTI;
};

inline void* cTalkStateOrbPlPowerUp::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "aStage.h"
#include "../../XFramework/sArea.h"

inline void cTalkStateOrbPlPowerUp::requestPowerUpCamera() {
    if (sArea::getInstance()->getArea(2) != nullptr) {
        static_cast<aStage*>(sArea::getInstance()->getArea(2))->requestCameraEvt(28, nullptr);
    }
}

inline MtAllocator* cTalkStateOrbPlPowerUp::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cTalkStateOrbPlPowerUp::DTI);
}

inline void cTalkStateOrbPlPowerUp::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cTalkStateOrbPlPowerUp::DTI)->memFree(p_addr);
}

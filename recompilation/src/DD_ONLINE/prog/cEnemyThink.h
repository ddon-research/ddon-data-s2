#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../MT/MtObject.h"

// Forward declarations
class MtAllocator;
class MtDTI;
namespace cThinkMgrName { class cThinkMgr; }
class kTHINKDATA;
class uCharacter;
class uDDOModel;
class uEnemy;
class uHuman;

// Declarations
namespace cEnemyThinkName { class cEnemyThink; }

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using size_t = _Sizet;
using u32 = unsigned int;

namespace cEnemyThinkName {
    class cEnemyThink : public ::MtObject
    {
    public:
        class MyDTI;
    public:
        class MyDTI : public ::MtDTI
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
        cEnemyThink();
        virtual ~cEnemyThink();
    protected:
        static uEnemy* castObjEnemy(MtObject* pMtObj);
        static uCharacter* castObjCharacter(MtObject* pMtObj);
        static uHuman* castObjHuman(MtObject* pMtObj);
        static uDDOModel* getObjNewTarget(MtObject* pMtObj);
    public:
        static bool castUserFunc(cThinkMgrName::cThinkMgr* pThinkMgr, const kTHINKDATA& tbl, u32 funcNo, u32 value, MtObject* pMtObj);
        static void* castUserFuncExec(cThinkMgrName::cThinkMgr* pThinkMgr, const kTHINKDATA& tbl, u32 funcNo, u32 value, MtObject* pMtObj);
        static bool checkCommonScript(cThinkMgrName::cThinkMgr* pThinkMgr, MtObject* pMtObj, u32 funcNo, u32 value);
        static void* actCommonScript(cThinkMgrName::cThinkMgr* pThinkMgr, MtObject* pMtObj, u32 funcNo, u32 value);
        static bool checkBigEnemy(MtObject* pMtObj, u32 value);
        static bool checkTraceExist(MtObject* pMtObj, u32 value);
        static bool checkTraceEnd(MtObject* pMtObj, u32 value);
        static bool checkNaviMeshExist(MtObject* pMtObj, u32 value);
        static bool checkJump(MtObject* pMtObj, u32 value);
        static bool checkEnemyID(MtObject* pMtObj, u32 value);
        static bool checkEnemyGroup(MtObject* pMtObj, u32 value);
        static bool checkEmLevel(MtObject* pMtObj, u32 value);
        static bool checkClimb(MtObject* pMtObj, u32 value);
        static bool checkClimbTarget(MtObject* pMtObj, u32 value);
        static bool checkLessLife(MtObject* pMtObj, u32 value);
        static bool checkLessLifeTarget(MtObject* pMtObj, u32 value);
        static bool checkFrontWall(MtObject* pMtObj, u32 value);
        static bool checkLessSetGroup(MtObject* pMtObj, u32 value);
        static bool checkGuardSuccess(MtObject* pMtObj, u32 value);
        static bool checkTargetBuff(MtObject* pMtObj, u32 value);
        static bool checkSelfBuff(MtObject* pMtObj, u32 value);
        static bool checkHighEvaluation(MtObject* pMtObj, u32 value);
        static bool checkLowEvaluation(MtObject* pMtObj, u32 value);
        static bool checkTargetObjStatus(MtObject* pMtObj, u32 value);
        static bool checkTargetJob(MtObject* pMtObj, u32 value);
        static bool checkRegionLost(MtObject* pMtObj, u32 value);
        static bool checkWaitingEnemyCountL(MtObject* pMtObj, u32 value);
        static bool checkWaitingEnemyCountS(MtObject* pMtObj, u32 value);
        static bool checkActiveEnemyCountL(MtObject* pMtObj, u32 value);
        static bool checkActiveEnemyCountS(MtObject* pMtObj, u32 value);
        static bool checkWaitingEnemy(MtObject* pMtObj, u32 value);
        static bool checkStartWaitEnemy(MtObject* pMtObj, u32 value);
        static bool checkPartyNum(MtObject* pMtObj, u32 value);
        static bool checkSelfFuryLevelHigh(MtObject* pMtObj, u32 value);
        static bool checkActionCancelMotion(MtObject* pMtObj, u32 value);
        static bool checkSelfChantCancel(MtObject* pMtObj, u32 value);
        static bool checkSelfThinkID(MtObject* pMtObj, u32 value);
        static bool checkHoveringLevel(MtObject* pMtObj, u32 value);
        static bool checkReminderCount(MtObject* pMtObj, u32 value);
        static bool checkTutoFlag(MtObject* pMtObj, u32 value);
        static bool checkQuestFlag(MtObject* pMtObj, u32 value);
        static bool checkJob04HealS(MtObject* pMtObj, u32 value);
        static bool checkJob04CsS(MtObject* pMtObj, u32 value);
        static bool checkJob04Cs07(MtObject* pMtObj, u32 value);
        static bool checkJob09AlchemyVal(MtObject* pMtObj, u32 value);
        static bool checkWallBetweenTarget(MtObject* pMtObj, u32 value);
        static bool checkLessStamina(MtObject* pMtObj, u32 value);
        static bool checkErosionEnemy(MtObject* pMtObj, u32 value);
        static bool checkErosionStandby(MtObject* pMtObj, u32 value);
        static bool checkErosionActive(MtObject* pMtObj, u32 value);
        static bool checkErosionCurrentLevel(MtObject* pMtObj, u32 value);
        static bool checkErosionActiveNone(MtObject* pMtObj, u32 value);
        static bool checkErosionActiveAll(MtObject* pMtObj, u32 value);
        static bool checkErosionRealLevel(MtObject* pMtObj, u32 value);
        static bool checkErosionCurrentLevelEqual(MtObject* pMtObj, u32 value);
        static bool checkErosionRealLevelEqual(MtObject* pMtObj, u32 value);
        static bool checkBaphoFoundationAction(MtObject* pMtObj, u32 value);
        static bool checkBaphoFirstErosionAction(MtObject* pMtObj, u32 value);
        static bool checkCaughtTarget(MtObject* pMtObj, u32 value);
        static bool checkLessLifeParty(MtObject* pMtObj, u32 value);
        static bool checkBigEarGrimmBellowFirst(MtObject* pMtObj, u32 value);
        static bool checkBigEarGrimmBellow(MtObject* pMtObj, u32 value);
        static bool checkIsContinentGoblin(MtObject* pMtObj, u32 value);
        static bool checkIsScaleOver(MtObject* pMtObj, u32 value);
        static bool checkSpilitGaugeMax(MtObject* pMtObj, u32 value);
        static bool checkBoostMode(MtObject* pMtObj, u32 value);
        static bool checkSpilitBariaExist(MtObject* pMtObj, u32 value);
        static bool checkSpilitBariaMax(MtObject* pMtObj, u32 value);
        static bool checkTarasukSameEnchantTime(MtObject* pMtObj, u32 value);
        static void* actTraceInit(MtObject* pMtObj);
        static void* actTrace(MtObject* pMtObj, u32 value);
        static void* actTraceJump(MtObject* pMtObj, u32 value);
        static void* actSetTargetDataNoBattlePoint(cThinkMgrName::cThinkMgr* pThinkMgr, MtObject* pMtObj, u32 value);
        static void* actSetStartThinkEnd(cThinkMgrName::cThinkMgr* pThinkMgr, MtObject* pMtObj, u32 value);
        static void* actSetHoveringLevelUp(cThinkMgrName::cThinkMgr* pThinkMgr, MtObject* pMtObj, u32 value);
        static void* actSetHoveringLevelDown(cThinkMgrName::cThinkMgr* pThinkMgr, MtObject* pMtObj, u32 value);
        static void* actSetHoveringLevelSet(cThinkMgrName::cThinkMgr* pThinkMgr, MtObject* pMtObj, u32 value);
        static void* actStartWaitEnemy(cThinkMgrName::cThinkMgr* pThinkMgr, MtObject* pMtObj);
        static void* actSetHmEmActionLimitTime(cThinkMgrName::cThinkMgr* pThinkMgr, MtObject* pMtObj, u32 value);
        static void* actSetForceReturnTerritory(cThinkMgrName::cThinkMgr* pThinkMgr, MtObject* pMtObj, u32 value);
        static void* actSetHoveringTargetBase(cThinkMgrName::cThinkMgr* pThinkMgr, MtObject* pMtObj, u32 value);
        static void* actSetHoveringGroundBase(cThinkMgrName::cThinkMgr* pThinkMgr, MtObject* pMtObj, u32 value);
    public:
        static MyDTI DTI;
    };
}  // namespace cEnemyThinkName

inline void* cEnemyThinkName::cEnemyThink::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline cEnemyThinkName::cEnemyThink::cEnemyThink() {
}

inline cEnemyThinkName::cEnemyThink::~cEnemyThink() {
    return;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"
#include "cpEnemyThink.h"
#include "cpPawnThink.h"
#include "uCharacter.h"
#include "uEnemy.h"
#include "uHuman.h"

inline uCharacter* cEnemyThinkName::cEnemyThink::castObjCharacter(MtObject* pMtObj) {
    if (pMtObj == nullptr) {
        return nullptr;
    }
    return static_cast<uCharacter*>(pMtObj->cast(uCharacter::DTI));
}

inline uEnemy* cEnemyThinkName::cEnemyThink::castObjEnemy(MtObject* pMtObj) {
    if (pMtObj == nullptr) {
        return nullptr;
    }
    return static_cast<uEnemy*>(pMtObj->cast(uEnemy::DTI));
}

inline uHuman* cEnemyThinkName::cEnemyThink::castObjHuman(MtObject* pMtObj) {
    if (pMtObj == nullptr) {
        return nullptr;
    }
    return static_cast<uHuman*>(pMtObj->cast(uHuman::DTI));
}

inline uDDOModel* cEnemyThinkName::cEnemyThink::getObjNewTarget(MtObject* pMtObj) {
    uCharacter* p_char = castObjCharacter(pMtObj);
    if (p_char == nullptr) {
        return nullptr;
    }
    uDDOModel* p_ret = nullptr;
    if (p_char->isEnemy()) {
        uEnemy* p_em = static_cast<uEnemy*>(p_char);
        cpEnemyThink* p_em_thk = p_em->mpEnemyThink;
        if (p_em_thk != nullptr) {
            p_ret = p_em_thk->getNewTarget();
        }
    } else if (p_char->isHuman()) {
        cpPawnThink* p_pw_think = p_char->getPawnThinkPtr();
        if (p_pw_think != nullptr) {
            p_ret = p_pw_think->getThinkMgrNewTarget();
        }
    }
    return p_ret;
}

inline void* cEnemyThinkName::cEnemyThink::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cEnemyThinkName::cEnemyThink::DTI)->memAlloc(sz, align, ::cEnemyThinkName::cEnemyThink::DTI.::MtDTI::getID());
}

inline void cEnemyThinkName::cEnemyThink::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cEnemyThinkName::cEnemyThink::DTI)->memFree(p_addr);
}

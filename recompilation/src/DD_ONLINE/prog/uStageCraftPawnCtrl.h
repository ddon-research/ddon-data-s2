#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtCollection.h"
#include "../../MT/MtDTI.h"
#include "../../XFramework/cUnit.h"

// Forward declarations
class CDataCraftProgress;
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class uControlNpc;

// Declarations
class uStageCraftPawnCtrl;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uStageCraftPawnCtrl : public cUnit
{
public:
    enum
    {
        R0_MOVE_INIT = 0,
        R0_MOVE_MAIN = 1,
        R0_MOVE_EXIT = 2,
        RNO_MOVE_NUM = 3,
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
    uStageCraftPawnCtrl();
    virtual ~uStageCraftPawnCtrl();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    void requestUpdatePawn();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
protected:
    void moveInit();
    void moveMain();
    void moveExit();
    void updatePawnList();
    void updateMainPawnList();
    void updateRentalPawnList();
    void updateWorkPawnList();
    void updateWaitPawnList();
    void clearPawnList();
    void updatePawnDisp();
private:
    void updateWaitPawnListCore(u32* Dest, u32 WorkNum);
    void updateWorkPawnListCore(u32(*Dest)[4], CDataCraftProgress* pCraftData);
    void updateWaitPawnDispCore(u32* PawnList, const s32* NpcIdList, MtTypedArray<uControlNpc>& NpcList);
    void updateWorkPawnDispCore(u32(*PawnList)[4], const s32(*NpcIdList)[4], MtTypedArray<uControlNpc>& NpcList);
    void offDispPawn(uControlNpc* pCtrlNpc);
    void onDispPawn(uControlNpc* pCtrlNpc, u32 PawnId);
protected:
    u32 mMainPawnList[10];  // offset: 0x48
    u32 mRentalPawnList[10];  // offset: 0x70
    u32 mBlackSmithPawn[10][4];  // offset: 0x98
    u32 mDeskWorkPawn[10][4];  // offset: 0x138
    u32 mCookingPawn[10][4];  // offset: 0x1d8
    u32 mWaitMainPawn[10];  // offset: 0x278
    u32 mWaitRentalPawn[10];  // offset: 0x2a0
    f32 mUpdateTimer;  // offset: 0x2c8
    f32 mUpdateTime;  // offset: 0x2cc
public:
    static const u32 WORK_TASK_DISP_NUM = 2;
    static const u32 WORK_TASK_PAWN_NUM = 4;
    static const u32 PAWN_REGIST_NUM = 10;
    static const u32 WORK_TASK_NUM = 10;
    static MyDTI DTI;
};

inline void* uStageCraftPawnCtrl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "Protocol/PacketData/Craft.h"
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void uStageCraftPawnCtrl::updateWaitPawnListCore(u32* Dest, u32 WorkNum) {
    for (u32 i = 0; i < PAWN_REGIST_NUM; i++) {
        if (Dest[i] == 0) {
            continue;
        }
        bool isHit = false;
        for (u32 j = 0; j <= WorkNum - 1; j++) {
            for (u32 k = 0; k <= WORK_TASK_PAWN_NUM - 1; k++) {
                if (Dest[i] == mBlackSmithPawn[j][k] ||
                    Dest[i] == mDeskWorkPawn[j][k] ||
                    Dest[i] == mCookingPawn[j][k]) {
                    isHit = true;
                    break;
                }
            }
            if (isHit) {
                break;
            }
        }
        if (isHit) {
            Dest[i] = 0;
        }
    }
    for (u32 i = 0; i < PAWN_REGIST_NUM; i++) {
        if (Dest[i] == 0) {
            for (u32 j = i; j < PAWN_REGIST_NUM; j++) {
                if (Dest[j] != 0) {
                    Dest[i] = Dest[j];
                    Dest[j] = 0;
                    break;
                }
            }
        }
    }
}

inline void uStageCraftPawnCtrl::updateWorkPawnListCore(u32(*Dest)[4], CDataCraftProgress* pCraftData) {
    for (u32 i = 0; i < WORK_TASK_NUM; i++) {
        if (Dest[i][0] == 0) {
            Dest[i][0] = pCraftData->m_CraftMainPawnInfo.m_unPawnID;
            for (u32 j = 0; j < pCraftData->m_CraftSupportPawnInfoList.length(); j++) {
                if (j < WORK_TASK_PAWN_NUM - 1) {
                    Dest[i][j + 1] = pCraftData->m_CraftSupportPawnInfoList[j]->m_unPawnID;
                }
            }
            break;
        }
    }
}

inline MtAllocator* uStageCraftPawnCtrl::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::uStageCraftPawnCtrl::DTI);
}

inline void uStageCraftPawnCtrl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uStageCraftPawnCtrl::DTI)->memFree(p_addr);
}

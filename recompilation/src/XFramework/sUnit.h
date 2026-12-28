#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtCollection.h"
#include "../MT/MtDTI.h"
#include "../MT/MtObject.h"
#include "cDraw.h"
#include "cSystem.h"

// Forward declarations
class MtAllocator;
class MtArray;
class MtDTI;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtSphere;
class MtUI;
class MtVector3;
class aTitle;
class cDraw;
class cFSMTaskCtrl;
class cFSMUnit;
class cGUIClanExecutor;
class cGUIContentsExecutor;
class cMenuGetCharacterName;
class cOpeningMovie;
class cParticleGenerator;
class cParticleGeneratorFilter;
class cServerUIClientControl;
class cSynchronization;
class cUnit;
class cpWorkRate;
class rMetaSetXml;
class sControlManager;
class sEffectExt;
class sGUIExt;
class sGame;
class sGrass;
class sOmManager;
class sRender;
class sScene;
class sShadow;
class sUnitExt;
class uCameraGame;
class uCharacterEdit;
class uCharacterEditBase;
class uFade;
class uFullbodyIKHuman2;
class uGUIAreaMaster;
class uGUIBazaar;
class uGUIBoxGachaInfo;
class uGUICharacterSelect;
class uGUIJobOrbTree;
class uGUIMenuAreaInfo;
class uGUIPSStore;
class uGUIPawnExpedition;
class uMovieExt;
class uScreenSpace;
class uScrollCollisionGeometryGroupModel;
class uScrollCollisionGeometryModel;
class uShadow;
class uStageJointCtrl;
class uStagePartsCtrl;
class uWeather;

enum MOVE_LINE
{
    NOT_CHAINED = 127,
    LINE_0 = 0,
    LINE_1 = 1,
    LINE_2 = 2,
    LINE_3 = 3,
    LINE_4 = 4,
    LINE_5 = 5,
    LINE_6 = 6,
    LINE_7 = 7,
    LINE_8 = 8,
    LINE_9 = 9,
    LINE_10 = 10,
    LINE_11 = 11,
    LINE_12 = 12,
    LINE_13 = 13,
    LINE_14 = 14,
    LINE_15 = 15,
    LINE_16 = 16,
    LINE_17 = 17,
    LINE_18 = 18,
    LINE_19 = 19,
    LINE_20 = 20,
    LINE_21 = 21,
    LINE_22 = 22,
    LINE_23 = 23,
    LINE_24 = 24,
    LINE_25 = 25,
    LINE_26 = 26,
    LINE_27 = 27,
    LINE_28 = 28,
    LINE_29 = 29,
    LINE_30 = 30,
    LINE_31 = 31,
    LINE_32 = 32,
    LINE_33 = 33,
    LINE_34 = 34,
    LINE_35 = 35,
    LINE_36 = 36,
    LINE_37 = 37,
    LINE_38 = 38,
    LINE_39 = 39,
    LINE_40 = 40,
    LINE_41 = 41,
    LINE_42 = 42,
    LINE_43 = 43,
    LINE_44 = 44,
    LINE_45 = 45,
    LINE_46 = 46,
    LINE_47 = 47,
    LINE_48 = 48,
    LINE_49 = 49,
    LINE_50 = 50,
    LINE_51 = 51,
    LINE_52 = 52,
    LINE_53 = 53,
    LINE_54 = 54,
    LINE_55 = 55,
    LINE_56 = 56,
    LINE_57 = 57,
    LINE_58 = 58,
    LINE_59 = 59,
    LINE_60 = 60,
    LINE_61 = 61,
    LINE_62 = 62,
    LINE_63 = 63,
    MAX_MOVELINE = 64,
};

// Declarations
class sUnit;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using MT_MFUNC = void(MtObject::*)();
using u32 = unsigned int;
using MT_MFUNCPTRU32 = void(MtObject::*)(void*, u32);
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u64 = __uint64_t;

class sUnit : public cSystem
{
    friend class aTitle;
    friend class cFSMTaskCtrl;
    friend class cFSMUnit;
    friend class cGUIClanExecutor;
    friend class cGUIContentsExecutor;
    friend class cMenuGetCharacterName;
    friend class cOpeningMovie;
    friend class cParticleGenerator;
    friend class cParticleGeneratorFilter;
    friend class cServerUIClientControl;
    friend class cSynchronization;
    friend class cpWorkRate;
    friend class rMetaSetXml;
    friend class sControlManager;
    friend class sEffectExt;
    friend class sGUIExt;
    friend class sGame;
    friend class sGrass;
    friend class sOmManager;
    friend class sRender;
    friend class sScene;
    friend class sShadow;
    friend class sUnitExt;
    friend class uCameraGame;
    friend class uCharacterEdit;
    friend class uCharacterEditBase;
    friend class uFade;
    friend class uFullbodyIKHuman2;
    friend class uGUIAreaMaster;
    friend class uGUIBazaar;
    friend class uGUIBoxGachaInfo;
    friend class uGUICharacterSelect;
    friend class uGUIJobOrbTree;
    friend class uGUIMenuAreaInfo;
    friend class uGUIPSStore;
    friend class uGUIPawnExpedition;
    friend class uMovieExt;
    friend class uScreenSpace;
    friend class uScrollCollisionGeometryGroupModel;
    friend class uScrollCollisionGeometryModel;
    friend class uShadow;
    friend class uStageJointCtrl;
    friend class uStagePartsCtrl;
    friend class uWeather;
public:
    class MyDTI;
    class MoveLine;
    class UnitGroup;
public:
    using VALIDATE_RESULT_FUNC = void(MtObject::*)(MOVE_LINE, cUnit*, u64);
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class MoveLine : public MtObject
    {
    public:
        enum ePhase
        {
            PHASE_NOP = 0,
            PHASE_MOVE = 1,
            PHASE_SYNC = 2,
            PHASE_MOVEAFTER = 3,
            PHASE_DRAW = 4,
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
        MoveLine();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        cUnit* getUnit(u32 index);
        void setUnit(cUnit* punit, u32 i);
        u32 getCount();
        void setCount(u32);
        bool isParallel();
        void setParallel(bool p);
        bool isPause();
        void setPause(bool pause);
        bool isDraw() const;
        void setDraw(bool t);
        f32 getDeltaTime() const;
        void setDeltaTime(f32 NewValue);
        void setCastDraw(bool b);
        bool getCastDraw() const;
        void setRecvDraw(bool b);
        bool getRecvDraw() const;
        ePhase getPhase() const;
        bool isInParallel() const;
    public:
        MT_CTSTR mName;  // offset: 0x8
        u32 mParallel : 1;  // offset: 0x10
        u32 mPause : 1;  // offset: 0x10
        u32 mDraw : 1;  // offset: 0x10
        u32 mLineType : 7;  // offset: 0x10
        u32 mPhase : 4;  // offset: 0x10
        u32 mIsInParallel : 1;  // offset: 0x10
        u32 mCastDraw : 1;  // offset: 0x10
        u32 mRecvDraw : 1;  // offset: 0x10
        cUnit* mpTop;  // offset: 0x18
        cUnit* mpBottom;  // offset: 0x20
        f32 mDeltaTime;  // offset: 0x28
        static MyDTI DTI;
    };
public:
    class UnitGroup : public MtObject
    {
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
        UnitGroup();
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    public:
        MT_CTSTR mName;  // offset: 0x8
        MtArray mUnits;  // offset: 0x10
        static MyDTI DTI;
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
    sUnit(u32 line_num, u32 group_num);
    virtual ~sUnit();
    virtual void reset();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void moveAfter();  // vtable slot 10
    virtual void sync();  // vtable slot 11
    static sUnit* getInstance();
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 9
    u32 getCRC();
    u32 getLineNum();
    void setPause(MOVE_LINE, bool);
    bool isPause(MOVE_LINE n);
    void setDraw(MOVE_LINE, bool);
    bool isDraw(MOVE_LINE n) const;
    virtual MT_CTSTR getLineName(MOVE_LINE n);  // vtable slot 12
    bool isParallel(MOVE_LINE n);
    void setParralel(MOVE_LINE, bool);
    void setDeltaTime(MOVE_LINE, f32);
    f32 getDeltaTime(MOVE_LINE n);
    virtual void draw(cDraw* pdraw);  // vtable slot 13
    virtual void move(MOVE_LINE n);  // vtable slot 14
    virtual void moveAfter(MOVE_LINE n);  // vtable slot 15
    virtual void sync(MOVE_LINE n);  // vtable slot 16
    virtual void applyWorldOffset(const MtVector3& offset, MOVE_LINE n, const MtVector3& absolute_offset);  // vtable slot 17
    bool remove(cUnit* punit);
    bool addTop(MOVE_LINE n, cUnit* punit, u64 groupbit);
    bool addTop(MOVE_LINE n, cUnit* punit, const cUnit* pSrcUnit);
    bool addBottom(MOVE_LINE n, cUnit* punit, u64 groupbit);
    bool addBottom(MOVE_LINE n, cUnit* punit, const cUnit* pSrcUnit);
    bool insertAfter(cUnit* ppos, cUnit* punit, u64 groupbit);
    bool insertBefore(cUnit* ppos, cUnit* punit, u64 groupbit);
    s32 getUnitNum(MOVE_LINE n);
    s32 getUnitNum();
    void killAll(MOVE_LINE n);
    void killAll();
    bool isEmpty(MOVE_LINE n);
    bool isEmpty();
    cUnit* getTopUnit(MOVE_LINE n);
    bool isChained(cUnit* punit);
    bool isDrawUnit(const cUnit* punit) const;
    virtual void forceFlushDrawCommandCache();  // vtable slot 18
    virtual void setForceFlushDrawCommandCacheCount(u32 set) {}  // vtable slot 19
    bool isDrawCommandCacheEnable() const;
    void setDrawCommandCacheEnable(bool b);
    void updateDrawCommandCache();
    u32 getGroupCount() const;
    void reserveUnitGroup(u32 group, u32 num);
    void setUnitGroupMove(u32 group, bool flag);
    void setUnitGroupDraw(u32 group, bool flag);
    virtual MT_CTSTR getGroupName(u32 group);  // vtable slot 20
    void setUnitGroupBit(cUnit* punit, u64 groupbit);
    virtual void setDefaultUnitGroup(cUnit* punit);  // vtable slot 21
    void setUnitGroup(cUnit* punit, u32 group);
    void removeUnitGroup(cUnit* punit);
    void removeUnitGroup(cUnit* punit, u32 group);
    void copyUnitGroup(cUnit* pDst, cUnit* pSrc);
    bool isGroupDraw(const cUnit* punit) const;
    bool isGroupMove(const cUnit* punit) const;
    bool isGroupDraw(u32 group) const;
    bool isGroupMove(u32 group) const;
    bool isGroupDraw(u64 groupbit) const;
    bool isGroupMove(u64 groupbit) const;
    const MtArray* getGroupArray(u32 group) const;
protected:
    MoveLine* getMoveLine(MOVE_LINE n);
    void removeUnitGroupAll(cUnit* punit);
    void updateDrawCommandCacheCore();
    virtual void evAddUnit(cUnit& unit) {}  // vtable slot 22
    virtual void evRemoveUnit(cUnit& unit) {}  // vtable slot 23
public:
    static void setValidateResultCallback(MtObject*, VALIDATE_RESULT_FUNC);
    MOVE_LINE getExecutingMoveLine() const;
    void resetDrawCommandCacheCount();
    void calcDrawCommandCacheRate();
    void incrementDrawCommandCacheCount();
    void incrementDrawCommandCacheFailedCount();
    void incrementDrawCommandCacheAll();
    void incrementDrawCommandCacheReCreate();
    u32 getInvolveSphereUnits(cDraw* pDraw, cUnit* * pUnitArray, u32 maxUnitNum, MtSphere& sphere);
    void drawInvolvingArray(cDraw* pdraw, cUnit* * pUnitArray, u32 unit_num);
private:
    void validateUnitChain(MOVE_LINE n, cUnit* pUnit, u64 groupbit);
public:
    void resetDrawHookCallback();
    void setDrawHookCallBack(MtObject* pparent, MT_MFUNCPTRU32 pcallback);
    void callDrawHookCallBack(cDraw* pDraw);
    void flipFlowCallBack(MtObject* pinstance, MT_MFUNC pcallback);
    void callFlipFlowCallBack();
    virtual u32 getMoveLineId(u32 i);  // vtable slot 24
    virtual u32 getNextMoveLineId(u32 i);  // vtable slot 25
    virtual u32 getPrevMoveLineId(u32 i);  // vtable slot 26
    virtual u32 getLastMoveLineId();  // vtable slot 27
    virtual u32 getMoveLineOrder(u32 i);  // vtable slot 28
    void updateHardwareDispCtrl();
private:
    MoveLine mMoveLine[64];  // offset: 0x18
    u32 mLineNum;  // offset: 0xc18
protected:
    u32 mCRC;  // offset: 0xc1c
private:
    UnitGroup mUnitGroup[64];  // offset: 0xc20
    u32 mGroupCount;  // offset: 0x1820
    u64 mGroupMoveFlag;  // offset: 0x1828
    u64 mGroupDrawFlag;  // offset: 0x1830
    cDraw mSubDraw[6];  // offset: 0x1838
    bool mbDrawCommandCacheEnable;  // offset: 0x372d58
    bool mbDrawCommandCacheEnableUpdate;  // offset: 0x372d59
public:
    bool mbLimitCastReceiver;  // offset: 0x372d5a
    MtObject* mpDrawHookInstance;  // offset: 0x372d60
    MT_MFUNCPTRU32 mpDrawHookCallBack;  // offset: 0x372d68
    MtObject* mpFlipFlowInstance;  // offset: 0x372d78
    MT_MFUNC mpFlipFlowCallBack;  // offset: 0x372d80
    static MyDTI DTI;
protected:
    static sUnit* mpInstance;
};

inline void* sUnit::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline sUnit* sUnit::getInstance() {
    return ::sUnit::mpInstance;
}

inline void* sUnit::MoveLine::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline bool sUnit::MoveLine::isParallel() {
    return this->mParallel;
}

inline void sUnit::MoveLine::setParallel(bool p) {
    this->mParallel = p;
}

inline bool sUnit::MoveLine::isPause() {
    return this->mPause;
}

inline void sUnit::MoveLine::setPause(bool pause) {
    this->mPause = pause;
}

inline bool sUnit::MoveLine::isDraw() const {
    return this->mDraw;
}

inline void sUnit::MoveLine::setDraw(bool t) {
    this->mDraw = t;
}

inline f32 sUnit::MoveLine::getDeltaTime() const {
    return this->mDeltaTime;
}

inline void sUnit::MoveLine::setDeltaTime(f32 NewValue) {
    this->mDeltaTime = NewValue;
}

inline void sUnit::MoveLine::setCastDraw(bool b) {
    this->mCastDraw = b;
}

inline bool sUnit::MoveLine::getCastDraw() const {
    return this->mCastDraw;
}

inline void sUnit::MoveLine::setRecvDraw(bool b) {
    this->mRecvDraw = b;
}

inline bool sUnit::MoveLine::getRecvDraw() const {
    return this->mRecvDraw;
}

inline void* sUnit::UnitGroup::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline sUnit::UnitGroup::UnitGroup() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline u32 sUnit::getLineNum() {
    // unproven
    return mLineNum;
}

inline sUnit::MoveLine* sUnit::getMoveLine(MOVE_LINE n) {
    return &mMoveLine[n];
}

inline cUnit* sUnit::getTopUnit(MOVE_LINE n) {
    // unproven
    return mMoveLine[n].mpTop;
}

inline bool sUnit::isPause(MOVE_LINE n) {
    return mMoveLine[n].isPause();
}

inline void* sUnit::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::sUnit::DTI)->memAlloc(sz, align, ::sUnit::DTI.::MtDTI::mID);
}

inline void sUnit::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::sUnit::DTI)->memFree(p_addr);
}

inline void* sUnit::MoveLine::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::sUnit::MoveLine::DTI)->memAlloc(sz, align, ::sUnit::MoveLine::DTI.::MtDTI::mID);
}

inline void sUnit::MoveLine::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::sUnit::MoveLine::DTI)->memFree(p_addr);
}

inline void* sUnit::UnitGroup::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::sUnit::UnitGroup::DTI)->memAlloc(sz, align, ::sUnit::UnitGroup::DTI.::MtDTI::mID);
}

inline void sUnit::UnitGroup::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::sUnit::UnitGroup::DTI)->memFree(p_addr);
}

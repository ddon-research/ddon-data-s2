#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtString.h"
#include "cAI.h"
#include "cAIService.h"
#include "cGridCollision.h"

// Forward declarations
class MtAABB;
class MtAllocator;
class MtCapsule;
class MtDTI;
class MtMatrix;
class MtOBB;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtSphere;
class MtString;
class MtUI;
class MtVector3;
class cAISvWayPathFinding;
class cGridCollision;
class rAIPathConsecutive;
class rAIWayPoint;
class rArchive;
class uCoord;

// Declarations
class cAISvOpenField;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u32 = unsigned int;
using u8 = unsigned char;

class cAISvOpenField : public cAIService
{
public:
    enum CONNECT_CONDITION
    {
        CON_LEFT_BOTTOM = 0,
        CON_LEFT = 1,
        CON_LEFT_TOP = 2,
        CON_CENTER_BOTTOM = 3,
        CON_CENTER = 4,
        CON_CENTER_TOP = 5,
        CON_RIGHT_BOTTOM = 6,
        CON_RIGHT = 7,
        CON_RIGHT_TOP = 8,
        CONDITION_MAX = 9,
    };
    enum ARRAY
    {
        ONE = 0,
        TWO = 1,
    };
public:
    class MyDTI;
    struct PLACEMENT;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct PLACEMENT
    {
    public:
        void init();
    public:
        u16 mPlace;  // offset: 0x0
        u16 mNumberOfLink;  // offset: 0x2
        cAIGraph::Link* mpLink;  // offset: 0x8
        cAISvWayPathFinding* mpPath;  // offset: 0x10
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
    cAISvOpenField();
    virtual ~cAISvOpenField();
    virtual void reset();  // vtable slot 6
    virtual void move();  // vtable slot 7
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute);  // vtable slot 9
    void setWayPointList(rAIPathConsecutive* _pField);
    bool isWayPointList();
    void clear();
    void setUnit(uCoord*);
    u32 getNumberOfPath();
    cAISvWayPathFinding* getPath(u32 index);
    u32 getNumberOfNode();
    void setDivision(u32 n);
    u32 getDivision();
    void setWayPoint(rAIWayPoint* pWay, u32 index, u32 place);
    void setWayPointArc(rArchive* pArc, u32 index, u32 place);
    cAIGraph::Node* getNode(const MtVector3& pos, bool f, bool intersect);
    u32 getRegion(const MtVector3& pos);
    MtAABB getAABB(u32);
    MtAABB getAABBAll();
    void setLink(const MtSphere& sphere, bool f, const MtMatrix& mat);
    void setLink(const MtCapsule& capsule, bool f, const MtMatrix& mat);
    void setLink(const MtAABB& aabb, bool f, const MtMatrix& mat);
    void setLink(const MtOBB& obb, bool f, const MtMatrix& mat);
    void setNumberOfLimitNode(u32);
    void switchLinkEdge(bool);
    void setAttribute(const MtSphere& sphere, u32 index, u32 attr, bool f, const MtMatrix& mat);
    void setAttribute(const MtCapsule& capsule, u32 index, u32 attr, bool f, const MtMatrix& mat);
    void setAttribute(const MtAABB& aabb, u32 index, u32 attr, bool f, const MtMatrix& mat);
    void setAttribute(const MtOBB& obb, u32 index, u32 attr, bool f, const MtMatrix& mat);
    void setAttribute(const MtSphere& sphere, u32 index, u32 attr, u32 battr, u32 boolean, bool f, const MtMatrix& mat);
    void setAttribute(const MtCapsule& capsule, u32 index, u32 attr, u32 battr, u32 boolean, bool f, const MtMatrix& mat);
    void setAttribute(const MtAABB& aabb, u32 index, u32 attr, u32 battr, u32 boolean, bool f, const MtMatrix& mat);
    void setAttribute(const MtOBB& obb, u32 index, u32 attr, u32 battr, u32 boolean, bool f, const MtMatrix& mat);
    void Connect();
    void disConnect();
    void Shift(u32 index);
    void setNumberOfWaypoint(u32 num);
    bool isUsageResource();
    void releaseResource();
    void outputConfigFile(MT_CTSTR str, MtObject* pConfig);
    MtObject* inputConfigFile(MT_CTSTR str);
    void EnableArchive(bool);
    void setArchivePath(MT_CTSTR);
    void EnableConsistency(bool);
    void setLoadBlock(u32, u32);
    void getLoadBlock(u32&, u32&);
    void setLoadAhead(u32);
    void setWorldOffset(bool);
    void resetWorldOffset();
    bool isPause();
    bool isConsistency(u32 place);
    bool isReload();
    u32 getReloadCounter();
    void getPosToBlock(const MtVector3& p, s32& x, s32& z);
    void getCurrentPosToBlock(s32& x, s32& z);
    void evPause();
    void evContinue();
protected:
    rAIWayPoint* getWayPoint(u32 index, bool f);
    rArchive* getWayPointArc(u32 index, bool f);
    void createParam();
    void createLinkBuffer();
    void ConnectCore(u32 index, u32& NumberOfLink, bool enable);
    s32 ConnectWayPoint(u32 index, u32 shift);
    void ShiftCore(u32 shift, u32 index);
    void ShiftRight(u32 index);
    void ShiftLeft(u32 index);
    void ShiftTop(u32 index);
    void ShiftBottom(u32 index);
    void ShiftRightTop(u32 index);
    void ShiftRightBottom(u32 index);
    void ShiftLeftTop(u32 index);
    void ShiftLeftBottom(u32 index);
    void LoadCore(u32 shift, u32 index);
    u32 BaseRevision(u32 index);
    void updateAddNode();
protected:
    u32 mDivision;  // offset: 0x30
    PLACEMENT* mpPlace;  // offset: 0x38
    cAISvWayPathFinding* mpWay;  // offset: 0x40
    rAIPathConsecutive* mpField;  // offset: 0x48
    cGridCollision mFieldManagement;  // offset: 0x50
    uCoord* mpBaseUnit;  // offset: 0x1a0
    s32 mPrevGrid;  // offset: 0x1a8
    u32 mNumberOfTotalNode;  // offset: 0x1ac
    bool mPause;  // offset: 0x1b0
    bool mListEnable;  // offset: 0x1b1
    bool mConnect;  // offset: 0x1b2
    bool mEnableArchive;  // offset: 0x1b3
    bool mEnableWorldOffset;  // offset: 0x1b4
    bool mLoad;  // offset: 0x1b5
    bool mEnableConsistency;  // offset: 0x1b6
    u32 mReloadCount;  // offset: 0x1b8
    s32 mLoadIndex;  // offset: 0x1bc
    u32 mLoadShift;  // offset: 0x1c0
    u8 mNumberOfResource;  // offset: 0x1c4
    rAIWayPoint* * mpWayRes;  // offset: 0x1c8
    rArchive* * mpWayArchive;  // offset: 0x1d0
    MtString mArchivePath;  // offset: 0x1d8
    u32 mNumberOfDiv;  // offset: 0x1e0
    u32 mNumberOfTotalDiv;  // offset: 0x1e4
    u32 mAdd;  // offset: 0x1e8
    u32 mBlockAhead;  // offset: 0x1ec
    u32 mLoadBlockX;  // offset: 0x1f0
    u32 mLoadBlockZ;  // offset: 0x1f4
    MtVector3 mWorldOffset;  // offset: 0x200
    bool mLinkToEdge;  // offset: 0x210
    u32 mGetNodeNum;  // offset: 0x214
public:
    static MyDTI DTI;
    static const u32 DATA_NUM = 9;
};

inline void* cAISvOpenField::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 cAISvOpenField::getDivision() {
    return this->mDivision;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline u32 cAISvOpenField::getNumberOfNode() {
    return mNumberOfTotalNode;
}

inline cAISvWayPathFinding* cAISvOpenField::getPath(u32 index) {
    return mpPlace[index].mpPath;
}

inline void cAISvOpenField::PLACEMENT::init() {
    mPlace = 0;
    mNumberOfLink = 0;
    mpLink = nullptr;
    mpPath = nullptr;
}

inline void* cAISvOpenField::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cAISvOpenField::DTI)->memAlloc(sz, align, ::cAISvOpenField::DTI.::MtDTI::mID);
}

inline void cAISvOpenField::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAISvOpenField::DTI)->memFree(p_addr);
}

inline cAISvOpenField::cAISvOpenField() {
    this->mDivision = 50;
    this->mpBaseUnit = nullptr;
    this->mpField = nullptr;
    this->mPrevGrid = -1;
    this->mReloadCount = 0;
    this->mNumberOfResource = 0;
    this->mNumberOfDiv = 0;
    this->mNumberOfTotalDiv = 0;
    this->mAdd = 0;
    this->mpWay = nullptr;
    this->mpPlace = nullptr;
    this->mEnableConsistency = false;
    this->mEnableWorldOffset = false;
    this->mLoad = false;
    this->mPause = false;
    this->mListEnable = false;
    this->mConnect = false;
    this->mEnableArchive = false;
    this->mpWayArchive = nullptr;
    this->mpWayRes = nullptr;
    this->mWorldOffset.x = ::MtVector3::Zero.x;
    this->mWorldOffset.y = ::MtVector3::Zero.y;
    this->mWorldOffset.z = ::MtVector3::Zero.z;
    this->mWorldOffset.pad_ = 0.0f;
    this->mBlockAhead = 1;
    this->mLoadBlockX = 0;
    this->mLoadBlockZ = 0;
    this->mGetNodeNum = 6;
    this->mLinkToEdge = false;
}

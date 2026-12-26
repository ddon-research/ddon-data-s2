#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "../../XFramework/cAIObject.h"
#include "nDDOUtility.h"
#include "rTbl2.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtDataReader;
class MtObject;
class MtVector3;

// Declarations
class cAIPawnSkillParamNode;
class rAIPawnSkillParamTbl;
struct stSkillRangeXZY;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using cAIPawnOcdArray = nDDOUtility::cArray<unsigned int, 16>;
using cAIPawnSkillParamFlag = nDDOUtility::cBitSet<14>;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

struct stSkillRangeXZY
{
public:
    f32 MaxRangeXZ;  // offset: 0x0
    f32 MinRangeXZ;  // offset: 0x4
    f32 MaxRangeY;  // offset: 0x8
    f32 MinRangeY;  // offset: 0xc
};

class cAIPawnSkillParamNode : public cAIResource
{
public:
    enum
    {
        DATA_VERSION = 6,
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
    cAIPawnSkillParamNode();
    virtual ~cAIPawnSkillParamNode();
    void load(MtDataReader& r);
    void calcSkillRange(stSkillRangeXZY* pDst, bool isLand);
    bool isInRange(const MtVector3& srcPos, const MtVector3& targetPos, f32 targetSize, bool isLand);
    s32 getActionNo();
public:
    s32 mJob;  // offset: 0x8
    s32 mActNo;  // offset: 0xc
    s32 mNormalSkillId;  // offset: 0x10
    stSkillRangeXZY mSkillRange;  // offset: 0x14
    u32 mInputInfo;  // offset: 0x24
    u32 mInputInfoReady;  // offset: 0x28
    cAIPawnSkillParamFlag mAIPawnSkillParamFlag;  // offset: 0x2c
    cAIPawnOcdArray mSkillOcd;  // offset: 0x30
    static MyDTI DTI;
};

class rAIPawnSkillParamTbl : public rTbl2<cAIPawnSkillParamNode>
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
    rAIPawnSkillParamTbl();
    virtual ~rAIPawnSkillParamTbl();
    virtual bool loadCore(MtDataReader& r);  // vtable slot 21
    virtual bool loadData(MtDataReader& r, cAIPawnSkillParamNode* pData);  // vtable slot 16
    virtual MT_CTSTR getExt() const;  // vtable slot 7
    virtual u32 getDataVersion() const;  // vtable slot 20
public:
    static MyDTI DTI;
};

inline void* cAIPawnSkillParamNode::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* rAIPawnSkillParamTbl::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline rAIPawnSkillParamTbl::rAIPawnSkillParamTbl() {
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline bool cAIPawnSkillParamNode::isInRange(const MtVector3& srcPos, const MtVector3& targetPos, f32 targetSize, bool isLand) {
    extern bool isInSkilRange(const MtVector3&, const stSkillRangeXZY&, const MtVector3&, f32);
    stSkillRangeXZY range;
    calcSkillRange(&range, isLand);
    return isInSkilRange(srcPos, range, targetPos, targetSize);
}

inline void cAIPawnSkillParamNode::operator delete[](void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAIPawnSkillParamNode::DTI)->memFree(p_addr);
}

inline void* cAIPawnSkillParamNode::operator new[](size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cAIPawnSkillParamNode::DTI)->memAlloc(sz, align, ::cAIPawnSkillParamNode::DTI.::MtDTI::getID());
}

inline void* cAIPawnSkillParamNode::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cAIPawnSkillParamNode::DTI)->memAlloc(sz, align, ::cAIPawnSkillParamNode::DTI.::MtDTI::getID());
}

inline cAIPawnSkillParamNode::cAIPawnSkillParamNode() {
    mJob = 255;
    mActNo = -1;
    mNormalSkillId = 255;
    mSkillRange.MaxRangeXZ = 100.0f;
    mSkillRange.MinRangeXZ = 0.0f;
    mSkillRange.MaxRangeY = 300.0f;
    mSkillRange.MinRangeY = -300.0f;
    mInputInfo = 0u;
    mInputInfoReady = 0u;
    for (u32 i = 0; i < 16u; ++i) {
        mSkillOcd.elems[i] = 0u;
    }
}

inline void cAIPawnSkillParamNode::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cAIPawnSkillParamNode::DTI)->memFree(p_addr);
}

inline void* rAIPawnSkillParamTbl::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::rAIPawnSkillParamTbl::DTI)->memAlloc(sz, align, ::rAIPawnSkillParamTbl::DTI.::MtDTI::getID());
}

inline void rAIPawnSkillParamTbl::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::rAIPawnSkillParamTbl::DTI)->memFree(p_addr);
}

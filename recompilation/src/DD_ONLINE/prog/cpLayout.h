#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cpComponent.h"
#include "nLayout.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cGroupParam;
namespace nLayout { struct stLayoutID; }
namespace nLayout { struct stSplitID; }
class uDDOModel;

// Declarations
class cpLayout;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class cpLayout : public cpComponent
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
    cpLayout();
    virtual ~cpLayout();
    virtual void setOwner(MtObject* pOwner);  // vtable slot 14
    virtual void setup();  // vtable slot 6
    virtual void updatePtr();  // vtable slot 9
    void setLayoutId(const nLayout::stLayoutID& layoutID);
    const nLayout::stLayoutID& getLayoutId() const;
    u32 getLayoutIdArea() const;
    u32 getLayoutIdGroup() const;
    void setSetNo(s32 no);
    s32 getSetNo() const;
    void setGroupParam(const cGroupParam* pParam);
    const cGroupParam* getGroupParam() const;
    void setQuestId(u32 QuestId);
    u32 getQuestId();
    void setSplitId(const nLayout::stSplitID& splitID);
    const nLayout::stSplitID& getSplitId() const;
    u32 getSplitX() const;
    u32 getSplitZ() const;
    bool invalidGroupKill();
    void setFadeOut();
    void callbackDie();
    bool isKilled();
    bool isInsideLifeArea();
    bool isInsideLifeArea(const MtVector3& pos);
    f32 distNearLifeAreaCenter(const MtVector3& pos);
public:
    uDDOModel* mpModel;  // offset: 0x50
    nLayout::stLayoutID mLayoutId;  // offset: 0x58
    s32 mSetNo;  // offset: 0x5c
    const cGroupParam* mpGroupParam;  // offset: 0x60
    nLayout::stSplitID mSplitId;  // offset: 0x68
    u32 mQuestId;  // offset: 0x6c
    static MyDTI DTI;
};

inline void* cpLayout::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline s32 cpLayout::getSetNo() const {
    return this->mSetNo;
}

inline const cGroupParam* cpLayout::getGroupParam() const {
    return this->mpGroupParam;
}

inline void cpLayout::setQuestId(u32 QuestId) {
    this->mQuestId = QuestId;
}

inline u32 cpLayout::getQuestId() {
    return this->mQuestId;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline const nLayout::stLayoutID& cpLayout::getLayoutId() const {
    return mLayoutId;
}

inline u32 cpLayout::getLayoutIdArea() const {
    return mLayoutId.mArea;
}

inline u32 cpLayout::getLayoutIdGroup() const {
    return mLayoutId.mGroup;
}

inline void cpLayout::setGroupParam(const cGroupParam* pParam) {
    // unproven
    mpGroupParam = pParam;
}

inline void cpLayout::setLayoutId(const nLayout::stLayoutID& layoutID) {
    mLayoutId = layoutID;
}

inline void cpLayout::setSetNo(s32 no) {
    mSetNo = no;
}

inline void cpLayout::setSplitId(const nLayout::stSplitID& splitID) {
    mSplitId = splitID;
}

inline MtAllocator* cpLayout::getAllocator() {
    return ::MtMemoryAllocator::getAllocator(::cpLayout::DTI);
}

inline void cpLayout::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cpLayout::DTI)->memFree(p_addr);
}

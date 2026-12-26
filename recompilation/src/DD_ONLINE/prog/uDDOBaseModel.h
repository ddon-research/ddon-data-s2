#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../../MT/MtDTI.h"
#include "cComponentManager.h"
#include "../../XFramework/uBaseModel.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtPropertyList;
class cComponentManager;
class cDraw;
class cGroupParam;
class cpComponent;
namespace nLayout { struct stLayoutID; }
namespace nLayout { struct stSplitID; }

// Declarations
class uDDOBaseModel;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uDDOBaseModel : public uBaseModel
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
    uDDOBaseModel();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    virtual void sync();  // vtable slot 11
    virtual void moveAfter();  // vtable slot 10
    virtual void draw(cDraw* pDraw);  // vtable slot 12
    virtual void kill();  // vtable slot 16
    virtual void createComponent() {}  // vtable slot 37
    virtual void setupComponentPtr();  // vtable slot 38
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    cpComponent* getRootComponent() const;
private:
    void buildComponent();
public:
    void setLayoutId(const nLayout::stLayoutID& layoutID);
    const nLayout::stLayoutID getLayoutId() const;
    void setSetNo(s32 no);
    s32 getSetNo() const;
    void setSplitId(const nLayout::stSplitID& splitID);
    const nLayout::stSplitID getSplitId() const;
    void setGroupParam(const cGroupParam* param);
    const cGroupParam* getGroupParam() const;
    virtual u32 getHitLightToModel();  // vtable slot 36
public:
    cComponentManager mComponentMgr;  // offset: 0x11b0
private:
    bool mIsCreatedFromNewDDOModel;  // offset: 0x11c8
public:
    static MyDTI DTI;
};

inline void* uDDOBaseModel::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uDDOBaseModel::uDDOBaseModel() {
    this->mIsCreatedFromNewDDOModel = false;
}

// Included after the classes: the generic bodies below need these complete.
#include "../../MT/MtAllocator.h"
#include "../../MT/MtMemoryAllocator.h"

inline void* uDDOBaseModel::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uDDOBaseModel::DTI)->memAlloc(sz, align, ::uDDOBaseModel::DTI.::MtDTI::getID());
}

inline void uDDOBaseModel::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uDDOBaseModel::DTI)->memFree(p_addr);
}

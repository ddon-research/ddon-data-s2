#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "cUnit.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtMatrix;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class MtVector3;
class cTrans;
namespace nJointAnimator { struct JA_JOINT_BUFF; }
class uModel;

// Declarations
class uJointAnimator;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class uJointAnimator : public cUnit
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
    uJointAnimator();
    virtual ~uJointAnimator();
    virtual void setup() {}  // vtable slot 6
    virtual void moveAfter();  // vtable slot 10
    virtual void sync() {}  // vtable slot 11
    virtual void trans(cTrans* ptrans) {}  // vtable slot 24
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    bool isForcedInvalid();
    virtual void applyWorldOffset(const MtVector3& offset, const MtVector3& absolute_offset);  // vtable slot 15
protected:
    void releaseBuffer();
    uModel* getModel();
    void setupJointBuff(uModel* ref_model);
    virtual void blendRotationByWMat();  // vtable slot 25
    virtual void blendRotationByQuat();  // vtable slot 26
    virtual void writeBackWMat();  // vtable slot 27
    u8 getJointIndex(u32);
    MtMatrix getOrgJointWMatFromIndex(u32);
    MtVector3 getOrgJointWPosFromIndex(u32);
    MtMatrix getOrgJointWMatFromNo(u32 no);
    MtVector3 getOrgJointWPosFromNo(u32 no);
    MtMatrix getJointWMatFromIndex(u32);
    MtVector3 getJointWPosFromIndex(u32);
    MtMatrix getJointWMatFromNo(u32 no);
    MtVector3 getJointWPosFromNo(u32);
    void setJointWMatByIndex(u32, MtMatrix&);
    void setJointWPosByIndex(u32, MtVector3&);
    void setJointWMatByNo(u32 no, MtMatrix& mat);
    void setJointWPosByNo(u32 no, MtVector3& pos);
protected:
    uModel* mpTargetModel;  // offset: 0x48
    uModel* mpTargetModelOld;  // offset: 0x50
    f32 mBlendRatio;  // offset: 0x58
    nJointAnimator::JA_JOINT_BUFF* mpCloneBuff;  // offset: 0x60
    nJointAnimator::JA_JOINT_BUFF* mpWBBuff;  // offset: 0x68
    u32 mJointNum;  // offset: 0x70
    u8* mpJointNoTag;  // offset: 0x78
    MtMatrix* mpJointBaseMatrix;  // offset: 0x80
    MtMatrix* mpJointInvBaseMatrix;  // offset: 0x88
    bool mAvailable;  // offset: 0x90
    bool mForcedInvalid;  // offset: 0x91
public:
    static MyDTI DTI;
};

inline void* uJointAnimator::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void uJointAnimator::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uJointAnimator::DTI)->memFree(p_addr);
}

#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive3D.h"
#include "../MT/MtString.h"
#include "cUnit.h"
#include "rModel.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtMatrix;
class MtOBB;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtString;
class MtUI;
class MtVector3;
class cDraw;
namespace nDraw { class IndexBuffer; }
namespace nDraw { class Texture; }
namespace nDraw { class VertexBuffer; }
class rISC;
class uBaseModel;
class uModel;

// Declarations
class uISC;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;

class uISC : public cUnit
{
public:
    class MyDTI;
    class ISC;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    class ISC : public MtObject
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
        ISC();
        virtual ~ISC() {}
        virtual void createProperty(MtPropertyList& s);  // vtable slot 4
        virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
        bool isClusterDisp(u32 no) const;
        void setClusterDisp(bool disp, u32 no);
        void setClusterDispAll(bool disp);
        u32 getClusterNum();
        void setClusterNum(u32);
    public:
        u32 mClusterDisp[16];  // offset: 0x8
        u32 IscID;  // offset: 0x48
        u32 joint;  // offset: 0x4c
        bool enableBack;  // offset: 0x50
        MtOBB cam;  // offset: 0x60
        MtMatrix jointInvMat;  // offset: 0xb0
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
    uISC();
    virtual ~uISC();
    virtual void setup();  // vtable slot 6
    virtual void move();  // vtable slot 9
    virtual void moveAfter();  // vtable slot 10
    virtual void sync();  // vtable slot 11
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    const MtMatrix& getViewProjMatrix() const;
    const MtVector3& getViewInvVector() const;
    nDraw::Texture* getDepthNormTexture() const;
    uModel* getCamTargetUnit();
    void setCamTargetUnit(uModel* pModel);
    uBaseModel* getDrawTargetUnit0();
    void setDrawTargetUnit0(uBaseModel* pModel);
    uBaseModel* getDrawTargetUnit1();
    void setDrawTargetUnit1(uBaseModel* pModel);
    uBaseModel* getDrawTargetUnit2();
    void setDrawTargetUnit2(uBaseModel* pModel);
    uBaseModel* getDrawTargetUnit3();
    void setDrawTargetUnit3(uBaseModel* pModel);
    uBaseModel* getDrawTargetUnit4();
    void setDrawTargetUnit4(uBaseModel* pModel);
protected:
    void setTargetPrimState(cDraw* pdraw, const rModel::PRIMITIVE_INFO* pp, u32 unitLoop);
    void setTargetCommonState(cDraw* pdraw, u32 unitLoop);
    void setResource(rISC* p);
    rISC* getResource();
    void saveResource(u32 mode);
public:
    virtual u32 getUnitNum();  // vtable slot 24
    virtual bool isEnableCamTargetUnit();  // vtable slot 25
    virtual bool isEnableDrawTargetUnit(u32 i);  // vtable slot 26
    virtual const MtMatrix& getCamTargetJointMatrix(s32 jointIndex) const;  // vtable slot 27
    virtual const MtMatrix* getCamTargetJointInverseMatrix() const;  // vtable slot 28
    virtual f32 getCamTargetQuantPosScale() const;  // vtable slot 29
    virtual const MtVector3& getCamTargetQuantPosOffset() const;  // vtable slot 30
    virtual const MtMatrix& getDrawTargetWorldNullMatrix(u32 i) const;  // vtable slot 31
    virtual u32 getDrawTargetJointNum(u32 i) const;  // vtable slot 32
    virtual const rModel::PRIMITIVE_INFO* getDrawTargetPrimitives(u32 i) const;  // vtable slot 33
    virtual u32 getDrawTargetPrimitiveNum(u32 i) const;  // vtable slot 34
    virtual nDraw::VertexBuffer* getDrawTargetVertexBuffer(u32 i) const;  // vtable slot 35
    virtual nDraw::IndexBuffer* getDrawTargetIndexBuffer(u32 i) const;  // vtable slot 36
protected:
    ISC mIsc;  // offset: 0x50
    nDraw::Texture* mpTexDepthNorm;  // offset: 0x140
    nDraw::Texture* mpDepthStencil;  // offset: 0x148
    MtMatrix mVP;  // offset: 0x150
    MtVector3 mViewVecInv;  // offset: 0x190
    MtMatrix mVP2;  // offset: 0x1a0
    MtVector3 mViewVecInv2;  // offset: 0x1e0
    rISC* mpResISC;  // offset: 0x1f0
    MtString mPath;  // offset: 0x1f8
    uModel* mpCamTargetUnit;  // offset: 0x200
    uBaseModel* mpDrawTargetUnit[5];  // offset: 0x208
public:
    static MyDTI DTI;
protected:
    static const u32 TEX_DEPTH_NORM_SIZE = 32;
};

inline void* uISC::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline uModel* uISC::getCamTargetUnit() {
    return this->mpCamTargetUnit;
}

inline void uISC::setCamTargetUnit(uModel* pModel) {
    this->mpCamTargetUnit = pModel;
}

inline uBaseModel* uISC::getDrawTargetUnit0() {
    return this->mpDrawTargetUnit[0];
}

inline void uISC::setDrawTargetUnit0(uBaseModel* pModel) {
    this->mpDrawTargetUnit[0] = pModel;
}

inline uBaseModel* uISC::getDrawTargetUnit1() {
    return this->mpDrawTargetUnit[1];
}

inline void uISC::setDrawTargetUnit1(uBaseModel* pModel) {
    this->mpDrawTargetUnit[1] = pModel;
}

inline uBaseModel* uISC::getDrawTargetUnit2() {
    return this->mpDrawTargetUnit[2];
}

inline void uISC::setDrawTargetUnit2(uBaseModel* pModel) {
    this->mpDrawTargetUnit[2] = pModel;
}

inline uBaseModel* uISC::getDrawTargetUnit3() {
    return this->mpDrawTargetUnit[3];
}

inline void uISC::setDrawTargetUnit3(uBaseModel* pModel) {
    this->mpDrawTargetUnit[3] = pModel;
}

inline uBaseModel* uISC::getDrawTargetUnit4() {
    return this->mpDrawTargetUnit[4];
}

inline void uISC::setDrawTargetUnit4(uBaseModel* pModel) {
    this->mpDrawTargetUnit[4] = pModel;
}

inline void* uISC::ISC::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline u32 uISC::ISC::getClusterNum() {
    return 128;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

#include <string.h>
inline uISC::ISC::ISC() : IscID(0), joint(0), enableBack(false), cam(MtVector3(100.0f, 100.0f, 100.0f), MtMatrix::Identity) {
    // unproven
    memset(mClusterDisp, 0xFF, sizeof(mClusterDisp));
}

inline MtAllocator* uISC::ISC::getAllocator() {
    // unproven
    return ::MtMemoryAllocator::getAllocator(::uISC::ISC::DTI);
}

inline void uISC::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uISC::DTI)->memFree(p_addr);
}

inline void uISC::ISC::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uISC::ISC::DTI)->memFree(p_addr);
}

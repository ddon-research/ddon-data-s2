#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "cParticleGenerator.h"

// Forward declarations
class MtAllocator;
class MtColor;
class MtDTI;
class MtObject;
class MtRangeU16;
class MtRectF;
class MtVector3;
class cDraw;
class cParticle;
class cTrail;
namespace nPrim { struct Vertex; }
class uEffect;

// Declarations
class cParticleGeneratorTrail;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cParticleGeneratorTrail : public cParticleGenerator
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
    cParticleGeneratorTrail();
    virtual ~cParticleGeneratorTrail();
    virtual bool constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo);  // vtable slot 6
    virtual void initParam();  // vtable slot 8
    virtual bool allocMemory();  // vtable slot 15
    virtual void applyWorldOffset(const MtVector3& Offset);  // vtable slot 17
    virtual void updateConst();  // vtable slot 19
    virtual void draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);  // vtable slot 21
    void applyTrailTailOffset(const MtVector3& Offset);
protected:
    virtual bool initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param);  // vtable slot 23
    virtual bool moveParticleLoop();  // vtable slot 24
    bool moveParticleTrail(cParticle* pParticle);
    void initParticleTrailPos(cTrail* pTrail);
    bool moveParticleTrailPos(cTrail* pTrail);
    void calcParticleTrailOfs(cTrail* pTrail, bool UpdateOldFlag);
    void calcParticleTrailZigzag(cTrail* pTrail, const MtVector3& dir);
    void setTrailVertexColor(cTrail* pTrail, nPrim::Vertex* pVertex, const MtColor& Color, const MtRangeU16& FrameRange, u32 VertexNum, u32 DivNum);
    void setTrailVertexSize(cTrail* pTrail, nPrim::Vertex* pVertex, const MtRangeU16& FrameRange, u32 VertexNum, u32 DivNum);
    void setTrailVertexTexCoord(cTrail* pTrail, nPrim::Vertex* pVertex, const MtRectF& TexRect, u32 VertexNum);
    u32 extendTrailVertexTexCoordRepeat(nPrim::Vertex* pVertex, u32 VertexNum, u32 ExtNum);
    MtVector3* getTrailVertexBasePosition(cTrail* pTrail, nPrim::Vertex* pVertex, u32 DivNum);
    template <bool IS_ENABLE_CULLING, bool IS_ENABLE_DIVIDE, bool IS_ENABLE_EXTRACT> void drawParticleTrailLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    template <typename VERTICES, bool IS_ENABLE_DIVIDE, bool IS_ENABLE_EXTRACT> u32 setTrailVertexPosition(cTrail* pTrail, VERTICES* pVertex, u32 DivNum);
public:
    static MyDTI DTI;
};

inline void* cParticleGeneratorTrail::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void cParticleGeneratorTrail::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cParticleGeneratorTrail::DTI)->memFree(p_addr);
}

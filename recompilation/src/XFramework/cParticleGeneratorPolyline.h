#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "cParticleGenerator.h"
#include "sGpuParticle.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cDraw;
class cParticle;
class cPolyline;
namespace nPrim { struct Rect; }
namespace nPrim { struct Vertex; }
class uEffect;

// Declarations
class cParticleGeneratorLitePolyline;
class cParticleGeneratorPolyline;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cParticleGeneratorPolyline : public cParticleGenerator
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
    cParticleGeneratorPolyline();
    virtual ~cParticleGeneratorPolyline();
    virtual bool constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo);  // vtable slot 6
    virtual void initParam();  // vtable slot 8
    virtual bool allocMemory();  // vtable slot 15
    virtual void applyWorldOffset(const MtVector3& Offset);  // vtable slot 17
    virtual void updateConst();  // vtable slot 19
    virtual void update();  // vtable slot 20
    virtual void draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);  // vtable slot 21
protected:
    virtual bool initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param);  // vtable slot 23
    virtual bool moveParticleLoop();  // vtable slot 24
    bool moveParticlePolyline(cParticle* pParticle);
    void drawParticlePolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    void drawParticleRepeatPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    void drawParticleClothPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    void drawParticleClothRepeatPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    void drawParticleGpuPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    void drawParticleCullingPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    void drawParticleCullingRepeatPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    void drawParticleCullingClothPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    void drawParticleCullingClothRepeatPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    void drawParticleCullingGpuPolylineLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    bool setPolylineVertexParam(cPolyline* pPolyline, nPrim::Vertex* pVertex, nPrim::Rect& Rect, s32 Transparency);
    bool setPolylineVertexParamExt(cPolyline* pPolyline, nPrim::Vertex* pVertex, nPrim::Rect& Rect, s32 Transparency, u32 VertexNum);
    bool setPolylineVertexParam(cPolyline* pPolyline, sGpuParticle::Particle* pVertex, nPrim::Rect& Rect, s32 Transparency);
    bool setPolylineVertexParamExt(cPolyline* pPolyline, sGpuParticle::Particle* pVertex, nPrim::Rect& Rect, s32 Transparency, u32 VertexNum);
    bool setPolylineVertexParamRepeat(cPolyline* pPolyline, nPrim::Vertex* pVertex, s32 Transparency, u32 VertexNum);
public:
    static MyDTI DTI;
};

class cParticleGeneratorLitePolyline : public cParticleGeneratorPolyline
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
    cParticleGeneratorLitePolyline();
    virtual ~cParticleGeneratorLitePolyline();
    virtual bool constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo);  // vtable slot 6
    virtual void initParam();  // vtable slot 8
    virtual bool allocMemory();  // vtable slot 15
    virtual void draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);  // vtable slot 21
protected:
    virtual bool initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param);  // vtable slot 23
    virtual bool moveParticleLoop();  // vtable slot 24
private:
    bool moveParticleLitePolyline(cParticle* pParticle);
public:
    static MyDTI DTI;
};

inline void* cParticleGeneratorLitePolyline::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cParticleGeneratorPolyline::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void cParticleGeneratorLitePolyline::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cParticleGeneratorLitePolyline::DTI)->memFree(p_addr);
}

inline void cParticleGeneratorPolyline::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cParticleGeneratorPolyline::DTI)->memFree(p_addr);
}

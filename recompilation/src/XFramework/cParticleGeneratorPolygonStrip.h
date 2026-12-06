#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "cParticleGenerator.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtObject;
class MtVector3;
class cDraw;
class cParticle;
class cPolygonStrip;
class cPrim;
class cPrimDrawParam;
namespace nPrim { struct Material; }
namespace nPrim { struct TexCoord; }
namespace nPrim { struct Vertex; }
class uEffect;

// Declarations
class cParticleGeneratorPolygonStrip;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cParticleGeneratorPolygonStrip : public cParticleGenerator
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
    cParticleGeneratorPolygonStrip();
    virtual ~cParticleGeneratorPolygonStrip();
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
private:
    bool moveParticlePolygonStrip(cParticle* pParticle);
    void initPolygonStripPos(cPolygonStrip* pPolygonStrip);
    void movePolygonStripPos(cPolygonStrip* pPolygonStrip);
    void calcPolygonStripOldPos(cPolygonStrip* pPolygonStrip);
    void calcPolygonStripCurPos(cPolygonStrip* pPolygonStrip);
    void drawParticlePolygonStripLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    void drawParticleCullingPolygonStripLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    void drawPolygonStrip(cPrim* pPrim, cPolygonStrip* pPolygonStrip, u8* pDrawBuff, const cPrimDrawParam& DrawParam);
    void drawDividePolygonStrip(cPrim* pPrim, cPolygonStrip* pPolygonStrip, u8* pDrawBuff, const cPrimDrawParam& DrawParam);
    u32 calcPolygonStripPos(cPolygonStrip* pPolygonStrip, u8* pDrawBuff, const cPrimDrawParam& DrawParam);
    void drawDividePolygonStripPrim(cPrim* pPrim, nPrim::Vertex* pVertexBuff, const nPrim::Material& Material, s32 Zofs, s32 Depth, s32 Volume, bool NormalFlag, u32 LayerDivideNum);
    bool setPolygonStripVertexPattern(cPolygonStrip* pPolygonStrip, nPrim::TexCoord* pCoord);
    void interpolateVertexTexCoord(nPrim::Vertex* pVertex, nPrim::TexCoord* pCoord, f32 Rate0, f32 Rate1, bool PatRotFlag);
public:
    static MyDTI DTI;
};

inline void* cParticleGeneratorPolygonStrip::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void cParticleGeneratorPolygonStrip::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cParticleGeneratorPolygonStrip::DTI)->memFree(p_addr);
}

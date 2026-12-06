#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "cParticleGenerator.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtMatrix;
class MtObject;
class MtVector3;
class cDraw;
class cLightShaft;
class cParticle;
class cPrim;
class cPrimDrawParam;
namespace nPrim { struct Rect; }
class uEffect;
class uSynchroLightShaft;

// Declarations
class cParticleGeneratorLightShaft;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cParticleGeneratorLightShaft : public cParticleGenerator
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
    cParticleGeneratorLightShaft();
    virtual ~cParticleGeneratorLightShaft();
    virtual bool constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo);  // vtable slot 6
    virtual void initParam();  // vtable slot 8
    virtual void applyWorldOffset(const MtVector3& Offset);  // vtable slot 17
    virtual void updateConst();  // vtable slot 19
    virtual void update();  // vtable slot 20
    virtual void draw(cDraw* pDraw, s32 Transparency, u8*);  // vtable slot 21
protected:
    virtual bool initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param);  // vtable slot 23
    virtual bool moveParticleLoop();  // vtable slot 24
private:
    bool moveParticleLightShaft(cParticle* pParticle);
    void moveParticleLightShaftCullingLoop();
    uSynchroLightShaft* getSynchroLightShaft(cLightShaft* pLightShaft);
    void drawParticleLightShaftLoop(cDraw* pDraw, s32 Transparency);
    void drawParticleCullingLightShaftLoop(cDraw* pDraw, s32 Transparency);
    void drawLightShaft(cPrim* pPrim, cLightShaft* pLightShaft, const MtMatrix& Wmat, const nPrim::Rect& Rect, const cPrimDrawParam& DrawParam);
public:
    static MyDTI DTI;
};

inline void* cParticleGeneratorLightShaft::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void cParticleGeneratorLightShaft::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cParticleGeneratorLightShaft::DTI)->memFree(p_addr);
}

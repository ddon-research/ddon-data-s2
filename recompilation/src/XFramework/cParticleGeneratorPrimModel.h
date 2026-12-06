#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtDTI.h"
#include "cParticleGenerator.h"

// Forward declarations
class MtAllocator;
class MtDTI;
class MtEaseCurve;
class MtMatrix;
class MtObject;
class MtVector3;
class cDraw;
class cParticle;
class cPrim;
class cPrimDrawParam;
class cPrimModel;
namespace nPrim { struct TexCoord; }
namespace nPrim { struct Vertex; }
class uEffect;

// Declarations
class cParticleGeneratorPrimModel;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cParticleGeneratorPrimModel : public cParticleGenerator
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
    cParticleGeneratorPrimModel();
    virtual ~cParticleGeneratorPrimModel();
    virtual bool constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo);  // vtable slot 6
    virtual void initParam();  // vtable slot 8
    virtual bool allocMemory();  // vtable slot 15
    virtual void applyWorldOffset(const MtVector3& Offset);  // vtable slot 17
    virtual void updateConst();  // vtable slot 19
    virtual void draw(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);  // vtable slot 21
protected:
    virtual bool initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param);  // vtable slot 23
    virtual bool moveParticleLoop();  // vtable slot 24
private:
    bool moveParticlePrimModel(cParticle* pParticle);
    void moveParticlePrimModelCullingLoop();
    void drawParticlePrimModelRingLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    void drawParticlePrimModelTexRingLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    void drawParticlePrimModelSphereLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    void drawParticlePrimModelTexSphereLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    void drawParticlePrimModelTexSphereXZLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    void drawParticlePrimModelGridLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    void drawParticlePrimModelTexGridLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    void drawParticleCullingPrimModelRingLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    void drawParticleCullingPrimModelTexRingLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    void drawParticleCullingPrimModelSphereLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    void drawParticleCullingPrimModelTexSphereLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    void drawParticleCullingPrimModelTexSphereXZLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    void drawParticleCullingPrimModelGridLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    void drawParticleCullingPrimModelTexGridLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    void drawPrimModelRing(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam);
    void drawPrimModelRingAttenuate(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam, const MtVector3& CameraPos);
    void drawPrimModelTexRing(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam);
    void drawPrimModelTexRingAttenuate(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam, const MtVector3& CameraPos);
    void drawPrimModelSphere(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam);
    void drawPrimModelSphereAttenuate(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam, const MtVector3& CameraPos);
    void drawPrimModelTexSphere(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam);
    void drawPrimModelTexSphereAttenuate(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam, const MtVector3& CameraPos);
    void drawPrimModelTexSphereXZ(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam);
    void drawPrimModelTexSphereXZAttenuate(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam, const MtVector3& CameraPos);
    void drawPrimModelGrid(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam);
    void drawPrimModelTexGrid(cPrim* pPrim, cPrimModel* pPrimModel, MtVector3* pVecArray, const MtMatrix& Wmat, const cPrimDrawParam& DrawParam);
    bool setPrimModelVertexPattern(cPrimModel* pPrimModel, nPrim::TexCoord* pCoord);
    void interpolateVertexHoriPos(nPrim::Vertex* pVertex, MtVector3* pOfs, s32 No, f32 DivCoef);
    void interpolateVertexHoriPosAlpha(nPrim::Vertex* pVertex, MtVector3* pOfs, s32* pAlphaRate, s32 No, f32 DivCoef);
    void interpolateVertexTexCoordRot(nPrim::Vertex* pVertex, nPrim::TexCoord* pCoord, s32 No, f32 DivCoef, bool PatRotFlag);
    void interpolateVertexTexCoordHori(nPrim::Vertex* pVertex, nPrim::TexCoord* pCoord, s32 No, f32 DivCoef, bool PatRotFlag);
    s32 calcNormAttenuateRate(f32 AttenuateAngleStart, f32 AttenuateAngleEnd, const MtEaseCurve& AttenuateCurve, const MtVector3& CameraDir, const MtVector3& Norm, u32 AttenuateFlag);
    u32 calcRotDegree(s32 Ctr, s32 Start, s32 Ofs, s32 DivNum);
private:
    u32 mPrimModelType : 8;  // offset: 0x228
    u32 mProjectionType : 8;  // offset: 0x228
    u32 mGeneratorPrimModel0802 : 8;  // offset: 0x228
    u32 mGeneratorPrimModel0803 : 8;  // offset: 0x22c
public:
    static MyDTI DTI;
};

inline void* cParticleGeneratorPrimModel::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void cParticleGeneratorPrimModel::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cParticleGeneratorPrimModel::DTI)->memFree(p_addr);
}

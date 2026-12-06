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
class uEffect;

// Declarations
class cParticleGeneratorBillboard;
class cParticleGeneratorBillboardStrip;
class cParticleGeneratorLiteBillboard;
class cParticleGeneratorSizeBillboard;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u8 = unsigned char;

class cParticleGeneratorBillboard : public cParticleGenerator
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
    cParticleGeneratorBillboard();
    virtual ~cParticleGeneratorBillboard();
    virtual bool constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo);  // vtable slot 6
    virtual void initParam();  // vtable slot 8
    virtual bool allocMemory();  // vtable slot 15
    virtual void updateWorldMatrix();  // vtable slot 16
    virtual void applyWorldOffset(const MtVector3& Offset);  // vtable slot 17
    virtual void draw(cDraw* pDraw, s32 Transparency, u8*);  // vtable slot 21
protected:
    virtual bool initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param);  // vtable slot 23
    virtual bool moveParticleLoop();  // vtable slot 24
    void setShadeLightBuff(u32 BuffSize, u32 BuffOffset);
    void initShadeLight();
    void updateShadeLight();
private:
    bool moveParticleBillboard(cParticle* pParticle);
    void drawParticleBillboardLoop(cDraw* pDraw, s32 Transparency);
    void drawParticleGpuBillboardLoop(cDraw* pDraw, s32 Transparency);
    void drawParticleCullingBillboardLoop(cDraw* pDraw, s32 Transparency);
    void drawParticleCullingGpuBillboardLoop(cDraw* pDraw, s32 Transparency);
public:
    static MyDTI DTI;
};

class cParticleGeneratorBillboardStrip : public cParticleGeneratorBillboard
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
    cParticleGeneratorBillboardStrip();
    virtual ~cParticleGeneratorBillboardStrip();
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
    bool moveParticleBillboardStrip(cParticle* pParticle);
    void drawParticleBillboardStripLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
    void drawParticleCullingBillboardStripLoop(cDraw* pDraw, s32 Transparency, u8* pDrawBuff);
public:
    static MyDTI DTI;
};

class cParticleGeneratorLiteBillboard : public cParticleGenerator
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
    cParticleGeneratorLiteBillboard();
    virtual ~cParticleGeneratorLiteBillboard();
    virtual bool constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo);  // vtable slot 6
    virtual void initParam();  // vtable slot 8
    virtual void applyWorldOffset(const MtVector3& Offset);  // vtable slot 17
    virtual void draw(cDraw* pDraw, s32 Transparency, u8*);  // vtable slot 21
protected:
    virtual bool initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param);  // vtable slot 23
    virtual bool moveParticleLoop();  // vtable slot 24
private:
    bool moveParticleLiteBillboard(cParticle* pParticle);
public:
    static MyDTI DTI;
};

class cParticleGeneratorSizeBillboard : public cParticleGeneratorBillboard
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
    cParticleGeneratorSizeBillboard();
    virtual ~cParticleGeneratorSizeBillboard();
    virtual bool constructParam(uEffect* pOwner, u32 ListNo, u32 ManagerNo);  // vtable slot 6
    virtual void initParam();  // vtable slot 8
    virtual bool allocMemory();  // vtable slot 15
    virtual void draw(cDraw* pDraw, s32 Transparency, u8*);  // vtable slot 21
protected:
    virtual bool initParticle(cParticle* pParticle, cParticleGenerator::ParticleParam& Param);  // vtable slot 23
    virtual bool moveParticleLoop();  // vtable slot 24
private:
    bool moveParticleSizeBillboard(cParticle* pParticle);
    void drawParticleSizeBillboardLoop(cDraw* pDraw, s32 Transparency);
    void drawParticleCullingSizeBillboardLoop(cDraw* pDraw, s32 Transparency);
public:
    static MyDTI DTI;
};

inline void* cParticleGeneratorBillboard::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cParticleGeneratorBillboardStrip::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cParticleGeneratorLiteBillboard::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline void* cParticleGeneratorSizeBillboard::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void cParticleGeneratorBillboard::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cParticleGeneratorBillboard::DTI)->memFree(p_addr);
}

inline void cParticleGeneratorBillboardStrip::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cParticleGeneratorBillboardStrip::DTI)->memFree(p_addr);
}

inline void cParticleGeneratorLiteBillboard::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cParticleGeneratorLiteBillboard::DTI)->memFree(p_addr);
}

inline void cParticleGeneratorSizeBillboard::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cParticleGeneratorSizeBillboard::DTI)->memFree(p_addr);
}

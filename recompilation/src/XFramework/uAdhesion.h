#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "cUnit.h"

// Forward declarations
class MtAllocator;
class MtColor;
class MtDTI;
struct MtFloat2;
struct MtFloat3;
class MtMatrix;
class MtObject;
class MtProperty;
class MtPropertyList;
class MtUI;
class MtVector3;
class MtVector4;
class cDraw;
class rTexture;
class uSynchroAdhesion;

// Declarations
class uAdhesion;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u32 = unsigned int;
using u64 = __uint64_t;

class uAdhesion : public cUnit
{
    friend class uSynchroAdhesion;
public:
    class MyDTI;
    struct ADHESION_INFO;
    struct ADHESION_NODE;
    struct ADHESION_OPTIMIZED_TRIANGLE_INFO;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct ADHESION_INFO
    {
    public:
        MtMatrix projection;  // offset: 0x0
        MtVector3 dir;  // offset: 0x40
        MtVector3 tangent;  // offset: 0x50
        rTexture* texture;  // offset: 0x60
        rTexture* ntexture;  // offset: 0x68
        rTexture* mtexture;  // offset: 0x70
        MtColor col;  // offset: 0x78
        MtFloat2 uv_lt;  // offset: 0x7c
        MtFloat2 uv_rb;  // offset: 0x84
        f32 envmap_intensity;  // offset: 0x8c
        u32 specular_pow;  // offset: 0x90
        f32 fresnel_scale;  // offset: 0x94
        f32 fresnel_bias;  // offset: 0x98
        f32 fresnel_exponent;  // offset: 0x9c
        u32 light_group;  // offset: 0xa0
        u32 sbc_handle;  // offset: 0xa4
        u32 parts_id;  // offset: 0xa8
        u32 envmap_factor : 4;  // offset: 0xac
        u32 uvclamp : 1;  // offset: 0xac
        u32 binormal_flag : 1;  // offset: 0xac
        u32 tangent_flag : 1;  // offset: 0xac
        u32 padding01a0 : 1;  // offset: 0xac
        u32 prim_volume : 8;  // offset: 0xac
        u32 prim_intensity : 16;  // offset: 0xac
        s32 prim_zofs;  // offset: 0xb0
        u64 prim_material;  // offset: 0xb8
        MtVector4 uvclamp_range;  // offset: 0xc0
    };
public:
    struct ADHESION_NODE
    {
    public:
        uAdhesion::ADHESION_NODE* previous;  // offset: 0x0
        uAdhesion::ADHESION_NODE* next;  // offset: 0x8
        uAdhesion::ADHESION_INFO* adhesion_info;  // offset: 0x10
        MtVector3 vertices[3];  // offset: 0x20
        MtFloat3 normal;  // offset: 0x50
        MtFloat3 tangent;  // offset: 0x5c
    };
public:
    struct ADHESION_OPTIMIZED_TRIANGLE_INFO
    {
    public:
        MtFloat3 vertex;  // offset: 0x0
        u32 right_forward_vertex_cnt;  // offset: 0xc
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
    uAdhesion();
    virtual ~uAdhesion();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    virtual void draw(cDraw* pdraw);  // vtable slot 12
    void setLevelCorrection(bool Flag);
    void setLevelCorrection(s32 Attenuation, f32 LevelMin, f32 LevelMax, const MtFloat3& Color);
protected:
    void drawTriangleProjection(cDraw* pdraw, s32 Transparency);
    bool isDrawTriangleProjection();
private:
    void initialize();
    void freeMemory();
    void pushAdhesionInfo(ADHESION_INFO* ai);
    ADHESION_INFO* popAdhesionInfo();
    void removeAdhesionNode(ADHESION_NODE* ai_node);
    ADHESION_NODE* findAdhesionNodeWithInfo(const ADHESION_INFO* ai, ADHESION_NODE* start_node) const;
    ADHESION_NODE* findAdhesionNodeWithTexture(const rTexture* tex, ADHESION_NODE* start_node) const;
public:
    bool setAdhesionNumber(u32 ai_num, u32 at_num);
    u32 addAdhesionInfo();
    u32 addAdhesionTriangle(u32 info_id);
    bool addAdhesionOptimizedTriangle(u32 info_id, const MtMatrix& view_proj, const MtVector3* vertices, const MtVector3& normal, f32 bias);
    void setAdhesionTriangleVertices(u32 triangle_id, const MtVector3* vertices, const MtVector3& normal, const MtVector3& tangent, f32 bias);
    void setAdhesionProjection(u32 id, const MtVector3& eye, const MtVector3& at, const MtVector3& up, const MtMatrix& proj);
    void setAdhesionProjection(u32 id, const MtMatrix& view_proj, const MtVector3& dir);
    void setAdhesionUVRect(u32 id, const MtFloat2& lt, const MtFloat2& rb);
    void setAdhesionTexture(u32 id, rTexture* tex, rTexture* ntex, rTexture* mtex);
    void setAdhesionColor(u32 id, const MtColor& col);
    void setAdhesionNormal(u32 id, u32 binormal_flag, u32 tangent_flag);
    void setAdhesionSpecular(u32 id, f32 i, u32 ef, f32 p, f32 fresnel_scale, f32 fresnel_bias, f32 fresnel_exponent);
    void setAdhesionParallax(u32 id, u32 scale);
    void setAdhesionAlphaBlur(u32 id, u32 volume);
    void setAdhesionPrimMaterial(u32 id, u64 material);
    void setAdhesionPrimIntensity(u32 id, u32 intensity);
    void setAdhesionPrimVolume(u32 id, u32 volume);
    void setAdhesionPrimZofs(u32 id, s32 zofs);
    void setAdhesionPrimUVClamp(u32 id, const MtVector4& range);
    void setAdhesionLightGroup(u32 id, u32 light_group);
    void setAdhesionCollision(u32 id, u32 sbc_handle, u32 parts_id);
    void removeAdhesion(u32 id);
    void removeAdhesionTriangle(u32 id);
    void removeAdhesionTriangleWithInfo(u32 info_id);
    void removeAllAdhesion();
    void removeAllAdhesionTriangle();
    MtVector3 computeActualPositionWithRotation(const MtVector4& dest_eq, const MtVector4& src_eq, const MtVector3& src_position);
    void setLightGroup(u32 g);
    u32 getLightGroup() const;
    u32 getAdhesionNumber() const;
    u32 getAdhesionTriangleNumber() const;
private:
    void* memAlloc(u32 sz);
    void memFree(void* p_addr);
    template <typename T> void pushAdhesionNode(T* * & stack_ptr, T* node);
    template <typename T> T* popAdhesionNode(T* * & stack_ptr);
    template <typename T> void removeAdhesionWithInfo(T* * & stack_ptr, u32 info_id, T* start);
private:
    ADHESION_INFO* mpAdhesionInfoArray;  // offset: 0x48
    ADHESION_INFO* * mpAdhesionInfoStack;  // offset: 0x50
    ADHESION_INFO* * mpAdhesionInfoStackPtr;  // offset: 0x58
    ADHESION_NODE* mpAdhesionTriangleNodeArray;  // offset: 0x60
    ADHESION_NODE* * mpAdhesionTriangleStack;  // offset: 0x68
    ADHESION_NODE* * mpAdhesionTriangleStackPtr;  // offset: 0x70
    ADHESION_NODE* mpAdhesionTriangleList;  // offset: 0x78
    u32 mAdhesionNumber;  // offset: 0x80
    u32 mAdhesionTriangleNumber;  // offset: 0x84
    u32 mLightGroup;  // offset: 0x88
    bool mLevelCorrectionFlag;  // offset: 0x8c
    s32 mLevelCorrectionAttenuation;  // offset: 0x90
    f32 mLevelCorrectionLevelMin;  // offset: 0x94
    f32 mLevelCorrectionLevelMax;  // offset: 0x98
    MtFloat3 mLevelCorrectionColor;  // offset: 0x9c
public:
    static MyDTI DTI;
};

inline void* uAdhesion::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"

inline void* uAdhesion::memAlloc(u32 sz) {
    // unproven
    return MtMemoryAllocator::getAllocator(uAdhesion::DTI)->memAlloc(sz, 16);
}

inline void uAdhesion::memFree(void* p_addr) {
    // unproven
    MtMemoryAllocator::getAllocator(uAdhesion::DTI)->memFree(p_addr);
}

inline void* uAdhesion::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::uAdhesion::DTI)->memAlloc(sz, align, ::uAdhesion::DTI.::MtDTI::mID);
}

inline void uAdhesion::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::uAdhesion::DTI)->memFree(p_addr);
}

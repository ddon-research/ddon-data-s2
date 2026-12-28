#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "../MT/MtColor.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMath.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "nDraw.h"

// Forward declarations
class MtAABB;
class MtAllocator;
class MtColor;
class MtColorF;
class MtDTI;
struct MtFloat3;
class MtMatrix;
class MtOBB;
class MtPoint;
class MtProperty;
class MtPropertyList;
class MtRect;
class MtSize;
class MtSphere;
class MtUI;
class MtVector3;
class MtVector4;
class cBakeModelEx;
class cConeVolume;
class cInstancingCulling;
class cLightVolumePolyhedron;
class cParticleNodeInfinite;
class cPrim;
class cSphereVolume;
class cSwingModel;
namespace nDraw { class BlendState; }
namespace nDraw { class CommandCache; }
namespace nDraw { class ConstantTable; }
namespace nDraw { class DDMrlStdEstScrWater; }
namespace nDraw { class DepthStencilState; }
namespace nDraw { class DepthStencilView; }
namespace nDraw { class IndexBuffer; }
namespace nDraw { class Material; }
namespace nDraw { class MaterialNull; }
namespace nDraw { class MaterialSSS; }
namespace nDraw { class MaterialStd; }
namespace nDraw { struct OBJECT; }
namespace nDraw { struct OBJECT_INFO; }
namespace nDraw { class Query; }
namespace nDraw { class RasterizerState; }
namespace nDraw { class RenderTargetView; }
namespace nDraw { struct SHADER; }
namespace nDraw { struct SHADER_STATE; }
namespace nDraw { class Scene; }
namespace nDraw { struct TECHNIQUE; }
namespace nDraw { class Texture; }
namespace nDraw { class VertexBuffer; }
namespace nGUI { class Draw; }
namespace nGraphComponent { class Filter; }
class sBrowser;
class sCamera;
class sGpuParticle;
class sPrimitive;
class sRender;
class sScene;
class sShadow;
class sUnit;
class uBaseModel;
class uBloomFilter;
class uColorCorrectFilter;
class uDDOModel;
class uEffect;
class uEffect2D;
class uEnvMap;
class uFilter;
class uFog;
class uGrass;
class uGrass2;
class uGrassReceiver;
class uLightShaft;
class uMirror;
class uModel;
class uMultiBlurFilter;
class uMultiColorCorrectFilter;
class uPointShadow;
class uProjectionEffect;
class uProjectionShadow;
class uProjectionTexture;
class uRadialBlurFilter;
class uReflectionMap;
class uReflectiveShadowMap;
class uScrBaseModel;
class uScrModel;
class uShadow;
class uSimSoftBody;
class uSky;
class uSkyWaterModel;
class uSpotShadow;
class uStableShadow;
class uSynchroAdhesion;
class uSynchroModel;
class uTangentBlurFilter;
class uToneMapControl;
class uWater;

// Declarations
class cDraw;

// Type aliases from DWARF
using MT_CHAR = char;
using MT_CTSTR = const MT_CHAR*;
using u32 = unsigned int;
using SO_HANDLE = u32;
using _Sizet = long unsigned int;
using __uint64_t = long unsigned int;
using __uintptr_t = __uint64_t;
using f32 = float;
using s32 = int;
using size_t = _Sizet;
using u16 = unsigned short;
using u8 = unsigned char;
using uintptr = __uintptr_t;

class cDraw : public MtObject
{
    friend class cBakeModelEx;
    friend class cConeVolume;
    friend class cInstancingCulling;
    friend class cLightVolumePolyhedron;
    friend class cParticleNodeInfinite;
    friend class cPrim;
    friend class cSphereVolume;
    friend class cSwingModel;
    friend class nDraw::DDMrlStdEstScrWater;
    friend class nDraw::Material;
    friend class nDraw::MaterialNull;
    friend class nDraw::MaterialSSS;
    friend class nDraw::MaterialStd;
    friend class nGUI::Draw;
    friend class nGraphComponent::Filter;
    friend class sBrowser;
    friend class sCamera;
    friend class sGpuParticle;
    friend class sPrimitive;
    friend class sRender;
    friend class sScene;
    friend class sShadow;
    friend class sUnit;
    friend class uBaseModel;
    friend class uBloomFilter;
    friend class uColorCorrectFilter;
    friend class uDDOModel;
    friend class uEffect;
    friend class uEffect2D;
    friend class uEnvMap;
    friend class uFilter;
    friend class uFog;
    friend class uGrass;
    friend class uGrass2;
    friend class uGrassReceiver;
    friend class uLightShaft;
    friend class uMirror;
    friend class uModel;
    friend class uMultiBlurFilter;
    friend class uMultiColorCorrectFilter;
    friend class uPointShadow;
    friend class uProjectionEffect;
    friend class uProjectionShadow;
    friend class uProjectionTexture;
    friend class uRadialBlurFilter;
    friend class uReflectionMap;
    friend class uReflectiveShadowMap;
    friend class uScrBaseModel;
    friend class uScrModel;
    friend class uShadow;
    friend class uSimSoftBody;
    friend class uSky;
    friend class uSkyWaterModel;
    friend class uSpotShadow;
    friend class uStableShadow;
    friend class uSynchroAdhesion;
    friend class uSynchroModel;
    friend class uTangentBlurFilter;
    friend class uToneMapControl;
    friend class uWater;
public:
    enum ENTRY_STATE
    {
        ES_CONSTANT_SET = 2,
        ES_IMMEDIATE_SET = 4,
        ES_DRAW = 8,
        ES_DRAW_CANCEL = 16,
        ES_MATERIAL = 32,
        ES_MATERIAL_CANCEL = 64,
        ES_MATERIAL_MULTIPASS = 128,
        ES_COMMAND_CACHE = 256,
        ES_STATE_DISABLE = 30,
    };
public:
    class MyDTI;
    struct TAG;
    struct CMD;
    struct GEOM_STATE;
    struct CONTEXT;
    struct TARGET_STATE;
    struct VIEWPORT;
    struct DRAW_STATE;
    struct SHADER_STATE;
    struct MISC_STATE;
    struct BRANCH_STATE;
    struct CMD_BRANCH;
    struct STATE_CUE;
    struct SORT_WORK;
    struct MARGE_WORK;
    struct CMD_QUERY;
    struct CMD_DRAW_BASE;
    struct CMD_NOP;
    struct CMD_RESOLVE;
    struct CMD_DRAW;
    struct CMD_CLEAR;
    struct CMD_DRAW_INDEXED;
    struct CMD_MARKER;
    struct CMD_DRAW_INDEXED_INSTANCED;
    struct CMD_DRAW_INSTANCED;
public:
    class MyDTI : public MtDTI
    {
    public:
        MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr);
        virtual MtObject* newInstance() const;  // vtable slot 2
    };
public:
    struct TAG
    {
    public:
        union
        {
        public:
            struct
            {
            public:
                u32 pri : 27;  // offset: 0x0
                u32 pass : 5;  // offset: 0x0
            };  // offset: 0x0
            u32 cmdpri;  // offset: 0x0
        };  // offset: 0x0
        cDraw::CMD* pcmd;  // offset: 0x8
    };
public:
    struct CMD
    {
    public:
        enum TYPE
        {
            T_DRAW = 0,
            T_DRAW_INDEXED = 1,
            T_DRAW_INSTANCED = 2,
            T_DRAW_INDEXED_INSTANCED = 3,
            T_CLEAR = 4,
            T_RESOLVE = 5,
            T_BRANCH = 6,
            T_QUERY = 7,
            T_MARKER = 8,
            T_SYNC = 9,
            T_NOP = 10,
            T_FLUSH = 11,
            T_DRAW_INDEXED_TESSELLATE = 12,
            T_CALLBACK = 13,
        };
    public:
        u32 cache_no : 15;  // offset: 0x0
        u32 draw_cancel : 1;  // offset: 0x0
        u32 type : 4;  // offset: 0x0
        u32 statept : 12;  // offset: 0x0
    };
public:
    struct GEOM_STATE
    {
    public:
        nDraw::VertexBuffer* pvbuf[4];  // offset: 0x0
        u8 stride[4];  // offset: 0x20
        u32 offset[4];  // offset: 0x24
        bool instance[4];  // offset: 0x34
        nDraw::IndexBuffer* pibuf;  // offset: 0x38
        u32 modified;  // offset: 0x40
    };
public:
    struct VIEWPORT
    {
    public:
        MtRect r[4];  // offset: 0x0
        u32 count;  // offset: 0x40
        static const u32 MAX_COUNT = 4;
    };
public:
    struct DRAW_STATE
    {
    public:
        MtColor blendfactor;  // offset: 0x0
        u32 stencilref : 8;  // offset: 0x4
        u32 clockwise : 1;  // offset: 0x4
        u32 scull : 2;  // offset: 0x4
        u32 dbtest : 1;  // offset: 0x4
        u32 modified : 20;  // offset: 0x4
        nDraw::BlendState* pbstate;  // offset: 0x8
        nDraw::DepthStencilState* pdstate;  // offset: 0x10
        nDraw::RasterizerState* prstate;  // offset: 0x18
    };
public:
    struct SHADER_STATE
    {
    public:
        u32 modified : 1;  // offset: 0x0
        u32 modifiedcrc : 1;  // offset: 0x0
        u32 atc : 1;  // offset: 0x0
        u32 atest_func : 8;  // offset: 0x0
        u32 atest_ref : 8;  // offset: 0x0
        u32 atest_rop : 1;  // offset: 0x0
        u32 atest_enable : 1;  // offset: 0x0
        u32 topology : 8;  // offset: 0x0
        u32 padd : 3;  // offset: 0x0
        u32 tech_index : 16;  // offset: 0x4
        u32 tech_pass : 16;  // offset: 0x4
        const nDraw::SHADER* pshader;  // offset: 0x8
        void* resources[1];  // offset: 0x10
    };
public:
    struct MISC_STATE
    {
    public:
        MtFloat3 lod_base_pos;  // offset: 0x0
        u32 occ_no : 7;  // offset: 0xc
        u32 occ_autoupdate : 1;  // offset: 0xc
        u32 auto_zpass : 1;  // offset: 0xc
        u32 disable_gbuffer : 1;  // offset: 0xc
        u32 disable_stretch : 1;  // offset: 0xc
        u32 limit_detect : 1;  // offset: 0xc
        u32 shader_faild : 1;  // offset: 0xc
        u32 reserved : 20;  // offset: 0x10
    };
public:
    struct BRANCH_STATE
    {
    public:
        MT_CTSTR name;  // offset: 0x0
        u32 tag_pt;  // offset: 0x8
    };
public:
    struct CMD_BRANCH : public cDraw::CMD
    {
    public:
        MT_CTSTR name;  // offset: 0x8
        cDraw::TAG* tags;  // offset: 0x10
        u32 tag_num;  // offset: 0x18
    };
public:
    struct STATE_CUE
    {
    public:
        u32 index : 31;  // offset: 0x0
        u32 layout : 1;  // offset: 0x0
        nDraw::SHADER_STATE state;  // offset: 0x8
    };
public:
    struct SORT_WORK
    {
    public:
        cDraw::TAG* tags;  // offset: 0x0
        u32 tag_num;  // offset: 0x8
        cDraw::TAG* dtags;  // offset: 0x10
    };
public:
    struct MARGE_WORK
    {
    public:
        cDraw::SORT_WORK* sorts;  // offset: 0x0
        u32 sort_num;  // offset: 0x8
        cDraw::TAG* dtags;  // offset: 0x10
    };
public:
    struct CMD_QUERY : public cDraw::CMD
    {
    public:
        enum MODE
        {
            MODE_BEGIN = 0,
            MODE_END = 1,
        };
    public:
        u32 mode;  // offset: 0x4
        nDraw::Query* pquery;  // offset: 0x8
    };
public:
    struct CMD_DRAW_BASE : public cDraw::CMD
    {
    public:
        cDraw::TARGET_STATE* ptstate;  // offset: 0x8
        cDraw::DRAW_STATE* pdstate;  // offset: 0x10
        cDraw::SHADER_STATE* psstate;  // offset: 0x18
        cDraw::GEOM_STATE* pgstate;  // offset: 0x20
    };
public:
    struct CMD_NOP : public cDraw::CMD
    {
    };
public:
    struct CMD_RESOLVE : public cDraw::CMD
    {
    public:
        nDraw::Texture* ptarget;  // offset: 0x8
        u32 subresource;  // offset: 0x10
        u32 flags;  // offset: 0x14
        MtRect src;  // offset: 0x18
        MtPoint dest;  // offset: 0x28
        cDraw::CMD_DRAW* pdraw;  // offset: 0x30
    };
public:
    struct CMD_DRAW : public cDraw::CMD_DRAW_BASE
    {
    public:
        u32 vertex_count;  // offset: 0x28
        u32 vertex_start;  // offset: 0x2c
    };
public:
    struct CMD_CLEAR : public cDraw::CMD
    {
    public:
        u32 flags;  // offset: 0x4
        f32 depth;  // offset: 0x8
        u32 stencil;  // offset: 0xc
        f32 color[4];  // offset: 0x10
        cDraw::CMD_DRAW* pdraw;  // offset: 0x20
    };
public:
    struct CMD_DRAW_INDEXED : public cDraw::CMD_DRAW_BASE
    {
    public:
        u32 index_count;  // offset: 0x28
        u32 index_start;  // offset: 0x2c
        u32 index_offset;  // offset: 0x30
    };
public:
    struct CMD_MARKER : public cDraw::CMD
    {
    public:
        u32 mark_type;  // offset: 0x4
        MT_CTSTR marker;  // offset: 0x8
        MtColor color;  // offset: 0x10
    };
public:
    struct CMD_DRAW_INDEXED_INSTANCED : public cDraw::CMD_DRAW_BASE
    {
    public:
        u32 index_count;  // offset: 0x28
        u32 index_start;  // offset: 0x2c
        u32 index_offset;  // offset: 0x30
        u32 instance_count;  // offset: 0x34
        u32 instance_start;  // offset: 0x38
    };
public:
    struct CMD_DRAW_INSTANCED : public cDraw::CMD_DRAW_BASE
    {
    public:
        u32 vertex_count;  // offset: 0x28
        u32 vertex_start;  // offset: 0x2c
        u32 instance_count;  // offset: 0x30
        u32 instance_start;  // offset: 0x34
    };
public:
    struct TARGET_STATE
    {
    public:
        nDraw::RenderTargetView* ptargets[4];  // offset: 0x0
        nDraw::DepthStencilView* pdepthstencil;  // offset: 0x20
        u32 num : 3;  // offset: 0x28
        u32 modified : 1;  // offset: 0x28
        u32 rtflags : 12;  // offset: 0x28
        u32 reserved : 16;  // offset: 0x28
        cDraw::VIEWPORT viewport;  // offset: 0x2c
        MtRect rviewport;  // offset: 0x70
        MtRect scissor;  // offset: 0x80
        MtRect rscissor;  // offset: 0x90
        u32 target_width : 16;  // offset: 0xa0
        u32 target_height : 16;  // offset: 0xa0
    };
public:
    struct CONTEXT
    {
    public:
        cDraw::TARGET_STATE tstate;  // offset: 0x0
        cDraw::DRAW_STATE dstate;  // offset: 0xa8
        cDraw::GEOM_STATE gstate;  // offset: 0xc8
        cDraw::SHADER_STATE sstate;  // offset: 0x110
        u32 pass : 5;  // offset: 0x128
        u32 priority : 27;  // offset: 0x128
        u32 view : 8;  // offset: 0x12c
        u32 techpass : 8;  // offset: 0x12c
        u32 drawmode : 16;  // offset: 0x12c
        u32 drawmask_and : 16;  // offset: 0x130
        u32 drawmask_equal : 16;  // offset: 0x130
        u32 encode_targets;  // offset: 0x134
        u32 convert_type;  // offset: 0x138
        u32 override_pass : 5;  // offset: 0x13c
        u32 pri_ofs : 27;  // offset: 0x13c
        f32 transparency;  // offset: 0x140
        uintptr cacheId;  // offset: 0x148
        bool limit_enable;  // offset: 0x150
        u32 limit_begin;  // offset: 0x154
        u32 limit_end;  // offset: 0x158
        cDraw::MISC_STATE mstate;  // offset: 0x15c
        cDraw::DRAW_STATE* pdstate;  // offset: 0x170
        cDraw::SHADER_STATE* psstate;  // offset: 0x178
        cDraw::GEOM_STATE* pgstate;  // offset: 0x180
        cDraw::TARGET_STATE* ptstate;  // offset: 0x188
        cDraw::SHADER_STATE* pzsstate;  // offset: 0x190
        cDraw::TARGET_STATE* pztstate;  // offset: 0x198
        cDraw::DRAW_STATE* pzdstate;  // offset: 0x1a0
        cDraw::SHADER_STATE* pbf_zsstate;  // offset: 0x1a8
        cDraw::TARGET_STATE* pbf_ztstate;  // offset: 0x1b0
        cDraw::DRAW_STATE* pbf_zdstate;  // offset: 0x1b8
        SO_HANDLE layouts[4];  // offset: 0x1c0
        SO_HANDLE technique;  // offset: 0x1d0
        SO_HANDLE dmytechnique;  // offset: 0x1d4
        nDraw::Scene* pscene;  // offset: 0x1d8
        nDraw::RenderTargetView* pztarget;  // offset: 0x1e0
        nDraw::DepthStencilView* pzdepthstencil;  // offset: 0x1e8
        void* pglobalcb[6];  // offset: 0x1f0
        nDraw::SHADER_STATE states[4096];  // offset: 0x220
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
    cDraw();
    virtual void createProperty(MtPropertyList& s);  // vtable slot 4
    virtual MtUI* createUI(MtProperty& prop);  // vtable slot 2
    void scatterCommand(cDraw* subdraw, u32 num);
    void gatherCommand(cDraw* subdraw, u32 num);
    void setScene(nDraw::Scene* pscene);
    void beginScene(nDraw::Scene* pscene, nDraw::DRAW_MODE mode, MT_CTSTR name);
    void endScene();
    void beginBranch(nDraw::DRAW_MODE drawmode, MT_CTSTR name);
    void endBranch();
    void beginMaterial(nDraw::Material* pm);
    void endMaterial();
    void beginCommandCache();
    nDraw::CommandCache* endCommandCache(u32& dst_cachenum);
    void pushContext(bool allstates);
    void popContext(bool allstates);
    void initContext();
    void setDrawPass(nDraw::PASS_TYPE pass, bool force);
    void setDrawMode(nDraw::DRAW_MODE mode);
    void setDrawModeCullMask(u32 andMask, u32 equalMask);
    void setOverrideDrawPass(nDraw::PASS_TYPE pass);
    void setDrawPriority(u32 pri);
    void setDrawPriorityOffset(u32 ofs);
    void setDrawView(nDraw::DRAW_VIEW view);
    void setRenderTarget(nDraw::RenderTargetView* ptarget, nDraw::DepthStencilView* pds, u32 rtflags, u32 offset);
    void setRenderTargets(u32 num, nDraw::RenderTargetView* * ptargets, nDraw::DepthStencilView* pds, u32 rtflags, u32 offset);
    void setViewport(const MtRect& viewport);
    void setViewports(u32 count, const MtRect* viewports);
    void setScissorRect(const MtRect& rect);
    void setConstantBuffer(SO_HANDLE handle, const nDraw::ConstantTable* pct, u32 block_num);
    nDraw::ConstantTable* beginConstantBuffer(SO_HANDLE handle, bool initialize);
    void endConstantBuffer(SO_HANDLE handle);
    nDraw::ConstantTable* newConstantBuffer(SO_HANDLE handle);
    nDraw::ConstantTable* duplicateConstantBuffer(SO_HANDLE handle);
    void setFunction(SO_HANDLE handle, SO_HANDLE function_handle);
    void setSamplerState(SO_HANDLE handle, SO_HANDLE sampler_handle);
    void setTexture(SO_HANDLE handle, nDraw::Texture* ptex);
    void setBlendState(SO_HANDLE handle, MtColor blendfactor);
    void setBlendState(nDraw::BlendState* pbs, MtColor blendfactor);
    void setDepthStencilState(SO_HANDLE handle, u8 stencilref);
    void setDepthStencilState(nDraw::DepthStencilState* pds, u8 stencilref);
    void setRasterizerState(SO_HANDLE handle);
    void setRasterizerState(nDraw::RasterizerState* prs);
    void setInputLayout(SO_HANDLE handle, u32 slot);
    void setCacheId(uintptr cacheId);
    uintptr getCacheId();
    void setVertexBuffer(u32 slot, nDraw::VertexBuffer* pvbuf, u32 stride, u32 offset);
    void setIndexBuffer(nDraw::IndexBuffer* pibuf, u32 offset);
    void setTechnique(SO_HANDLE handle, s32 pass, SO_HANDLE dmytechnique);
    void setPrimitiveTopology(nDraw::PRIMITIVE_TOPOLOGY topology);
    void setAlphaTest(bool enable, nDraw::COMPARISON_FUNC cmpfunc, u8 ref, bool rop_test);
    void setClockwise(bool clockwise);
    void setOcclusion(bool autoupdate);
    void setAutoZPass(bool enable);
    void setGBufferPass(bool);
    void setStretch(bool enable);
    void setEarlyStencilCulling(nDraw::EARLY_STENCIL_CULLING scull);
    void setDepthBoundsTest(bool, f32, f32);
    void setTransparency(f32 v);
    void disableDepthWrite();
    void clear(u32 clear_flags, const MtColorF& color, f32 depth, u32 stencil);
    void clearOutside(u32 clear_flags, const MtColorF& color, f32 depth, u32 stencil);
    void resolve(nDraw::Texture* ptarget, u32 resolve_flags, u32 subresource);
    void resolve(const MtRect& src, const MtPoint& dest, nDraw::Texture* ptarget, u32 resolve_flags, u32 subresource);
    void beginQuery(nDraw::Query* pquery);
    void endQuery(nDraw::Query* pquery);
    void beginLimit(nDraw::PASS_TYPE begin_pass, u32 begin_priority, nDraw::PASS_TYPE end_pass, u32 end_priority);
    bool endLimit();
    u32 beginDraw();
    void endDraw();
    void draw(u32 vertex_count, u32 start_vertex_location);
    void drawIndexed(u32 index_count, u32 start_index_location, u32 index_base);
    void drawInstanced(u32 vertex_count_per_instance, u32 instance_count, u32 start_vertex_location, u32 instance_start_location);
    void drawIndexedInstanced(u32 index_count_per_instance, u32 instance_count, u32 start_index_location, u32 index_base, u32 instance_start_location);
    void* drawUP(u32 vertex_count, u32 stride);
    void* drawIndexedUP(u32 index_base, u32 vertex_count, u32 index_count, u32 stride, u16* * ppibuf);
    bool drawCommandCache(nDraw::CommandCache* pcmdlist, bool bcopy);
    u32 getDrawMode() const;
    nDraw::PASS_TYPE getDrawPass() const;
    u32 getDrawPriority() const;
    u32 getDrawPriorityOffset() const;
    u32 getJobThreadIndex() const;
    const MtSize getRenderTargetSize() const;
    nDraw::Scene* getScene() const;
    MtRect getViewport() const;
    MtRect getReductionViewport() const;
    nDraw::Texture* getTexture(SO_HANDLE handle) const;
    const nDraw::ConstantTable* getConstantBuffer(SO_HANDLE handle) const;
    nDraw::DRAW_VIEW getDrawView() const;
    SO_HANDLE getFunction(SO_HANDLE handle);
    bool isClockwise();
    SO_HANDLE getTechnique();
    u32 getTechniquePass();
    bool isGBufferPass();
    bool isStretch();
    f32 getTransparency();
    nDraw::RenderTargetView* getRenderTarget(u32 slot);
    nDraw::DepthStencilView* getDepthStencil();
    s32 intersectAABB(const MtAABB& a);
    s32 intersectAABB(const MtAABB& a, s32 cullmask);
    s32 intersectOBB(const MtOBB& obb);
    s32 intersectOBB(const MtOBB& obb, s32 cullmask);
    s32 intersectSphere(const MtSphere& a);
    s32 intersectSphere(const MtSphere& a, s32 cullmask);
    bool cullingAABB(const MtAABB& a);
    bool cullingOBB(const MtOBB& obb);
    bool cullingSphere(const MtSphere& a);
    void setupOcclusion(const MtMatrix& view_projection, const MtMatrix& view_projection_inverse);
    void setupScene(const MtMatrix& view, const MtMatrix& projection, const MtRect& viewport, f32 target_dist);
    const MtMatrix& getViewProjMat();
    const MtMatrix& getViewProjInveseMat();
    const MtMatrix& getViewMat();
    const MtMatrix& getProjMat();
    const MtMatrix& getViewInverseMat();
    const MtMatrix& getProjInverseMat();
    const MtFloat3& getCameraPos();
    const MtFloat3& getCameraDir();
    f32 getCameraNearClip();
    f32 getCameraTargetDist();
    const MtVector4* getViewFrustum();
    MtVector4 getSVPosition(const MtVector3& world_pos);
    void setLODBase(const MtVector3& pos);
    f32 getLODDistance(const MtVector3& world_pos);
    f32 getViewDistance(const MtVector3& world_pos);
    u32 getTransparentPriority(f32 view_dist);
    bool isDrawModeCullMask(u32 drawmode);
    void* allocBuf(size_t size);
    void perfMarker(const MtColor& color, MT_CTSTR name);
    void perfMarkerBegin(const MtColor& color, MT_CTSTR name);
    void perfMarkerEnd();
    void flush();
    bool isLimited();
    bool isShaderFailed() const;
private:
    void duplicateCommandForBackFace();
protected:
    void init();
    void beginCommand(TAG* tags, u32 max_tag);
    u32 endCommand();
    void addState(u32 index);
    void addLayout(u32 index);
    bool setupDraw(const nDraw::TECHNIQUE* ptech, u32 tech_pass);
    TAG* getTags();
    u32 getTagNum();
    const u32& getTotalTagNum() const;
    TAG* sortCommand(TAG* tag, s32 n, TAG* work);
    u8* allocVBuf(u32 size);
    u16* allocIBuf(u32 size);
    void nextBuffer(size_t size);
    void nextVBuffer(u32 size);
    void nextIBuffer(u32 size);
    TAG* entryTag(CMD* pcmd);
    void sortJob(SORT_WORK* pwk);
    void margeJob(MARGE_WORK* pwk);
private:
    void notifyEndDrawToSystem();
protected:
    u32 mObjectNum;  // offset: 0x8
    const nDraw::OBJECT* * mpObjects;  // offset: 0x10
    const nDraw::OBJECT_INFO* mObjectInfos;  // offset: 0x18
    const nDraw::SHADER_STATE* mDefaultStates;  // offset: 0x20
    u8* mpBuffer;  // offset: 0x28
    u8* mpBufferEnd;  // offset: 0x30
    u8* mpVBuffer;  // offset: 0x38
    u8* mpVBufferTop;  // offset: 0x40
    u8* mpVBufferEnd;  // offset: 0x48
    u16* mpIBuffer;  // offset: 0x50
    u16* mpIBufferTop;  // offset: 0x58
    u16* mpIBufferEnd;  // offset: 0x60
    TAG* mTags;  // offset: 0x68
    u32 mTagNum;  // offset: 0x70
    u32 mMaxTag;  // offset: 0x74
    u32 mTagSize;  // offset: 0x78
    TAG* mTempTags;  // offset: 0x80
    u32 mJobThreadIndex;  // offset: 0x88
    u32 mES;  // offset: 0x8c
    u32 mDrawTagPt;  // offset: 0x90
    u32 mMaterialTagPt;  // offset: 0x94
    u32 mMaterialPass;  // offset: 0x98
    u32 mStateCuePt;  // offset: 0x9c
    u32 mCacheTag;  // offset: 0xa0
    u32 mCachePt;  // offset: 0xa4
    nDraw::Material* mpMaterial;  // offset: 0xa8
    GEOM_STATE mGStateUP;  // offset: 0xb0
    u32 mVertexStartUP;  // offset: 0xf8
    GEOM_STATE* mpGStateUP;  // offset: 0x100
    CONTEXT mContext;  // offset: 0x108
    CONTEXT mContextStack[5];  // offset: 0x10328
    BRANCH_STATE mBranchStack[5];  // offset: 0x60dc8
    u32 mStackPt;  // offset: 0x60e18
    CMD_BRANCH* mpBranches[1024];  // offset: 0x60e20
    u32 mBranchNum;  // offset: 0x62e20
    STATE_CUE mStateCue[8192];  // offset: 0x62e28
    u32 mTotalTagNum;  // offset: 0x92e28
public:
    static MyDTI DTI;
    static const u32 MAX_STACK = 5;
protected:
    static const u32 MAX_BRANCHES = 1024;
    static const u32 MAX_SORT_DIV = 8;
    static const u32 MAX_SORT_JOB = 256;
    static const u32 MIN_SORT_NUM = 1024;
    static const u32 MAX_STATE_CUE = 8192;
};

inline void* cDraw::operator new(size_t sz, void* p_addr) {
    return p_addr;
}

inline nDraw::Scene* cDraw::getScene() const {
    return this->mContext.pscene;
}

// Included after the classes: the generic bodies below need these complete.
#include "../MT/MtAllocator.h"
#include "../MT/MtMemoryAllocator.h"
#include "nDrawIndexBuffer.h"
#include "nDrawShader.h"
#include "nDrawTexture.h"
#include "nDrawVertexBuffer.h"

#include <math.h>
#include <string.h>
inline void cDraw::addLayout(u32 index) {
    // unproven
    STATE_CUE& cue = mStateCue[mStateCuePt];
    cue.index = index;
    cue.layout = 1;
    cue.state.crc = mContext.layouts[index];
    mStateCuePt++;
}

inline void cDraw::addState(u32 index) {
    STATE_CUE& cue = mStateCue[mStateCuePt];
    cue.index = index;
    cue.layout = 0;
    cue.state = mContext.states[index];
    mStateCuePt++;
}

inline void* cDraw::allocBuf(size_t size) {
    // unproven
    size_t asize = (size + 15) & ~static_cast<size_t>(15);
    if (mpBuffer + asize > mpBufferEnd) {
        nextBuffer(asize);
    }
    void* pbuf = mpBuffer;
    mpBuffer += asize;
    return pbuf;
}

inline nDraw::ConstantTable* cDraw::beginConstantBuffer(SO_HANDLE handle, bool initialize) {
    // unproven
    mES |= ES_CONSTANT_SET;
    if (mES & ES_MATERIAL_MULTIPASS) {
        addState(handle & 0xFFFu);
    }
    if (initialize) {
        return newConstantBuffer(handle);
    }
    const nDraw::CBUFFER* pcb = static_cast<const nDraw::CBUFFER*>(mpObjects[handle & 0xFFFu]);
    nDraw::ConstantTable* pct = static_cast<nDraw::ConstantTable*>(allocBuf(pcb->size * 4));
    mContext.states[handle & 0xFFFu].pvalue = pct;
    mContext.sstate.modified = 1;
    return pct;
}

inline nDraw::ConstantTable* cDraw::duplicateConstantBuffer(SO_HANDLE handle) {
    // unproven
    const nDraw::CBUFFER* t0 = static_cast<const nDraw::CBUFFER*>(mpObjects[handle & 0xFFFu]);
    nDraw::ConstantTable* t1 = static_cast<nDraw::ConstantTable*>(allocBuf(t0->size * 4));
    memcpy(t1, mContext.states[handle & 0xFFFu].pvalue, t0->size * 4);
    mContext.states[handle & 0xFFFu].pvalue = t1;
    mContext.sstate.modified = 1;
    return t1;
}

inline void cDraw::endConstantBuffer(SO_HANDLE handle) {
    // unproven
    mES &= ~ES_CONSTANT_SET;
}

inline uintptr cDraw::getCacheId() {
    return mContext.cacheId;
}

inline const nDraw::ConstantTable* cDraw::getConstantBuffer(SO_HANDLE handle) const {
    // unproven
    return reinterpret_cast<const nDraw::ConstantTable*>(mContext.states[handle & 0xFFFu].ivalue & ~static_cast<uintptr>(15));
}

inline nDraw::DepthStencilView* cDraw::getDepthStencil() {
    return mContext.tstate.pdepthstencil;
}

inline u32 cDraw::getDrawMode() const {
    // unproven
    return mContext.drawmode;
}

inline nDraw::PASS_TYPE cDraw::getDrawPass() const {
    // unproven
    return static_cast<nDraw::PASS_TYPE>(mContext.pass);
}

inline nDraw::DRAW_VIEW cDraw::getDrawView() const {
    // unproven
    return static_cast<nDraw::DRAW_VIEW>(mContext.view);
}

inline SO_HANDLE cDraw::getFunction(SO_HANDLE handle) {
    // unproven
    u32 index = mContext.states[handle & 0xFFFu].crc & 0xFFFu;
    return (mObjectInfos[index].id << 12) | index;
}

inline u32 cDraw::getJobThreadIndex() const {
    return mJobThreadIndex;
}

inline f32 cDraw::getLODDistance(const MtVector3& world_pos) {
    // unproven
    const MtFloat3& base = mContext.mstate.lod_base_pos;
    f32 x = world_pos.x - base.x;
    f32 y = world_pos.y - base.y;
    f32 z = world_pos.z - base.z;
    return sqrtf(x * x + y * y + z * z);
}

inline nDraw::RenderTargetView* cDraw::getRenderTarget(u32 slot) {
    return mContext.tstate.ptargets[slot];
}

inline const MtSize cDraw::getRenderTargetSize() const {
    return MtSize(mContext.tstate.target_width, mContext.tstate.target_height);
}

inline cDraw::TAG* cDraw::getTags() {
    return mTags;
}

inline nDraw::Texture* cDraw::getTexture(SO_HANDLE handle) const {
    return static_cast<nDraw::Texture*>(mContext.states[handle & 0xFFFu].pvalue);
}

inline const u32& cDraw::getTotalTagNum() const {
    return mTotalTagNum;
}

inline u32 cDraw::getTransparentPriority(f32 view_dist) {
    // unproven
    s32 dist = static_cast<s32>(view_dist);
    if (dist > 0x7fff) {
        dist = 0x7fff;
    }
    if (dist <= 0) {
        dist = 0;
    }
    return static_cast<u32>(0x7fff - dist) << 12;
}

inline f32 cDraw::getViewDistance(const MtVector3& world_pos) {
    // unproven
    const MtMatrix& view = getViewMat();
    return -(world_pos.x * view.m[0].z + world_pos.y * view.m[1].z + world_pos.z * view.m[2].z + view.m[3].z);
}

inline MtRect cDraw::getViewport() const {
    // unproven
    return mContext.tstate.viewport.r[0];
}

inline bool cDraw::isClockwise() {
    return mContext.dstate.clockwise;
}

inline bool cDraw::isStretch() {
    return !mContext.mstate.disable_stretch;
}

inline nDraw::ConstantTable* cDraw::newConstantBuffer(SO_HANDLE handle) {
    // unproven
    const nDraw::CBUFFER* pBuffer = static_cast<const nDraw::CBUFFER*>(mpObjects[handle & 0xFFFu]);
    nDraw::ConstantTable* pTable = static_cast<nDraw::ConstantTable*>(allocBuf(pBuffer->size * 4));
    mContext.states[handle & 0xFFFu].pvalue = pTable;
    mContext.sstate.modified = 1;
    if (pTable != nullptr) {
        memcpy(pTable, pBuffer->pinitvalues, pBuffer->size * 4);
    }
    return pTable;
}

inline void cDraw::setAlphaTest(bool enable, nDraw::COMPARISON_FUNC cmpfunc, u8 ref, bool rop_test) {
    // unproven
    if (mContext.sstate.atest_enable != enable || mContext.sstate.atest_func != cmpfunc || mContext.sstate.atest_ref != ref || mContext.sstate.atest_rop != rop_test) {
        mContext.sstate.atest_enable = enable;
        mContext.sstate.atest_func = cmpfunc;
        mContext.sstate.atest_ref = ref;
        mContext.sstate.atest_rop = rop_test;
        mContext.sstate.modified = 1;
    }
}

inline void cDraw::setAutoZPass(bool enable) {
    mContext.mstate.auto_zpass = enable;
}

inline void cDraw::setBlendState(SO_HANDLE handle, MtColor blendfactor) {
    // unproven
    setBlendState(static_cast<nDraw::BlendState*>(mContext.states[handle & 0xFFF].pvalue), blendfactor);
}

inline void cDraw::setBlendState(nDraw::BlendState* pbs, MtColor blendfactor) {
    if (mContext.dstate.pbstate != pbs || blendfactor != mContext.dstate.blendfactor) {
        mContext.dstate.pbstate = pbs;
        mContext.dstate.blendfactor = blendfactor;
        mContext.dstate.modified = 1;
    }
}

inline void cDraw::setCacheId(uintptr cacheId) {
    mContext.cacheId = cacheId;
}

inline void cDraw::setClockwise(bool clockwise) {
    if (mContext.dstate.clockwise != clockwise) {
        mContext.dstate.clockwise = clockwise;
        mContext.dstate.modified = 1;
    }
}

inline void cDraw::setConstantBuffer(SO_HANDLE handle, const nDraw::ConstantTable* pct, u32 block_num) {
    // unproven
    nDraw::SHADER_STATE& state = mContext.states[handle & 0xFFFu];
    const void* pvalue = pct != nullptr ? pct : mDefaultStates[handle & 0xFFFu].pvalue;
    if ((state.ivalue & ~static_cast<uintptr>(15)) != reinterpret_cast<uintptr>(pvalue) || state.crc != 0) {
        if (mES & ES_MATERIAL_MULTIPASS) {
            addState(handle & 0xFFFu);
        }
        state.ivalue = reinterpret_cast<uintptr>(pvalue) | block_num;
        if (state.crc != 0) {
            state.crc = 0;
            mContext.sstate.modifiedcrc = 1;
        }
        mContext.sstate.modified = 1;
    }
}

inline void cDraw::setDepthStencilState(SO_HANDLE handle, u8 stencilref) {
    // unproven
    nDraw::DepthStencilState* t0 = static_cast<nDraw::DepthStencilState*>(mContext.states[handle & 0xFFFu].pvalue);
    if (mContext.dstate.pdstate != t0 || mContext.dstate.stencilref != stencilref) {
        mContext.dstate.pdstate = t0;
        mContext.dstate.stencilref = stencilref;
        mContext.dstate.modified = 1;
    }
}

inline void cDraw::setDepthStencilState(nDraw::DepthStencilState* pds, u8 stencilref) {
    if (mContext.dstate.pdstate != pds || mContext.dstate.stencilref != stencilref) {
        mContext.dstate.pdstate = pds;
        mContext.dstate.stencilref = stencilref;
        mContext.dstate.modified = 1;
    }
}

inline void cDraw::setDrawMode(nDraw::DRAW_MODE mode) {
    // unproven
    mContext.drawmode = mode;
}

inline void cDraw::setDrawPriority(u32 pri) {
    // unproven
    mContext.priority = pri;
}

inline void cDraw::setDrawPriorityOffset(u32 ofs) {
    mContext.pri_ofs = ofs;
}

inline void cDraw::setDrawView(nDraw::DRAW_VIEW view) {
    mContext.view = view;
}

inline void cDraw::setFunction(SO_HANDLE handle, SO_HANDLE function_handle) {
    // unproven
    nDraw::SHADER_STATE& state = mContext.states[handle & 0xFFFu];
    if (state.pvalue != mDefaultStates[function_handle & 0xFFFu].pvalue) {
        if (mES & ES_MATERIAL_MULTIPASS) {
            addState(handle & 0xFFFu);
        }
        state.pvalue = mDefaultStates[function_handle & 0xFFFu].pvalue;
        state.crc = ((handle ^ function_handle) & 0xFFFFF000u) | (function_handle & 0xFFFu);
        mContext.sstate.modified = 1;
        mContext.sstate.modifiedcrc = 1;
    }
}

inline void cDraw::setIndexBuffer(nDraw::IndexBuffer* pibuf, u32 offset) {
    if (pibuf == this->mContext.gstate.pibuf) {
        return;
    }
    pibuf->protect();
    this->mContext.gstate.pibuf = pibuf;
    this->mContext.gstate.modified = 1;
}

inline void cDraw::setInputLayout(SO_HANDLE handle, u32 slot) {
    // unproven
    if (mContext.layouts[slot] != handle) {
        if (mES & ES_MATERIAL_MULTIPASS) {
            u32 pt = mStateCuePt;
            mStateCue[pt].index = slot;
            mStateCue[pt].layout = 1;
            mStateCue[pt].state.crc = mContext.layouts[slot];
            mStateCuePt = pt + 1;
        }
        mContext.layouts[slot] = handle;
        mContext.sstate.modified = 1;
        mContext.sstate.modifiedcrc = 1;
    }
}

inline void cDraw::setLODBase(const MtVector3& pos) {
    mContext.mstate.lod_base_pos.x = pos.x;
    mContext.mstate.lod_base_pos.y = pos.y;
    mContext.mstate.lod_base_pos.z = pos.z;
}

inline void cDraw::setOcclusion(bool autoupdate) {
    // unproven
    mContext.mstate.occ_autoupdate = autoupdate;
}

inline void cDraw::setOverrideDrawPass(nDraw::PASS_TYPE pass) {
    mContext.override_pass = pass;
}

inline void cDraw::setPrimitiveTopology(nDraw::PRIMITIVE_TOPOLOGY topology) {
    // unproven
    if (mContext.sstate.topology != topology) {
        mContext.sstate.modified = 1;
        mContext.sstate.topology = topology;
    }
}

inline void cDraw::setRasterizerState(SO_HANDLE handle) {
    // unproven
    if (mContext.dstate.prstate != mContext.states[handle & 0xFFFu].pvalue) {
        mContext.dstate.prstate = static_cast<nDraw::RasterizerState*>(mContext.states[handle & 0xFFFu].pvalue);
        mContext.dstate.modified = 1;
    }
}

inline void cDraw::setRasterizerState(nDraw::RasterizerState* prs) {
    if (mContext.dstate.prstate != prs) {
        mContext.dstate.prstate = prs;
        mContext.dstate.modified = 1;
    }
}

inline void cDraw::setSamplerState(SO_HANDLE handle, SO_HANDLE sampler_handle) {
    setFunction(handle, sampler_handle);
}

inline void cDraw::setScissorRect(const MtRect& rect) {
    if (rect != mContext.tstate.scissor) {
        mContext.tstate.scissor = rect;
        mContext.tstate.rscissor = rect;
        mContext.tstate.rscissor.l /= 2;
        mContext.tstate.rscissor.t /= 2;
        mContext.tstate.rscissor.r /= 2;
        mContext.tstate.rscissor.b /= 2;
        mContext.tstate.modified = 1;
    }
}

inline void cDraw::setTechnique(SO_HANDLE handle, s32 pass, SO_HANDLE dmytechnique) {
    // unproven
    if (mContext.technique != handle || mContext.techpass != pass || mContext.dmytechnique != dmytechnique) {
        mContext.technique = handle;
        mContext.techpass = pass;
        mContext.dmytechnique = dmytechnique;
        mContext.sstate.tech_index = handle & 0xFFFu;
        mContext.sstate.tech_pass = pass;
        mContext.sstate.modified = 1;
        mContext.sstate.modifiedcrc = 1;
    }
}

inline void cDraw::setTexture(SO_HANDLE handle, nDraw::Texture* ptex) {
    // unproven
    nDraw::SHADER_STATE& state = mContext.states[handle & 0xFFFu];
    if (state.pvalue != ptex) {
        if (mES & ES_MATERIAL_MULTIPASS) {
            addState(handle & 0xFFFu);
        }
        u32 crc;
        if (ptex != nullptr) {
            ptex->protect();
            state.pvalue = ptex;
            crc = (handle & 0xFFFFF000u) | ptex->getCRC();
        } else {
            state.pvalue = nullptr;
            crc = 0;
        }
        if (state.crc != crc) {
            state.crc = crc;
            mContext.sstate.modifiedcrc = 1;
        }
        mContext.sstate.modified = 1;
    }
}

inline void cDraw::setVertexBuffer(u32 slot, nDraw::VertexBuffer* pvbuf, u32 stride, u32 offset) {
    // unproven
    if (mContext.gstate.offset[slot] != offset || mContext.gstate.pvbuf[slot] != pvbuf || mContext.gstate.stride[slot] != stride) {
        if (pvbuf != nullptr) {
            pvbuf->protect();
        }
        mContext.gstate.pvbuf[slot] = pvbuf;
        mContext.gstate.stride[slot] = stride;
        mContext.gstate.offset[slot] = offset;
        mContext.gstate.modified = 1;
    }
}

inline void* cDraw::operator new(size_t sz, u32 align) {
    return ::MtMemoryAllocator::getAllocator(::cDraw::DTI)->memAlloc(sz, align, ::cDraw::DTI.::MtDTI::mID);
}

inline void cDraw::operator delete(void* p_addr) {
    ::MtMemoryAllocator::getAllocator(::cDraw::DTI)->memFree(p_addr);
}

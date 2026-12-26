#include "engine.h"

// `sRender::mpInstance`: the renderer, an engine singleton whose pointer the
// library defines and the game's start-up sets. The host's instance is a
// zeroed block of `sizeof(sRender)` bytes (18,009,328), untouched pages
// staying unmapped and shared across the file's forks, whose vptr is a table
// of traps: the host answers no virtual of the renderer. Only `mScreenSize`
// holds a value, the game's: `sRender::sRender` (0x125e990) stores 0x780 and
// 0x438 at +0xc8 and +0xcc (0x125eb9a, 0x125eba4), which rRenderTargetTexture's
// load and save read through the inlined `getScreenSize`. The constructor's
// other stores (`mDisplaySize` at +0xd0, the same two values; `mFeatureLevel`
// 2 at +0x3c) and everything it builds stay zero: no load reads them. The
// library defines the pointer; the host only sets it, where the library has
// the class.
#if __has_include("sRender.h")
#include "sRender.h"

namespace {

// `mScreenSize` is protected; named as DWARF names it ([temp.explicit]/14).
struct ScreenSizeOf {
    friend constexpr auto member(ScreenSizeOf);
};
template struct Grant<&sRender::mScreenSize, ScreenSizeOf>;

// The ELF's screen: the immediates of the two stores at 0x125eb9a.
constexpr s32 kScreenWidth = 0x780;
constexpr s32 kScreenHeight = 0x438;

[[noreturn]] void host_render_other(sRender*) {
    ddon_trap("sRender (host): a virtual of the renderer, which the host does not answer");
}

// More slots than `sRender`'s vtable has (its own and `cSystem`'s); all trap.
constexpr unsigned long kRenderSlots = 256;
// Offset to top and the type information, then the slots.
void* host_render_vtable[2 + kRenderSlots];
alignas(16) unsigned char host_render[sizeof(sRender)];

}  // namespace

extern sRender* ddon_render_instance __asm__("_ZN7sRender10mpInstanceE");

namespace {

void host_render_init() {
    for (unsigned long i = 0; i < kRenderSlots; ++i) {
        host_render_vtable[2 + i] = reinterpret_cast<void*>(&host_render_other);
    }
    void* vptr = static_cast<void*>(&host_render_vtable[2]);
    __builtin_memcpy(host_render, static_cast<const void*>(&vptr), sizeof vptr);
    sRender* render = reinterpret_cast<sRender*>(host_render);
    const s32 screen[2] = {kScreenWidth, kScreenHeight};
    static_assert(sizeof(render->*member(ScreenSizeOf{})) == sizeof screen,
                  "MtSize is DWARF's two s32, w then h");
    __builtin_memcpy(static_cast<void*>(&(render->*member(ScreenSizeOf{}))), screen, sizeof screen);
    ddon_render_instance = render;
}

}  // namespace
#endif

// `sShader2::mpInstance`: the shader manager, an engine singleton the game
// builds at start-up (`sShader2::sShader2`, 0x127aa40, which sets the pointer
// at 0x127aa82). The host's instance is a zeroed block of `sizeof(sShader2)`
// bytes whose vptr is a table of traps, as the renderer's. The members the
// loads read hold a value:
// - `mShaderVersion` (+0xc0050), which rMaterial::load compares with its
//   header's `shader_version` (0x11d3a46) and fails on a mismatch. The
//   constructor copies it from the root shader file it loads (0x127ac04:
//   the rShader2 at +0x18, its +0x70, that record's +0x8), so no ELF byte
//   holds it. inferred: the version every .mrl file of the PC client carries,
//   0x4363cdf4 (14,122 of 14,122), the one value that takes the ELF's
//   matching path; the PC client has no shader file to read it from.
// - `mSRGBEnable` (+0xc6173), which rTexture::getDataVersion reads
//   (0x11e1f73) to pick the texture version 0x2000 | 157 over 0xa000 | 157.
//   The constructor copies the renderer's `mSRGBEnable` (0x127aad6), which
//   `sRender::sRender` sets from its flags' bit 9 (0x125eb75), passed by its
//   caller. inferred: true, the setting every .tex file of the PC client was
//   written for (version 0x209d in 81,927 of 81,927).
// - `mObjectNum`, `mObjectInfos` and `mpRemapObjectHandleSearchAccessTable`
//   (+0x40, +0x28, +0x30), the root shader package's objects, which
//   sShader2::remapObjectHandle (0x12807e0) searches: a handle is the CRC of
//   an object's name (its low 20 bits) and the object's index.
//   inferred: the PC client's DDOShaderPackage.mfx (the PC client's shader
//   version, 0x4363cdf4), whose objects 1 to 118 are its input layouts, below by
//   name; every inputlayout of the 14,048 .mod files is one of them, its id and
//   its index (22 handles of 188,918 primitives), so the remap keeps each. The
//   later objects (shaders and states) are left out: no load reads one here.
// - `mpNullMaterial` (+0xc6060), which rModel::initMaterial (0x11d854f) takes a
//   reference of where a model's material has no such name: a zeroed block of
//   `sizeof(nDraw::Material)` bytes with one reference, the manager's own, its
//   vptr a table of traps but for `release`, the reconstruction's own body called by
//   its qualified name (rModel::clear releases the reference). inferred: that it is not null (the
//   ELF adds the reference unchecked).
// Exit: the game's own start-up values, from a PS4 shader file and the
// renderer's flags, read by the host; until then they are catalogued.
#if __has_include("sShader2.h")
#include "sShader2.h"
#if __has_include("nDrawMaterial.h")
#include "nDrawMaterial.h"
#endif

namespace {

DDON_GRANT(ShaderVersionOf, &sShader2::mShaderVersion);
DDON_GRANT(ShaderSrgbOf, &sShader2::mSRGBEnable);
DDON_GRANT(ShaderObjectNumOf, &sShader2::mObjectNum);
DDON_GRANT(ShaderObjectInfosOf, &sShader2::mObjectInfos);
DDON_GRANT(ShaderSearchOf, &sShader2::mpRemapObjectHandleSearchAccessTable);

// inferred: the PC client's shader version and sRGB setting (above).
constexpr u32 kShaderVersion = 0x4363cdf4u;
constexpr bool kShaderSrgb = true;

// inferred: the PC client's shader package's objects (above), from object 1.
constexpr const char* kShaderObjects[] = {"IASystemCopy",
                                          "IASystemClear",
                                          "IADevelopPrim2D",
                                          "IADevelopPrim3D",
                                          "IACollisionInput",
                                          "IAFilter",
                                          "IAFilter0",
                                          "IAFilter1",
                                          "IAFilter2",
                                          "IASwing",
                                          "IASwing2",
                                          "IASwingHighPrecision",
                                          "IASwing2HighPrecision",
                                          "IAInstancing",
                                          "IAInstancingColor",
                                          "IALatticeDeform",
                                          "IATetraDeform",
                                          "IATetraDeform2",
                                          "IASkinBridge1wt",
                                          "IASkinBridge2wt",
                                          "IASkinBridge4wt",
                                          "IASkinBridge8wt",
                                          "IASkinBridge4wt4M",
                                          "IASkinTB1wt",
                                          "IASkinTBN1wt",
                                          "IASkinTBC1wt",
                                          "IASkinTBNLA1wt",
                                          "IASkinTB2wt",
                                          "IASkinTBN2wt",
                                          "IASkinTBC2wt",
                                          "IASkinTBNLA2wt",
                                          "IASkinTB4wt",
                                          "IASkinTBN4wt",
                                          "IASkinTBC4wt",
                                          "IASkinTBNLA4wt",
                                          "IASkinTB8wt",
                                          "IASkinTBN8wt",
                                          "IASkinTBC8wt",
                                          "IASkinTBNLA8wt",
                                          "IANonSkinTB",
                                          "IANonSkinTBC",
                                          "IANonSkinTBL",
                                          "IANonSkinTBL_LA",
                                          "IANonSkinTBN",
                                          "IANonSkinTBA",
                                          "IANonSkinTBNC",
                                          "IANonSkinTBNL",
                                          "IANonSkinTBNL_LA",
                                          "IANonSkinTBNA",
                                          "IANonSkinTBLA",
                                          "IANonSkinTBCA",
                                          "IANonSkinTBNCA",
                                          "IANonSkinTBNLA",
                                          "IANonSkinB",
                                          "IANonSkinBC",
                                          "IANonSkinBL",
                                          "IANonSkinBL_LA",
                                          "IANonSkinBA",
                                          "IANonSkinBLA",
                                          "IANonSkinBCA",
                                          "IASkinOTB_4WT_4M",
                                          "IANonSkinTBN_4M",
                                          "IASkinBridge1wtf",
                                          "IASkinBridge2wtf",
                                          "IASkinBridge4wtf",
                                          "IASkinBridge8wtf",
                                          "IASkinTB1wtf",
                                          "IASkinTB2wtf",
                                          "IASkinTB4wtf",
                                          "IASkinTB8wtf",
                                          "IASkinVelocytyEdge",
                                          "IADualParaboloid",
                                          "IA_DeferredLighting_LightVolume",
                                          "IAPrimitiveCloudBillboard",
                                          "IAPrimitiveCloud",
                                          "IAPrimitiveSprite",
                                          "IAPrimitiveNT",
                                          "IAPrimitivePolyline",
                                          "IAPrimitivePolygon",
                                          "IACubeMapFilter",
                                          "IAGSDOFFilter",
                                          "IABokeh",
                                          "IAWater",
                                          "IAWaterRipple",
                                          "IAGUI",
                                          "IATextureBlend",
                                          "IAGPUParticle",
                                          "IAGPULineParticle",
                                          "IAGPUPolylineParticle",
                                          "IALightShaftInput",
                                          "IAGrass",
                                          "IAGrassHicomp",
                                          "IAGrassHicomp2",
                                          "IAGrassPoint",
                                          "IAGrassLowest",
                                          "IAGrassSPU",
                                          "IAGrassOutsourcing",
                                          "IAGrassOutsourcingF32",
                                          "IAMirage",
                                          "IASimWaterForViewInput",
                                          "IASoftBodyQuad",
                                          "IASoftBodyVertex",
                                          "IASoftBodyDecouple",
                                          "IASoftBodyVertexNoVTF",
                                          "IASoftBodyVertexPS3",
                                          "IASoftBodyDecoupleNoVTF",
                                          "IATattooBlend2D",
                                          "IABuilder",
                                          "IASky",
                                          "IAAstralBody",
                                          "IASkyStar",
                                          "IAAmbientShadow",
                                          "IAVertexIndexF32",
                                          "IAVertexIndexF16",
                                          "IATriangleF32",
                                          "IATriangleF16",
                                          "IAInfParticle",
                                          "IABrowserFont"};
constexpr u32 kShaderObjectNum = 1 + sizeof kShaderObjects / sizeof *kShaderObjects;

// nDraw::OBJECT_INFO (0x10 bytes): id, the low 20 bits of its first word, is
// all the loads read.
struct HostObjectInfo {
    u32 bits;
    u32 padding;
    const u16* indices;
};
static_assert(sizeof(HostObjectInfo) == 0x10);
HostObjectInfo host_shader_objects[kShaderObjectNum];
// The objects' indices by their ids, as the search expects them.
u32 host_shader_search[kShaderObjectNum];

[[noreturn]] void host_shader_other(sShader2*) {
    ddon_trap("sShader2 (host): a virtual of the shader manager, which the host does not answer");
}

constexpr unsigned long kShaderSlots = 256;
void* host_shader_vtable[2 + kShaderSlots];
alignas(16) unsigned char host_shader[sizeof(sShader2)];

}  // namespace

#if __has_include("nDrawMaterial.h")
namespace {

DDON_GRANT(ShaderNullMaterialOf, &sShader2::mpNullMaterial);
DDON_GRANT(DrawReferencesOf, &nDraw::Resource::mRefCount);

[[noreturn]] void host_material_other(nDraw::Material*) {
    ddon_trap("sShader2 (host): a virtual of the null material, which the host does not answer");
}

void host_material_release(nDraw::Material* material) { material->nDraw::Resource::release(); }

void* host_material_vtable[2 + kHostSlots];
alignas(16) unsigned char host_null_material[sizeof(nDraw::Material)];

void host_null_material_init(sShader2* shader) {
    for (unsigned long i = 0; i < kHostSlots; ++i) {
        host_material_vtable[2 + i] = reinterpret_cast<void*>(&host_material_other);
    }
    using Release = void (nDraw::Resource::*)();
    unsigned long release = slot_of(Release{&nDraw::Resource::release},
                                    "sShader2 (host): no slot for nDraw::Resource::release");
    host_material_vtable[2 + release] = reinterpret_cast<void*>(&host_material_release);
    void* vptr = static_cast<void*>(&host_material_vtable[2]);
    __builtin_memcpy(host_null_material, static_cast<const void*>(&vptr), sizeof vptr);
    nDraw::Material* material = reinterpret_cast<nDraw::Material*>(host_null_material);
    material->*member(DrawReferencesOf{}) = 1;
    shader->*member(ShaderNullMaterialOf{}) = material;
}

}  // namespace
#endif

extern sShader2* ddon_shader_instance __asm__("_ZN8sShader210mpInstanceE");

namespace {

void host_shader_init() {
    for (unsigned long i = 0; i < kShaderSlots; ++i) {
        host_shader_vtable[2 + i] = reinterpret_cast<void*>(&host_shader_other);
    }
    void* vptr = static_cast<void*>(&host_shader_vtable[2]);
    __builtin_memcpy(host_shader, static_cast<const void*>(&vptr), sizeof vptr);
    sShader2* shader = reinterpret_cast<sShader2*>(host_shader);
    shader->*member(ShaderVersionOf{}) = kShaderVersion;
    shader->*member(ShaderSrgbOf{}) = kShaderSrgb;
    for (u32 i = 1; i < kShaderObjectNum; ++i) {
        host_shader_objects[i].bits = MtCRC::getCRC(kShaderObjects[i - 1], 0xFFFFFFFFu) & 0xFFFFFu;
    }
    for (u32 i = 0; i < kShaderObjectNum; ++i) {
        u32 at = i;
        for (; at != 0 &&
               host_shader_objects[host_shader_search[at - 1]].bits > host_shader_objects[i].bits;
             --at) {
            host_shader_search[at] = host_shader_search[at - 1];
        }
        host_shader_search[at] = i;
    }
    shader->*member(ShaderObjectNumOf{}) = kShaderObjectNum;
    shader->*member(ShaderObjectInfosOf{}) =
        reinterpret_cast<nDraw::OBJECT_INFO*>(host_shader_objects);
    shader->*member(ShaderSearchOf{}) = host_shader_search;
#if __has_include("nDrawMaterial.h")
    host_null_material_init(shader);
#endif
    ddon_shader_instance = shader;
}

}  // namespace
#endif

// `sScene::mpInstance`: the scene, an engine singleton the game builds as an
// `sSceneExt` (`sSceneExt::sSceneExt` 0x839740, called at 0x85e7a4), whose
// base constructor sets the pointer. The host's instance is a zeroed block
// of `sizeof(sSceneExt)` bytes whose vptr is a table of traps but for the
// three virtuals rTexture::load reaches, each the
// reconstruction's own body called by its qualified name: `getTextureDetail`
// (sSceneExt's, which calls `getTextureDetailMain`, sSceneExt's, reading
// `mTextureDetail`) and `getTextureMipLimite` (sScene's, reading
// `mTextureMipLimite`). Their slots are the reconstruction's declarations', read
// from the member function pointers. The two members hold the values
// `sScene::sScene` stores (0x126f35f: one 8-byte store at +0x7c of
// 0x100000000, `mTextureDetail` 0 and `mTextureMipLimite` 1, sScene.cpp:153);
// sSceneExt's constructor stores neither. The texture detail table that
// `loadTxd` reads from an archive stays empty, as the members alone answer.
#if __has_include("sSceneExt.h")
#include "sSceneExt.h"

namespace {

DDON_GRANT(TextureDetailOf, &sScene::mTextureDetail);
DDON_GRANT(TextureMipLimiteOf, &sScene::mTextureMipLimite);

// The immediate of `movabsq $0x100000000, %rax` at 0x126f35f, stored at +0x7c.
constexpr u32 kTextureDetail = 0;
constexpr u32 kTextureMipLimite = 1;

[[noreturn]] void host_scene_other(sSceneExt*) {
    ddon_trap("sScene (host): a virtual of the scene, which the host does not answer");
}

u32 host_scene_detail(sSceneExt* scene, MT_CTSTR path) {
    return scene->sSceneExt::getTextureDetail(path);
}

u32 host_scene_detail_main(sSceneExt* scene, MT_CTSTR path) {
    return scene->sSceneExt::getTextureDetailMain(path);
}

u32 host_scene_mip_limite(sSceneExt* scene, MT_CTSTR path) {
    return scene->sScene::getTextureMipLimite(path);
}

void* host_scene_vtable[2 + kHostSlots];
alignas(16) unsigned char host_scene[sizeof(sSceneExt)];

}  // namespace

extern sScene* ddon_scene_instance __asm__("_ZN6sScene10mpInstanceE");

namespace {

void host_scene_init() {
    using Query = u32 (sSceneExt::*)(MT_CTSTR);
    unsigned long detail = slot_of(Query{&sSceneExt::getTextureDetail},
                                   "sScene (host): getTextureDetail is no virtual of sSceneExt");
    unsigned long detail_main =
        slot_of(Query{&sSceneExt::getTextureDetailMain},
                "sScene (host): getTextureDetailMain is no virtual of sSceneExt");
    unsigned long mip_limite =
        slot_of(Query{&sSceneExt::getTextureMipLimite},
                "sScene (host): getTextureMipLimite is no virtual of sSceneExt");
    for (unsigned long i = 0; i < kHostSlots; ++i) {
        host_scene_vtable[2 + i] = reinterpret_cast<void*>(&host_scene_other);
    }
    host_scene_vtable[2 + detail] = reinterpret_cast<void*>(&host_scene_detail);
    host_scene_vtable[2 + detail_main] = reinterpret_cast<void*>(&host_scene_detail_main);
    host_scene_vtable[2 + mip_limite] = reinterpret_cast<void*>(&host_scene_mip_limite);
    void* vptr = static_cast<void*>(&host_scene_vtable[2]);
    __builtin_memcpy(host_scene, static_cast<const void*>(&vptr), sizeof vptr);
    sSceneExt* scene = reinterpret_cast<sSceneExt*>(host_scene);
    scene->*member(TextureDetailOf{}) = kTextureDetail;
    scene->*member(TextureMipLimiteOf{}) = kTextureMipLimite;
    ddon_scene_instance = scene;
}

}  // namespace
#endif

void ddon_engine::start_graphics() {
#if __has_include("sRender.h")
    host_render_init();
#endif
#if __has_include("sShader2.h")
    host_shader_init();
#endif
#if __has_include("sSceneExt.h")
    host_scene_init();
#endif
}

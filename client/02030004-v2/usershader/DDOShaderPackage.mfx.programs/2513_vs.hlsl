float4 __reserved0 : register(c0);
struct GRASS_INPUT
{
    float3 position : POSITION;
    float color_blend : TEXCOORD;
    float lightmap : TEXCOORD1;
    float2 cos_sin : TEXCOORD2;
    float vert_no : TEXCOORD3;
    float vno_cb : TEXCOORD4;
    float2 width_height : TEXCOORD5;
    float power : TEXCOORD6;
    float ambient_occlusion : TEXCOORD7;
    float angle : TEXCOORD8;
    float scaling : TEXCOORD9;
    float color_tweak : TEXCOORD10;
};
struct FOG_OUT
{
    float3 addfactor;
    float3 mulfactor;
    float effect;
};
struct GRASS_OUTPUT
{
    float4 position : SV_POSITION;
    float4 color : GRASS_COLOR;
    float2 uv_basemap : UV_BASEMAP;
    float3 world_position : WORLD_POSITION;
    float3 world_normal : WORLD_NORMAL;
    float3 world_tangent : WORLD_TANGENT;
    float3 world_binormal : WORLD_BINORMAL;
    float2 origin : GRASS_ORIGIN;
    float4 reflection : REFLECTION;
    float3 diffuse : DIFFUSE;
    float3 specular : SPECULAR;
    float ambient_occlusion : AMBIENT_OCCLUSION;
    float color_tweak : COLOR_TWEAK;
    FOG_OUT fog : FOG;
};
float4 fGrassColor[2];
float4x4 fViewProj;
float4 CBViewProjection__packed4;
float4 fAmbientOcclusionFactor;
float4 fFadeParams;
float4 CBGrassCommon__packed2;
float4 fQuantScale;
float4 fQuantOffset;

float4 FGrassPosition(int vert_no)
{
    return 0;
}

float3 FGrassDiffuse(float color_factor)
{
    return fGrassColor[1] * color_factor + fGrassColor[0];
}

float FGrassFade(float3 world_position)
{
    float camera_distance = length(world_position - CBViewProjection__packed4.xyz);
    float fade = saturate(fFadeParams.x + camera_distance * fFadeParams.y);
    if (CBGrassCommon__packed2.x > camera_distance)
        fade = -1;
    return fade;
}

float2 FGrassUV(int vert_no)
{
    return 0;
}

GRASS_OUTPUT __impl_VS_GrassDummy(GRASS_INPUT I)
{
    GRASS_OUTPUT O = (GRASS_OUTPUT)0;
    int vert_no = I.vert_no * 15.5;
    float3 wpos = I.position * fQuantScale + fQuantOffset;
    float3 pivot = FGrassPosition(vert_no);
    pivot *= I.width_height.xyx;
    wpos += pivot;
    float static_lighting = I.lightmap * fAmbientOcclusionFactor.z + fAmbientOcclusionFactor.w;
    O.position = mul(float4(wpos, 1), fViewProj);
    O.color.xyz = FGrassDiffuse(I.color_blend) * (I.ambient_occlusion * fAmbientOcclusionFactor.x + fAmbientOcclusionFactor.y) * static_lighting;
    O.color.w = FGrassFade(wpos);
    O.uv_basemap = FGrassUV(vert_no);
    return O;
}

struct __OUT_GRASS_OUTPUT
{
    float4 position : POSITION;
    float4 color : TEXCOORD;
    float2 uv_basemap : TEXCOORD1;
};
__OUT_GRASS_OUTPUT VS_GrassDummy(GRASS_INPUT I)
{
    GRASS_OUTPUT __o = __impl_VS_GrassDummy(I);
    __OUT_GRASS_OUTPUT __out = (__OUT_GRASS_OUTPUT)0;
    __out.position = __o.position;
    __out.color = __o.color;
    __out.uv_basemap = __o.uv_basemap;
    return __out;
}

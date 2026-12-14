float4 __reserved0 : register(c0);
struct SYSTEM_DEPTHOUT
{
    float4 color : COLOR;
    float depth : DEPTH;
};
struct MATERIAL_CONTEXT
{
    float4 svposition;
    float3 wposition;
    float3 normal;
    float3 tangent;
    float3 binormal;
    float3 eye_dir;
    float3 reflect_dir;
    float2 uv_primary;
    float2 uv_secondary;
    float2 uv_unique;
    float2 uv_extend;
    float2 uv_screen;
    float2 light_mask;
    float3 vertex_color;
    float3 vertex_normal;
    float transparency;
    float shininess;
    float fresnel;
    float ambient_occlusion;
    float occlusion;
    float3 albedo;
    float3 diffuse;
    float3 specular;
    float3 diffuse2;
    float3 specular2;
    float3 diffuse3;
    float3 tangent_primary;
    float3 tangent_secondary;
    float global_transparency;
    float4 attributes;
};
struct MATERIAL_OUTPUT
{
    float4 position : VPOS;
    float3 wnormal : TEXCOORD;
    float3 wposition : TEXCOORD1;
    float3 wtangent : TEXCOORD2;
    float3 wbinormal : TEXCOORD3;
    float2 uv_primary : TEXCOORD4;
    float2 uv_secondary : TEXCOORD5;
    float2 uv_unique : TEXCOORD6;
    float2 uv_extend : TEXCOORD7;
    float4 vcolor : COLOR;
    float occlusion : TEXCOORD8;
    float4 attributes : TEXCOORD9;
};
struct SHADOWCAST_OUTPUT
{
    float4 position;
    float3 wposition : TEXCOORD;
    float2 uv_primary : TEXCOORD1;
    float2 uv_secondary : TEXCOORD2;
    float2 uv_unique : TEXCOORD3;
    float2 uv_extend : TEXCOORD4;
    float4 vcolor : COLOR;
};
float4 CBViewProjection__packed4;
float4 CBScreen__packed1;
float4 Globals__packed0;
float fGlobalTransparency;
float4 CBShadowCast__packed0;
float fShadowDepthBiasTextureScale;
sampler2D SSAlbedoMap__tDepthBiasMap;

float3 FFrontFaceNormal(float3 normal, bool isfrontface)
{
    if (!isfrontface)
        normal *= -1;
    return normal;
}

MATERIAL_CONTEXT initMaterialContext(float4 svposition, float3 wposition, float3 normal, float3 tangent, float3 binormal, float2 uv_primary, float2 uv_secondary, float2 uv_unique, float2 uv_extend)
{
    MATERIAL_CONTEXT mc = (MATERIAL_CONTEXT)0;
    mc.svposition = svposition;
    mc.wposition = wposition;
    mc.normal = normal;
    mc.vertex_normal = normal;
    mc.tangent = tangent;
    mc.binormal = binormal;
    mc.uv_primary = uv_primary;
    mc.uv_secondary = uv_secondary;
    mc.uv_unique = uv_unique;
    mc.uv_extend = uv_extend;
    mc.eye_dir = normalize(wposition - CBViewProjection__packed4.xyz);
    mc.reflect_dir = reflect(mc.eye_dir, normal);
    mc.albedo = 1;
    mc.shininess = 1;
    mc.transparency = 1;
    mc.ambient_occlusion = 1;
    mc.occlusion = 1;
    mc.fresnel = 1;
    mc.uv_screen = svposition.xy * CBScreen__packed1.zw;
    mc.global_transparency = 1;
    mc.tangent_primary = tangent;
    mc.tangent_secondary = tangent;
    return mc;
}

MATERIAL_CONTEXT FDefaultTransparency(MATERIAL_CONTEXT mc)
{
    return mc;
}

MATERIAL_CONTEXT createMaterialContext(MATERIAL_OUTPUT I, bool isfrontface = true)
{
    I.wnormal = FFrontFaceNormal(I.wnormal, isfrontface);
    float ln = max(1e-6, sqrt(dot(I.wnormal, I.wnormal)));
    float lt = max(1e-6, sqrt(dot(I.wtangent, I.wtangent)));
    float lb = max(1e-6, sqrt(dot(I.wbinormal, I.wbinormal)));
    MATERIAL_CONTEXT mc = initMaterialContext(I.position, I.wposition, I.wnormal / ln, I.wtangent / lt, I.wbinormal / lb, I.uv_primary, I.uv_secondary, I.uv_unique, I.uv_extend);
    mc.occlusion = I.occlusion;
    mc.vertex_color = I.vcolor.xyz;
    mc.transparency = I.vcolor.w;
    mc.attributes = I.attributes;
    mc = FDefaultTransparency(mc);
    return mc;
}

float2 FUVAlbedoMap(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_primary;
}

MATERIAL_CONTEXT FAlbedo(MATERIAL_CONTEXT mc) : Albedo
{
    mc.albedo *= Globals__packed0.yzw;
    return mc;
}

float FTransparency(MATERIAL_CONTEXT mc) : Transparency
{
    return 1;
}

void FDepthTest(float4 svposition)
{
}

void FAlphaTest(inout float alpha)
{
}

void FDissolve(inout float alpha, MATERIAL_CONTEXT mc)
{
}

float4 FColorModifier(MATERIAL_CONTEXT mc, float4 color)
{
    return color;
}

float4 FFinalCombinerNoFog(MATERIAL_CONTEXT mc)
{
    FDepthTest(mc.svposition);
    FAlphaTest(mc.transparency);
    float4 color = float4(mc.albedo * mc.diffuse + mc.specular * mc.fresnel, mc.transparency * fGlobalTransparency * mc.global_transparency);
    FDissolve(color.w, mc);
    color = FColorModifier(mc, color);
    return color;
}

float4 FShadowCast(float4 position, float3 wposition)
{
    return (float4)0;
}

float4 PS_ShadowCastTransparent(SHADOWCAST_OUTPUT I) : COLOR
{
    MATERIAL_OUTPUT MO = (MATERIAL_OUTPUT)0;
    MO.position = I.position;
    MO.wnormal = float3(0, 1, 0);
    MO.wposition = 0;
    MO.wtangent = float3(1, 0, 0);
    MO.wbinormal = float3(0, 0, 1);
    MO.uv_primary = I.uv_primary;
    MO.uv_secondary = I.uv_secondary;
    MO.uv_unique = I.uv_unique;
    MO.uv_extend = I.uv_extend;
    MO.vcolor = I.vcolor;
    MO.occlusion = 0;
    MATERIAL_CONTEXT mc = createMaterialContext(MO, 1);
    mc = FAlbedo(mc);
    mc.transparency = FTransparency(mc);
    float alpha = FFinalCombinerNoFog(mc).w;
    clip(alpha - CBShadowCast__packed0.z);
    return FShadowCast(I.position, I.wposition);
}

SYSTEM_DEPTHOUT __impl_PS_ShadowCastTransparentZOffset(SHADOWCAST_OUTPUT I)
{
    SYSTEM_DEPTHOUT sd = (SYSTEM_DEPTHOUT)0;
    MATERIAL_OUTPUT MO = (MATERIAL_OUTPUT)0;
    MO.position = I.position;
    MO.wnormal = float3(0, 1, 0);
    MO.wposition = 0;
    MO.wtangent = float3(1, 0, 0);
    MO.wbinormal = float3(0, 0, 1);
    MO.uv_primary = I.uv_primary;
    MO.uv_secondary = I.uv_secondary;
    MO.uv_unique = I.uv_unique;
    MO.uv_extend = I.uv_extend;
    MO.vcolor = I.vcolor;
    MO.occlusion = 0;
    MATERIAL_CONTEXT mc = createMaterialContext(MO, 1);
    I.position.z += tex2D(SSAlbedoMap__tDepthBiasMap, FUVAlbedoMap(mc)).x * fShadowDepthBiasTextureScale;
    (sd.depth = sd.color) = PS_ShadowCastTransparent(I);
    return sd;
}

struct __VPOS_SHADOWCAST_OUTPUT
{
    float2 position : VPOS;
    float3 wposition : TEXCOORD;
    float2 uv_primary : TEXCOORD1;
    float2 uv_secondary : TEXCOORD2;
    float2 uv_unique : TEXCOORD3;
    float2 uv_extend : TEXCOORD4;
    float4 vcolor : COLOR;
};
SYSTEM_DEPTHOUT PS_ShadowCastTransparentZOffset(__VPOS_SHADOWCAST_OUTPUT __in_I)
{
    SHADOWCAST_OUTPUT I = (SHADOWCAST_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.wposition = __in_I.wposition;
    I.uv_primary = __in_I.uv_primary;
    I.uv_secondary = __in_I.uv_secondary;
    I.uv_unique = __in_I.uv_unique;
    I.uv_extend = __in_I.uv_extend;
    I.vcolor = __in_I.vcolor;
    return __impl_PS_ShadowCastTransparentZOffset(I);
}

float4 __reserved0 : register(c0);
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
struct DIFERRED_LIGHTING_MRT
{
    float4 color0 : COLOR;
    float4 color1 : COLOR1;
};
struct DD_MATERIAL_OUTPUT
{
    float4 position;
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
    float3 lposition : COLOR1;
};
float4 CBViewProjection__packed4;
float4 CBViewProjection__packed6;
float4x4 fView;
float4 CBScreen__packed1;
float4 Globals__packed0;
float4 Globals__packed10;
float3 fPlaneNormal;
float3 fPlanePoint;
float3 fAppClipMask;
float fGlobalTransparency;
float fLightGroup;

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

MATERIAL_CONTEXT createDDMaterialContext(DD_MATERIAL_OUTPUT I, bool isfrontface = true)
{
    I.wnormal = FFrontFaceNormal(I.wnormal, isfrontface);
    MATERIAL_CONTEXT mc = initMaterialContext(I.position, I.wposition, I.wnormal, I.wtangent, I.wbinormal, I.uv_primary, I.uv_secondary, I.uv_unique, I.uv_extend);
    mc.occlusion = I.occlusion;
    mc.vertex_color = I.vcolor.xyz;
    mc.transparency = I.vcolor.w;
    mc.attributes = I.attributes;
    mc = FDefaultTransparency(mc);
    return mc;
}

MATERIAL_CONTEXT FBump(MATERIAL_CONTEXT mc) : Bump
{
    return mc;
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

float FShininess(MATERIAL_CONTEXT mc) : Shininess
{
    return Globals__packed10.w;
}

MATERIAL_CONTEXT FAppClip(MATERIAL_CONTEXT mc, float3 lposition) : AppClip
{
    float3 vec = fPlanePoint * fAppClipMask[0] + mc.wposition * fAppClipMask[1] + lposition * fAppClipMask[2] - fPlanePoint;
    clip(dot(vec, fPlaneNormal));
    return mc;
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

float2 FDeferredLightingEncodeNormal(float3 n)
{
    n = mul(float4(n, 0), fView).xyz;
    float p = sqrt(n.z * 8 + 8);
    return (float2)(n.xy / p + 0.5);
}

float2 FDeferredLightingEncodeLinearDepth(float linearDepth)
{
    float d = log2(linearDepth + 1.0) * CBViewProjection__packed6.y;
    const float2 bitShift = float2(1.0, 255.0);
    const float2 bitMask = float2(1.0 / 255.0, 0.0);
    float2 enc = frac(bitShift * d);
    enc.xy -= enc.yy * bitMask;
    return enc;
}

DIFERRED_LIGHTING_MRT FDeferredLightingEncodeParameterMRT(MATERIAL_CONTEXT mc, float4 color)
{
    DIFERRED_LIGHTING_MRT o = (DIFERRED_LIGHTING_MRT)0;
    o.color0.xy = FDeferredLightingEncodeNormal(mc.normal.xyz);
    o.color0.z = saturate(log(mc.shininess) / 8.0);
    o.color0.w = fLightGroup;
    o.color1.xy = FDeferredLightingEncodeLinearDepth(mc.svposition.w);
    o.color1.zw = o.color0.xy;
    return o;
}

DIFERRED_LIGHTING_MRT __impl_PS_DDDeferredLighting_GBufferPassMRTObj(DD_MATERIAL_OUTPUT I, bool isfrontface = true)
{
    MATERIAL_CONTEXT mc = createDDMaterialContext(I, isfrontface);
    mc = FBump(mc);
    mc = FAlbedo(mc);
    mc.transparency = FTransparency(mc);
    mc.shininess = FShininess(mc);
    mc = FAppClip(mc, I.lposition);
    float4 o = FFinalCombinerNoFog(mc);
    return FDeferredLightingEncodeParameterMRT(mc, o);
}

struct __VPOS_DD_MATERIAL_OUTPUT
{
    float2 position : VPOS;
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
    float3 lposition : COLOR1;
};
DIFERRED_LIGHTING_MRT PS_DDDeferredLighting_GBufferPassMRTObj(__VPOS_DD_MATERIAL_OUTPUT __in_I, bool isfrontface : VFACE = true)
{
    DD_MATERIAL_OUTPUT I = (DD_MATERIAL_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.wnormal = __in_I.wnormal;
    I.wposition = __in_I.wposition;
    I.wtangent = __in_I.wtangent;
    I.wbinormal = __in_I.wbinormal;
    I.uv_primary = __in_I.uv_primary;
    I.uv_secondary = __in_I.uv_secondary;
    I.uv_unique = __in_I.uv_unique;
    I.uv_extend = __in_I.uv_extend;
    I.vcolor = __in_I.vcolor;
    I.occlusion = __in_I.occlusion;
    I.attributes = __in_I.attributes;
    I.lposition = __in_I.lposition;
    return __impl_PS_DDDeferredLighting_GBufferPassMRTObj(I, isfrontface);
}

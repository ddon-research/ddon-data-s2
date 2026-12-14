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
struct DEFERRED_MATERIAL_PS_OUTPUT
{
    float4 color0 : COLOR;
    float4 color1 : COLOR1;
};
float4x4 fView;
float fLightGroup;
float4 CBGrassMaterial__packed0;
float4 fAmbientOcclusionFactor;
sampler2D SSGrass__tGrassAlbedoMap;

void FAlphaTest(inout float alpha)
{
}

float2 FDeferredLightingEncodeNormal(float3 n)
{
    n = mul(float4(n, 0), fView).xyz;
    float p = sqrt(n.z * 8 + 8);
    return (float2)(n.xy / p + 0.5);
}

float4 FDeferredLightingEncodeParameter(MATERIAL_CONTEXT mc, float4 color)
{
    float4 o;
    o.xy = FDeferredLightingEncodeNormal(mc.normal.xyz);
    o.z = saturate(log(mc.shininess) / 8.0);
    o.w = fLightGroup;
    return o;
}

DEFERRED_MATERIAL_PS_OUTPUT __impl_PS_Grass_Deferred(float4 position, float3 vnormal = float3(0.0, 0.0, 1.0), float3 vtangent = float3(1.0, 0.0, 0.0), float3 vbinormal = float3(0.0, 1.0, 0.0), float3 wposition = float3(0.0, 0.0, 0.0), float2 uv_basemap = float2(0.0, 0.0), float4 vertex_color = float4(0.0, 0.0, 0.0, 1.0))
{
    float4 albedo = tex2D(SSGrass__tGrassAlbedoMap, uv_basemap.xy) * vertex_color;
    FAlphaTest(albedo.w);
    float3 wn = normalize(vnormal);
    float3 wt = normalize(vtangent);
    float3 wb = normalize(vbinormal);
    MATERIAL_CONTEXT mc = (MATERIAL_CONTEXT)0;
    mc.normal = normalize(wn);
    mc.shininess = CBGrassMaterial__packed0.w;
    DEFERRED_MATERIAL_PS_OUTPUT Output = (DEFERRED_MATERIAL_PS_OUTPUT)0;
    float4 encoded_param = FDeferredLightingEncodeParameter(mc, float4(0, 0, 0, 1));
    Output.color0 = encoded_param;
    Output.color1 = albedo + fAmbientOcclusionFactor.z;
    return Output;
}

DEFERRED_MATERIAL_PS_OUTPUT PS_Grass_Deferred(float2 __vpos_position : VPOS, float3 vnormal : TEXCOORD = float3(0.0, 0.0, 1.0), float3 vtangent : TEXCOORD1 = float3(1.0, 0.0, 0.0), float3 vbinormal : TEXCOORD2 = float3(0.0, 1.0, 0.0), float3 wposition : TEXCOORD3 = float3(0.0, 0.0, 0.0), float2 uv_basemap : TEXCOORD4 = float2(0.0, 0.0), float4 vertex_color : TEXCOORD5 = float4(0.0, 0.0, 0.0, 1.0))
{
    float4 position = float4(__vpos_position, 0.0, 1.0);
    return __impl_PS_Grass_Deferred(position, vnormal, vtangent, vbinormal, wposition, uv_basemap, vertex_color);
}

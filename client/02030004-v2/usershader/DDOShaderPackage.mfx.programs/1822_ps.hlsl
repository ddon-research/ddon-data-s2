float4 __reserved0 : register(c0);
struct DEFERRED_LIGHTING_GEOMETRY_PARAMETER
{
    float3 normal;
    float specularPower;
    float lightGroup;
    float HalfLambert;
};
struct DEFERRED_LIGHTING_LIGHT_VOLUME_MRT_PS_OUTPUT
{
    float4 color0 : COLOR;
    float4 color1 : COLOR1;
};
float4x4 fViewI;
float4 CBScreen__packed1;
float fLightGroupDisable;
float fLightGroup;
sampler2D SSBorderPoint__tGBuffer;
sampler2D SSBorderPoint__tComparisonTexture;

float3 FDeferredLightingDecodeNormal(float2 enc)
{
    float2 fenc = enc * 4 - 2;
    float f = dot(fenc, fenc);
    float g = sqrt(1 - f / 4);
    float3 n;
    n.xy = fenc * g;
    n.z = 1 - f / 2;
    n = mul(float4(n, 0), fViewI).xyz;
    n = normalize(n);
    return n;
}

DEFERRED_LIGHTING_GEOMETRY_PARAMETER FDeferredLightingDecodeParameter(float4 encoded)
{
    DEFERRED_LIGHTING_GEOMETRY_PARAMETER o = (DEFERRED_LIGHTING_GEOMETRY_PARAMETER)0;
    o.normal.xyz = FDeferredLightingDecodeNormal(encoded.xy);
    o.specularPower = exp(encoded.z * 8.0);
    o.lightGroup = encoded.w;
    o.HalfLambert = 0.0;
    return o;
}

void FDeferredLightingGetLightingParameter(out DEFERRED_LIGHTING_GEOMETRY_PARAMETER param, out float2 suv, float4 position, float4 sposition)
{
    float3 svpos = position.xyz;
    suv = svpos.xy * CBScreen__packed1.zw.xy;
    float4 encodedParam = tex2D(SSBorderPoint__tGBuffer, suv.xy).xyzw;
    param = FDeferredLightingDecodeParameter(encodedParam);
}

float FDeferredLightingCompareEqualLightGroup(float lightGroup0, float lightGroup1, float hLambert)
{
    float2 g;
    g.x = lightGroup1 - 128.0 / 255.0 * hLambert;
    g.x = lightGroup1;
    g.y = lightGroup0;
    g.xy = g.xy * (255.0 / 256.0);
    g.xy += 0.5 / 256.0;
    float cmp = saturate(tex2D(SSBorderPoint__tComparisonTexture, g.xy).y + fLightGroupDisable);
    return cmp;
}

void FAlphaTest(inout float alpha)
{
}

DEFERRED_LIGHTING_LIGHT_VOLUME_MRT_PS_OUTPUT __impl_PS_DeferredLighting_LightVolume_NoLighting_LightGroup_MRT(float4 position, float4 sposition)
{
    DEFERRED_LIGHTING_GEOMETRY_PARAMETER p = (DEFERRED_LIGHTING_GEOMETRY_PARAMETER)0;
    float2 suv;
    FDeferredLightingGetLightingParameter(p, suv, position, sposition);
    float4 color = FDeferredLightingCompareEqualLightGroup(fLightGroup, p.lightGroup, p.HalfLambert);
    FAlphaTest(color.w);
    DEFERRED_LIGHTING_LIGHT_VOLUME_MRT_PS_OUTPUT o = (DEFERRED_LIGHTING_LIGHT_VOLUME_MRT_PS_OUTPUT)0;
    o.color0 = 0.0;
    o.color1 = 0.0;
    return o;
}

DEFERRED_LIGHTING_LIGHT_VOLUME_MRT_PS_OUTPUT PS_DeferredLighting_LightVolume_NoLighting_LightGroup_MRT(float2 __vpos_position : VPOS, float4 sposition : TEXCOORD)
{
    float4 position = float4(__vpos_position, 0.0, 1.0);
    return __impl_PS_DeferredLighting_LightVolume_NoLighting_LightGroup_MRT(position, sposition);
}

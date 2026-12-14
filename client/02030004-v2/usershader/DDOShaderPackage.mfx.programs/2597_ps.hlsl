float4 __reserved0 : register(c0);
float fMipLevel;
float fTattooHeightScale;
sampler2D SSLinearMipPoint__tNormalMap;
sampler2D SSLinearMipPoint__tDetailNormalMap;

float4 __impl_PS_TattooNormalBlend2D(float4 svposition, float2 texcoord)
{
    float2 tv = tex2Dlod(SSLinearMipPoint__tNormalMap, float4(texcoord, 0, fMipLevel)).xy + tex2Dlod(SSLinearMipPoint__tDetailNormalMap, float4(texcoord, 0, fMipLevel)).xy * fTattooHeightScale;
    float3 tN = float3(tv.xy, sqrt(1.0 - saturate(tv.x * tv.x + tv.y * tv.y)));
    tN = normalize(tN);
    return float4(tN.xyz, 1);
}

float4 PS_TattooNormalBlend2D(float2 __vpos_svposition : VPOS, float2 texcoord : TEXCOORD) : COLOR
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_TattooNormalBlend2D(svposition, texcoord);
}

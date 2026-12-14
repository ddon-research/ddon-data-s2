float4 __reserved0 : register(c0);
float4x4 fViewI;
float4x4 fProj;
float4 CBScreen__packed1;
float4 CBRSMIndirectLighting__packed10;
sampler2D SSClampPoint__tDepthMap;
sampler2D SSClampPoint__tGBuffer;

float calcViewDepth(float sz)
{
    return fProj._m32 * (1.0 / (sz + fProj._m22));
}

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

float4 __impl_PS_DeferredLighting_GBufferReduction(float4 position, float4 sposition)
{
    float2 suv = (position.xy + 0.5125) * CBScreen__packed1.zw.xy;
    float depth = tex2D(SSClampPoint__tDepthMap, suv.xy).x;
    float viewDepth = calcViewDepth(depth);
    float2 encoded = tex2D(SSClampPoint__tGBuffer, suv.xy).xy;
    float3 normal = FDeferredLightingDecodeNormal(encoded.xy);
    viewDepth = viewDepth >= CBRSMIndirectLighting__packed10.y * 2.0 ? CBRSMIndirectLighting__packed10.y * 2.0 : viewDepth;
    viewDepth /= CBRSMIndirectLighting__packed10.y;
    return float4(normal.xyz, viewDepth);
}

float4 PS_DeferredLighting_GBufferReduction(float2 __vpos_position : VPOS, float4 sposition : TEXCOORD) : COLOR
{
    float4 position = float4(__vpos_position, 0.0, 1.0);
    return __impl_PS_DeferredLighting_GBufferReduction(position, sposition);
}

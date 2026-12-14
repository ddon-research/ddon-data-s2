float4 __reserved0 : register(c0);
struct MRTOutput
{
    float4 Target0 : COLOR;
    float4 Target1 : COLOR1;
};
struct TRIANGLE_OUTPUT
{
    float4 position;
    float2 idx0 : TEXCOORD;
    float2 idx1 : TEXCOORD1;
    float2 idx2 : TEXCOORD2;
};
sampler2D SSPoint__tVertexPositionMap;
sampler2D SSPoint__tVertexPositionSubMap;

MRTOutput __impl_PS_NormalizedSeparation(TRIANGLE_OUTPUT I)
{
    float3 v0 = float3(tex2D(SSPoint__tVertexPositionMap, I.idx0).xy, tex2D(SSPoint__tVertexPositionSubMap, I.idx0).x);
    float3 v1 = float3(tex2D(SSPoint__tVertexPositionMap, I.idx1).xy, tex2D(SSPoint__tVertexPositionSubMap, I.idx1).x);
    float3 v2 = float3(tex2D(SSPoint__tVertexPositionMap, I.idx2).xy, tex2D(SSPoint__tVertexPositionSubMap, I.idx2).x);
    float4 normal = float4(normalize(cross(v1 - v0, v2 - v0)), 0) * 0.025;
    MRTOutput O = (MRTOutput)0;
    O.Target0 = saturate(normal);
    O.Target1 = saturate(-normal);
    return O;
}

struct __VPOS_TRIANGLE_OUTPUT
{
    float2 position : VPOS;
    float2 idx0 : TEXCOORD;
    float2 idx1 : TEXCOORD1;
    float2 idx2 : TEXCOORD2;
};
MRTOutput PS_NormalizedSeparation(__VPOS_TRIANGLE_OUTPUT __in_I)
{
    TRIANGLE_OUTPUT I = (TRIANGLE_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.idx0 = __in_I.idx0;
    I.idx1 = __in_I.idx1;
    I.idx2 = __in_I.idx2;
    return __impl_PS_NormalizedSeparation(I);
}

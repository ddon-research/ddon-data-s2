float4 __reserved0 : register(c0);
struct TRIANGLE_OUTPUT
{
    float4 position;
    float2 idx0 : TEXCOORD;
    float2 idx1 : TEXCOORD1;
    float2 idx2 : TEXCOORD2;
};
sampler2D SSPoint__tVertexPositionMap;

float4 __impl_PS_ModelNormalize(TRIANGLE_OUTPUT I)
{
    float3 v0 = tex2D(SSPoint__tVertexPositionMap, I.idx0);
    float3 v1 = tex2D(SSPoint__tVertexPositionMap, I.idx1);
    float3 v2 = tex2D(SSPoint__tVertexPositionMap, I.idx2);
    return float4(normalize(cross(v1 - v0, v2 - v0)), 0);
}

struct __VPOS_TRIANGLE_OUTPUT
{
    float2 position : VPOS;
    float2 idx0 : TEXCOORD;
    float2 idx1 : TEXCOORD1;
    float2 idx2 : TEXCOORD2;
};
float4 PS_ModelNormalize(__VPOS_TRIANGLE_OUTPUT __in_I) : COLOR
{
    TRIANGLE_OUTPUT I = (TRIANGLE_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.idx0 = __in_I.idx0;
    I.idx1 = __in_I.idx1;
    I.idx2 = __in_I.idx2;
    return __impl_PS_ModelNormalize(I);
}

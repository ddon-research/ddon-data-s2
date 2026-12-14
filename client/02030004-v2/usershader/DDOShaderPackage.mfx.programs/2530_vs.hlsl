float4 __reserved0 : register(c0);
struct MIRAGE_FILTER_VS_INPUT
{
    float3 position : POSITION;
    float2 texcoord0 : TEXCOORD;
    float2 decompress : TEXCOORD1;
};
struct MIRAGE_FILTER_PS_INPUT
{
    float4 svposition : POSITION;
    float3 position : TEXCOORD;
    float3 w_pos : TEXCOORD1;
    float2 texcoord : TEXCOORD2;
};
float4x4 fViewProj;
float4 CBViewProjection__packed4;
float4 CBViewProjection__packed5;
float4x4 fViewProjI;

float4 FViewProj(float3 wposition, float2 uv_unique = float2(0.0, 0.0))
{
    return mul(float4(wposition, 1), fViewProj);
}

MIRAGE_FILTER_PS_INPUT VS_Mirage(MIRAGE_FILTER_VS_INPUT I)
{
    MIRAGE_FILTER_PS_INPUT O = (MIRAGE_FILTER_PS_INPUT)0;
    float4 depth = float4(CBViewProjection__packed4.xyz + CBViewProjection__packed5.xyz * I.position.z, 1.0);
    depth = FViewProj(depth);
    depth.z /= depth.w;
    O.svposition = float4(I.position.xy, depth.z, 1.0);
    O.position = I.position;
    O.texcoord = I.texcoord0;
    float4 wp = mul(O.svposition, fViewProjI);
    O.w_pos = wp.xyz / wp.w;
    return O;
}


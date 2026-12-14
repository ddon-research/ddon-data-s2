float4 __reserved0 : register(c0);
struct MIRAGE_HEAT_VS_INPUT
{
    float3 position : POSITION;
};
struct MIRAGE_HEAT_PS_INPUT
{
    float4 svposition : POSITION;
};
float4x4 fViewProj;
float3x4 fWorld;

float4 FViewProj(float3 wposition, float2 uv_unique = float2(0.0, 0.0))
{
    return mul(float4(wposition, 1), fViewProj);
}

MIRAGE_HEAT_PS_INPUT VS_HeatDepth(MIRAGE_HEAT_VS_INPUT I)
{
    MIRAGE_HEAT_PS_INPUT O = (MIRAGE_HEAT_PS_INPUT)0;
    float3 wp = mul(fWorld, float4(I.position, 1.0)).xyz;
    O.svposition = FViewProj(float4(wp, 1.0));
    return O;
}


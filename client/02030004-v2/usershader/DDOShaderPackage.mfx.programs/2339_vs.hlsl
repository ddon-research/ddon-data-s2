float4 __reserved0 : register(c0);
struct IA_WATER_RIPPLE
{
    float3 position : POSITION;
    float height : TEXCOORD;
    float2 texcoord : TEXCOORD1;
};
struct WATER_RIPPLE_OUTPUT
{
    float4 svposition : POSITION;
    float2 texcoord : TEXCOORD;
    float height : TEXCOORD1;
};
float4 CBWaterRipple__packed0;
float4x4 fWaterRippleProjection;

WATER_RIPPLE_OUTPUT VS_WaterRipple(IA_WATER_RIPPLE I)
{
    WATER_RIPPLE_OUTPUT O = (WATER_RIPPLE_OUTPUT)0;
    float4 vpos = mul(float4(I.position, 1), fWaterRippleProjection);
    O.svposition = vpos;
    O.texcoord = (float2)(I.texcoord * CBWaterRipple__packed0.zw);
    O.height = I.height;
    return O;
}


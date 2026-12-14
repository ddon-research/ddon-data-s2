float4 __reserved0 : register(c0);
struct SKY_MAP_VS_OUT
{
    float4 position : POSITION;
    float3 wposition : TEXCOORD;
    float2 sposition : TEXCOORD1;
};
float4x4 fViewProjI;

SKY_MAP_VS_OUT VS_SkyMap(float2 position : POSITION)
{
    SKY_MAP_VS_OUT O = (SKY_MAP_VS_OUT)0;
    float4 wp = mul(float4(position, 0, 1), fViewProjI);
    wp.xyz /= wp.w;
    O.position = float4(position, 1, 1);
    O.wposition = wp.xyz;
    O.sposition = position;
    return O;
}


float4 __reserved0 : register(c0);
struct IA_COLLISION_VS_INPUT
{
    float3 position : POSITION;
    float4 color : COLOR;
};
struct COLLISION_OUT
{
    float4 position : POSITION;
    float4 color : COLOR;
};
float3x4 fWorld;
float4x4 fViewProj;

COLLISION_OUT FCollisionSimpleVS(IA_COLLISION_VS_INPUT I)
{
    COLLISION_OUT O = (COLLISION_OUT)0;
    float3 wpos = mul(fWorld, float4(I.position.xyz, 1.0));
    O.position = mul(float4(wpos, 1.0), fViewProj);
    O.color = I.color;
    return O;
}


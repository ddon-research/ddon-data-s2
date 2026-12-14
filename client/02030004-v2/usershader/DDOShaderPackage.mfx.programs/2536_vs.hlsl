float4 __reserved0 : register(c0);
struct IA_SIMWATER_FOR_VIEW_VS_INPUT
{
    float4 position : POSITION;
    float4 color : COLOR;
    float2 texcoord2 : TEXCOORD;
};
struct SIMWATER_FOR_VIEW_VS_OUTPUT
{
    float4 position : POSITION;
    float4 color : COLOR;
    float2 texcoord2 : TEXCOORD;
};
struct SIMWATER_FOR_VIEW_PS_INPUT
{
    float4 svposition : POSITION;
    float4 color : COLOR;
    float2 texcoord2 : TEXCOORD;
};
float3x4 fWorld;
float4x4 fViewProj;

SIMWATER_FOR_VIEW_VS_OUTPUT FSimWaterSimpleTexVS(IA_SIMWATER_FOR_VIEW_VS_INPUT I)
{
    SIMWATER_FOR_VIEW_VS_OUTPUT O = (SIMWATER_FOR_VIEW_PS_INPUT)0;
    float3 wpos = mul(fWorld, float4(I.position.xyz, 1.0));
    O.position = mul(float4(wpos, 1.0), fViewProj);
    O.color = I.color;
    O.texcoord2 = I.texcoord2;
    return O;
}


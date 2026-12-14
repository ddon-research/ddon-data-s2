float4 __reserved0 : register(c0);
struct SYSTEM_OUTPUT
{
    float4 position : POSITION;
    float2 texcoord : TEXCOORD;
    float4 color : COLOR;
    float2 texcoord1 : TEXCOORD1;
    float2 texcoord2 : TEXCOORD2;
    float2 texcoord3 : TEXCOORD3;
};
float4 CBScreen__packed1;

SYSTEM_OUTPUT VS_FXAA3(float3 position : POSITION, float2 texcoord : TEXCOORD, float4 color : COLOR)
{
    SYSTEM_OUTPUT O = (SYSTEM_OUTPUT)0;
    O.position = float4(position, 1);
    O.texcoord = texcoord;
    O.texcoord1 = texcoord.xy - CBScreen__packed1.zw.xy * 0.5;
    O.texcoord2 = texcoord.xy + CBScreen__packed1.zw.xy * 0.5;
    return O;
}


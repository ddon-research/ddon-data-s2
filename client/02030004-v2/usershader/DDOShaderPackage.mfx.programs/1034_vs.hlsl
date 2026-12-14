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

SYSTEM_OUTPUT VS_SystemDownSample16(float3 position : POSITION, float2 texcoord : TEXCOORD)
{
    SYSTEM_OUTPUT O = (SYSTEM_OUTPUT)0;
    float2 rhs = CBScreen__packed1.zw * 0.25;
    O.position = float4(position, 1);
    O.texcoord = texcoord + float2(rhs.x * 1, rhs.y * 1);
    O.texcoord1 = texcoord + float2(rhs.x * 3, rhs.y * 1);
    O.texcoord2 = texcoord + float2(rhs.x * 1, rhs.y * 3);
    O.texcoord3 = texcoord + float2(rhs.x * 3, rhs.y * 3);
    return O;
}


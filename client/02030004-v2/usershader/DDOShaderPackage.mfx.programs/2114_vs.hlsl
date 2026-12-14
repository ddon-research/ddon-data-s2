float4 __reserved0 : register(c0);
struct IA_FILTER
{
    float2 position : POSITION;
    float2 texcoord0 : TEXCOORD;
    float2 texcoord1 : TEXCOORD1;
    float4 color : COLOR;
};
struct FILTER_OUTPUT_16
{
    float4 position : POSITION;
    float4 texcoord0 : TEXCOORD;
    float4 texcoord1 : TEXCOORD1;
    float4 texcoord2 : TEXCOORD2;
    float4 texcoord3 : TEXCOORD3;
    float4 texcoord4 : TEXCOORD4;
    float4 texcoord5 : TEXCOORD5;
    float4 texcoord6 : TEXCOORD6;
    float4 texcoord7 : TEXCOORD7;
};
float4 CBScreen__packed1;

FILTER_OUTPUT_16 VS_AvgLog16(IA_FILTER I)
{
    FILTER_OUTPUT_16 O = (FILTER_OUTPUT_16)0;
    float2 rhs = CBScreen__packed1.zw * 0.25;
    float2 texcoord = I.texcoord0;
    O.position = float4(I.position, 0, 1);
    O.texcoord0 = float4(texcoord + float2(rhs.x * 0, rhs.y * 0), texcoord + float2(rhs.x * 0, rhs.y * 1));
    O.texcoord1 = float4(texcoord + float2(rhs.x * 0, rhs.y * 2), texcoord + float2(rhs.x * 0, rhs.y * 3));
    O.texcoord2 = float4(texcoord + float2(rhs.x * 1, rhs.y * 0), texcoord + float2(rhs.x * 1, rhs.y * 1));
    O.texcoord3 = float4(texcoord + float2(rhs.x * 1, rhs.y * 2), texcoord + float2(rhs.x * 1, rhs.y * 3));
    O.texcoord4 = float4(texcoord + float2(rhs.x * 2, rhs.y * 0), texcoord + float2(rhs.x * 2, rhs.y * 1));
    O.texcoord5 = float4(texcoord + float2(rhs.x * 2, rhs.y * 2), texcoord + float2(rhs.x * 2, rhs.y * 3));
    O.texcoord6 = float4(texcoord + float2(rhs.x * 3, rhs.y * 0), texcoord + float2(rhs.x * 3, rhs.y * 1));
    O.texcoord7 = float4(texcoord + float2(rhs.x * 3, rhs.y * 2), texcoord + float2(rhs.x * 3, rhs.y * 3));
    return O;
}


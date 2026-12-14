float4 __reserved0 : register(c0);
struct IA_FILTER
{
    float2 position : POSITION;
    float2 texcoord0 : TEXCOORD;
    float2 texcoord1 : TEXCOORD1;
    float4 color : COLOR;
};
struct FILTER_OUT
{
    float4 svposition : POSITION;
    float2 texcoord : TEXCOORD;
    float2 texcoord1 : TEXCOORD1;
    float2 sposition : TEXCOORD2;
    float4 color : COLOR;
};

float2 FFilterTexcoord(IA_FILTER I)
{
    return I.texcoord0;
}

FILTER_OUT VS_Filter(IA_FILTER I)
{
    FILTER_OUT O = (FILTER_OUT)0;
    O.svposition = float4(I.position, 0, 1);
    O.texcoord = FFilterTexcoord(I);
    O.color = I.color;
    O.sposition = I.position;
    O.texcoord1 = I.texcoord1;
    return O;
}


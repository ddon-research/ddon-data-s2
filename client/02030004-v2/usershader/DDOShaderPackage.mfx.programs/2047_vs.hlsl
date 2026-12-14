float4 __reserved0 : register(c0);
struct IA_FILTER
{
    float2 position : POSITION;
    float2 texcoord0 : TEXCOORD;
    float2 texcoord1 : TEXCOORD1;
    float4 color : COLOR;
};
struct TVNOISE_FILTER_OUTPUT
{
    float4 position : POSITION;
    float2 texcoord0 : TEXCOORD;
    float2 texcoord1 : TEXCOORD1;
};

TVNOISE_FILTER_OUTPUT VS_TVNoiseFilter(IA_FILTER I)
{
    TVNOISE_FILTER_OUTPUT O = (TVNOISE_FILTER_OUTPUT)0;
    O.position = float4(I.position, 0, 1);
    O.texcoord0 = I.texcoord0;
    O.texcoord1 = I.texcoord1;
    return O;
}


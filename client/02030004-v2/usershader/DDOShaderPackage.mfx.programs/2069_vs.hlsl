float4 __reserved0 : register(c0);
struct IA_FILTER1
{
    float2 position : POSITION;
    float2 texcoord0 : TEXCOORD;
    float4 color : COLOR;
};
struct VARIANCE_FILTER_OUTPUT
{
    float4 svposition : POSITION;
    float2 texcoord : TEXCOORD;
};

VARIANCE_FILTER_OUTPUT VS_VarianceFilter(IA_FILTER1 I)
{
    VARIANCE_FILTER_OUTPUT O = (VARIANCE_FILTER_OUTPUT)0;
    O.svposition = float4(I.position, 0, 1);
    O.texcoord = I.texcoord0;
    return O;
}


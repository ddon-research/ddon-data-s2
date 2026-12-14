float4 __reserved0 : register(c0);
struct IA_FILTER
{
    float2 position : POSITION;
    float2 texcoord0 : TEXCOORD;
    float2 texcoord1 : TEXCOORD1;
    float4 color : COLOR;
};
struct TANGENT_FILTER_OUT
{
    float4 position : POSITION;
    float2 texcoord1 : TEXCOORD1;
};

TANGENT_FILTER_OUT VS_TangentFilter(IA_FILTER I)
{
    TANGENT_FILTER_OUT O = (TANGENT_FILTER_OUT)0;
    O.position = float4(I.position, 0, 1);
    O.texcoord1 = I.texcoord0;
    return O;
}


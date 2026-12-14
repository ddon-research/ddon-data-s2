float4 __reserved0 : register(c0);
struct MIRAGE_FILTER_PS_INPUT
{
    float4 svposition;
    float3 position : TEXCOORD;
    float3 w_pos : TEXCOORD1;
    float2 texcoord : TEXCOORD2;
};

float4 __impl_PS_MirageSect(MIRAGE_FILTER_PS_INPUT I)
{
    return float4(0.0, 0.0, 0.0, 1.0);
}

struct __VPOS_MIRAGE_FILTER_PS_INPUT
{
    float2 svposition : VPOS;
    float3 position : TEXCOORD;
    float3 w_pos : TEXCOORD1;
    float2 texcoord : TEXCOORD2;
};
float4 PS_MirageSect(__VPOS_MIRAGE_FILTER_PS_INPUT __in_I) : COLOR
{
    MIRAGE_FILTER_PS_INPUT I = (MIRAGE_FILTER_PS_INPUT)0;
    I.svposition = float4(__in_I.svposition, 0.0, 1.0);
    I.position = __in_I.position;
    I.w_pos = __in_I.w_pos;
    I.texcoord = __in_I.texcoord;
    return __impl_PS_MirageSect(I);
}

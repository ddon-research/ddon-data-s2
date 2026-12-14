float4 __reserved0 : register(c0);
struct MIRAGE_HEAT_PS_INPUT
{
    float4 svposition;
};

float4 __impl_PS_HeatDepth(MIRAGE_HEAT_PS_INPUT I)
{
    float4 ret = float4(0.0, 0.0, 1.0, 1.0);
    return ret;
}

struct __VPOS_MIRAGE_HEAT_PS_INPUT
{
    float2 svposition : VPOS;
};
float4 PS_HeatDepth(__VPOS_MIRAGE_HEAT_PS_INPUT __in_I) : COLOR
{
    MIRAGE_HEAT_PS_INPUT I = (MIRAGE_HEAT_PS_INPUT)0;
    I.svposition = float4(__in_I.svposition, 0.0, 1.0);
    return __impl_PS_HeatDepth(I);
}

float4 __reserved0 : register(c0);
struct VARIANCE_FILTER_OUTPUT
{
    float4 svposition;
    float2 texcoord : TEXCOORD;
};

float4 FVarianceFilter(float2 texcoord)
{
    return (float4)0;
}

float4 __impl_PS_VarianceFilter(VARIANCE_FILTER_OUTPUT I)
{
    return FVarianceFilter(I.texcoord);
}

struct __VPOS_VARIANCE_FILTER_OUTPUT
{
    float2 svposition : VPOS;
    float2 texcoord : TEXCOORD;
};
float4 PS_VarianceFilter(__VPOS_VARIANCE_FILTER_OUTPUT __in_I) : COLOR
{
    VARIANCE_FILTER_OUTPUT I = (VARIANCE_FILTER_OUTPUT)0;
    I.svposition = float4(__in_I.svposition, 0.0, 1.0);
    I.texcoord = __in_I.texcoord;
    return __impl_PS_VarianceFilter(I);
}

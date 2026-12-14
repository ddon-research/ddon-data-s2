float4 __reserved0 : register(c0);
struct CUBEMAP_VARIANCE_FILTER_OUTPUT
{
    float4 svposition;
    float3 dir0 : TEXCOORD;
    float3 dir1 : TEXCOORD1;
};

float4 FCubeMapVarianceFilter(float3 dir0, float3 dir1)
{
    return (float4)0;
}

float4 __impl_PS_CubeMapVarianceFilter(CUBEMAP_VARIANCE_FILTER_OUTPUT I)
{
    return FCubeMapVarianceFilter(I.dir0, I.dir1);
}

struct __VPOS_CUBEMAP_VARIANCE_FILTER_OUTPUT
{
    float2 svposition : VPOS;
    float3 dir0 : TEXCOORD;
    float3 dir1 : TEXCOORD1;
};
float4 PS_CubeMapVarianceFilter(__VPOS_CUBEMAP_VARIANCE_FILTER_OUTPUT __in_I) : COLOR
{
    CUBEMAP_VARIANCE_FILTER_OUTPUT I = (CUBEMAP_VARIANCE_FILTER_OUTPUT)0;
    I.svposition = float4(__in_I.svposition, 0.0, 1.0);
    I.dir0 = __in_I.dir0;
    I.dir1 = __in_I.dir1;
    return __impl_PS_CubeMapVarianceFilter(I);
}

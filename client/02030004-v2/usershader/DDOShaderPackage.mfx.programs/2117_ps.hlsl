float4 __reserved0 : register(c0);
struct FILTER_OUTPUT_16
{
    float4 position;
    float4 texcoord0 : TEXCOORD;
    float4 texcoord1 : TEXCOORD1;
    float4 texcoord2 : TEXCOORD2;
    float4 texcoord3 : TEXCOORD3;
    float4 texcoord4 : TEXCOORD4;
    float4 texcoord5 : TEXCOORD5;
    float4 texcoord6 : TEXCOORD6;
    float4 texcoord7 : TEXCOORD7;
};
sampler2D SSWrapPoint__tBaseMap;

float4 __impl_PS_AvgLogInit(FILTER_OUTPUT_16 I)
{
    const float3 RGB2Y = float3(+0.29901, +0.587, +0.114);
    const float EPSILON = 1e-5;
    float l0 = dot(RGB2Y, tex2D(SSWrapPoint__tBaseMap, I.texcoord0.xy));
    float l1 = dot(RGB2Y, tex2D(SSWrapPoint__tBaseMap, I.texcoord0.zw));
    float l2 = dot(RGB2Y, tex2D(SSWrapPoint__tBaseMap, I.texcoord1.xy));
    float l3 = dot(RGB2Y, tex2D(SSWrapPoint__tBaseMap, I.texcoord1.zw));
    float lavg = log(EPSILON + l0) + log(EPSILON + l1) + log(EPSILON + l2) + log(EPSILON + l3);
    return float4(lavg * 0.25, 0, 0, 0);
}

struct __VPOS_FILTER_OUTPUT_16
{
    float2 position : VPOS;
    float4 texcoord0 : TEXCOORD;
    float4 texcoord1 : TEXCOORD1;
    float4 texcoord2 : TEXCOORD2;
    float4 texcoord3 : TEXCOORD3;
    float4 texcoord4 : TEXCOORD4;
    float4 texcoord5 : TEXCOORD5;
    float4 texcoord6 : TEXCOORD6;
    float4 texcoord7 : TEXCOORD7;
};
float4 PS_AvgLogInit(__VPOS_FILTER_OUTPUT_16 __in_I) : COLOR
{
    FILTER_OUTPUT_16 I = (FILTER_OUTPUT_16)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.texcoord0 = __in_I.texcoord0;
    I.texcoord1 = __in_I.texcoord1;
    I.texcoord2 = __in_I.texcoord2;
    I.texcoord3 = __in_I.texcoord3;
    I.texcoord4 = __in_I.texcoord4;
    I.texcoord5 = __in_I.texcoord5;
    I.texcoord6 = __in_I.texcoord6;
    I.texcoord7 = __in_I.texcoord7;
    return __impl_PS_AvgLogInit(I);
}

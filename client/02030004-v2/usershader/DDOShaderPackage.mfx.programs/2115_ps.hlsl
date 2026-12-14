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

float4 __impl_PS_AvgLog16(FILTER_OUTPUT_16 I)
{
    float l0 = tex2D(SSWrapPoint__tBaseMap, I.texcoord0.xy);
    float l1 = tex2D(SSWrapPoint__tBaseMap, I.texcoord0.zw);
    float l2 = tex2D(SSWrapPoint__tBaseMap, I.texcoord1.xy);
    float l3 = tex2D(SSWrapPoint__tBaseMap, I.texcoord1.zw);
    float l4 = tex2D(SSWrapPoint__tBaseMap, I.texcoord2.xy);
    float l5 = tex2D(SSWrapPoint__tBaseMap, I.texcoord2.zw);
    float l6 = tex2D(SSWrapPoint__tBaseMap, I.texcoord3.xy);
    float l7 = tex2D(SSWrapPoint__tBaseMap, I.texcoord3.zw);
    float l8 = tex2D(SSWrapPoint__tBaseMap, I.texcoord4.xy);
    float l9 = tex2D(SSWrapPoint__tBaseMap, I.texcoord4.zw);
    float l10 = tex2D(SSWrapPoint__tBaseMap, I.texcoord5.xy);
    float l11 = tex2D(SSWrapPoint__tBaseMap, I.texcoord5.zw);
    float l12 = tex2D(SSWrapPoint__tBaseMap, I.texcoord6.xy);
    float l13 = tex2D(SSWrapPoint__tBaseMap, I.texcoord6.zw);
    float l14 = tex2D(SSWrapPoint__tBaseMap, I.texcoord7.xy);
    float l15 = tex2D(SSWrapPoint__tBaseMap, I.texcoord7.zw);
    float lavg = (l0 + l1 + l2 + l3 + l4 + l5 + l6 + l7 + l8 + l9 + l10 + l11 + l12 + l13 + l14 + l15) * (1.0 / 16.0);
    return float4(lavg, 0, 0, 0);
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
float4 PS_AvgLog16(__VPOS_FILTER_OUTPUT_16 __in_I) : COLOR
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
    return __impl_PS_AvgLog16(I);
}

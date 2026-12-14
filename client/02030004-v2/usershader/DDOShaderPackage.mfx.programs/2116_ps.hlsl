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
float4 CBToneMapFilter__packed0;
sampler2D SSWrapPoint__tBaseMap;
sampler2D SSWrapPoint__tFilterTempMap1;

float4 __impl_PS_AvgLogFinal(FILTER_OUTPUT_16 I)
{
    float l0 = tex2D(SSWrapPoint__tBaseMap, float2(0.0, 0));
    float l1 = tex2D(SSWrapPoint__tBaseMap, float2(0.25, 0));
    float l2 = tex2D(SSWrapPoint__tBaseMap, float2(0.5, 0));
    float l3 = tex2D(SSWrapPoint__tBaseMap, float2(0.75, 0));
    float l4 = tex2D(SSWrapPoint__tBaseMap, float2(0.0, 0.25));
    float l5 = tex2D(SSWrapPoint__tBaseMap, float2(0.25, 0.25));
    float l6 = tex2D(SSWrapPoint__tBaseMap, float2(0.5, 0.25));
    float l7 = tex2D(SSWrapPoint__tBaseMap, float2(0.75, 0.25));
    float l8 = tex2D(SSWrapPoint__tBaseMap, float2(0.0, 0.5));
    float l9 = tex2D(SSWrapPoint__tBaseMap, float2(0.25, 0.5));
    float l10 = tex2D(SSWrapPoint__tBaseMap, float2(0.5, 0.5));
    float l11 = tex2D(SSWrapPoint__tBaseMap, float2(0.75, 0.5));
    float l12 = tex2D(SSWrapPoint__tBaseMap, float2(0.0, 0.75));
    float l13 = tex2D(SSWrapPoint__tBaseMap, float2(0.25, 0.75));
    float l14 = tex2D(SSWrapPoint__tBaseMap, float2(0.5, 0.75));
    float l15 = tex2D(SSWrapPoint__tBaseMap, float2(0.75, 0.75));
    float lavg = exp(-(l0 + l1 + l2 + l3 + l4 + l5 + l6 + l7 + l8 + l9 + l10 + l11 + l12 + l13 + l14 + l15) * (1.0 / 16.0));
    l0 = tex2D(SSWrapPoint__tFilterTempMap1, float2(0.0, 0));
    l1 = tex2D(SSWrapPoint__tFilterTempMap1, float2(0.25, 0));
    l2 = tex2D(SSWrapPoint__tFilterTempMap1, float2(0.5, 0));
    l3 = tex2D(SSWrapPoint__tFilterTempMap1, float2(0.75, 0));
    l4 = tex2D(SSWrapPoint__tFilterTempMap1, float2(0.0, 0.25));
    l5 = tex2D(SSWrapPoint__tFilterTempMap1, float2(0.25, 0.25));
    l6 = tex2D(SSWrapPoint__tFilterTempMap1, float2(0.5, 0.25));
    l7 = tex2D(SSWrapPoint__tFilterTempMap1, float2(0.75, 0.25));
    l8 = tex2D(SSWrapPoint__tFilterTempMap1, float2(0.0, 0.5));
    l9 = tex2D(SSWrapPoint__tFilterTempMap1, float2(0.25, 0.5));
    l10 = tex2D(SSWrapPoint__tFilterTempMap1, float2(0.5, 0.5));
    l11 = tex2D(SSWrapPoint__tFilterTempMap1, float2(0.75, 0.5));
    l12 = tex2D(SSWrapPoint__tFilterTempMap1, float2(0.0, 0.75));
    l13 = tex2D(SSWrapPoint__tFilterTempMap1, float2(0.25, 0.75));
    l14 = tex2D(SSWrapPoint__tFilterTempMap1, float2(0.5, 0.75));
    l15 = tex2D(SSWrapPoint__tFilterTempMap1, float2(0.75, 0.75));
    float lavgc = exp(-((l0 + l1 + l2 + l3 + l4 + l5 + l6 + l7 + l8 + l9 + l10 + l11 + l12 + l13 + l14 + l15) * (1.0 / 16.0)));
    return float4(lerp(lavg, lavgc, CBToneMapFilter__packed0.x) * CBToneMapFilter__packed0.y, 1, 1, 1);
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
float4 PS_AvgLogFinal(__VPOS_FILTER_OUTPUT_16 __in_I) : COLOR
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
    return __impl_PS_AvgLogFinal(I);
}

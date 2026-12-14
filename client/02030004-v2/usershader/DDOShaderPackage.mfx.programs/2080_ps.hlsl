float4 __reserved0 : register(c0);
struct BLOOM_FILTER_OUTPUT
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
float4 fBloomGaussWeights[2];
sampler2D SSBorderPoint__tBaseMap;

float4 __impl_PS_BloomGaussBlur(BLOOM_FILTER_OUTPUT I)
{
    float3 c = fBloomGaussWeights[0].x * tex2D(SSBorderPoint__tBaseMap, I.texcoord0.xy).xyz;
    c += fBloomGaussWeights[0].y * (tex2D(SSBorderPoint__tBaseMap, I.texcoord1.xy).xyz + tex2D(SSBorderPoint__tBaseMap, I.texcoord1.zw).xyz);
    c += fBloomGaussWeights[0].z * (tex2D(SSBorderPoint__tBaseMap, I.texcoord2.xy).xyz + tex2D(SSBorderPoint__tBaseMap, I.texcoord2.zw).xyz);
    c += fBloomGaussWeights[0].w * (tex2D(SSBorderPoint__tBaseMap, I.texcoord3.xy).xyz + tex2D(SSBorderPoint__tBaseMap, I.texcoord3.zw).xyz);
    c += fBloomGaussWeights[1].x * (tex2D(SSBorderPoint__tBaseMap, I.texcoord4.xy).xyz + tex2D(SSBorderPoint__tBaseMap, I.texcoord4.zw).xyz);
    c += fBloomGaussWeights[1].y * (tex2D(SSBorderPoint__tBaseMap, I.texcoord5.xy).xyz + tex2D(SSBorderPoint__tBaseMap, I.texcoord5.zw).xyz);
    c += fBloomGaussWeights[1].z * (tex2D(SSBorderPoint__tBaseMap, I.texcoord6.xy).xyz + tex2D(SSBorderPoint__tBaseMap, I.texcoord6.zw).xyz);
    c += fBloomGaussWeights[1].w * (tex2D(SSBorderPoint__tBaseMap, I.texcoord7.xy).xyz + tex2D(SSBorderPoint__tBaseMap, I.texcoord7.zw).xyz);
    return float4(c, 1);
}

struct __VPOS_BLOOM_FILTER_OUTPUT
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
float4 PS_BloomGaussBlur(__VPOS_BLOOM_FILTER_OUTPUT __in_I) : COLOR
{
    BLOOM_FILTER_OUTPUT I = (BLOOM_FILTER_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.texcoord0 = __in_I.texcoord0;
    I.texcoord1 = __in_I.texcoord1;
    I.texcoord2 = __in_I.texcoord2;
    I.texcoord3 = __in_I.texcoord3;
    I.texcoord4 = __in_I.texcoord4;
    I.texcoord5 = __in_I.texcoord5;
    I.texcoord6 = __in_I.texcoord6;
    I.texcoord7 = __in_I.texcoord7;
    return __impl_PS_BloomGaussBlur(I);
}

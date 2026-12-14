float4 __reserved0 : register(c0);
sampler2D SSLinear__tBaseMap;
sampler2D SSLinear__tFilterTempMap1;
sampler2D SSLinear__tFilterTempMap2;
sampler2D SSPoint__tBlendMap;

float4 __impl_PS_BloomGather(float4 svposition, float2 texcoord)
{
    float3 glare = tex2D(SSLinear__tBaseMap, texcoord).xyz + tex2D(SSLinear__tFilterTempMap1, texcoord).xyz + tex2D(SSLinear__tFilterTempMap2, texcoord).xyz + tex2D(SSPoint__tBlendMap, texcoord).xyz;
    return float4(glare, 1);
}

float4 PS_BloomGather(float2 __vpos_svposition : VPOS, float2 texcoord : TEXCOORD) : COLOR
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_BloomGather(svposition, texcoord);
}

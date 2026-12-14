float4 __reserved0 : register(c0);
sampler2D SSPoint__tBaseMap;
sampler2D SSPoint__tBlendMap;
sampler2D SSLinear__tReductionBlendMap;

float3 FToneMap(float3 c)
{
    return c;
}

float3 FDithering(float3 src, float2 svsvposition)
{
    return src;
}

float FLuminance(float4 c)
{
    return c.w;
}

float4 __impl_PS_SystemToneMap(float4 svposition, float2 texcoord)
{
    float4 color = tex2D(SSPoint__tBaseMap, texcoord);
    float4 blend = tex2D(SSPoint__tBlendMap, texcoord);
    float4 reduction = tex2D(SSLinear__tReductionBlendMap, texcoord);
    color.xyz *= blend.w;
    color.xyz += blend.xyz;
    color.xyz *= reduction.w;
    color.xyz += reduction.xyz;
    color.xyz = saturate(FToneMap(color.xyz));
    color.xyz = FDithering(color.xyz, svposition.xy);
    color.w = FLuminance(color);
    return color;
}

float4 PS_SystemToneMap(float2 __vpos_svposition : VPOS, float2 texcoord : TEXCOORD) : COLOR
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_SystemToneMap(svposition, texcoord);
}

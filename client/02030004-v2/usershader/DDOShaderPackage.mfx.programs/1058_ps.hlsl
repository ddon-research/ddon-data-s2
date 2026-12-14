float4 __reserved0 : register(c0);
struct SYSTEM_DEPTHOUT
{
    float4 color : COLOR;
    float depth : DEPTH;
};
sampler2D SSPoint__tBaseMap;
sampler2D SSPoint__tBlendMap;
sampler2D SSLinear__tReductionBlendMap;
sampler2D SSPoint__tDepthMap;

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

SYSTEM_DEPTHOUT __impl_PS_SystemToneMapDepth(float4 svposition, float2 texcoord)
{
    float4 color = tex2D(SSPoint__tBaseMap, texcoord);
    float4 blend = tex2D(SSPoint__tBlendMap, texcoord);
    float4 reduction = tex2D(SSLinear__tReductionBlendMap, texcoord);
    color.xyz *= blend.w;
    color.xyz += blend.xyz;
    color.xyz *= reduction.w;
    color.xyz += reduction.xyz;
    SYSTEM_DEPTHOUT O = (SYSTEM_DEPTHOUT)0;
    O.color = float4(saturate(FToneMap(color.xyz)), color.w);
    O.color.xyz = FDithering(O.color.xyz, svposition.xy);
    O.color.w = FLuminance(O.color);
    O.depth = tex2D(SSPoint__tDepthMap, texcoord).x;
    return O;
}

SYSTEM_DEPTHOUT PS_SystemToneMapDepth(float2 __vpos_svposition : VPOS, float2 texcoord : TEXCOORD)
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_SystemToneMapDepth(svposition, texcoord);
}

float4 __reserved0 : register(c0);
struct SYSTEM_DEPTHOUT
{
    float4 color : COLOR;
    float depth : DEPTH;
};
float fDepthCopyBias;
sampler2D SSPoint__tDepthMap;
float4 __tDepthMap__invsize;

SYSTEM_DEPTHOUT __impl_PS_SystemDepthDownSample(float4 svposition, float2 texcoord)
{
    SYSTEM_DEPTHOUT O = (SYSTEM_DEPTHOUT)0;
    float d0 = tex2D(SSPoint__tDepthMap, texcoord + int2(0, 0) * __tDepthMap__invsize.xy).x;
    float d1 = tex2D(SSPoint__tDepthMap, texcoord + int2(1, 0) * __tDepthMap__invsize.xy).x;
    float d2 = tex2D(SSPoint__tDepthMap, texcoord + int2(0, 1) * __tDepthMap__invsize.xy).x;
    float d3 = tex2D(SSPoint__tDepthMap, texcoord + int2(1, 1) * __tDepthMap__invsize.xy).x;
    O.depth = max(max(d0, d1), max(d2, d3)) + fDepthCopyBias;
    return O;
}

SYSTEM_DEPTHOUT PS_SystemDepthDownSample(float2 __vpos_svposition : VPOS, float2 texcoord : TEXCOORD)
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_SystemDepthDownSample(svposition, texcoord);
}

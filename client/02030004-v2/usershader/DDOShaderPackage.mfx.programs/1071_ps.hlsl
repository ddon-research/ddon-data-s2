float4 __reserved0 : register(c0);
struct SYSTEM_DEPTHOUT
{
    float4 color : COLOR;
    float depth : DEPTH;
};
sampler2D SSPoint__tDepthMap;

SYSTEM_DEPTHOUT __impl_PS_SystemPS3AADepthCopy(float4 svposition, float2 texcoord)
{
    SYSTEM_DEPTHOUT O = (SYSTEM_DEPTHOUT)0;
    float2 d0 = tex2D(SSPoint__tDepthMap, texcoord - float2(0.25 / 2560.0, 0.25 / 720.0).x);
    float2 d1 = tex2D(SSPoint__tDepthMap, texcoord + float2(0.25 / 2560.0, 0.25 / 720.0).x);
    O.depth = (d0 + d1) / 2.0;
    return O;
}

SYSTEM_DEPTHOUT PS_SystemPS3AADepthCopy(float2 __vpos_svposition : VPOS, float2 texcoord : TEXCOORD)
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_SystemPS3AADepthCopy(svposition, texcoord);
}

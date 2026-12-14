float4 __reserved0 : register(c0);
struct SYSTEM_DEPTHOUT
{
    float4 color : COLOR;
    float depth : DEPTH;
};
float fDepthCopyBias;
sampler2D SSPoint__tDepthMap;

SYSTEM_DEPTHOUT __impl_PS_SystemDepthCopy(float4 svposition, float2 texcoord)
{
    SYSTEM_DEPTHOUT O = (SYSTEM_DEPTHOUT)0;
    O.depth = tex2D(SSPoint__tDepthMap, texcoord).x + fDepthCopyBias;
    return O;
}

SYSTEM_DEPTHOUT PS_SystemDepthCopy(float2 __vpos_svposition : VPOS, float2 texcoord : TEXCOORD)
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_SystemDepthCopy(svposition, texcoord);
}

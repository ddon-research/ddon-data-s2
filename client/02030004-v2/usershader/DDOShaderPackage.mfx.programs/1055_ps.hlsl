float4 __reserved0 : register(c0);
struct SYSTEM_DEPTHOUT
{
    float4 color : COLOR;
    float depth : DEPTH;
};
float4x4 fProj;
sampler2D SSPoint__tBaseMap;
sampler2D SSPoint__tDepthMap;
sampler2D SSPoint__tTestMap;
sampler2D SSPoint__tBlendMap;

float calcViewDepth(float sz)
{
    return fProj._m32 * (1.0 / (sz + fProj._m22));
}

SYSTEM_DEPTHOUT __impl_PS_SystemMiniDepthCopy(float4 svposition, float2 texcoord)
{
    SYSTEM_DEPTHOUT O = (SYSTEM_DEPTHOUT)0;
    float d1 = tex2D(SSPoint__tBaseMap, texcoord).x;
    float d2 = tex2D(SSPoint__tDepthMap, texcoord).x;
    float d3 = tex2D(SSPoint__tTestMap, texcoord).x;
    float d4 = tex2D(SSPoint__tBlendMap, texcoord).x;
    float dm = max(max(d1, d2), max(d3, d4));
    float vz = -(calcViewDepth(dm) + 20.0);
    dm = (fProj._m22 * vz + fProj._m32) / (fProj._m23 * vz) + 1e-6;
    O.depth = 1.0 - dm;
    return O;
}

SYSTEM_DEPTHOUT PS_SystemMiniDepthCopy(float2 __vpos_svposition : VPOS, float2 texcoord : TEXCOORD)
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_SystemMiniDepthCopy(svposition, texcoord);
}

float4 __reserved0 : register(c0);
struct SB_OUTPUT
{
    float4 position;
    float2 texCoord : TEXCOORD;
};
sampler2D SSPoint__tSoftBodySrcTex1;
float4 __tSoftBodySrcTex1__invsize;

float4 __impl_SbFilterDepthNormPS(SB_OUTPUT IN)
{
    float4 depthNorm = tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex1__invsize.xy, 0, 0));
    if (!(depthNorm.w < 1))
        return depthNorm;
    float depth = 36.0 / 256.0 * depthNorm.w;
    depth += 1.0 / 256.0 * tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(-2, -2) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).w;
    depth += 1.0 / 256.0 * tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(2, -2) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).w;
    depth += 1.0 / 256.0 * tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(-2, 2) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).w;
    depth += 1.0 / 256.0 * tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(2, 2) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).w;
    depth += 16.0 / 256.0 * tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(-1, -1) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).w;
    depth += 16.0 / 256.0 * tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(1, -1) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).w;
    depth += 16.0 / 256.0 * tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(-1, 1) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).w;
    depth += 16.0 / 256.0 * tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(1, 1) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).w;
    depth += 6.0 / 256.0 * tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(-2, 0) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).w;
    depth += 24.0 / 256.0 * tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(-1, 0) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).w;
    depth += 24.0 / 256.0 * tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(1, 0) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).w;
    depth += 6.0 / 256.0 * tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(2, 0) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).w;
    depth += 6.0 / 256.0 * tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(0, -2) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).w;
    depth += 24.0 / 256.0 * tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(0, -1) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).w;
    depth += 24.0 / 256.0 * tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(0, 1) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).w;
    depth += 6.0 / 256.0 * tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(0, 2) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).w;
    depth += 4.0 / 256.0 * tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(-2, 1) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).w;
    depth += 4.0 / 256.0 * tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(2, 1) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).w;
    depth += 4.0 / 256.0 * tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(-2, -1) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).w;
    depth += 4.0 / 256.0 * tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(2, -1) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).w;
    depth += 4.0 / 256.0 * tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(1, -2) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).w;
    depth += 4.0 / 256.0 * tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(1, 2) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).w;
    depth += 4.0 / 256.0 * tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(-1, -2) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).w;
    depth += 4.0 / 256.0 * tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(-1, 2) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).w;
    return float4(depthNorm.xyz, depth);
}

struct __VPOS_SB_OUTPUT
{
    float2 position : VPOS;
    float2 texCoord : TEXCOORD;
};
float4 SbFilterDepthNormPS(__VPOS_SB_OUTPUT __in_IN) : COLOR
{
    SB_OUTPUT IN = (SB_OUTPUT)0;
    IN.position = float4(__in_IN.position, 0.0, 1.0);
    IN.texCoord = __in_IN.texCoord;
    return __impl_SbFilterDepthNormPS(IN);
}

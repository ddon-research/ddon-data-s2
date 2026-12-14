float4 __reserved0 : register(c0);
struct SB_OUTPUT
{
    float4 position;
    float2 texCoord : TEXCOORD;
};
float4 CBSoftBodyQuad__packed0;
float4 CBSoftBodyRtParam__packed0;
sampler2D SSPoint__tSoftBodySrcTex1;
float4 __tSoftBodySrcTex1__invsize;
sampler2D SSPoint__tSoftBodySrcTex2;
float4 __tSoftBodySrcTex2__invsize;
sampler2D SSPoint__tSoftBodySrcTex4;
float4 __tSoftBodySrcTex4__invsize;

float2 SbIdxToTexCoord(float idx, float2 WH)
{
    float v = floor(idx / WH.x);
    float u = idx - WH.x * v;
    return float2((u + CBSoftBodyQuad__packed0.x) / WH.x, (v + CBSoftBodyQuad__packed0.x) / WH.y);
}

float4 __impl_SbSolveEdgeConst2PS(SB_OUTPUT IN)
{
    float4 xCurr = {0.0, 0.0, 0.0, 0.0};
    float4 xNeighbor = {0.0, 0.0, 0.0, 0.0};
    float4 neighborConst = {0.0, 0.0, 0.0, 0.0};
    float3 xSkin = {0.0, 0.0, 0.0};
    float3 xSkinNe = {0.0, 0.0, 0.0};
    neighborConst = tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex1__invsize.xy, 0, 0));
    xCurr = tex2Dlod(SSPoint__tSoftBodySrcTex2, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex2__invsize.xy, 0, 0));
    xSkin = tex2Dlod(SSPoint__tSoftBodySrcTex4, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex4__invsize.xy, 0, 0)).xyz;
    if (neighborConst.x >= 0)
    {
        float2 texcoord = SbIdxToTexCoord(neighborConst.x, float2(CBSoftBodyQuad__packed0.y, CBSoftBodyQuad__packed0.z));
        xNeighbor = tex2Dlod(SSPoint__tSoftBodySrcTex2, float4(texcoord + int2(0, 0) * __tSoftBodySrcTex2__invsize.xy, 0, 0));
        xSkinNe = tex2Dlod(SSPoint__tSoftBodySrcTex4, float4(texcoord + int2(0, 0) * __tSoftBodySrcTex4__invsize.xy, 0, 0)).xyz;
        float3 delta = xCurr.xyz - xNeighbor.xyz;
        float deltaSq = dot(delta, delta);
        float3 restdelta = xSkin - xSkinNe;
        float restlengthSq = dot(restdelta, restdelta);
        float w = abs(xCurr.w) + neighborConst.z * 10.0;
        float nw = abs(xNeighbor.w) + neighborConst.w * 10.0;
        delta *= w * (deltaSq - restlengthSq) / (w * (deltaSq + restlengthSq) + nw * (deltaSq + restlengthSq));
        xCurr.xyz += -delta * CBSoftBodyRtParam__packed0.x;
        if (deltaSq > 20.0 * restlengthSq)
            xCurr.w = -abs(xCurr.w);
        else
            xCurr.w = abs(xCurr.w);
    }
    return xCurr;
}

struct __VPOS_SB_OUTPUT
{
    float2 position : VPOS;
    float2 texCoord : TEXCOORD;
};
float4 SbSolveEdgeConst2PS(__VPOS_SB_OUTPUT __in_IN) : COLOR
{
    SB_OUTPUT IN = (SB_OUTPUT)0;
    IN.position = float4(__in_IN.position, 0.0, 1.0);
    IN.texCoord = __in_IN.texCoord;
    return __impl_SbSolveEdgeConst2PS(IN);
}

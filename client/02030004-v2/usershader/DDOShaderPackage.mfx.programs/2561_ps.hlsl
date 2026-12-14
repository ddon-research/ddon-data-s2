float4 __reserved0 : register(c0);
struct SB_OUTPUT
{
    float4 position;
    float2 texCoord : TEXCOORD;
};
float4 CBSoftBodyQuad__packed0;
float fSbSRH;
sampler2D SSPoint__tSoftBodySrcTex1;
float4 __tSoftBodySrcTex1__invsize;
sampler2D SSPoint__tSoftBodySrcTex2;
float4 __tSoftBodySrcTex2__invsize;
sampler2D SSPoint__tSoftBodySrcTex3;
float4 __tSoftBodySrcTex3__invsize;
sampler2D SSPoint__tSoftBodySrcTex4;
float4 __tSoftBodySrcTex4__invsize;

float2 SbIdxToTexCoord(float idx, float2 WH)
{
    float v = floor(idx / WH.x);
    float u = idx - WH.x * v;
    return float2((u + CBSoftBodyQuad__packed0.x) / WH.x, (v + CBSoftBodyQuad__packed0.x) / WH.y);
}

float4 __impl_SbLodTransPS(SB_OUTPUT IN)
{
    float4 transCrd = {0.0, 0.0, 0.0, 0.0};
    float4 transIdx = {0.0, 0.0, 0.0, 0.0};
    float4 x = {0.0, 0.0, 0.0, 0.0};
    transCrd = tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex1__invsize.xy, 0, 0));
    transIdx = tex2Dlod(SSPoint__tSoftBodySrcTex2, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex2__invsize.xy, 0, 0));
    float3 wnv0 = tex2Dlod(SSPoint__tSoftBodySrcTex3, float4(SbIdxToTexCoord(transIdx.x, float2(CBSoftBodyQuad__packed0.w, fSbSRH)) + int2(0, 0) * __tSoftBodySrcTex3__invsize.xy, 0, 0)).xyz;
    float3 wnv1 = tex2Dlod(SSPoint__tSoftBodySrcTex3, float4(SbIdxToTexCoord(transIdx.y, float2(CBSoftBodyQuad__packed0.w, fSbSRH)) + int2(0, 0) * __tSoftBodySrcTex3__invsize.xy, 0, 0)).xyz;
    float3 wnv2 = tex2Dlod(SSPoint__tSoftBodySrcTex3, float4(SbIdxToTexCoord(transIdx.z, float2(CBSoftBodyQuad__packed0.w, fSbSRH)) + int2(0, 0) * __tSoftBodySrcTex3__invsize.xy, 0, 0)).xyz;
    x.w = tex2Dlod(SSPoint__tSoftBodySrcTex4, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex4__invsize.xy, 0, 0)).w;
    float3 n = normalize(cross(wnv2 - wnv0, wnv1 - wnv0));
    float3 c = (wnv0 + wnv1 + wnv2) * (1.0 / 3.0);
    float3 npos = c + n * 5.0;
    x.xyz = wnv0 * transCrd.x + wnv1 * transCrd.y + wnv2 * transCrd.z + npos * transCrd.w;
    return x;
}

struct __VPOS_SB_OUTPUT
{
    float2 position : VPOS;
    float2 texCoord : TEXCOORD;
};
float4 SbLodTransPS(__VPOS_SB_OUTPUT __in_IN) : COLOR
{
    SB_OUTPUT IN = (SB_OUTPUT)0;
    IN.position = float4(__in_IN.position, 0.0, 1.0);
    IN.texCoord = __in_IN.texCoord;
    return __impl_SbLodTransPS(IN);
}

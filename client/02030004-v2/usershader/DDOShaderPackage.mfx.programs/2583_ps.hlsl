float4 __reserved0 : register(c0);
struct SB_OUTPUT
{
    float4 position;
    float2 texCoord : TEXCOORD;
};
struct SB_PSMRTOUT
{
    float4 Color0 : COLOR;
    float4 Color1 : COLOR1;
};
float4 CBSoftBodyQuad__packed0;
float4x4 fSbViewProj1;
float4x4 fSbViewProj2;
float3 fSbViewVecInv1;
float3 fSbViewVecInv2;
sampler2D SSPoint__tSoftBodyTexDepthNorm2;
float4 __tSoftBodyTexDepthNorm2__invsize;
sampler2D SSPoint__tSoftBodyTexDepthNorm1;
float4 __tSoftBodyTexDepthNorm1__invsize;
sampler2D SSPoint__tSoftBodySrcTex1;
float4 __tSoftBodySrcTex1__invsize;
sampler2D SSPoint__tSoftBodySrcTex3;
float4 __tSoftBodySrcTex3__invsize;
sampler2D SSPoint__tSoftBodySrcTex4;
float4 __tSoftBodySrcTex4__invsize;

float SbPositionToTexCoordX(float x, float w)
{
    return 0.5 * (1 + x) + CBSoftBodyQuad__packed0.x / w;
}

float SbPositionToTexCoordY(float y, float h)
{
    return 0.5 * (1 - y) + CBSoftBodyQuad__packed0.x / h;
}

float2 SbPositionToTexCoord(float2 XY, float2 WH)
{
    return float2(SbPositionToTexCoordX(XY.x, WH.x), SbPositionToTexCoordY(XY.y, WH.y));
}

float3 SbNormalUnpackF16(float a)
{
    float2 sinCosPhi;
    float2 s;
    s.y = floor(a / 256.0);
    a = a - s.y * 256.0;
    s.x = floor(a);
    s = s / 255.0 * 2.0 - 1.0;
    sincos(s.x * 3.1415927, sinCosPhi.x, sinCosPhi.y);
    float2 sinCosTheta = float2(sqrt(1.0 - s.y * s.y), s.y);
    return float3(sinCosPhi.y * sinCosTheta.x, sinCosPhi.x * sinCosTheta.x, sinCosTheta.y);
}

float4 SbIscCalcBk(float4 xArg, float4 localPos, float3 viewVecInv, float4 depthNormTex)
{
    float4 xCurr = xArg;
    float4 depthNorm = float4(0, 0, 0, 0);
    depthNorm.xyz = -SbNormalUnpackF16(depthNormTex.z);
    depthNorm.w = depthNormTex.w;
    localPos.z = saturate(localPos.z);
    depthNorm.w = saturate(depthNorm.w);
    float boxDepth = length(viewVecInv);
    viewVecInv = -normalize(viewVecInv);
    if (localPos.z <= depthNorm.w)
    {
        float bias = 1.0;
        float diff = abs(localPos.z - depthNorm.w);
        bias = abs(dot(depthNorm.xyz, viewVecInv));
        float3 aveNorm = bias * depthNorm.xyz + (1.0 - bias) * viewVecInv;
        diff = clamp(diff, 0, boxDepth * 0.1);
        xCurr.xyz += aveNorm * (boxDepth * diff);
    }
    return xCurr;
}

float4 SbIscCalcFt(float4 xArg, float4 localPos, float3 viewVecInv, float4 depthNormTex)
{
    float4 xCurr = xArg;
    float4 depthNorm = depthNormTex;
    depthNorm.xyz = SbNormalUnpackF16(depthNormTex.x);
    depthNorm.w = depthNormTex.y;
    localPos.z = saturate(localPos.z);
    depthNorm.w = saturate(depthNorm.w);
    float boxDepth = length(viewVecInv);
    viewVecInv = normalize(viewVecInv);
    if (localPos.z >= depthNorm.w)
    {
        float bias = 1.0;
        float diff = abs(localPos.z - depthNorm.w);
        bias = abs(dot(depthNorm.xyz, viewVecInv));
        float3 aveNorm = depthNorm.xyz;
        xCurr.xyz += aveNorm * (boxDepth * diff);
    }
    return xCurr;
}

float4 SbIscConstraint(float4 xArg, float iscBit)
{
    float4 xCurr = xArg;
    float4 depthNormTex = float4(0, 0, 0, 0);
    float TEX_DEPTH_NORM_SIZE = 32;
    float bitCheck = iscBit;
    bitCheck = iscBit - 8;
    if (bitCheck >= 0)
    {
        iscBit = bitCheck;
        float4x4 viewProj = fSbViewProj2;
        float3 viewVecInv = fSbViewVecInv2;
        float4 localPos = mul(float4(xCurr.xyz, 1), viewProj);
        float2 texCoord = SbPositionToTexCoord(localPos.xy, float2(TEX_DEPTH_NORM_SIZE, TEX_DEPTH_NORM_SIZE));
        texCoord = clamp(texCoord, 0.0 + 0.25 / TEX_DEPTH_NORM_SIZE, 1.0 - 0.25 / TEX_DEPTH_NORM_SIZE);
        depthNormTex = tex2Dlod(SSPoint__tSoftBodyTexDepthNorm2, float4(texCoord + int2(0, 0) * __tSoftBodyTexDepthNorm2__invsize.xy, 0, 0));
        xCurr = SbIscCalcBk(xCurr, localPos, viewVecInv, depthNormTex);
    }
    bitCheck = iscBit - 4;
    if (bitCheck >= 0)
    {
        iscBit = bitCheck;
        float4x4 viewProj = fSbViewProj2;
        float3 viewVecInv = fSbViewVecInv2;
        float4 localPos = mul(float4(xCurr.xyz, 1), viewProj);
        float2 texCoord = SbPositionToTexCoord(localPos.xy, float2(TEX_DEPTH_NORM_SIZE, TEX_DEPTH_NORM_SIZE));
        texCoord = clamp(texCoord, 0.0 + 0.25 / TEX_DEPTH_NORM_SIZE, 1.0 - 0.25 / TEX_DEPTH_NORM_SIZE);
        depthNormTex = tex2Dlod(SSPoint__tSoftBodyTexDepthNorm2, float4(texCoord + int2(0, 0) * __tSoftBodyTexDepthNorm2__invsize.xy, 0, 0));
        xCurr = SbIscCalcFt(xCurr, localPos, viewVecInv, depthNormTex);
    }
    bitCheck = iscBit - 2;
    if (bitCheck >= 0)
    {
        iscBit = bitCheck;
        float4x4 viewProj = fSbViewProj1;
        float3 viewVecInv = fSbViewVecInv1;
        float4 localPos = mul(float4(xCurr.xyz, 1), viewProj);
        float2 texCoord = SbPositionToTexCoord(localPos.xy, float2(TEX_DEPTH_NORM_SIZE, TEX_DEPTH_NORM_SIZE));
        texCoord = clamp(texCoord, 0.0 + 0.25 / TEX_DEPTH_NORM_SIZE, 1.0 - 0.25 / TEX_DEPTH_NORM_SIZE);
        depthNormTex = tex2Dlod(SSPoint__tSoftBodyTexDepthNorm1, float4(texCoord + int2(0, 0) * __tSoftBodyTexDepthNorm1__invsize.xy, 0, 0));
        xCurr = SbIscCalcBk(xCurr, localPos, viewVecInv, depthNormTex);
    }
    bitCheck = iscBit - 1;
    if (bitCheck >= 0)
    {
        iscBit = bitCheck;
        float4x4 viewProj = fSbViewProj1;
        float3 viewVecInv = fSbViewVecInv1;
        float4 localPos = mul(float4(xCurr.xyz, 1), viewProj);
        float2 texCoord = SbPositionToTexCoord(localPos.xy, float2(TEX_DEPTH_NORM_SIZE, TEX_DEPTH_NORM_SIZE));
        texCoord = clamp(texCoord, 0.0 + 0.25 / TEX_DEPTH_NORM_SIZE, 1.0 - 0.25 / TEX_DEPTH_NORM_SIZE);
        depthNormTex = tex2Dlod(SSPoint__tSoftBodyTexDepthNorm1, float4(texCoord + int2(0, 0) * __tSoftBodyTexDepthNorm1__invsize.xy, 0, 0));
        xCurr = SbIscCalcFt(xCurr, localPos, viewVecInv, depthNormTex);
    }
    return xCurr;
}

SB_PSMRTOUT __impl_SbSolveConstIscPS_XBOX(SB_OUTPUT IN)
{
    SB_PSMRTOUT Output = (SB_PSMRTOUT)0;
    float4 xCurr = {0.0, 0.0, 0.0, 0.0};
    float iscBit = 0;
    xCurr = float4(tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).xy, tex2Dlod(SSPoint__tSoftBodySrcTex3, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex3__invsize.xy, 0, 0)).xy);
    iscBit = tex2Dlod(SSPoint__tSoftBodySrcTex4, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex4__invsize.xy, 0, 0)).y;
    xCurr = SbIscConstraint(xCurr, iscBit);
    Output.Color0 = float4(xCurr.xy, 0.0, 1.0);
    Output.Color1 = float4(xCurr.zw, 0.0, 1.0);
    return Output;
}

struct __VPOS_SB_OUTPUT
{
    float2 position : VPOS;
    float2 texCoord : TEXCOORD;
};
SB_PSMRTOUT SbSolveConstIscPS_XBOX(__VPOS_SB_OUTPUT __in_IN)
{
    SB_OUTPUT IN = (SB_OUTPUT)0;
    IN.position = float4(__in_IN.position, 0.0, 1.0);
    IN.texCoord = __in_IN.texCoord;
    return __impl_SbSolveConstIscPS_XBOX(IN);
}

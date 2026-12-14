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
float4 CBSbExtrapolation__packed0;
float4 CBSoftBodySim__packed0;
sampler2D SSPoint__tSoftBodySrcTex1;
float4 __tSoftBodySrcTex1__invsize;
sampler2D SSPoint__tSoftBodySrcTex4;
float4 __tSoftBodySrcTex4__invsize;
sampler2D SSPoint__tSoftBodySrcTex2;
float4 __tSoftBodySrcTex2__invsize;
sampler2D SSPoint__tSoftBodySrcTex5;
float4 __tSoftBodySrcTex5__invsize;
sampler2D SSPoint__tSoftBodySrcTex3;
float4 __tSoftBodySrcTex3__invsize;
sampler2D SSPoint__tSoftBodySrcTex6;
float4 __tSoftBodySrcTex6__invsize;

SB_PSMRTOUT __impl_SbPsSkinningAddPosPS_XBOX(SB_OUTPUT IN)
{
    SB_PSMRTOUT Output = (SB_PSMRTOUT)0;
    float4 x = float4(tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).xy, tex2Dlod(SSPoint__tSoftBodySrcTex4, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex4__invsize.xy, 0, 0)).xy);
    float3 xPrev = float3(tex2Dlod(SSPoint__tSoftBodySrcTex2, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex2__invsize.xy, 0, 0)).xy, tex2Dlod(SSPoint__tSoftBodySrcTex5, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex5__invsize.xy, 0, 0)).x);
    float3 skin = float3(tex2Dlod(SSPoint__tSoftBodySrcTex3, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex3__invsize.xy, 0, 0)).xy, tex2Dlod(SSPoint__tSoftBodySrcTex6, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex6__invsize.xy, 0, 0)).x);
    if (abs(x.w) < 0.0001)
    {
        x.xyz = skin;
    }
    else
    {
        float3 diff = x.xyz - xPrev;
        if (length(diff) > CBSbExtrapolation__packed0.y * 0.07)
        {
            diff = normalize(diff) * CBSbExtrapolation__packed0.y * 0.07;
        }
        x.xyz += diff * CBSbExtrapolation__packed0.x * CBSoftBodySim__packed0.y;
    }
    Output.Color0 = float4(x.xy, 0.0, 1.0);
    Output.Color1 = float4(x.zw, 0.0, 1.0);
    return Output;
}

struct __VPOS_SB_OUTPUT
{
    float2 position : VPOS;
    float2 texCoord : TEXCOORD;
};
SB_PSMRTOUT SbPsSkinningAddPosPS_XBOX(__VPOS_SB_OUTPUT __in_IN)
{
    SB_OUTPUT IN = (SB_OUTPUT)0;
    IN.position = float4(__in_IN.position, 0.0, 1.0);
    IN.texCoord = __in_IN.texCoord;
    return __impl_SbPsSkinningAddPosPS_XBOX(IN);
}

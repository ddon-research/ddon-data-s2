float4 __reserved0 : register(c0);
struct SB_OUTPUT
{
    float4 position;
    float2 texCoord : TEXCOORD;
};
float4 CBSbExtrapolation__packed0;
float4 CBSoftBodySim__packed0;
sampler2D SSPoint__tSoftBodySrcTex1;
float4 __tSoftBodySrcTex1__invsize;
sampler2D SSPoint__tSoftBodySrcTex2;
float4 __tSoftBodySrcTex2__invsize;
sampler2D SSPoint__tSoftBodySrcTex3;
float4 __tSoftBodySrcTex3__invsize;

float4 __impl_SbPsSkinningAddPosPS(SB_OUTPUT IN)
{
    float4 x = tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex1__invsize.xy, 0, 0));
    float3 xPrev = tex2Dlod(SSPoint__tSoftBodySrcTex2, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex2__invsize.xy, 0, 0)).xyz;
    float3 skin = tex2Dlod(SSPoint__tSoftBodySrcTex3, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex3__invsize.xy, 0, 0)).xyz;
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
    return x;
}

struct __VPOS_SB_OUTPUT
{
    float2 position : VPOS;
    float2 texCoord : TEXCOORD;
};
float4 SbPsSkinningAddPosPS(__VPOS_SB_OUTPUT __in_IN) : COLOR
{
    SB_OUTPUT IN = (SB_OUTPUT)0;
    IN.position = float4(__in_IN.position, 0.0, 1.0);
    IN.texCoord = __in_IN.texCoord;
    return __impl_SbPsSkinningAddPosPS(IN);
}

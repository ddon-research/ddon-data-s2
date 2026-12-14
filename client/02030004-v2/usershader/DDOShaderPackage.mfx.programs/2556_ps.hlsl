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
float4 CBSoftBodyWorldOffset__packed0;
sampler2D SSPoint__tSoftBodySrcTex1;
float4 __tSoftBodySrcTex1__invsize;
sampler2D SSPoint__tSoftBodySrcTex2;
float4 __tSoftBodySrcTex2__invsize;

SB_PSMRTOUT __impl_SbApplyWorldOffsetPS_XBOX(SB_OUTPUT IN)
{
    SB_PSMRTOUT Output = (SB_PSMRTOUT)0;
    float4 x = {0.0, 0.0, 0.0, 0.0};
    x = float4(tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).xy, tex2Dlod(SSPoint__tSoftBodySrcTex2, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex2__invsize.xy, 0, 0)).xy);
    x.x += CBSoftBodyWorldOffset__packed0.x;
    x.y += CBSoftBodyWorldOffset__packed0.y;
    x.z += CBSoftBodyWorldOffset__packed0.z;
    Output.Color0 = float4(x.xy, 0.0, 1.0);
    Output.Color1 = float4(x.zw, 0.0, 1.0);
    return Output;
}

struct __VPOS_SB_OUTPUT
{
    float2 position : VPOS;
    float2 texCoord : TEXCOORD;
};
SB_PSMRTOUT SbApplyWorldOffsetPS_XBOX(__VPOS_SB_OUTPUT __in_IN)
{
    SB_OUTPUT IN = (SB_OUTPUT)0;
    IN.position = float4(__in_IN.position, 0.0, 1.0);
    IN.texCoord = __in_IN.texCoord;
    return __impl_SbApplyWorldOffsetPS_XBOX(IN);
}

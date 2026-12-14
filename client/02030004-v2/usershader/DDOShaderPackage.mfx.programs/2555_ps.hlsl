float4 __reserved0 : register(c0);
struct SB_OUTPUT
{
    float4 position;
    float2 texCoord : TEXCOORD;
};
float4 CBSoftBodyWorldOffset__packed0;
sampler2D SSPoint__tSoftBodySrcTex1;
float4 __tSoftBodySrcTex1__invsize;

float4 __impl_SbApplyWorldOffsetPS(SB_OUTPUT IN)
{
    float4 x = {0.0, 0.0, 0.0, 0.0};
    x = tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex1__invsize.xy, 0, 0));
    x.x += CBSoftBodyWorldOffset__packed0.x;
    x.y += CBSoftBodyWorldOffset__packed0.y;
    x.z += CBSoftBodyWorldOffset__packed0.z;
    return x;
}

struct __VPOS_SB_OUTPUT
{
    float2 position : VPOS;
    float2 texCoord : TEXCOORD;
};
float4 SbApplyWorldOffsetPS(__VPOS_SB_OUTPUT __in_IN) : COLOR
{
    SB_OUTPUT IN = (SB_OUTPUT)0;
    IN.position = float4(__in_IN.position, 0.0, 1.0);
    IN.texCoord = __in_IN.texCoord;
    return __impl_SbApplyWorldOffsetPS(IN);
}

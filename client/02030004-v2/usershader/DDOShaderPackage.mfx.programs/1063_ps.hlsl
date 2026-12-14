float4 __reserved0 : register(c0);
sampler2D SSPoint__tDepthMap;

float4 __impl_PS_SystemDepthToAlpha(float4 svposition, float2 texcoord)
{
    float4 color;
    float depth = tex2D(SSPoint__tDepthMap, texcoord).x;
    color.xyz = 0.0;
    color.w = step(1e-6, depth);
    return color;
}

float4 PS_SystemDepthToAlpha(float2 __vpos_svposition : VPOS, float2 texcoord : TEXCOORD) : COLOR
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_SystemDepthToAlpha(svposition, texcoord);
}

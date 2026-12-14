float4 __reserved0 : register(c0);
float4 CBScreen__packed1;
sampler2D SSPoint__tDepthMap;

float4 __impl_PS_SystemDepthToAlphaAA(float4 svposition, float2 texcoord)
{
    float4 color;
    float2 ofs_uv;
    if (texcoord.x > 0.5)
        ofs_uv.x = -1.0 * CBScreen__packed1.zw.x;
    else
        ofs_uv.x = CBScreen__packed1.zw.x;
    if (texcoord.y > 0.5)
        ofs_uv.y = -1.0 * CBScreen__packed1.zw.y;
    else
        ofs_uv.y = CBScreen__packed1.zw.y;
    float depth = tex2D(SSPoint__tDepthMap, texcoord).x;
    float depth_sub0 = tex2D(SSPoint__tDepthMap, float2(texcoord.x + ofs_uv.x, texcoord.y + ofs_uv.y)).x;
    float depth_sub1 = tex2D(SSPoint__tDepthMap, float2(texcoord.x, texcoord.y + ofs_uv.y)).x;
    float depth_sub2 = tex2D(SSPoint__tDepthMap, float2(texcoord.x + ofs_uv.x, texcoord.y)).x;
    color.xyz = 0.0;
    color.w = step(1e-6, depth) * 0.1 + step(1e-6, depth_sub0) * 0.4 + step(1e-6, depth_sub1) * 0.25 + step(1e-6, depth_sub2) * 0.25;
    return color;
}

float4 PS_SystemDepthToAlphaAA(float2 __vpos_svposition : VPOS, float2 texcoord : TEXCOORD) : COLOR
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_SystemDepthToAlphaAA(svposition, texcoord);
}

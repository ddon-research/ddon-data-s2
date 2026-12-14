float4 __reserved0 : register(c0);
float4 fRadialBlurColor;
float4 CBRadialBlurFilter__packed2;
sampler2D SSRadialFilterClampLinear__tFilterTempMap1;
sampler2D SSFilter__tBaseMap;

int FSampleCount()
{
    return 0;
}

float FRadialFilterMask(float2 maskuv)
{
    return tex2D(SSRadialFilterClampLinear__tFilterTempMap1, maskuv).y;
}

float3 FRadialFilterSampleColorScale(float3 color, int i)
{
    return color;
}

float4 FRadialFilterAlpha(float4 color, float alpha)
{
    return float4(color.xyz, color.w * alpha);
}

float4 __impl_PS_RadialBlurFilter(float4 position, float occlusion, float4 texcoord[8])
{
    float3 color = float3(0, 0, 0);
    float4 tc[8] = texcoord;
    float2 maskuv = float2(tc[FSampleCount() / 2][0 + FSampleCount() % 2 * 2], tc[FSampleCount() / 2][1 + FSampleCount() % 2 * 2]);
    float alpha = FRadialFilterMask(maskuv);
    [unroll] for (int i = 0; i < FSampleCount(); i++)
    {
        float2 uv;
        uv.x = tc[i / 2][0 + i % 2 * 2];
        uv.y = tc[i / 2][1 + i % 2 * 2];
        float3 c = tex2D(SSFilter__tBaseMap, uv).xyz;
        c -= CBRadialBlurFilter__packed2.x;
        c = max(c, (float3)0);
        c = FRadialFilterSampleColorScale(c, i);
        color += c;
    }
    alpha *= occlusion;
    return FRadialFilterAlpha(float4(color * fRadialBlurColor.xyz, fRadialBlurColor.w), alpha);
}

float4 PS_RadialBlurFilter(float2 __vpos_position : VPOS, float occlusion : TEXCOORD, float4 texcoord[8] : TEXCOORD1) : COLOR
{
    float4 position = float4(__vpos_position, 0.0, 1.0);
    return __impl_PS_RadialBlurFilter(position, occlusion, texcoord);
}

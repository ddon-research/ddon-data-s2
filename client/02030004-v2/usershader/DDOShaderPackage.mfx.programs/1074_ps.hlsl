float4 __reserved0 : register(c0);

float4 __impl_PS_SystemFillStencilRouting(float4 svposition)
{
    float2 b = fmod(floor(svposition.xy), 2.0);
    float s = 1.0 / 255.0;
    s += b.x != 0.0 ? 1.0 / 255.0 : 0.0;
    s += b.y != 0.0 ? 2.0 / 255.0 : 0.0;
    return (float4)s.xxxx;
}

float4 PS_SystemFillStencilRouting(float2 __vpos_svposition : VPOS) : COLOR
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_SystemFillStencilRouting(svposition);
}

float4 __reserved0 : register(c0);
float2 fStencilRoutingIndex;

float4 __impl_PS_SystemClearStencilRouting(float4 svposition)
{
    float2 b = fmod(floor(svposition.xy), 2.0);
    if (b.x != fStencilRoutingIndex.x || b.y != fStencilRoutingIndex.y)
    {
        discard;
    }
    return 0.0;
}

float4 PS_SystemClearStencilRouting(float2 __vpos_svposition : VPOS) : COLOR
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_SystemClearStencilRouting(svposition);
}

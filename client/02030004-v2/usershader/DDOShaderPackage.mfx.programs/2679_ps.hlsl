float4 __reserved0 : register(c0);

float4 __impl_PS_OcclusinQuery_Basic(float4 position)
{
    return float4(1.0, 0.0, 0.0, 1.0);
}

float4 PS_OcclusinQuery_Basic(float2 __vpos_position : VPOS) : COLOR
{
    float4 position = float4(__vpos_position, 0.0, 1.0);
    return __impl_PS_OcclusinQuery_Basic(position);
}

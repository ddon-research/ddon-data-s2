float4 __reserved0 : register(c0);

float4 __impl_PS_WaterMask(float4 svposition)
{
    return float4(0, 0, 0, 0);
}

float4 PS_WaterMask(float2 __vpos_svposition : VPOS) : COLOR
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_WaterMask(svposition);
}

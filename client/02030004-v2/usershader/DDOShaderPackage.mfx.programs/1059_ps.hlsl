float4 __reserved0 : register(c0);

float4 __impl_PS_SystemClear(float4 svposition, float4 color)
{
    return color;
}

float4 PS_SystemClear(float2 __vpos_svposition : VPOS, float4 color : COLOR) : COLOR
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_SystemClear(svposition, color);
}

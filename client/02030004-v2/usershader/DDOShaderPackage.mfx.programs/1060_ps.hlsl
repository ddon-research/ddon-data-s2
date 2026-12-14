float4 __reserved0 : register(c0);
struct SYSTEM_MRT2
{
    float4 color0 : COLOR;
    float4 color1 : COLOR1;
};

SYSTEM_MRT2 __impl_PS_SystemClearMRT2(float4 svposition, float4 color)
{
    SYSTEM_MRT2 O = (SYSTEM_MRT2)0;
    O.color0 = color;
    O.color1 = color;
    return O;
}

SYSTEM_MRT2 PS_SystemClearMRT2(float2 __vpos_svposition : VPOS, float4 color : COLOR)
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_SystemClearMRT2(svposition, color);
}

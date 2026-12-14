float4 __reserved0 : register(c0);
struct SYSTEM_MRT3
{
    float4 color0 : COLOR;
    float4 color1 : COLOR1;
    float4 color2 : COLOR2;
};

SYSTEM_MRT3 __impl_PS_SystemClearMRT3(float4 svposition, float4 color)
{
    SYSTEM_MRT3 O = (SYSTEM_MRT3)0;
    O.color0 = color;
    O.color1 = color;
    O.color2 = color;
    return O;
}

SYSTEM_MRT3 PS_SystemClearMRT3(float2 __vpos_svposition : VPOS, float4 color : COLOR)
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_SystemClearMRT3(svposition, color);
}

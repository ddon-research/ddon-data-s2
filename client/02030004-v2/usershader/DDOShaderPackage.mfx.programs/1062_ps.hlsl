float4 __reserved0 : register(c0);
struct SYSTEM_MRT4
{
    float4 color0 : COLOR;
    float4 color1 : COLOR1;
    float4 color2 : COLOR2;
    float4 color3 : COLOR3;
};

SYSTEM_MRT4 __impl_PS_SystemClearMRT4(float4 svposition, float4 color)
{
    SYSTEM_MRT4 O = (SYSTEM_MRT4)0;
    O.color0 = color;
    O.color1 = color;
    O.color2 = color;
    O.color3 = color;
    return O;
}

SYSTEM_MRT4 PS_SystemClearMRT4(float2 __vpos_svposition : VPOS, float4 color : COLOR)
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_SystemClearMRT4(svposition, color);
}

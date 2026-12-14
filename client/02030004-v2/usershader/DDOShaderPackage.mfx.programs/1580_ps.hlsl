float4 __reserved0 : register(c0);
float4 fDummyColor;

float4 __impl_PS_Dummy(float4 sv_position)
{
    return fDummyColor;
}

float4 PS_Dummy(float2 __vpos_sv_position : VPOS) : COLOR
{
    float4 sv_position = float4(__vpos_sv_position, 0.0, 1.0);
    return __impl_PS_Dummy(sv_position);
}

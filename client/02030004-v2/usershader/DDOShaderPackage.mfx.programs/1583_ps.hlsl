float4 __reserved0 : register(c0);
float4 fPickColor1;

float4 __impl_PS_DummyPicker1(float4 sv_position)
{
    return fPickColor1;
}

float4 PS_DummyPicker1(float2 __vpos_sv_position : VPOS) : COLOR
{
    float4 sv_position = float4(__vpos_sv_position, 0.0, 1.0);
    return __impl_PS_DummyPicker1(sv_position);
}

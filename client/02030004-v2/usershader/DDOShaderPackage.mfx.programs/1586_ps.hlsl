float4 __reserved0 : register(c0);
float4 fDynamicPickerColor;

float4 __impl_PS_DummyDynamicPicker(float4 sv_position)
{
    return fDynamicPickerColor;
}

float4 PS_DummyDynamicPicker(float2 __vpos_sv_position : VPOS) : COLOR
{
    float4 sv_position = float4(__vpos_sv_position, 0.0, 1.0);
    return __impl_PS_DummyDynamicPicker(sv_position);
}

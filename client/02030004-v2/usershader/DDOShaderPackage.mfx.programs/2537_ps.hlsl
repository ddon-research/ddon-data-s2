float4 __reserved0 : register(c0);
struct SIMWATER_FOR_VIEW_VS_OUTPUT
{
    float4 position;
    float4 color : COLOR;
    float2 texcoord2 : TEXCOORD;
};
sampler2D SSWrapLinear__tSimWaterForView;

float4 __impl_FSimWaterSimpleTexPS(SIMWATER_FOR_VIEW_VS_OUTPUT I)
{
    return tex2D(SSWrapLinear__tSimWaterForView, I.texcoord2);
}

struct __VPOS_SIMWATER_FOR_VIEW_VS_OUTPUT
{
    float2 position : VPOS;
    float4 color : COLOR;
    float2 texcoord2 : TEXCOORD;
};
float4 FSimWaterSimpleTexPS(__VPOS_SIMWATER_FOR_VIEW_VS_OUTPUT __in_I) : COLOR
{
    SIMWATER_FOR_VIEW_VS_OUTPUT I = (SIMWATER_FOR_VIEW_VS_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.color = __in_I.color;
    I.texcoord2 = __in_I.texcoord2;
    return __impl_FSimWaterSimpleTexPS(I);
}

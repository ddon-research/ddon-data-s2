float4 __reserved0 : register(c0);
float4 fDummyColor;
sampler2D SSWrapLinear__tAlbedoMap;

float4 __impl_PS_MaterialDummy(float4 sv_position = float4(0.0, 0.0, 0.0, 0.0), float2 uv_primary = float2(0.0, 0.0))
{
    float4 c = tex2D(SSWrapLinear__tAlbedoMap, uv_primary);
    c *= fDummyColor;
    clip(c.w - 0.001);
    return c;
}

float4 PS_MaterialDummy(float2 __vpos_sv_position : VPOS = float4(0.0, 0.0, 0.0, 0.0), float2 uv_primary : TEXCOORD = float2(0.0, 0.0)) : COLOR
{
    float4 sv_position = float4(__vpos_sv_position, 0.0, 1.0);
    return __impl_PS_MaterialDummy(sv_position, uv_primary);
}

float4 __reserved0 : register(c0);
struct DEFERRED_LIGHTING_LIGHT_VOLUME_MRT_PS_OUTPUT
{
    float4 color0 : COLOR;
    float4 color1 : COLOR1;
};

DEFERRED_LIGHTING_LIGHT_VOLUME_MRT_PS_OUTPUT __impl_PS_DeferredLighting_LightVolume_NoLighting_MRT(float4 position)
{
    DEFERRED_LIGHTING_LIGHT_VOLUME_MRT_PS_OUTPUT o = (DEFERRED_LIGHTING_LIGHT_VOLUME_MRT_PS_OUTPUT)0;
    o.color0 = 0.0;
    o.color1 = 0.0;
    return o;
}

DEFERRED_LIGHTING_LIGHT_VOLUME_MRT_PS_OUTPUT PS_DeferredLighting_LightVolume_NoLighting_MRT(float2 __vpos_position : VPOS)
{
    float4 position = float4(__vpos_position, 0.0, 1.0);
    return __impl_PS_DeferredLighting_LightVolume_NoLighting_MRT(position);
}

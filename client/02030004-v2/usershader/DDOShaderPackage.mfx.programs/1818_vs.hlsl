float4 __reserved0 : register(c0);
struct DEFERRED_LIGHTING_LIGHT_VOLUME_VS_OUTPUT
{
    float4 position : POSITION;
    float4 sposition : TEXCOORD;
    float3 eye_ray : TEXCOORD1;
};
float4 CBViewProjection__packed4;
float4x4 fViewProjI;

DEFERRED_LIGHTING_LIGHT_VOLUME_VS_OUTPUT VS_DeferredLighting_LightVolumeRectangle(float3 position : POSITION)
{
    DEFERRED_LIGHTING_LIGHT_VOLUME_VS_OUTPUT O = (DEFERRED_LIGHTING_LIGHT_VOLUME_VS_OUTPUT)0;
    O.position = float4(position.xy, 0, 1);
    O.sposition = O.position;
    float4 wpos = mul(O.position, fViewProjI);
    wpos.xyz = wpos.xyz / wpos.w;
    float3 ray = wpos.xyz - CBViewProjection__packed4.xyz;
    O.eye_ray = ray;
    return O;
}


float4 __reserved0 : register(c0);
struct DEFERRED_LIGHTING_LIGHT_VOLUME_VS_OUTPUT
{
    float4 position : POSITION;
    float4 sposition : TEXCOORD;
    float3 eye_ray : TEXCOORD1;
};
float4x4 fViewProj;
float4 CBViewProjection__packed4;
float3x4 fWorld;

float4 FViewProj(float3 wposition, float2 uv_unique = float2(0.0, 0.0))
{
    return mul(float4(wposition, 1), fViewProj);
}

DEFERRED_LIGHTING_LIGHT_VOLUME_VS_OUTPUT VS_DeferredLighting_LightVolume(float3 position : POSITION)
{
    DEFERRED_LIGHTING_LIGHT_VOLUME_VS_OUTPUT O = (DEFERRED_LIGHTING_LIGHT_VOLUME_VS_OUTPUT)0;
    float3 wpos = mul(fWorld, float4(position, 1));
    O.position = FViewProj(wpos);
    O.sposition = O.position;
    float3 ray = wpos - CBViewProjection__packed4.xyz;
    O.eye_ray = ray;
    return O;
}


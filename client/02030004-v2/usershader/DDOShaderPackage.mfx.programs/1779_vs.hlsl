float4 __reserved0 : register(c0);
struct SHADOWRECEIVE_DEFERRED_OUTPUT
{
    float4 position : POSITION;
    float4 sposition : TEXCOORD;
    float3 eye_ray : TEXCOORD1;
};
float4 CBViewProjection__packed4;
float4 CBViewProjection__packed5;
float4x4 fViewProjI;

SHADOWRECEIVE_DEFERRED_OUTPUT VS_ShadowReceiveDeferredRectangle(float3 position : POSITION)
{
    SHADOWRECEIVE_DEFERRED_OUTPUT O = (SHADOWRECEIVE_DEFERRED_OUTPUT)0;
    O.position = float4(position.xy, 0, 1);
    O.sposition = O.position;
    float4 wpos = mul(O.position, fViewProjI);
    wpos.xyz = wpos.xyz / wpos.w;
    float3 ray = wpos.xyz - CBViewProjection__packed4.xyz;
    float ratio = dot(CBViewProjection__packed5.xyz, ray);
    O.eye_ray = ray / ratio;
    return O;
}


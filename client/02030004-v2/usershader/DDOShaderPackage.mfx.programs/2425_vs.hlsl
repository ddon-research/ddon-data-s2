float4 __reserved0 : register(c0);
struct IA_LIGHTSHAFT_INPUT
{
    float3 position : POSITION;
};
struct LIGHTSHAFT_OUTPUT
{
    float4 position : POSITION;
    float3 wposition : TEXCOORD;
    float4 vposition : TEXCOORD1;
    float3 texcoord : TEXCOORD2;
    float3 plane_dist0 : TEXCOORD3;
    float3 plane_dist1 : TEXCOORD4;
};
float4x4 fViewProj;
float4x4 fLightShaftProj;
float4 fLightShaftPlane[6];

float4 FViewProj(float3 wposition, float2 uv_unique = float2(0.0, 0.0))
{
    return mul(float4(wposition, 1), fViewProj);
}

LIGHTSHAFT_OUTPUT VS_LightShaft(IA_LIGHTSHAFT_INPUT I)
{
    LIGHTSHAFT_OUTPUT O = (LIGHTSHAFT_OUTPUT)0;
    O.position = FViewProj(I.position);
    O.wposition = I.position;
    O.vposition = O.position;
    O.texcoord = mul(float4(I.position, 1), fLightShaftProj).xyw;
    O.plane_dist0.x = dot(fLightShaftPlane[0], float4(I.position, 1));
    O.plane_dist0.y = dot(fLightShaftPlane[1], float4(I.position, 1));
    O.plane_dist0.z = dot(fLightShaftPlane[2], float4(I.position, 1));
    O.plane_dist1.x = dot(fLightShaftPlane[3], float4(I.position, 1));
    O.plane_dist1.y = dot(fLightShaftPlane[4], float4(I.position, 1));
    O.plane_dist1.z = dot(fLightShaftPlane[5], float4(I.position, 1));
    return O;
}


float4 __reserved0 : register(c0);
struct ASTRAL_BODY_VS_OUT
{
    float4 position : POSITION;
    float2 texcoord : TEXCOORD;
    float3 dir : TEXCOORD1;
    float4 sposition : TEXCOORD2;
};
float4x4 fViewProj;
float4 CBViewProjection__packed4;
float4x4 fViewProjI;
float3 fAstralBodyAxisX;
float3 fAstralBodyAxisY;
float4 CBSkyAstralBody__packed8;

ASTRAL_BODY_VS_OUT VS_SkyAstralBody(float3 position : POSITION, float2 texcoord : TEXCOORD)
{
    ASTRAL_BODY_VS_OUT O = (ASTRAL_BODY_VS_OUT)0;
    float4 cp = mul(float4(position, 1), fViewProj);
    cp.y += CBSkyAstralBody__packed8.x * cp.w;
    cp = mul(cp, fViewProjI);
    cp /= cp.w;
    float l = distance(position, cp.xyz);
    float2 offset = (float2)(texcoord * 2.0 - 1.0);
    offset.y = -offset.y;
    float3 wp = position;
    wp += fAstralBodyAxisX * offset.x * l;
    wp += fAstralBodyAxisY * offset.y * l;
    float4 vp = mul(float4(wp, 1), fViewProj);
    O.position = float4(vp.xy, vp.ww);
    O.texcoord = texcoord;
    O.sposition = vp;
    O.dir = wp - CBViewProjection__packed4.xyz;
    return O;
}


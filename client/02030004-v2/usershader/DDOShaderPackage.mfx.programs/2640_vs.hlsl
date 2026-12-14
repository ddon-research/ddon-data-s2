float4 __reserved0 : register(c0);
struct IA_SKY_STAR
{
    float3 position : POSITION;
    float3 color : COLOR;
    float2 offset : TEXCOORD;
};
struct SKY_STAR_OUT
{
    float4 position : POSITION;
    float4 color : COLOR;
    float2 texcoord : TEXCOORD;
};
float4x4 fSkyStarMatrix;
float4 CBSkyStar__packed4;
float fSkyTwinklePhase;
float4 CBSky__packed7;

SKY_STAR_OUT VS_SkyStar(IA_SKY_STAR I)
{
    SKY_STAR_OUT O = (SKY_STAR_OUT)0;
    float4 center = mul(float4(I.position * 5000000, 1), fSkyStarMatrix);
    float2 size = CBSkyStar__packed4.xy * center.w;
    O.position = float4(center.xy + (1.0 + I.offset) * size, center.ww);
    O.texcoord = I.offset * 0.5 + 0.5;
    float twinkle = sin((I.color.x + I.color.y + I.color.z + fSkyTwinklePhase) * 2.0 * 3.1415927) * CBSkyStar__packed4.w;
    float intensity = CBSkyStar__packed4.z * (1.0 + twinkle);
    O.color = float4(I.color * intensity, CBSky__packed7.w);
    return O;
}


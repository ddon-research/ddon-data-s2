float4 __reserved0 : register(c0);
struct SKY_STARRY_SKY_OUT
{
    float4 position : POSITION;
    float sposition : TEXCOORD;
};

SKY_STARRY_SKY_OUT VS_SkyStarrySkyColor(float2 position : POSITION)
{
    SKY_STARRY_SKY_OUT O = (SKY_STARRY_SKY_OUT)0;
    O.position = float4(position, 0, 1);
    O.sposition = position.x * 0.5 + 0.5;
    return O;
}


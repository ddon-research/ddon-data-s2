float4 __reserved0 : register(c0);
struct PROCEDURAL_TEXTURE_OUT
{
    float4 position : POSITION;
    float2 texcoord : TEXCOORD;
};

PROCEDURAL_TEXTURE_OUT VS_ProceduralTexture(float2 position : POSITION)
{
    PROCEDURAL_TEXTURE_OUT O = (PROCEDURAL_TEXTURE_OUT)0;
    O.position = float4(position * 2 - 1, 0, 1);
    O.texcoord = position.xy;
    O.texcoord.y = 1.0 - position.y;
    return O;
}


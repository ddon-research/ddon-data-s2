float4 __reserved0 : register(c0);
struct TEXTURE_BLEND_OUTPUT
{
    float4 svposition : POSITION;
    float2 texcoord : TEXCOORD;
    float3 view : TEXCOORD1;
};

TEXTURE_BLEND_OUTPUT VS_TextureBlend(float2 position : POSITION, float2 texcoord : TEXCOORD, float3 view : TEXCOORD1)
{
    TEXTURE_BLEND_OUTPUT O = (TEXTURE_BLEND_OUTPUT)0;
    O.svposition = float4(position, 0, 1);
    O.texcoord = texcoord;
    O.view = view;
    return O;
}


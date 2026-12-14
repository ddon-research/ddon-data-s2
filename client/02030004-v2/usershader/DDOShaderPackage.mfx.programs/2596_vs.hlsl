float4 __reserved0 : register(c0);
struct TATTOO_BLEND2D_OUTPUT
{
    float4 svposition : POSITION;
    float2 texcoord : TEXCOORD;
    float3 view : TEXCOORD1;
};

TATTOO_BLEND2D_OUTPUT VS_TattooNormalBlend2D(float2 position : POSITION, float2 texcoord : TEXCOORD, float3 view : TEXCOORD1)
{
    TATTOO_BLEND2D_OUTPUT O = (TATTOO_BLEND2D_OUTPUT)0;
    O.svposition = float4(position, 0, 1);
    O.texcoord = texcoord;
    O.view = view;
    return O;
}


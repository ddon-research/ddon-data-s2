float4 __reserved0 : register(c0);
struct IA_CUBEMAP_FILTER
{
    float2 position : POSITION;
    float3 view : TEXCOORD;
};
struct CUBEMAP_FILTER_OUTPUT
{
    float4 position : POSITION;
    float3 view : TEXCOORD;
};

CUBEMAP_FILTER_OUTPUT VS_CubicBlend(IA_CUBEMAP_FILTER I)
{
    CUBEMAP_FILTER_OUTPUT O = (CUBEMAP_FILTER_OUTPUT)0;
    O.position = float4(I.position.x, I.position.y, 0, 1);
    O.view = I.view;
    return O;
}


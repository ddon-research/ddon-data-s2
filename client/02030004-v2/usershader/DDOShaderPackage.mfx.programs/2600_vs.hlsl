float4 __reserved0 : register(c0);
struct BUILDER_VS_INPUT
{
    float3 position : POSITION;
    float4 color : COLOR;
    float2 texcoord : TEXCOORD;
    float2 reserved : TEXCOORD1;
};
struct BUILDER_PS_INPUT
{
    float4 position : POSITION;
    float4 color : COLOR;
    float2 texcoord : TEXCOORD;
};

BUILDER_PS_INPUT VS_Builder(BUILDER_VS_INPUT I)
{
    BUILDER_PS_INPUT O = (BUILDER_PS_INPUT)0;
    O.position = float4(I.position, 1.0);
    O.color = I.color;
    O.texcoord = I.texcoord;
    return O;
}


float4 __reserved0 : register(c0);
struct BUILDER_PS_INPUT
{
    float4 position;
    float4 color : COLOR;
    float2 texcoord : TEXCOORD;
};

float4 FBuilderSample(float2 uv)
{
    return float4(1.0, 1.0, 1.0, 1.0);
}

float4 __impl_PS_Builder(BUILDER_PS_INPUT I)
{
    float4 tex = FBuilderSample(I.texcoord);
    return I.color * tex;
}

struct __VPOS_BUILDER_PS_INPUT
{
    float2 position : VPOS;
    float4 color : COLOR;
    float2 texcoord : TEXCOORD;
};
float4 PS_Builder(__VPOS_BUILDER_PS_INPUT __in_I) : COLOR
{
    BUILDER_PS_INPUT I = (BUILDER_PS_INPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.color = __in_I.color;
    I.texcoord = __in_I.texcoord;
    return __impl_PS_Builder(I);
}

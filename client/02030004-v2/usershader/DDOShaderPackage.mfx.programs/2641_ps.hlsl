float4 __reserved0 : register(c0);
struct SKY_STAR_OUT
{
    float4 position;
    float4 color : COLOR;
    float2 texcoord : TEXCOORD;
};
sampler2D SSLinear__tBaseMap;

float4 __impl_PS_SkyStar(SKY_STAR_OUT I)
{
    float4 col = tex2D(SSLinear__tBaseMap, I.texcoord);
    return col * I.color;
}

struct __VPOS_SKY_STAR_OUT
{
    float2 position : VPOS;
    float4 color : COLOR;
    float2 texcoord : TEXCOORD;
};
float4 PS_SkyStar(__VPOS_SKY_STAR_OUT __in_I) : COLOR
{
    SKY_STAR_OUT I = (SKY_STAR_OUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.color = __in_I.color;
    I.texcoord = __in_I.texcoord;
    return __impl_PS_SkyStar(I);
}

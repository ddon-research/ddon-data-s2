float4 __reserved0 : register(c0);
struct DYNAMICEDIT_OUTPUT
{
    float4 position;
    float2 uv : TEXCOORD;
    float power : TEXCOORD1;
};
sampler2D SSGrass__tMaskMap;

float4 __impl_PS_DynamicEdit(DYNAMICEDIT_OUTPUT I)
{
    float mask = tex2D(SSGrass__tMaskMap, I.uv);
    clip(mask - 0.5);
    return I.power;
}

struct __VPOS_DYNAMICEDIT_OUTPUT
{
    float2 position : VPOS;
    float2 uv : TEXCOORD;
    float power : TEXCOORD1;
};
float4 PS_DynamicEdit(__VPOS_DYNAMICEDIT_OUTPUT __in_I) : COLOR
{
    DYNAMICEDIT_OUTPUT I = (DYNAMICEDIT_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.uv = __in_I.uv;
    I.power = __in_I.power;
    return __impl_PS_DynamicEdit(I);
}

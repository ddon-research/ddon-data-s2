float4 __reserved0 : register(c0);
struct DYNAMICEDIT_OUTPUT
{
    float4 position;
    float2 uv : TEXCOORD;
    float power : TEXCOORD1;
};
sampler2D SSGrass__tDynamicEditMap;

float4 __impl_PS_TransitionDynamicEdit(DYNAMICEDIT_OUTPUT I)
{
    return float4(tex2D(SSGrass__tDynamicEditMap, I.uv).xyz, 1);
}

struct __VPOS_DYNAMICEDIT_OUTPUT
{
    float2 position : VPOS;
    float2 uv : TEXCOORD;
    float power : TEXCOORD1;
};
float4 PS_TransitionDynamicEdit(__VPOS_DYNAMICEDIT_OUTPUT __in_I) : COLOR
{
    DYNAMICEDIT_OUTPUT I = (DYNAMICEDIT_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.uv = __in_I.uv;
    I.power = __in_I.power;
    return __impl_PS_TransitionDynamicEdit(I);
}

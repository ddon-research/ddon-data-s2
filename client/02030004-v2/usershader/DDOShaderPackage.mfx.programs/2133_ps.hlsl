float4 __reserved0 : register(c0);
struct PS_DOF_INPUT
{
    float4 position;
    float4 color : COLOR;
    float2 texuv : TEXCOORD;
};
sampler2D SSBorderPoint__tFilterTempMap1;

float4 __impl_PS_GSDOFFilter(PS_DOF_INPUT I)
{
    return tex2Dlod(SSBorderPoint__tFilterTempMap1, float4(I.texuv, 0, 0)).x * I.color;
}

struct __VPOS_PS_DOF_INPUT
{
    float2 position : VPOS;
    float4 color : COLOR;
    float2 texuv : TEXCOORD;
};
float4 PS_GSDOFFilter(__VPOS_PS_DOF_INPUT __in_I) : COLOR
{
    PS_DOF_INPUT I = (PS_DOF_INPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.color = __in_I.color;
    I.texuv = __in_I.texuv;
    return __impl_PS_GSDOFFilter(I);
}

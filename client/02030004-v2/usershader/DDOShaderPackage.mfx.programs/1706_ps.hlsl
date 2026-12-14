float4 __reserved0 : register(c0);
struct MATERIAL_OUTLINE_OUTPUT
{
    float4 position;
    float2 texcoord : TEXCOORD;
    float4 color : COLOR;
    float viewdepth : TEXCOORD1;
};

float4 __impl_PS_MaterialOutline(MATERIAL_OUTLINE_OUTPUT I)
{
    return I.color;
}

struct __VPOS_MATERIAL_OUTLINE_OUTPUT
{
    float2 position : VPOS;
    float2 texcoord : TEXCOORD;
    float4 color : COLOR;
    float viewdepth : TEXCOORD1;
};
float4 PS_MaterialOutline(__VPOS_MATERIAL_OUTLINE_OUTPUT __in_I) : COLOR
{
    MATERIAL_OUTLINE_OUTPUT I = (MATERIAL_OUTLINE_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.texcoord = __in_I.texcoord;
    I.color = __in_I.color;
    I.viewdepth = __in_I.viewdepth;
    return __impl_PS_MaterialOutline(I);
}

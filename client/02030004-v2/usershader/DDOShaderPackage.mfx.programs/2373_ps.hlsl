float4 __reserved0 : register(c0);
struct VS_OUT_GUI
{
    float4 Position;
    float2 TexCoord0 : TEXCOORD;
    float2 TexCoord1 : TEXCOORD1;
    float4 Color0 : COLOR;
};

void FAlphaTest(inout float alpha)
{
}

float4 __impl_PS_GUI_Dev(VS_OUT_GUI I)
{
    float4 Color = I.Color0;
    FAlphaTest(Color.w);
    return Color;
}

struct __VPOS_VS_OUT_GUI
{
    float2 Position : VPOS;
    float2 TexCoord0 : TEXCOORD;
    float2 TexCoord1 : TEXCOORD1;
    float4 Color0 : COLOR;
};
float4 PS_GUI_Dev(__VPOS_VS_OUT_GUI __in_I) : COLOR
{
    VS_OUT_GUI I = (VS_OUT_GUI)0;
    I.Position = float4(__in_I.Position, 0.0, 1.0);
    I.TexCoord0 = __in_I.TexCoord0;
    I.TexCoord1 = __in_I.TexCoord1;
    I.Color0 = __in_I.Color0;
    return __impl_PS_GUI_Dev(I);
}

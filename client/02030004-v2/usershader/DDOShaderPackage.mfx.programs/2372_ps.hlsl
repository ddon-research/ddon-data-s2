float4 __reserved0 : register(c0);
struct VS_OUT_GUI
{
    float4 Position;
    float2 TexCoord0 : TEXCOORD;
    float2 TexCoord1 : TEXCOORD1;
    float4 Color0 : COLOR;
};
sampler2D SSGUI__tGUIBaseMap;
sampler2D SSGUI__tGUIBlendMap;

float2 FGUICalcUV(float2 uv)
{
    return uv;
}

float4 FGUITextureSampling(float2 uv)
{
    return tex2D(SSGUI__tGUIBaseMap, uv);
}

float4 FGUICalcColorScaling(float4 col)
{
    return col;
}

float4 FGUICalcColorAttribute(float4 col)
{
    return col;
}

float4 FGUICalcColorAlphaMask(VS_OUT_GUI I, float4 col)
{
    return col;
}

void FAlphaTest(inout float alpha)
{
}

float4 FGUICalcColor(VS_OUT_GUI I, float4 col)
{
    float4 Color = FGUICalcColorScaling(col);
    Color = FGUICalcColorAttribute(Color);
    Color = FGUICalcColorAlphaMask(I, Color);
    FAlphaTest(Color.w);
    return Color;
}

float4 __impl_PS_GUI_Blend(VS_OUT_GUI I)
{
    float2 uv = FGUICalcUV(I.TexCoord0);
    float4 Color = FGUITextureSampling(uv);
    float4 go = tex2D(SSGUI__tGUIBlendMap, float2(I.TexCoord1.x, I.TexCoord1.y));
    Color = Color * I.Color0 * go;
    return FGUICalcColor(I, Color);
}

struct __VPOS_VS_OUT_GUI
{
    float2 Position : VPOS;
    float2 TexCoord0 : TEXCOORD;
    float2 TexCoord1 : TEXCOORD1;
    float4 Color0 : COLOR;
};
float4 PS_GUI_Blend(__VPOS_VS_OUT_GUI __in_I) : COLOR
{
    VS_OUT_GUI I = (VS_OUT_GUI)0;
    I.Position = float4(__in_I.Position, 0.0, 1.0);
    I.TexCoord0 = __in_I.TexCoord0;
    I.TexCoord1 = __in_I.TexCoord1;
    I.Color0 = __in_I.Color0;
    return __impl_PS_GUI_Blend(I);
}

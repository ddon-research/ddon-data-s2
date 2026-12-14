float4 __reserved0 : register(c0);
struct IA_GUI
{
    float3 Position : POSITION;
    float4 Color : COLOR;
    float2 TexCoord : TEXCOORD;
};
struct VS_OUT_GUI
{
    float4 Position : POSITION;
    float2 TexCoord0 : TEXCOORD;
    float2 TexCoord1 : TEXCOORD1;
    float4 Color0 : COLOR;
};
float2 fGUIInvTextureSize;

float4 FGUICalcPosition(float4 pos)
{
    return pos;
}

float3 FLinearColor(float3 color)
{
    return color;
}

float4 FGUIGetVertexColor(float4 col)
{
    return float4(FLinearColor(col.xyz), col.w);
}

float2 FGUICalcUVAlphaMask(float4 pos)
{
    float2 uv = float2(0.0, 0.0);
    return uv;
}

VS_OUT_GUI VS_GUI_Texture(IA_GUI I)
{
    VS_OUT_GUI O = (VS_OUT_GUI)0;
    O.Position = FGUICalcPosition(float4(I.Position.x, I.Position.y, I.Position.z, 1));
    O.TexCoord0 = I.TexCoord * fGUIInvTextureSize;
    O.Color0 = FGUIGetVertexColor(I.Color);
    O.TexCoord1.xy = FGUICalcUVAlphaMask(O.Position);
    return O;
}


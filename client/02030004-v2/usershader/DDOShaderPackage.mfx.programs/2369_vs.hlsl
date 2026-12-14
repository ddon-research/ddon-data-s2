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

float4 FGUICalcPositionDev(float4 pos)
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

VS_OUT_GUI VS_GUI_Dev(IA_GUI I)
{
    VS_OUT_GUI O = (VS_OUT_GUI)0;
    O.Position = FGUICalcPositionDev(float4(I.Position.x, I.Position.y, I.Position.z, 1));
    O.TexCoord0.x = 0.0;
    O.TexCoord0.y = 0.0;
    O.Color0 = FGUIGetVertexColor(I.Color);
    return O;
}


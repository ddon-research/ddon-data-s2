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
float4 fGUIFF0;
float4 fGUIFF1;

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

VS_OUT_GUI VS_GUI_Blend(IA_GUI I)
{
    VS_OUT_GUI O = (VS_OUT_GUI)0;
    O.Position = FGUICalcPosition(float4(I.Position.x, I.Position.y, I.Position.z, 1));
    O.TexCoord0 = I.TexCoord * fGUIInvTextureSize;
    O.Color0 = FGUIGetVertexColor(I.Color);
    if (fGUIFF0.x == 0.0)
    {
        float v = I.Position.y - fGUIFF0.z;
        O.TexCoord1.x = 0.0;
        O.TexCoord1.y = v * fGUIFF0.w;
    }
    else
        if (fGUIFF0.x == 1.0)
        {
            O.TexCoord1.xy = I.Position.xy * fGUIFF0.zw;
        }
        else
            if (fGUIFF0.x == 2.0)
            {
                float2 temp = I.Position.xy - fGUIFF1.xy;
                O.TexCoord1.xy = temp * fGUIFF0.zw;
            }
    return O;
}


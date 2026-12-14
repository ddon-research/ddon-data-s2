float4 __reserved0 : register(c0);
struct DEVELOP_OUTPUT
{
    float4 Pos : POSITION;
    float4 Color : COLOR;
    float2 TexCoord : TEXCOORD;
};
float4x4 fViewProj;

float3 FLinearColor(float3 color)
{
    return color;
}

DEVELOP_OUTPUT VS_Develop2D(int2 Pos : POSITION, float4 Col : COLOR, float2 TexCoord : TEXCOORD)
{
    DEVELOP_OUTPUT Out = (DEVELOP_OUTPUT)0;
    Out.Pos = mul(float4(Pos, 0, 1), fViewProj);
    Col.xyz = FLinearColor(Col.xyz);
    Out.Color = Col;
    Out.TexCoord = TexCoord;
    return Out;
}


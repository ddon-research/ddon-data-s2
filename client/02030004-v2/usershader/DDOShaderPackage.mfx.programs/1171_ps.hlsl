float4 __reserved0 : register(c0);
struct DEVELOP_OUTPUT
{
    float4 Pos;
    float4 Color : COLOR;
    float2 TexCoord : TEXCOORD;
};
float4 CBDevelopFlags__packed0;
sampler2D SSDevelop__tBaseMap;

float4 __impl_PS_DevelopSimple(DEVELOP_OUTPUT Input)
{
    float4 pixel = tex2D(SSDevelop__tBaseMap, Input.TexCoord);
    if (CBDevelopFlags__packed0.x == 10)
    {
        pixel = float4(1, 1, 1, pixel.x);
    }
    return pixel * Input.Color;
}

struct __VPOS_DEVELOP_OUTPUT
{
    float2 Pos : VPOS;
    float4 Color : COLOR;
    float2 TexCoord : TEXCOORD;
};
float4 PS_DevelopSimple(__VPOS_DEVELOP_OUTPUT __in_Input) : COLOR
{
    DEVELOP_OUTPUT Input = (DEVELOP_OUTPUT)0;
    Input.Pos = float4(__in_Input.Pos, 0.0, 1.0);
    Input.Color = __in_Input.Color;
    Input.TexCoord = __in_Input.TexCoord;
    return __impl_PS_DevelopSimple(Input);
}

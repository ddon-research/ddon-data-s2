float4 __reserved0 : register(c0);
struct DEVELOP_OUTPUT
{
    float4 Pos;
    float4 Color : COLOR;
    float2 TexCoord : TEXCOORD;
};
sampler2D SSDevelop__tBaseMap;
float4 __tBaseMap__invsize;

float4 getDevelopTexEdgeFont(float2 uv)
{
    float4 pixel = tex2D(SSDevelop__tBaseMap, uv);
    float4 c0;
    float4 c1;
    float4 c2;
    float4 c3;
    float4 c4;
    float4 c5;
    float4 c6;
    float4 c7;
    c0 = tex2D(SSDevelop__tBaseMap, uv + int2(-1, 0) * __tBaseMap__invsize.xy);
    c1 = tex2D(SSDevelop__tBaseMap, uv + int2(+1, 0) * __tBaseMap__invsize.xy);
    c2 = tex2D(SSDevelop__tBaseMap, uv + int2(0, -1) * __tBaseMap__invsize.xy);
    c3 = tex2D(SSDevelop__tBaseMap, uv + int2(0, +1) * __tBaseMap__invsize.xy);
    c4 = tex2D(SSDevelop__tBaseMap, uv + int2(-1, 1) * __tBaseMap__invsize.xy);
    c5 = tex2D(SSDevelop__tBaseMap, uv + int2(+1, 1) * __tBaseMap__invsize.xy);
    c6 = tex2D(SSDevelop__tBaseMap, uv + int2(-1, -1) * __tBaseMap__invsize.xy);
    c7 = tex2D(SSDevelop__tBaseMap, uv + int2(-1, +1) * __tBaseMap__invsize.xy);
    float g = min((c0.x + c1.x + c2.x + c3.x + c4.x + c5.x + c6.x + c7.x) * 0.5, 1);
    return float4(pixel.x, pixel.x, pixel.x, max(g, pixel.x));
}

float4 __impl_PS_DevelopEdgeFont(DEVELOP_OUTPUT Input)
{
    float4 pixel = getDevelopTexEdgeFont(Input.TexCoord);
    return pixel * Input.Color;
}

struct __VPOS_DEVELOP_OUTPUT
{
    float2 Pos : VPOS;
    float4 Color : COLOR;
    float2 TexCoord : TEXCOORD;
};
float4 PS_DevelopEdgeFont(__VPOS_DEVELOP_OUTPUT __in_Input) : COLOR
{
    DEVELOP_OUTPUT Input = (DEVELOP_OUTPUT)0;
    Input.Pos = float4(__in_Input.Pos, 0.0, 1.0);
    Input.Color = __in_Input.Color;
    Input.TexCoord = __in_Input.TexCoord;
    return __impl_PS_DevelopEdgeFont(Input);
}

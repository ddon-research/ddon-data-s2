float4 __reserved0 : register(c0);
struct BROWSER_FONT_OUTPUT
{
    float4 position;
    float3 texcoord : TEXCOORD;
    float4 color : COLOR;
};
sampler2D SSLinear__tBaseMap;

float2 FBrowserFontCalcUV(float3 uv)
{
    return float2(uv.x, uv.y);
}

float4 __impl_PS_BrowserBase(BROWSER_FONT_OUTPUT I)
{
    float2 uv = FBrowserFontCalcUV(I.texcoord);
    float4 Color = tex2D(SSLinear__tBaseMap, uv);
    return Color;
}

struct __VPOS_BROWSER_FONT_OUTPUT
{
    float2 position : VPOS;
    float3 texcoord : TEXCOORD;
    float4 color : COLOR;
};
float4 PS_BrowserBase(__VPOS_BROWSER_FONT_OUTPUT __in_I) : COLOR
{
    BROWSER_FONT_OUTPUT I = (BROWSER_FONT_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.texcoord = __in_I.texcoord;
    I.color = __in_I.color;
    return __impl_PS_BrowserBase(I);
}

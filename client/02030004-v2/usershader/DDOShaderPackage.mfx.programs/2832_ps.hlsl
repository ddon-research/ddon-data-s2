float4 __reserved0 : register(c0);
struct BROWSER_FONT_OUTPUT
{
    float4 position;
    float3 texcoord : TEXCOORD;
    float4 color : COLOR;
};
sampler2D SSLinear__tBaseMap;
sampler2D SSLinear__tDepthMap;
sampler2D SSLinear__tTestMap;
sampler2D SSLinear__tBlendMap;
sampler2D SSLinear__tReductionBlendMap;
sampler2D SSLinear__tOcclusionDepth;
sampler2D SSLinear__tVertexPositionMap;
sampler2D SSLinear__tVertexPositionSubMap;

float2 FBrowserFontCalcUV(float3 uv)
{
    return float2(uv.x, uv.y);
}

float4 FBrowserFontTextureSampling(float4 color, float2 uv, float tex_idx)
{
    float pixel;
    if (tex_idx < 0.5)
    {
        pixel = tex2D(SSLinear__tBaseMap, uv).w;
    }
    else
        if (tex_idx < 1.5)
        {
            pixel = tex2D(SSLinear__tDepthMap, uv).w;
        }
        else
            if (tex_idx < 2.5)
            {
                pixel = tex2D(SSLinear__tTestMap, uv).w;
            }
            else
                if (tex_idx < 3.5)
                {
                    pixel = tex2D(SSLinear__tBlendMap, uv).w;
                }
                else
                    if (tex_idx < 4.5)
                    {
                        pixel = tex2D(SSLinear__tReductionBlendMap, uv).w;
                    }
                    else
                        if (tex_idx < 5.5)
                        {
                            pixel = tex2D(SSLinear__tOcclusionDepth, uv).w;
                        }
                        else
                            if (tex_idx < 6.5)
                            {
                                pixel = tex2D(SSLinear__tVertexPositionMap, uv).w;
                            }
                            else
                                if (tex_idx < 7.5)
                                {
                                    pixel = tex2D(SSLinear__tVertexPositionSubMap, uv).w;
                                }
    return float4(color.xyz, pixel);
}

float4 __impl_PS_BrowserFont(BROWSER_FONT_OUTPUT I)
{
    float2 uv = FBrowserFontCalcUV(I.texcoord);
    float4 Color = FBrowserFontTextureSampling(I.color, uv, I.texcoord.z);
    return Color;
}

struct __VPOS_BROWSER_FONT_OUTPUT
{
    float2 position : VPOS;
    float3 texcoord : TEXCOORD;
    float4 color : COLOR;
};
float4 PS_BrowserFont(__VPOS_BROWSER_FONT_OUTPUT __in_I) : COLOR
{
    BROWSER_FONT_OUTPUT I = (BROWSER_FONT_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.texcoord = __in_I.texcoord;
    I.color = __in_I.color;
    return __impl_PS_BrowserFont(I);
}

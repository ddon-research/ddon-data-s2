float4 __reserved0 : register(c0);
struct BROWSER_FONT_OUTPUT
{
    float4 position : POSITION;
    float3 texcoord : TEXCOORD;
    float4 color : COLOR;
};

BROWSER_FONT_OUTPUT VS_BrowserBase(float3 position : POSITION, float2 texcoord : TEXCOORD, float4 color : COLOR)
{
    BROWSER_FONT_OUTPUT O = (BROWSER_FONT_OUTPUT)0;
    O.position = float4(position.xy, 0.0, 1.0);
    O.texcoord = float3(texcoord, position.z);
    O.color = color;
    return O;
}


float4 __reserved0 : register(c0);
struct SKY_STARRY_SKY_OUT
{
    float4 position;
    float sposition : TEXCOORD;
};
float3 fSkyStarrySkyColor0;
float3 fSkyStarrySkyColor1;
float3 fSkyStarrySkyColor2;
float4 CBSkyStarrySkyColor__packed3;
float fSkyStarrySkyColorT2;

float4 __impl_PS_SkyStarrySkyColor(SKY_STARRY_SKY_OUT I)
{
    float t = I.sposition;
    float3 col = 0;
    if (t > CBSkyStarrySkyColor__packed3.w)
    {
        col = lerp(fSkyStarrySkyColor0, fSkyStarrySkyColor1, smoothstep(1.0, CBSkyStarrySkyColor__packed3.w, t));
    }
    else
        if (t > fSkyStarrySkyColorT2)
        {
            col = lerp(fSkyStarrySkyColor1, fSkyStarrySkyColor2, smoothstep(CBSkyStarrySkyColor__packed3.w, fSkyStarrySkyColorT2, t));
        }
        else
        {
            col = lerp(fSkyStarrySkyColor2, CBSkyStarrySkyColor__packed3.xyz, smoothstep(fSkyStarrySkyColorT2, 0, t));
        }
    return float4(col, 1);
}

struct __VPOS_SKY_STARRY_SKY_OUT
{
    float2 position : VPOS;
    float sposition : TEXCOORD;
};
float4 PS_SkyStarrySkyColor(__VPOS_SKY_STARRY_SKY_OUT __in_I) : COLOR
{
    SKY_STARRY_SKY_OUT I = (SKY_STARRY_SKY_OUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.sposition = __in_I.sposition;
    return __impl_PS_SkyStarrySkyColor(I);
}

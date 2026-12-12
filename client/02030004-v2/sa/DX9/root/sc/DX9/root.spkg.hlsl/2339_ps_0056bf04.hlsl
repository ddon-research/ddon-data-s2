float4 CBSkyStarrySkyColor__packed3 : register(c4);
float3 fSkyStarrySkyColor0 : register(c1);
float3 fSkyStarrySkyColor1 : register(c2);
float3 fSkyStarrySkyColor2 : register(c3);
float fSkyStarrySkyColorT2 : register(c5);

void main(in float v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    float4 r3;
    r0 = CBSkyStarrySkyColor__packed3;
    r1.x = -r0.w + fSkyStarrySkyColorT2;
    r1.x = 1.0 / r1.x;
    r1.y = -CBSkyStarrySkyColor__packed3.w + v0;
    r1.x = saturate(r1.x * r1.y);
    r1.y = r1.x * -2.0 + 3.0;
    r1.x = r1.x * r1.x;
    r1.x = r1.x * r1.y;
    r2.xyz = fSkyStarrySkyColor2;
    r3.xyz = lerp(fSkyStarrySkyColor1, r2.xyz, r1.xxx);
    r1.x = -fSkyStarrySkyColorT2 + v0;
    r1.y = 1.0 / -fSkyStarrySkyColorT2;
    r1.x = saturate(r1.y * r1.x);
    r1.y = r1.x * -2.0 + 3.0;
    r1.x = r1.x * r1.x;
    r1.x = r1.x * r1.y;
    r2.xyz = lerp(fSkyStarrySkyColor2, r0.xyz, r1.xxx);
    r0.x = fSkyStarrySkyColorT2 + -v0;
    r0.xyz = (r0.xxx >= 0 ? r2.xyz : r3.xyz);
    r0.w = r0.w + -1.0;
    r0.w = 1.0 / r0.w;
    r1.x = -1.0 + v0;
    r0.w = saturate(r0.w * r1.x);
    r1.x = r0.w * -2.0 + 3.0;
    r0.w = r0.w * r0.w;
    r0.w = r0.w * r1.x;
    r1.xyz = fSkyStarrySkyColor1;
    r2.xyz = lerp(fSkyStarrySkyColor0, r1.xyz, r0.www);
    r0.w = CBSkyStarrySkyColor__packed3.w + -v0;
    oC0.xyz = (r0.www >= 0 ? r0.xyz : r2.xyz);
    oC0.w = 1.0;
}

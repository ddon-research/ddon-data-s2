float4 CBDissolve__packed0 : register(c4);
float4 CBMaterial__packed0 : register(c3);
float4 CBShadowCast__packed0 : register(c5);
float4 CBShadowLight__packed0 : register(c6);
float4 CBShadowLight__packed2 : register(c7);
sampler2D SSAlbedoMap__tAlbedoMap : register(s1);
sampler2D SSAlbedoMap__tDepthBiasMap : register(s0);
sampler2D SSDisolveMap__tNoise : register(s2);
float fGlobalTransparency : register(c1);
float fShadowDepthBiasTextureScale : register(c2);

void main(in float2 v0 : COLOR0, in float4 v1 : TEXCOORD0, in float3 v2 : TEXCOORD1, in float2 v3 : TEXCOORD2, in float2 vPos : VPOS, out float4 oC0 : COLOR0, out float oDepth : DEPTH)
{
    float4 r0;
    float4 r1;
    r0.xy = float2(0.5, 0.5) + vPos;
    r0.xy = r0.xy * CBDissolve__packed0.xy;
    r0 = tex2D(SSDisolveMap__tNoise, r0.xy);
    r1 = tex2D(SSAlbedoMap__tAlbedoMap, v3);
    r0.y = r1.w * v1.w;
    r0.y = r0.y * CBMaterial__packed0.w;
    r0.x = r0.y * fGlobalTransparency + -r0.x;
    r0.z = CBDissolve__packed0.z;
    r0.y = saturate(r0.y * fGlobalTransparency + r0.z);
    r1 = r0.yyyy + -CBShadowCast__packed0.zzzz;
    clip(r1.xyzw);
    r0.x = r0.x + -CBDissolve__packed0.z;
    r0 = r0.xxxx + float4(1.0, 1.0, 1.0, 1.0);
    clip(r0.xyzw);
    r0 = tex2D(SSAlbedoMap__tDepthBiasMap, v3);
    r0.x = r0.x * r0.x;
    r0.x = r0.x * fShadowDepthBiasTextureScale;
    r0.y = 1.0 / v0.y;
    r0.x = v0.x * r0.y + r0.x;
    r0.y = ddx(r0.x);
    r0.z = ddy(r0.x);
    r0.y = abs(r0.z) + abs(r0.y);
    r0.x = r0.y * CBShadowCast__packed0.y + r0.x;
    r0.yzw = CBShadowLight__packed0.xyz + -v2;
    r0.y = dot(r0.yzw, r0.yzw);
    r0.y = sqrt(r0.y);
    r0.y = r0.y * CBShadowLight__packed0.w;
    r0.y = r0.y * CBShadowLight__packed2.y;
    r0.x = r0.x * CBShadowLight__packed2.x + r0.y;
    oC0.y = r0.x * r0.x;
    oC0.zw = float2(0.0, 1.0);
    oC0.x = r0.x;
    oDepth = r0.x;
}

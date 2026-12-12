float4 CBShadowCast__packed0 : register(c2);
float4 CBShadowLight__packed0 : register(c3);
float4 CBShadowLight__packed2 : register(c4);
sampler2D SSAlbedoMap__tDepthBiasMap : register(s0);
float fShadowDepthBiasTextureScale : register(c1);

void main(in float2 v0 : COLOR0, in float3 v1 : TEXCOORD0, in float2 v2 : TEXCOORD1, out float4 oC0 : COLOR0, out float oDepth : DEPTH)
{
    float4 r0;
    r0 = tex2D(SSAlbedoMap__tDepthBiasMap, v2);
    r0.x = r0.x * r0.x;
    r0.x = r0.x * fShadowDepthBiasTextureScale;
    r0.y = 1.0 / v0.y;
    r0.x = v0.x * r0.y + r0.x;
    r0.y = ddx(r0.x);
    r0.z = ddy(r0.x);
    r0.y = abs(r0.z) + abs(r0.y);
    r0.x = r0.y * CBShadowCast__packed0.y + r0.x;
    r0.yzw = CBShadowLight__packed0.xyz + -v1;
    r0.y = dot(r0.yzw, r0.yzw);
    r0.y = rsqrt(r0.y);
    r0.y = 1.0 / r0.y;
    r0.y = r0.y * CBShadowLight__packed0.w;
    r0.y = r0.y * CBShadowLight__packed2.y;
    r0.x = r0.x * CBShadowLight__packed2.x + r0.y;
    oC0.y = r0.x * r0.x;
    oC0.zw = float2(0.0, 1.0);
    oC0.x = r0.x;
    oDepth = r0.x;
}

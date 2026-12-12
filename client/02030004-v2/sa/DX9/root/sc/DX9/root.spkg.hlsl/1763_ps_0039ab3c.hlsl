float4 CBShadowCast__packed0 : register(c1);
sampler2D SSAlbedoMap__tDepthBiasMap : register(s0);
float fShadowDepthBiasTextureScale : register(c2);

void main(in float2 v0 : COLOR0, in float2 v1 : TEXCOORD0, out float4 oC0 : COLOR0, out float oDepth : DEPTH)
{
    float4 r0;
    r0 = tex2D(SSAlbedoMap__tDepthBiasMap, v1);
    r0.x = r0.x * r0.x;
    r0.x = r0.x * fShadowDepthBiasTextureScale;
    r0.y = 1.0 / v0.y;
    r0.x = v0.x * r0.y + r0.x;
    r0.y = ddx(r0.x);
    r0.z = ddy(r0.x);
    r0.y = abs(r0.z) + abs(r0.y);
    r0.x = r0.y * CBShadowCast__packed0.y + r0.x;
    oC0.y = r0.x * r0.x;
    oC0.zw = float2(0.0, 1.0);
    oC0.x = r0.x;
    oDepth = r0.x;
}

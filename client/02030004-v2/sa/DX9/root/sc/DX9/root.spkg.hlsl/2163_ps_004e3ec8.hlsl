float4 CBROPTest__packed0 : register(c1);
sampler2D SSGrass__tGrassAlbedoMap : register(s0);

void main(in float2 v0 : COLOR0, in float4 v1 : TEXCOORD0, in float4 v2 : TEXCOORD1, out float4 oC0 : COLOR0)
{
    float4 r0;
    r0 = tex2D(SSGrass__tGrassAlbedoMap, v2.zw);
    r0.x = r0.w * v1.w + -CBROPTest__packed0.x;
    r0 = (r0.xxxx >= 0 ? float4(-0.0, -0.0, -0.0, -0.0) : float4(-1.0, -1.0, -1.0, -1.0));
    clip(r0.xyzw);
    r0.x = 1.0 / v0.y;
    r0.x = r0.x * v0.x;
    r0.xyz = r0.xxx * float3(1.0, 255.0, 65025.0);
    r0.xyz = frac(r0.xyz);
    oC0.xyz = r0.yzz * float3(-0.003921569, -0.003921569, -0.0) + r0.xyz;
    oC0.w = CBROPTest__packed0.y;
}

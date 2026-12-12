float4 CBShadowLight__packed0 : register(c1);

void main(in float3 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    r0.xyz = CBShadowLight__packed0.xyz + -v0;
    r0.x = dot(r0.xyz, r0.xyz);
    r0.x = rsqrt(r0.x);
    r0.x = 1.0 / r0.x;
    r0.x = r0.x * CBShadowLight__packed0.w;
    oC0.y = r0.x * r0.x;
    oC0.x = r0.x;
    oC0.zw = float2(0.0, 1.0);
}

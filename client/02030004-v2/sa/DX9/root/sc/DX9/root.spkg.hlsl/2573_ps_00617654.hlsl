float4 CBSbExtrapolation__packed0 : register(c1);
float4 CBSoftBodySim__packed0 : register(c2);
sampler2D SSPoint__tSoftBodySrcTex1 : register(s0);
sampler2D SSPoint__tSoftBodySrcTex2 : register(s1);
sampler2D SSPoint__tSoftBodySrcTex3 : register(s2);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    float4 r3;
    r0 = float4(1.0, 1.0, 0.0, 0.0) * v0.xyxx;
    r1 = tex2Dlod(SSPoint__tSoftBodySrcTex2, r0);
    r2 = tex2Dlod(SSPoint__tSoftBodySrcTex1, r0);
    r0 = tex2Dlod(SSPoint__tSoftBodySrcTex3, r0);
    r1.xyz = -r1.xyz + r2.xyz;
    r0.w = dot(r1.xyz, r1.xyz);
    r0.w = rsqrt(r0.w);
    r3.xyz = r0.www * r1.xyz;
    r0.w = 1.0 / r0.w;
    r1.w = 0.07;
    r0.w = CBSbExtrapolation__packed0.y * r1.w + -r0.w;
    r3.xyz = r3.xyz * CBSbExtrapolation__packed0.yyy;
    r3.xyz = r3.xyz * float3(0.07, 0.07, 0.07);
    r1.xyz = (r0.www >= 0 ? r1.xyz : r3.xyz);
    r1.xyz = r1.xyz * CBSbExtrapolation__packed0.xxx;
    r1.xyz = r1.xyz * CBSoftBodySim__packed0.yyy + r2.xyz;
    r0.w = abs(r2.w) + -0.0001;
    oC0.w = r2.w;
    oC0.xyz = (r0.www >= 0 ? r1.xyz : r0.xyz);
}

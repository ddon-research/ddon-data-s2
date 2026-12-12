float4 CBDOFFilter__packed10 : register(c2);
float4 CBDOFFilter__packed11 : register(c3);
float4 CBDOFFilter__packed9 : register(c1);
sampler2D SSLinear__tDOFMap : register(s1);
sampler2D SSPoint__tDepthMap : register(s0);
float fDOFCorrectParamFar : register(c4);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0 = tex2D(SSPoint__tDepthMap, v0);
    r0.x = dot(r0.xyz, float3(1.0, 0.003921569, 1.53787e-5));
    r0.x = r0.x + -CBDOFFilter__packed9.w;
    r1.x = fDOFCorrectParamFar;
    r0.y = (r0.x >= 0 ? r1.x : CBDOFFilter__packed11.w);
    r0.y = r0.y * r0.x;
    r0.w = 0.0;
    r0.z = (r0.x >= 0 ? r0.w : -CBDOFFilter__packed10.z);
    r0.x = (r0.x >= 0 ? CBDOFFilter__packed10.w : r0.w);
    r1.x = max(r0.y, r0.z);
    r2.x = min(r0.x, r1.x);
    oC0.w = abs(r2.x);
    r0 = tex2D(SSLinear__tDOFMap, v0);
    r0.xyz = r0.xyz * r0.xyz;
    r0.xyz = r0.xyz * CBDOFFilter__packed9.xyz;
    r0.x = rsqrt(r0.x);
    oC0.x = 1.0 / r0.x;
    r0.x = rsqrt(r0.y);
    r0.y = rsqrt(r0.z);
    oC0.z = 1.0 / r0.y;
    oC0.y = 1.0 / r0.x;
}

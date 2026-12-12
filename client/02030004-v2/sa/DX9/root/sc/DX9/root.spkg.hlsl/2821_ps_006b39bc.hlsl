float4 CBROPTest__packed0 : register(c5);
float4 CBScreen__packed1 : register(c6);
sampler2D SSPoint__tPrimDepthMap : register(s1);
sampler2D SSWrapLinear__tBaseMap : register(s0);
row_major float4x4 fProj : register(c1);

void main(in float2 v0 : COLOR0, in float4 v1 : TEXCOORD0, in float4 v2 : TEXCOORD1, in float3 v3 : TEXCOORD2, in float2 v4 : TEXCOORD3, in float2 vPos : VPOS, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0.xy = float2(0.5, 0.5) + vPos;
    r0.xy = r0.xy * CBScreen__packed1.zw;
    r1 = tex2D(SSWrapLinear__tBaseMap, v4);
    r0.z = r1.w * v1.w;
    r1 = tex2D(SSPoint__tPrimDepthMap, r0.xy);
    r0.x = dot(r1.xyz, float3(1.0, 0.003921569, 1.53787e-5));
    r0.x = r0.x + fProj[2].z;
    r0.x = 1.0 / r0.x;
    r0.x = fProj[3].z * r0.x + -v3.z;
    r0.x = abs(r0.x) * v2.w;
    r1.x = min(r0.x, 1.0);
    r0.x = r0.z * -r1.x + CBROPTest__packed0.x;
    r0 = (r0.xxxx >= 0 ? float4(-1.0, -1.0, -1.0, -1.0) : float4(-0.0, -0.0, -0.0, -0.0));
    clip(r0.xyzw);
    r0.x = 1.0 / v0.y;
    r0.x = r0.x * v0.x;
    r0.xyz = r0.xxx * float3(1.0, 255.0, 65025.0);
    r0.xyz = frac(r0.xyz);
    oC0.xyz = r0.yzz * float3(-0.003921569, -0.003921569, -0.0) + r0.xyz;
    oC0.w = CBROPTest__packed0.y;
}

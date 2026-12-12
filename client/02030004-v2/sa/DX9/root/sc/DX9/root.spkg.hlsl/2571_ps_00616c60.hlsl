float4 CBHDRFactor__packed0 : register(c5);
float4 CBROPTest__packed0 : register(c7);
float4 CBScreen__packed1 : register(c6);
sampler2D SSPoint__tPrimDepthMap : register(s0);
row_major float4x4 fProj : register(c1);

void main(in float4 v0 : TEXCOORD0, in float4 v1 : TEXCOORD1, in float3 v2 : TEXCOORD2, in float2 vPos : VPOS, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0.xy = float2(0.5, 0.5) + vPos;
    r0.xy = r0.xy * CBScreen__packed1.zw;
    r0 = tex2D(SSPoint__tPrimDepthMap, r0.xy);
    r0.x = dot(r0.xyz, float3(1.0, 0.003921569, 1.53787e-5));
    r0.x = r0.x + fProj[2].z;
    r0.x = 1.0 / r0.x;
    r0.x = fProj[3].z * r0.x + -v2.z;
    r0.x = abs(r0.x) * v1.w;
    r1.x = min(r0.x, 1.0);
    r0.x = r1.x * v0.w;
    r0.y = v0.w * -r1.x + CBROPTest__packed0.x;
    r1 = (r0.yyyy >= 0 ? float4(-1.0, -1.0, -1.0, -1.0) : float4(-0.0, -0.0, -0.0, -0.0));
    clip(r1.xyzw);
    r0.yzw = CBHDRFactor__packed0.xxx * v0.xyz;
    r0.y = rsqrt(r0.y);
    r0.z = rsqrt(r0.z);
    r0.w = rsqrt(r0.w);
    oC0.x = 1.0 / r0.y;
    oC0.y = 1.0 / r0.z;
    oC0.z = 1.0 / r0.w;
    oC0.w = r0.x;
}

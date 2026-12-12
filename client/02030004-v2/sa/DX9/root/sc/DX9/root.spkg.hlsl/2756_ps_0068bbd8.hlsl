float4 CBMotionBlur__packed0 : register(c5);
sampler2D SSPoint__tBaseMap : register(s1);
sampler2D SSPoint__tDepthMap : register(s0);
row_major float4x4 fProj : register(c1);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    r0 = tex2D(SSPoint__tDepthMap, v0);
    r0.x = dot(r0.xyz, float3(1.0, 0.003921569, 1.53787e-5));
    r0.x = r0.x + fProj[2].z;
    r0.x = 1.0 / r0.x;
    r0.x = r0.x * fProj[3].z;
    oC0.w = r0.x * CBMotionBlur__packed0.x;
    r0 = tex2D(SSPoint__tBaseMap, v0);
    r0.xyz = r0.xyz * r0.xyz;
    r0.x = rsqrt(r0.x);
    oC0.x = 1.0 / r0.x;
    r0.x = rsqrt(r0.y);
    r0.y = rsqrt(r0.z);
    oC0.z = 1.0 / r0.y;
    oC0.y = 1.0 / r0.x;
}

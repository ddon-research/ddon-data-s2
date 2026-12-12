float4 CBShadowCast__packed0 : register(c14);
float4 CBShadowLight__packed1 : register(c13);
float2 fScreenHalfPixelOffset : register(c12);
row_major float2x4 fUVTransform : register(c8);
row_major float2x4 fUVTransform2 : register(c10);
row_major float4x4 fViewProj : register(c1);
row_major float3x4 fWorld : register(c5);

void main(in float4 v0 : POSITION0, in float4 v1 : BINORMAL0, in float4 v2 : TEXCOORD0, out float4 o0 : POSITION0, out float2 o1 : COLOR0, out float4 o2 : TEXCOORD0, out float4 o3 : TEXCOORD1, out float4 o4 : TEXCOORD2)
{
    float4 r0;
    float4 r1;
    r0.xyz = v1.xyx * float3(1.0, 1.0, 0.0) + float3(0.0, 0.0, 1.0);
    o4.x = dot(r0.xyz, fUVTransform[0].xyw);
    o4.y = dot(r0.xyz, fUVTransform[1].xyw);
    o4.z = dot(r0.xyz, fUVTransform2[0].xyw);
    o4.w = dot(r0.xyz, fUVTransform2[1].xyw);
    r0.xyz = float3(1.001, 1.001, 1.001) + -v2.xyz;
    r0.x = 1.0 / r0.x;
    r0.x = r0.x * v2.x;
    r1.x = log2(r0.x);
    r0.x = 1.0 / r0.y;
    r0.y = 1.0 / r0.z;
    r0.xy = r0.xy * v2.yz;
    r1.z = log2(r0.y);
    r1.y = log2(r0.x);
    r0.xyz = r1.xyz * float3(2.2, 2.2, 2.2);
    o2.x = exp2(r0.x);
    o2.y = exp2(r0.y);
    o2.z = exp2(r0.z);
    r0 = v0.xyzx * float4(1.0, 1.0, 1.0, 0.0) + float4(0.0, 0.0, 0.0, 1.0);
    r1.x = dot(fWorld[0], r0);
    r1.y = dot(fWorld[1], r0);
    r1.z = dot(fWorld[2], r0);
    r0.yzw = CBShadowLight__packed1.yzw;
    r0.xyz = r0.yzw * CBShadowCast__packed0.xxx + r1.xyz;
    r1 = r0.yyyy * fViewProj[1];
    r1 = r0.xxxx * fViewProj[0] + r1;
    r1 = r0.zzzz * fViewProj[2] + r1;
    o3.xyz = r0.xyz;
    r0 = r1 + fViewProj[3];
    o0.x = fScreenHalfPixelOffset.x * -r0.w + r0.x;
    o0.y = fScreenHalfPixelOffset.y * r0.w + r0.y;
    o0.zw = r0.zw;
    o1 = r0.zw;
    o2.w = v2.w;
    o3.w = 0.0;
}

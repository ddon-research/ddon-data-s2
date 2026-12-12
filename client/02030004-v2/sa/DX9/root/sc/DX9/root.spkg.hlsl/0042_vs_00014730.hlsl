float2 fScreenHalfPixelOffset : register(c10);
row_major float2x4 fUVTransform : register(c8);
row_major float4x4 fViewProj : register(c1);
row_major float3x4 fWorld : register(c5);

void main(in float4 v0 : POSITION0, in float4 v1 : NORMAL0, in float4 v2 : TANGENT0, out float4 o0 : POSITION0, out float2 o1 : COLOR0, out float4 o2 : TEXCOORD0, out float4 o3 : TEXCOORD1, out float4 o4 : TEXCOORD2, out float4 o5 : TEXCOORD3)
{
    float4 r0;
    float4 r1;
    float4 r2;
    float4 r3;
    float4 r4;
    r0.xyz = v1.xyz * float3(2.0, 2.0, 2.0) + float3(-1.0, -1.0, -1.0);
    r1.xyz = normalize(r0.xyz).xyz;
    r0.xyz = r1.xyz * float3(1.0, -1.0, -1.0);
    r1.x = dot(fWorld[0].xyz, r0.xyz);
    r1.y = dot(fWorld[1].xyz, r0.xyz);
    r1.z = dot(fWorld[2].xyz, r0.xyz);
    r0.x = dot(r1.xyz, r1.xyz);
    r0.x = rsqrt(r0.x);
    o3.xyz = r0.xxx * r1.xyz;
    r0.xyz = v2.xyx * float3(1.0, 1.0, 0.0) + float3(0.0, 0.0, 1.0);
    o5.x = dot(r0.xyz, fUVTransform[0].xyw);
    o5.y = dot(r0.xyz, fUVTransform[1].xyw);
    r0.yz = float2(-1.0, 1.0);
    r1 = r0.yzzz * fWorld[1];
    r2 = v0.xyzx * float4(1.0, 1.0, 1.0, 0.0) + float4(0.0, 0.0, 0.0, 1.0);
    r1.y = dot(r1, r2);
    r3 = r1.yyyy * fViewProj[1];
    r4 = r0.yzzz * fWorld[0];
    r1.x = dot(r4, r2);
    r3 = r1.xxxx * fViewProj[0] + r3;
    r0 = r0.yzzz * fWorld[2];
    r1.z = dot(r0, r2);
    r0 = r1.zzzz * fViewProj[2] + r3;
    o4.xyz = r1.xyz;
    r0 = r0 + fViewProj[3];
    o0.x = fScreenHalfPixelOffset.x * -r0.w + r0.x;
    o0.y = fScreenHalfPixelOffset.y * r0.w + r0.y;
    o0.zw = r0.zw;
    o1 = r0.zw;
    o2 = float4(0.0, 0.0, 0.0, 1.0);
    o3.w = 1.0;
    o4.w = 0.0;
    o5.zw = v2.xy;
}

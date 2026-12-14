float4 CBViewProjection__packed4 : register(c9);
float2 fScreenHalfPixelOffset : register(c8);
row_major float4x4 fViewProj : register(c1);
row_major float3x4 fWorld : register(c5);

void main(in float4 v0 : POSITION0, in float4 v1 : NORMAL0, in float4 v2 : BINORMAL0, in float4 v3 : TEXCOORD0, out float4 o0 : POSITION0, out float2 o1 : COLOR0, out float4 o2 : TEXCOORD0, out float4 o3 : TEXCOORD1, out float4 o4 : TEXCOORD2, out float4 o5 : TEXCOORD3, out float4 o6 : TEXCOORD4, out float4 o7 : TEXCOORD5, out float4 o8 : TEXCOORD6)
{
    float4 r0;
    float4 r1;
    r0.xyz = v1.xyz * float3(2.0, 2.0, 2.0) + float3(-1.0, -1.0, -1.0);
    r1.x = dot(fWorld[0].xyz, r0.xyz);
    r1.y = dot(fWorld[1].xyz, r0.xyz);
    r1.z = dot(fWorld[2].xyz, r0.xyz);
    o3.xyz = normalize(r1.xyz);
    o5 = float4(0.0, 1.0, 0.0, 0.0);
    o6 = float4(1.0, 0.0, 0.0, 0.0);
    r0.xyz = float3(1.001, 1.001, 1.001) + -v3.xyz;
    r0.x = v3.x / r0.x;
    r1.x = log2(r0.x);
    r0.x = 1.0 / r0.y;
    r0.y = 1.0 / r0.z;
    r0.xy = r0.xy * v3.yz;
    r1.z = log2(r0.y);
    r1.y = log2(r0.x);
    o4.w = 0.0;
    o7.w = 0.0;
    r0.xyz = r1.xyz * float3(2.2, 2.2, 2.2);
    o2.x = exp2(r0.x);
    o2.y = exp2(r0.y);
    o2.z = exp2(r0.z);
    r0 = v0.xyzx * float4(1.0, 1.0, 1.0, 0.0) + float4(0.0, 0.0, 0.0, 1.0);
    r1.x = dot(fWorld[0], r0);
    r1.y = dot(fWorld[1], r0);
    r1.z = dot(fWorld[2], r0);
    r0.xyz = r1.xyz + -CBViewProjection__packed4.xyz;
    o7.xyz = normalize(r0.xyz);
    r0 = r1.yyyy * fViewProj[1];
    o4.xyz = r1.xyz;
    r0 = r1.xxxx * fViewProj[0] + r0;
    r0 = r1.zzzz * fViewProj[2] + r0;
    r0 = r0 + fViewProj[3];
    o0.x = fScreenHalfPixelOffset.x * -r0.w + r0.x;
    o0.y = fScreenHalfPixelOffset.y * r0.w + r0.y;
    o0.zw = r0.zw;
    o1 = r0.zw;
    o2.w = v3.w;
    o3.w = v1.w;
    o8 = v2.xyxy;
}

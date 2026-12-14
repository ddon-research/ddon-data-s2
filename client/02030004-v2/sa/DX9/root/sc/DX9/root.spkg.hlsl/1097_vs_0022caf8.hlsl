float2 fScreenHalfPixelOffset : register(c8);
row_major float4x4 fViewProj : register(c1);
row_major float3x4 fWorld : register(c5);

void main(in float4 v0 : POSITION0, in float4 v1 : NORMAL0, in float4 v2 : BINORMAL0, in float4 v3 : TEXCOORD0, in float4 v4 : TEXCOORD1, in float4 v5 : TEXCOORD2, in float4 v6 : TEXCOORD3, out float4 o0 : POSITION0, out float2 o1 : COLOR0, out float4 o2 : TEXCOORD0, out float4 o3 : TEXCOORD1, out float4 o4 : TEXCOORD2, out float4 o5 : TEXCOORD3, out float4 o6 : TEXCOORD4)
{
    float4 r0;
    float4 r1;
    float4 r2;
    float4 r3;
    float4 r4;
    float4 r5;
    r0 = fWorld[0].yyyy * v4;
    r0 = fWorld[0].xxxx * v3 + r0;
    r0 = fWorld[0].zzzz * v5 + r0;
    r2.xyz = v1.xyz * float3(2.0, 2.0, 2.0) + float3(-1.0, -1.0, -1.0);
    r1.zw = float2(0.0, 1.0);
    r0 = fWorld[0].wwww * r1.zzzw + r0;
    r3.x = dot(r0.xyz, r2.xyz);
    r4 = fWorld[1].yyyy * v4;
    r4 = fWorld[1].xxxx * v3 + r4;
    r4 = fWorld[1].zzzz * v5 + r4;
    r4 = fWorld[1].wwww * r1.zzzw + r4;
    r3.y = dot(r4.xyz, r2.xyz);
    r5 = fWorld[2].yyyy * v4;
    r5 = fWorld[2].xxxx * v3 + r5;
    r5 = fWorld[2].zzzz * v5 + r5;
    r1 = fWorld[2].wwww * r1.zzzw + r5;
    r3.z = dot(r1.xyz, r2.xyz);
    o3.xyz = normalize(r3.xyz);
    o2 = float4(0.0, 0.0, 0.0, 1.0) * v6;
    r2 = v0.xyzx * float4(1.0, 1.0, 1.0, 0.0) + float4(0.0, 0.0, 0.0, 1.0);
    r3.y = dot(r4, r2);
    r4 = r3.yyyy * fViewProj[1];
    r3.x = dot(r0, r2);
    r3.z = dot(r1, r2);
    r0 = r3.xxxx * fViewProj[0] + r4;
    o4.xyz = r3.xyz;
    r0 = r3.zzzz * fViewProj[2] + r0;
    r0 = r0 + fViewProj[3];
    o0.x = fScreenHalfPixelOffset.x * -r0.w + r0.x;
    o0.y = fScreenHalfPixelOffset.y * r0.w + r0.y;
    o0.zw = r0.zw;
    o1 = r0.zw;
    o3.w = v1.w;
    o4.w = 0.0;
    o5 = v2.xyxy;
    o6 = v2.xyxy;
}

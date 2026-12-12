float4 CBViewProjection__packed4 : register(c11);
float2 fScreenHalfPixelOffset : register(c10);
row_major float2x4 fUVTransform : register(c8);
row_major float4x4 fViewProj : register(c1);
row_major float3x4 fWorld : register(c5);

void main(in float4 v0 : POSITION0, in float4 v1 : NORMAL0, in float4 v2 : TANGENT0, out float4 o0 : POSITION0, out float2 o1 : COLOR0, out float4 o2 : TEXCOORD0, out float4 o3 : TEXCOORD1, out float4 o4 : TEXCOORD2, out float4 o5 : TEXCOORD3, out float4 o6 : TEXCOORD4, out float4 o7 : TEXCOORD5)
{
    float4 r0;
    float4 r1;
    float4 r2;
    float4 r3;
    r0.xyz = v2.xyx * float3(1.0, 1.0, 0.0) + float3(0.0, 0.0, 1.0);
    o7.x = dot(r0.xyz, fUVTransform[0].xyw);
    o7.y = dot(r0.xyz, fUVTransform[1].xyw);
    r0.xyz = v1.xyz * float3(2.0, 2.0, 2.0) + float3(-1.0, -1.0, -1.0);
    r1.x = dot(fWorld[0].xyz, r0.xyz);
    r1.y = dot(fWorld[1].xyz, r0.xyz);
    r1.z = dot(fWorld[2].xyz, r0.xyz);
    r0.xyz = normalize(r1.xyz).xyz;
    r1 = v0.xyzx * float4(1.0, 1.0, 1.0, 0.0) + float4(0.0, 0.0, 0.0, 1.0);
    r2.x = dot(fWorld[0], r1);
    r2.y = dot(fWorld[1], r1);
    r2.z = dot(fWorld[2], r1);
    r1.xyz = r2.xyz + -CBViewProjection__packed4.xyz;
    r3.xyz = normalize(r1.xyz).xyz;
    r0.w = dot(r3.xyz, r0.xyz);
    r0.w = r0.w + r0.w;
    o6.xyz = r0.xyz * -r0.www + r3.xyz;
    o3.xyz = r0.xyz;
    o5.xyz = r3.xyz;
    r0 = r2.yyyy * fViewProj[1];
    o4.xyz = r2.xyz;
    r0 = r2.xxxx * fViewProj[0] + r0;
    r0 = r2.zzzz * fViewProj[2] + r0;
    r0 = r0 + fViewProj[3];
    o0.x = fScreenHalfPixelOffset.x * -r0.w + r0.x;
    o0.y = fScreenHalfPixelOffset.y * r0.w + r0.y;
    o0.zw = r0.zw;
    o1 = r0.zw;
    o2 = float4(0.0, 0.0, 0.0, 1.0);
    o3.w = 1.0;
    o4.w = 0.0;
    o5.w = 0.0;
    o6.w = 0.0;
    o7.zw = v2.xy;
}

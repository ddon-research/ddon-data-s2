float4 CBROPTest__packed0 : register(c10);
float2 fScreenHalfPixelOffset : register(c11);
row_major float2x4 fUVTransform : register(c8);
row_major float4x4 fViewProj : register(c1);
row_major float3x4 fWorld : register(c5);

void main(in float4 v0 : POSITION0, in float4 v1 : BINORMAL0, out float4 o0 : POSITION0, out float2 o1 : COLOR0, out float4 o2 : TEXCOORD0, out float4 o3 : TEXCOORD1, out float4 o4 : TEXCOORD2)
{
    float4 r0;
    float4 r1;
    float4 r2;
    float4 r3;
    float4 r4;
    r0.xyz = v1.xyx * float3(1.0, 1.0, 0.0) + float3(0.0, 0.0, 1.0);
    o4.x = dot(r0.xyz, fUVTransform[0].xyw);
    o4.y = dot(r0.xyz, fUVTransform[1].xyw);
    r0.xy = float2(-1.0, 1.0);
    r1 = r0.xyyy * fWorld[1];
    r2 = v0.xyzx * float4(1.0, 1.0, 1.0, 0.0) + float4(0.0, 0.0, 0.0, 1.0);
    r1.y = dot(r1, r2);
    r3 = r1.yyyy * fViewProj[1];
    r4 = r0.xyyy * fWorld[0];
    r1.x = dot(r4, r2);
    r3 = r1.xxxx * fViewProj[0] + r3;
    r0 = r0.xyyy * fWorld[2];
    r1.z = dot(r0, r2);
    r0 = r1.zzzz * fViewProj[2] + r3;
    o3.xyz = r1.xyz;
    r0 = r0 + fViewProj[3];
    o0.x = fScreenHalfPixelOffset.x * -r0.w + r0.x;
    o0.y = fScreenHalfPixelOffset.y * r0.w + r0.y;
    o0.z = r0.z + CBROPTest__packed0.z;
    o0.w = r0.w;
    o1 = r0.zw;
    o2 = float4(0.0, 0.0, 0.0, 1.0);
    o3.w = 0.0;
    o4.zw = v1.xy;
}

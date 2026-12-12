float4 CBShadowCast__packed0 : register(c12);
float4 CBShadowLight__packed1 : register(c11);
float2 fScreenHalfPixelOffset : register(c10);
row_major float2x4 fUVTransform : register(c8);
row_major float4x4 fViewProj : register(c1);
row_major float3x4 fWorld : register(c5);

void main(in float4 v0 : POSITION0, in float4 v1 : BINORMAL0, in float4 v2 : TEXCOORD0, in float4 v3 : TEXCOORD1, in float4 v4 : TEXCOORD2, out float4 o0 : POSITION0, out float2 o1 : COLOR0, out float4 o2 : TEXCOORD0, out float4 o3 : TEXCOORD1, out float4 o4 : TEXCOORD2)
{
    float4 r0;
    float4 r1;
    float4 r2;
    float4 r3;
    r0.xyz = v1.xyx * float3(1.0, 1.0, 0.0) + float3(0.0, 0.0, 1.0);
    o4.x = dot(r0.xyz, fUVTransform[0].xyw);
    o4.y = dot(r0.xyz, fUVTransform[1].xyw);
    r0 = fWorld[0].yyyy * v3;
    r0 = fWorld[0].xxxx * v2 + r0;
    r0 = fWorld[0].zzzz * v4 + r0;
    r1.xy = float2(0.0, 1.0);
    r0 = fWorld[0].wwww * r1.xxxy + r0;
    r2 = v0.xyzx * float4(1.0, 1.0, 1.0, 0.0) + float4(0.0, 0.0, 0.0, 1.0);
    r0.x = dot(r0, r2);
    r3 = fWorld[1].yyyy * v3;
    r3 = fWorld[1].xxxx * v2 + r3;
    r3 = fWorld[1].zzzz * v4 + r3;
    r3 = fWorld[1].wwww * r1.xxxy + r3;
    r0.y = dot(r3, r2);
    r3 = fWorld[2].yyyy * v3;
    r3 = fWorld[2].xxxx * v2 + r3;
    r3 = fWorld[2].zzzz * v4 + r3;
    r1 = fWorld[2].wwww * r1.xxxy + r3;
    r0.z = dot(r1, r2);
    r1.yzw = CBShadowLight__packed1.yzw;
    r0.xyz = r1.yzw * CBShadowCast__packed0.xxx + r0.xyz;
    r1 = r0.yyyy * fViewProj[1];
    r1 = r0.xxxx * fViewProj[0] + r1;
    r1 = r0.zzzz * fViewProj[2] + r1;
    o3.xyz = r0.xyz;
    r0 = r1 + fViewProj[3];
    o0.x = fScreenHalfPixelOffset.x * -r0.w + r0.x;
    o0.y = fScreenHalfPixelOffset.y * r0.w + r0.y;
    o0.zw = r0.zw;
    o1 = r0.zw;
    o2 = float4(0.0, 0.0, 0.0, 1.0);
    o3.w = 0.0;
    o4.zw = v1.xy;
}

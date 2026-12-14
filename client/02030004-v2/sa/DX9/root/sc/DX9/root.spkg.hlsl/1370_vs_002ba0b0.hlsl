float4 CBPrimitiveEx__packed2 : register(c9);
float2 fScreenHalfPixelOffset : register(c8);
row_major float4x4 fViewI : register(c5);
row_major float4x4 fViewProj : register(c1);

void main(in float4 v0 : POSITION0, in float4 v1 : NORMAL0, in float4 v2 : TANGENT0, in float4 v3 : BINORMAL0, out float4 o0 : POSITION0, out float4 o1 : TEXCOORD0, out float4 o2 : TEXCOORD1, out float4 o3 : TEXCOORD2, out float4 o4 : TEXCOORD3)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0.x = fViewProj[0].w;
    r0.y = fViewProj[1].w;
    r0.z = fViewProj[2].w;
    r0.w = fViewProj[3].w;
    r1.xyz = v0.xyz;
    r1.xyz = fViewI[2].xyz * -v3.xxx + r1.xyz;
    r1.w = 1.0;
    r0.x = dot(r1, r0);
    r0.x = 1.0 / r0.x;
    r0.yzw = fViewProj[1].xyw * v0.yyy;
    r0.yzw = v0.xxx * fViewProj[0].xyw + r0.yzw;
    r0.yzw = v0.zzz * fViewProj[2].xyw + r0.yzw;
    r0.yzw = r0.yzw + fViewProj[3].xyw;
    r2.x = r0.w * fViewProj[0].z;
    r2.y = r0.w * fViewProj[1].z;
    r2.z = r0.w * fViewProj[2].z;
    r2.w = r0.w * fViewProj[3].z;
    r2 = r0.xxxx * r2;
    o0.z = dot(r1, r2);
    r0.x = 32768.0 + v3.y;
    r0.x = r0.x * CBPrimitiveEx__packed2.z;
    o2.xyz = float3(1.0, 0.0, 0.0);
    o3 = float4(1.0, 1.0, 1.0, 0.0) * v0.xyzx;
    o2.w = r0.x * 3.90625e-5;
    o0.x = fScreenHalfPixelOffset.x * -r0.w + r0.y;
    o0.y = fScreenHalfPixelOffset.y * r0.w + r0.z;
    o0.w = r0.w;
    o1 = v1;
    o4 = float4(0.00024414063, 0.00024414063, 0.0, 0.0) * v2.xyxx;
}

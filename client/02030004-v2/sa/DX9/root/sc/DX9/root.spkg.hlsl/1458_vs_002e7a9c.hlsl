float4 CBPrimitiveEx__packed2 : register(c11);
float4 CBViewProjection__packed4 : register(c9);
float4 fPrimInvTextureSize : register(c10);
float2 fScreenHalfPixelOffset : register(c8);
row_major float4x4 fViewI : register(c5);
row_major float4x4 fViewProj : register(c1);

void main(in float4 v0 : POSITION0, in float4 v1 : NORMAL0, in float4 v2 : TANGENT0, in float4 v3 : BINORMAL0, in float4 v4 : TEXCOORD0, in float4 v5 : TEXCOORD1, out float4 o0 : POSITION0, out float4 o1 : TEXCOORD0, out float4 o2 : TEXCOORD1, out float4 o3 : TEXCOORD2)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0.xyz = float3(-128.0, -128.0, -128.0) + v5.zxy;
    r0.xyz = r0.xyz * float3(0.0078125, 0.0078125, 0.0078125);
    r1.xyz = -CBViewProjection__packed4.yzx + v0.yzx;
    r2.xyz = r0.xyz * r1.xyz;
    r0.xyz = r0.zxy * r1.yzx + -r2.xyz;
    r1.xyz = normalize(r0.xyz).xyz;
    r0.x = 0.03125 * v4.x;
    r0.xyz = r1.xyz * r0.xxx + v0.xyz;
    r1.xyz = fViewI[2].xyz * -v3.xxx + r0.xyz;
    r2.x = fViewProj[0].w;
    r2.y = fViewProj[1].w;
    r2.z = fViewProj[2].w;
    r2.w = fViewProj[3].w;
    r1.w = 1.0;
    r0.w = dot(r1, r2);
    r0.w = 1.0 / r0.w;
    r2.xyz = r0.yyy * fViewProj[1].xyw;
    r2.xyz = r0.xxx * fViewProj[0].xyw + r2.xyz;
    r0.xyz = r0.zzz * fViewProj[2].xyw + r2.xyz;
    r0.xyz = r0.xyz + fViewProj[3].xyw;
    r2.x = r0.z * fViewProj[0].z;
    r2.y = r0.z * fViewProj[1].z;
    r2.z = r0.z * fViewProj[2].z;
    r2.w = r0.z * fViewProj[3].z;
    r2 = r0.wwww * r2;
    o0.z = dot(r1, r2);
    o3.xy = fPrimInvTextureSize.xy * v2.xy;
    r0.w = 32768.0 + v3.y;
    r0.w = r0.w * CBPrimitiveEx__packed2.z;
    o2.xyz = float3(1.0, 0.0, 0.0);
    o2.w = r0.w * 3.90625e-5;
    o0.x = fScreenHalfPixelOffset.x * -r0.z + r0.x;
    o0.y = fScreenHalfPixelOffset.y * r0.z + r0.y;
    o0.w = r0.z;
    o1 = v1;
    o3.zw = float2(0.0, 0.0);
}

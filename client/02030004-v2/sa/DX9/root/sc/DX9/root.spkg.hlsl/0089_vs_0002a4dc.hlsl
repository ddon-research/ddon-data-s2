float4 CBPrimitiveEx__packed2 : register(c4);
float4 fPrimInvTextureSize : register(c3);
float4 fPrimInvViewportSize : register(c2);
float2 fScreenHalfPixelOffset : register(c1);

void main(in float4 v0 : POSITION0, in float4 v1 : NORMAL0, in float4 v2 : TANGENT0, in float4 v3 : BINORMAL0, in float4 v4 : TEXCOORD0, out float4 o0 : POSITION0, out float4 o1 : TEXCOORD0, out float4 o2 : TEXCOORD1, out float4 o3 : TEXCOORD2)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0.x = v3.x;
    o0.z = r0.x + v0.z;
    o3.xy = fPrimInvTextureSize.xy * v2.xy;
    r0.xyz = float3(32768.0, 32768.0, 32768.0) + v3.yzw;
    r0.x = r0.x * CBPrimitiveEx__packed2.z;
    o2.w = r0.x * 3.90625e-5;
    r0.x = r0.y * 0.00390625;
    r0.y = r0.z * 0.00024414065 + 0.5;
    r0.y = frac(r0.y);
    r0.y = r0.y * 6.2831855 + -3.1415927;
    r1.x = cos(r0.y);
    r1.y = sin(r0.y);
    r0.yz = float2(-128.0, -128.0) + v4.xy;
    r0.xy = r0.xx * r0.yz;
    r0.zw = v4.zz * float2(1.0, 0.0) + float2(-128.0, 4.0);
    r0.xy = r0.zw * r0.xy;
    r0.yz = r1.yx * r0.yy;
    r0.x = r0.x * 0.25;
    r2.x = r0.x * r1.x + -r0.y;
    r2.y = r0.x * r1.y + r0.z;
    r0.xy = r2.xy + v0.xy;
    r0.xy = r0.xy * fPrimInvViewportSize.xy;
    o2.xyz = float3(1.0, 0.0, 0.0);
    o3.zw = float2(0.0, 0.0);
    r0.xy = r0.xy * float2(2.0, 2.0) + float2(-1.0, 1.0);
    r0.z = (float)(v1.w < 1e-6);
    r0.z = -r0.z + 1.0;
    o0.x = fScreenHalfPixelOffset.x * -r0.z + r0.x;
    o0.y = fScreenHalfPixelOffset.y * r0.z + r0.y;
    o0.w = r0.z;
    o1 = v1;
}

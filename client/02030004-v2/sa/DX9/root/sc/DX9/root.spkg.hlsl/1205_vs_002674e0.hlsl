float4 fPrimInvViewportSize : register(c2);
float2 fScreenHalfPixelOffset : register(c1);

void main(in float4 v0 : POSITION0, in float4 v1 : NORMAL0, in float4 v2 : TANGENT0, in float4 v3 : BINORMAL0, out float4 o0 : POSITION0, out float4 o1 : TEXCOORD0, out float4 o2 : TEXCOORD1)
{
    float4 r0;
    float4 r1;
    r0.z = v0.z;
    o0.z = r0.z + v3.x;
    r0.x = 32768.0 + v3.y;
    r0.x = r0.x * 0.00390625;
    o1.xyz = r0.xxx * v1.xyz;
    r0.xy = fPrimInvViewportSize.xy * v0.xy;
    r0.x = r0.x * 2.0 + -1.0;
    r1.y = 2.0;
    r0.y = r0.y * r1.y + fScreenHalfPixelOffset.y;
    o0.y = r0.y + 1.0;
    o0.x = r0.x + -fScreenHalfPixelOffset.x;
    o0.w = 1.0;
    o1.w = v1.w;
    o2 = float4(0.00024414063, 0.00024414063, 0.0, 0.0) * v2.xyxx;
}

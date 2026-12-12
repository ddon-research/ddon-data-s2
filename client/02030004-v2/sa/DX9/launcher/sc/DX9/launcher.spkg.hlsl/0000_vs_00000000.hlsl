float2 fScreenHalfPixelOffset : register(c5);
row_major float4x4 fViewProj : register(c1);

void main(in float4 v0 : POSITION0, in float4 v1 : NORMAL0, in float4 v2 : TANGENT0, out float4 o0 : POSITION0, out float4 o1 : TEXCOORD0, out float4 o2 : TEXCOORD1)
{
    float4 r0;
    float4 r1;
    r0.x = log2(v1.x);
    r0.y = log2(v1.y);
    r0.z = log2(v1.z);
    r0.xyz = r0.xyz * float3(2.2, 2.2, 2.2);
    o1.x = exp2(r0.x);
    o1.y = exp2(r0.y);
    o1.z = exp2(r0.z);
    r0.xy = (float2)(v0.xy < -v0.xy);
    r0.zw = frac(v0.xy);
    r1.xy = -r0.zw + v0.xy;
    r0.zw = (float2)(-r0.zw < r0.zw);
    r0.xy = r0.xy * r0.zw + r1.xy;
    r1 = r0.yyyy * fViewProj[1];
    r0 = r0.xxxx * fViewProj[0] + r1;
    r0 = r0 + fViewProj[3];
    o0.x = fScreenHalfPixelOffset.x * -r0.w + r0.x;
    o0.y = fScreenHalfPixelOffset.y * r0.w + r0.y;
    o0.zw = r0.zw;
    o1.w = v1.w;
    o2 = float4(1.0, 1.0, 0.0, 0.0) * v2.xyxx;
}

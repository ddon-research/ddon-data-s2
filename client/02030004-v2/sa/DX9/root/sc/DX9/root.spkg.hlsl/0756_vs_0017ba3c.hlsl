float2 fScreenHalfPixelOffset : register(c5);
row_major float4x4 fViewProjI : register(c1);

void main(in float4 v0 : POSITION0, out float4 o0 : POSITION0, out float4 o1 : TEXCOORD0, out float4 o2 : TEXCOORD1)
{
    float4 r0;
    r0 = fViewProjI[1] * v0.yyyy;
    r0 = v0.xxxx * fViewProjI[0] + r0;
    r0 = r0 + fViewProjI[3];
    r0.w = 1.0 / r0.w;
    o1.xyz = r0.www * r0.xyz;
    o0.x = -fScreenHalfPixelOffset.x + v0.x;
    o0.y = fScreenHalfPixelOffset.y + v0.y;
    o0.zw = float2(1.0, 1.0);
    o1.w = 0.0;
    o2 = float4(1.0, 1.0, 0.0, 0.0) * v0.xyxx;
}

float2 fScreenHalfPixelOffset : register(c1);

void main(out float4 o0 : POSITION0)
{
    float4 r0;
    r0.xyz = float3(-1.0, 1.0, 0.0);
    o0 = fScreenHalfPixelOffset.xyxx * r0.xyzz + r0.zzzy;
}

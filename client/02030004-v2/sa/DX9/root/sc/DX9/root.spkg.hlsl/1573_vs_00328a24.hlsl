float2 fScreenHalfPixelOffset : register(c1);

void main(in float4 v0 : POSITION0, out float4 o0 : POSITION0, out float4 o1 : TEXCOORD0, out float4 o2 : TEXCOORD1)
{
    o0.x = -fScreenHalfPixelOffset.x + v0.x;
    o0.y = fScreenHalfPixelOffset.y + v0.y;
    o0.zw = float2(0.0, 1.0);
    o1 = float4(1.0, 1.0, 0.0, 0.0) * v0.zwzz;
    o2 = float4(1.0, 1.0, 0.0, 0.0) * v0.xyzz;
}

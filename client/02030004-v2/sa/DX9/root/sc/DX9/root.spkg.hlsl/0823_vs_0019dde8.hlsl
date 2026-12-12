float2 fScreenHalfPixelOffset : register(c1);

void main(in float4 v0 : POSITION0, in float4 v1 : NORMAL0, out float4 o0 : POSITION0, out float4 o1 : TEXCOORD0)
{
    o0.x = -fScreenHalfPixelOffset.x + v0.x;
    o0.y = fScreenHalfPixelOffset.y + v0.y;
    o0.zw = float2(0.0, 1.0);
    o1.xyw = float3(1.0, 1.0, 0.0) * v0.zwz;
    o1.z = v1.x;
}

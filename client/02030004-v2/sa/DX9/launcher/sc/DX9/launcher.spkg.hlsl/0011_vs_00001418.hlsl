float2 fScreenHalfPixelOffset : register(c1);

void main(in float4 v0 : POSITION0, in float4 v1 : NORMAL0, in float4 v2 : TANGENT0, out float4 o0 : POSITION0, out float4 o1 : TEXCOORD0, out float4 o2 : TEXCOORD1)
{
    o0.x = -fScreenHalfPixelOffset.x + v0.x;
    o0.y = fScreenHalfPixelOffset.y + v0.y;
    o0.zw = float2(0.0, 1.0);
    o1 = v2;
    o2.xy = v0.zw;
    o2.zw = v1.xy;
}

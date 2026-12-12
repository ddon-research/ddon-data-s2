float4 CBScreen__packed1 : register(c1);
float2 fScreenHalfPixelOffset : register(c2);

void main(in float4 v0 : POSITION0, out float4 o0 : POSITION0, out float4 o1 : TEXCOORD0)
{
    float4 r0;
    r0.x = 0.75;
    o1.zw = CBScreen__packed1.zw * -r0.xx + v0.zw;
    o0.x = -fScreenHalfPixelOffset.x + v0.x;
    o0.y = fScreenHalfPixelOffset.y + v0.y;
    o0.zw = float2(0.0, 1.0);
    o1.xy = v0.zw;
}

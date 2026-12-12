float4 CBScreen__packed1 : register(c1);
float2 fScreenHalfPixelOffset : register(c2);

void main(in float4 v0 : POSITION0, out float4 o0 : POSITION0, out float4 o1 : TEXCOORD0, out float4 o2 : TEXCOORD1)
{
    float4 r0;
    r0.x = 0.5;
    o1.z = CBScreen__packed1.z * r0.x + v0.z;
    o1.xyw = CBScreen__packed1.zww * -r0.xxx + v0.zww;
    o2.x = CBScreen__packed1.z * -r0.x + v0.z;
    o2.yzw = CBScreen__packed1.wzw * r0.xxx + v0.wzw;
    o0.x = -fScreenHalfPixelOffset.x + v0.x;
    o0.y = fScreenHalfPixelOffset.y + v0.y;
    o0.zw = float2(0.0, 1.0);
}

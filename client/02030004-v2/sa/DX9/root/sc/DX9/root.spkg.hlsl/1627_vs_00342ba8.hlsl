float4 fBloomGaussOffsets[7] : register(c1);
float2 fScreenHalfPixelOffset : register(c8);

void main(in float4 v0 : POSITION0, out float4 o0 : POSITION0, out float4 o1 : TEXCOORD0, out float4 o2 : TEXCOORD1, out float4 o3 : TEXCOORD2, out float4 o4 : TEXCOORD3, out float4 o5 : TEXCOORD4, out float4 o6 : TEXCOORD5, out float4 o7 : TEXCOORD6, out float4 o8 : TEXCOORD7)
{
    o2.xy = -fBloomGaussOffsets[0].xy + v0.zw;
    o2.zw = fBloomGaussOffsets[0].xy + v0.zw;
    o3.xy = -fBloomGaussOffsets[1].xy + v0.zw;
    o3.zw = fBloomGaussOffsets[1].xy + v0.zw;
    o4.xy = -fBloomGaussOffsets[2].xy + v0.zw;
    o4.zw = fBloomGaussOffsets[2].xy + v0.zw;
    o5.xy = -fBloomGaussOffsets[3].xy + v0.zw;
    o5.zw = fBloomGaussOffsets[3].xy + v0.zw;
    o6.xy = -fBloomGaussOffsets[4].xy + v0.zw;
    o6.zw = fBloomGaussOffsets[4].xy + v0.zw;
    o7.xy = -fBloomGaussOffsets[5].xy + v0.zw;
    o7.zw = fBloomGaussOffsets[5].xy + v0.zw;
    o8.xy = -fBloomGaussOffsets[6].xy + v0.zw;
    o8.zw = fBloomGaussOffsets[6].xy + v0.zw;
    o0.x = -fScreenHalfPixelOffset.x + v0.x;
    o0.y = fScreenHalfPixelOffset.y + v0.y;
    o0.zw = float2(0.0, 1.0);
    o1 = float4(1.0, 1.0, 0.0, 0.0) * v0.zwzz;
}

float4 CBFilter__packed0 : register(c7);
float4 CBScreen__packed0 : register(c5);
row_major float4x4 fImagePlaneUVTransform : register(c1);
float2 fScreenHalfPixelOffset : register(c6);

void main(in float4 v0 : POSITION0, out float4 o0 : POSITION0, out float4 o1 : TEXCOORD0)
{
    float4 r0;
    r0.xy = fImagePlaneUVTransform[1].xy * v0.ww;
    r0.xy = v0.zz * fImagePlaneUVTransform[0].xy + r0.xy;
    o1.zw = r0.xy + fImagePlaneUVTransform[3].xy;
    r0.xy = CBScreen__packed0.xy + v0.xy;
    r0.xy = r0.xy * CBScreen__packed0.zw;
    r0.xy = max(r0.xy, CBFilter__packed0.xy);
    o1.xy = min(r0.xy, CBFilter__packed0.zw);
    o0.x = -fScreenHalfPixelOffset.x + v0.x;
    o0.y = fScreenHalfPixelOffset.y + v0.y;
    o0.zw = float2(0.0, 1.0);
}

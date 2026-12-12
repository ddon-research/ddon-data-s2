float4 CBSoftBodyQuad__packed0 : register(c2);
float2 fScreenHalfPixelOffset : register(c1);

void main(in float4 v0 : POSITION0, out float4 o0 : POSITION0, out float4 o1 : TEXCOORD0)
{
    float4 r0;
    r0.x = 1.0 / CBSoftBodyQuad__packed0.y;
    r0.x = r0.x * CBSoftBodyQuad__packed0.x;
    r0.y = 1.0 + v0.x;
    o1.x = r0.y * 0.5 + r0.x;
    r0.x = 1.0 / CBSoftBodyQuad__packed0.z;
    r0.x = r0.x * CBSoftBodyQuad__packed0.x;
    r0.y = 1.0 + -v0.y;
    o1.y = r0.y * 0.5 + r0.x;
    o0.x = -fScreenHalfPixelOffset.x + v0.x;
    o0.y = fScreenHalfPixelOffset.y + v0.y;
    o0.zw = float2(0.0, 1.0);
    o1.zw = float2(0.0, 0.0);
}

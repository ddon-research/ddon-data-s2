float4 CBROPTest__packed0 : register(c8);
float2 fScreenHalfPixelOffset : register(c9);
row_major float4x4 fViewProj : register(c1);
row_major float3x4 fWorld : register(c5);

void main(out float4 o0 : POSITION0, out float2 o1 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0.w = fWorld[1].w;
    r0 = r0.wwww * fViewProj[1];
    r1.w = fWorld[0].w;
    r0 = r1.wwww * fViewProj[0] + r0;
    r1.w = fWorld[2].w;
    r0 = r1.wwww * fViewProj[2] + r0;
    r0 = r0 + fViewProj[3];
    o0.x = fScreenHalfPixelOffset.x * -r0.w + r0.x;
    o0.y = fScreenHalfPixelOffset.y * r0.w + r0.y;
    o0.z = r0.z + CBROPTest__packed0.z;
    o0.w = r0.w;
    o1 = r0.zw;
}

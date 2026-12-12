sampler2D SSPoint__tDepthMap : register(s0);
float fDepthCopyBias : register(c1);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0, out float oDepth : DEPTH)
{
    float4 r0;
    r0 = tex2D(SSPoint__tDepthMap, v0);
    r0.x = dot(r0.xyz, float3(1.0, 0.003921569, 1.53787e-5));
    oDepth = r0.x + fDepthCopyBias;
    oC0 = float4(0.0, 0.0, 0.0, 1.0);
}

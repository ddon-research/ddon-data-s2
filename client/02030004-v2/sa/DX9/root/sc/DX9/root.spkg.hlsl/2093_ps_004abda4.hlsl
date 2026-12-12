sampler2D SSPoint__tDepthMap : register(s0);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    r0 = tex2D(SSPoint__tDepthMap, v0);
    r0.x = dot(r0.xyz, float3(1.0, 0.003921569, 1.53787e-5));
    r0.x = r0.x + -1e-6;
    oC0.w = (r0.x >= 0 ? 1.0 : 0.0);
    oC0.xyz = float3(0.0, 0.0, 0.0);
}

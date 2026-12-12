sampler2D SSLinear__tBaseMap : register(s0);
float fMipLevel : register(c1);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    r0.xyz = float3(1.0, 1.0, 0.0) * v0.xyx;
    r0.w = fMipLevel;
    r0 = tex2Dlod(SSLinear__tBaseMap, r0);
    oC0.xy = r0.xy;
    oC0.zw = float2(0.0, 1.0);
}

float4 CBHDRFactor__packed0 : register(c1);
sampler2D SSPoint__tBaseMap : register(s0);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    r0 = tex2D(SSPoint__tBaseMap, v0);
    r0.xyz = r0.xyz * r0.xyz;
    oC0.w = r0.w;
    r0.xyz = saturate(r0.xyz * CBHDRFactor__packed0.yyy);
    oC0.xyz = sqrt(r0.xyz);
}

float4 CBHDRFactor__packed0 : register(c1);
sampler2D SSLinear__tBaseMap : register(s0);

void main(in float4 v0 : TEXCOORD0, in float2 v1 : TEXCOORD1, out float4 oC0 : COLOR0)
{
    float4 r0;
    r0 = tex2D(SSLinear__tBaseMap, v1);
    r0.xyz = r0.xyz * r0.xyz;
    r0 = r0 * v0;
    r0.xyz = r0.xyz * CBHDRFactor__packed0.xxx;
    oC0.w = r0.w;
    oC0.xyz = sqrt(r0.xyz);
}

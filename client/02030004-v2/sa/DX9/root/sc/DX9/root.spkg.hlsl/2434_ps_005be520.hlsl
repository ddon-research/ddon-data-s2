sampler2D SSLinear__tBaseMap : register(s0);
sampler2D SSLinear__tFilterTempMap1 : register(s1);
sampler2D SSLinear__tFilterTempMap2 : register(s2);
sampler2D SSPoint__tBlendMap : register(s3);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0 = tex2D(SSLinear__tFilterTempMap1, v0);
    r0.xyz = r0.xyz * r0.xyz;
    r1 = tex2D(SSLinear__tBaseMap, v0);
    r0.xyz = r1.xyz * r1.xyz + r0.xyz;
    r1 = tex2D(SSLinear__tFilterTempMap2, v0);
    r0.xyz = r1.xyz * r1.xyz + r0.xyz;
    r1 = tex2D(SSPoint__tBlendMap, v0);
    r0.xyz = r1.xyz * r1.xyz + r0.xyz;
    oC0.xyz = sqrt(r0.xyz);
    oC0.w = 1.0;
}

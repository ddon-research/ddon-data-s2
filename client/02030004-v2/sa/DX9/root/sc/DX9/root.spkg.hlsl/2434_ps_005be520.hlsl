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
    r0.x = rsqrt(r0.x);
    oC0.x = 1.0 / r0.x;
    r0.x = rsqrt(r0.y);
    r0.y = rsqrt(r0.z);
    oC0.z = 1.0 / r0.y;
    oC0.y = 1.0 / r0.x;
    oC0.w = 1.0;
}

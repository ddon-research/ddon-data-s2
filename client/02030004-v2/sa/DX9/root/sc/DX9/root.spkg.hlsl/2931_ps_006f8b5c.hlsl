float4 CBGodRaysFilter__packed2 : register(c1);
sampler2D SSBorderLinear__tBaseMap : register(s0);
float4 fGodRaysColor : register(c2);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0 = tex2D(SSBorderLinear__tBaseMap, v0);
    r0.xyz = r0.xyz * r0.xyz;
    r0.w = 1.0 / r0.w;
    r0.xyz = r0.www * r0.xyz;
    r1.x = log2(r0.x);
    r1.y = log2(r0.y);
    r1.z = log2(r0.z);
    r0.xyz = r1.xyz * CBGodRaysFilter__packed2.www;
    r1.x = exp2(r0.x);
    r1.y = exp2(r0.y);
    r1.z = exp2(r0.z);
    r0.xyz = r1.xyz * fGodRaysColor.xyz;
    r0.x = rsqrt(r0.x);
    oC0.x = 1.0 / r0.x;
    r0.x = rsqrt(r0.y);
    r0.y = rsqrt(r0.z);
    oC0.z = 1.0 / r0.y;
    oC0.y = 1.0 / r0.x;
    oC0.w = fGodRaysColor.w;
}

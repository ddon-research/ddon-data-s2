float4 CBGodRaysFilter__packed2 : register(c1);
sampler2D SSBorderLinear__tBaseMap : register(s0);
float4 fGodRaysColor : register(c2);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0 = tex2D(SSBorderLinear__tBaseMap, v0);
    r0.xyz = r0.xyz * r0.xyz;
    r0.xyz = r0.xyz / r0.w;
    r1.x = log2(r0.x);
    r1.y = log2(r0.y);
    r1.z = log2(r0.z);
    r0.xyz = r1.xyz * CBGodRaysFilter__packed2.www;
    r1.x = exp2(r0.x);
    r1.y = exp2(r0.y);
    r1.z = exp2(r0.z);
    r0.xyz = r1.xyz * fGodRaysColor.xyz;
    oC0.xyz = sqrt(r0.xyz);
    oC0.w = fGodRaysColor.w;
}

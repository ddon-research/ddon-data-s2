sampler2D SSBorderLinear__tBaseMap : register(s0);
float4 fGodRaysColor : register(c1);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    r0 = tex2D(SSBorderLinear__tBaseMap, v0);
    r0.xyz = r0.xyz * r0.xyz;
    r0.xyz = r0.xyz / r0.w;
    r0.xyz = r0.xyz * fGodRaysColor.xyz;
    oC0.xyz = sqrt(r0.xyz);
    oC0.w = fGodRaysColor.w;
}

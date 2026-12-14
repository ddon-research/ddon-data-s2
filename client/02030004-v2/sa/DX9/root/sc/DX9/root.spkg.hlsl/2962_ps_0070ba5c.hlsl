sampler2D SSBorderLinear__tBaseMap : register(s0);
float4 fGodRaysColor : register(c1);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    r0 = tex2D(SSBorderLinear__tBaseMap, v0);
    r0.xyz = r0.xyz * r0.xyz;
    r0 = r0 * fGodRaysColor;
    oC0.xy = sqrt(r0.xy);
    r0.x = rsqrt(r0.z);
    oC0.w = r0.w;
    oC0.z = 1.0 / r0.x;
}

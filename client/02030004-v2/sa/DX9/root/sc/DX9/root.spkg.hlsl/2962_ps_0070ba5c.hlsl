sampler2D SSBorderLinear__tBaseMap : register(s0);
float4 fGodRaysColor : register(c1);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    r0 = tex2D(SSBorderLinear__tBaseMap, v0);
    r0.xyz = r0.xyz * r0.xyz;
    r0 = r0 * fGodRaysColor;
    r0.x = rsqrt(r0.x);
    oC0.x = 1.0 / r0.x;
    r0.x = rsqrt(r0.y);
    oC0.y = 1.0 / r0.x;
    r0.x = rsqrt(r0.z);
    oC0.w = r0.w;
    oC0.z = 1.0 / r0.x;
}

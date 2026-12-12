sampler2D SSPoint__tBaseMap : register(s0);
float3 fGamma : register(c1);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0 = tex2D(SSPoint__tBaseMap, v0);
    r0.xyz = r0.xyz * r0.xyz;
    oC0.w = r0.w;
    r1.x = pow(r0.x, fGamma.x);
    r0.x = rsqrt(r1.x);
    oC0.x = 1.0 / r0.x;
    r1.x = pow(r0.y, fGamma.x);
    r1.y = pow(r0.z, fGamma.x);
    r0.x = rsqrt(r1.y);
    oC0.z = 1.0 / r0.x;
    r0.x = rsqrt(r1.x);
    oC0.y = 1.0 / r0.x;
}

sampler2D SSBorderLinear__tBaseMap : register(s0);

void main(in float4 v0 : TEXCOORD0, in float4 v1 : TEXCOORD1, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0 = tex2D(SSBorderLinear__tBaseMap, v0.zw);
    r0.xyz = r0.xyz * r0.xyz;
    r1 = tex2D(SSBorderLinear__tBaseMap, v0.xy);
    r0.xyz = r1.xyz * r1.xyz + r0.xyz;
    r1 = tex2D(SSBorderLinear__tBaseMap, v1.xy);
    r0.xyz = r1.xyz * r1.xyz + r0.xyz;
    r1 = tex2D(SSBorderLinear__tBaseMap, v1.zw);
    r0.xyz = r1.xyz * r1.xyz + r0.xyz;
    r0.xyz = r0.xyz * float3(0.25, 0.25, 0.25);
    r0.x = rsqrt(r0.x);
    oC0.x = 1.0 / r0.x;
    r0.x = rsqrt(r0.y);
    r0.y = rsqrt(r0.z);
    oC0.z = 1.0 / r0.y;
    oC0.y = 1.0 / r0.x;
    oC0.w = 1.0;
}

sampler2D SSFilter__tBaseMap : register(s0);

void main(in float4 v0 : TEXCOORD0, in float2 v1 : TEXCOORD1, out float4 oC0 : COLOR0)
{
    float4 r0;
    r0 = tex2D(SSFilter__tBaseMap, v1);
    r0.xyz = r0.xyz * r0.xyz;
    r0 = r0 * v0;
    oC0.xy = sqrt(r0.xy);
    r0.x = rsqrt(r0.z);
    oC0.w = r0.w;
    oC0.z = 1.0 / r0.x;
}

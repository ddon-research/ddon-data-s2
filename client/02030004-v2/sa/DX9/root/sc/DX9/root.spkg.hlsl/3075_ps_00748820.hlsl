sampler2D SSSystemCopy__tBaseMap : register(s0);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    r0 = tex2D(SSSystemCopy__tBaseMap, v0);
    r0.xyz = r0.xyz * r0.xyz;
    oC0.w = r0.w;
    oC0.xyz = sqrt(r0.xyz);
}

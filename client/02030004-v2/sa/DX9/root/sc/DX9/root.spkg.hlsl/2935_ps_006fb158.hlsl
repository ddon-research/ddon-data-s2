sampler2D SSFilter__tBaseMap : register(s0);

void main(in float4 v0 : TEXCOORD0, in float2 v1 : TEXCOORD1, out float4 oC0 : COLOR0)
{
    float4 r0;
    r0 = tex2D(SSFilter__tBaseMap, v1);
    r0.xyz = r0.xyz * v0.xyz;
    oC0.xyz = sqrt(r0.xyz);
    oC0.w = v0.w;
}

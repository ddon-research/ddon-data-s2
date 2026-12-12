sampler2D SSSystemCopy__tBaseMap : register(s0);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    r0 = tex2D(SSSystemCopy__tBaseMap, v0);
    oC0.xy = r0.xy;
    oC0.zw = float2(0.0, 1.0);
}

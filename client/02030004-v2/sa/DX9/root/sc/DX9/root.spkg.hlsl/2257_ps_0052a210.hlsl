sampler2D SSFilter__tBaseMap : register(s0);
float4 fImagePlaneColor : register(c1);

void main(in float4 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    r0 = tex2D(SSFilter__tBaseMap, v0.zw);
    r0.xyz = r0.xyz * r0.xyz;
    r0 = r0 * fImagePlaneColor;
    oC0.xy = sqrt(r0.xy);
    r0.x = rsqrt(r0.z);
    oC0.w = r0.w;
    oC0.z = 1.0 / r0.x;
}

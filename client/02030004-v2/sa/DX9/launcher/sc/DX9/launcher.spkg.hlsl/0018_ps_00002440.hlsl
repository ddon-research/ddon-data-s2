float4 CBHDRFactor__packed0 : register(c1);
sampler2D SSSystemCopy__tBaseMap : register(s0);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    r0 = tex2D(SSSystemCopy__tBaseMap, v0);
    r0.xyz = r0.xyz * r0.xyz;
    oC0.w = r0.w;
    r0.xyz = r0.xyz * CBHDRFactor__packed0.yyy;
    r0.xyz = r0.xyz * CBHDRFactor__packed0.xxx;
    r0.x = rsqrt(r0.x);
    oC0.x = 1.0 / r0.x;
    r0.x = rsqrt(r0.y);
    r0.y = rsqrt(r0.z);
    oC0.z = 1.0 / r0.y;
    oC0.y = 1.0 / r0.x;
}

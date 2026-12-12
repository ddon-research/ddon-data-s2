float4 CBBloomFilter__packed0 : register(c2);
float4 CBHDRFactor__packed0 : register(c1);
sampler2D SSPoint__tBaseMap : register(s0);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0 = tex2D(SSPoint__tBaseMap, v0);
    r0.xyz = r0.xyz * r0.xyz;
    r0.w = 1.0 / r0.w;
    r0.xyz = r0.www * r0.xyz;
    r0.xyz = r0.xyz * CBHDRFactor__packed0.www;
    r0.xyz = r0.xyz * CBHDRFactor__packed0.zzz;
    r1.x = max(r0.x, r0.y);
    r2.x = max(r1.x, r0.z);
    r0.w = r2.x + -CBBloomFilter__packed0.w;
    r1.x = max(r0.w, 1.0);
    r1.y = max(r0.w, 0.0);
    r0.w = r1.x * r2.x;
    r0.w = 1.0 / r0.w;
    r0.w = r0.w * r1.y;
    r0.xyz = r0.www * r0.xyz;
    r0.x = rsqrt(r0.x);
    oC0.x = 1.0 / r0.x;
    r0.x = rsqrt(r0.y);
    r0.y = rsqrt(r0.z);
    oC0.z = 1.0 / r0.y;
    oC0.y = 1.0 / r0.x;
    oC0.w = 1.0;
}

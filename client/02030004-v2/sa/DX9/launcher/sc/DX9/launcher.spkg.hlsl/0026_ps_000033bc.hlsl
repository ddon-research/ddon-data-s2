int4 CBDevelopFlags__packed0 : register(c2);
float4 CBHDRFactor__packed0 : register(c1);
sampler2D SSDevelop__tBaseMap : register(s0);

void main(in float4 v0 : TEXCOORD0, in float2 v1 : TEXCOORD1, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0.x = -10.0;
    r0.x = r0.x + CBDevelopFlags__packed0.x;
    r1 = tex2D(SSDevelop__tBaseMap, v1);
    r2 = r1.xxxx * float4(0.0, 0.0, 0.0, 1.0) + float4(1.0, 1.0, 1.0, 0.0);
    r0 = (-abs(r0.xxxx) >= 0 ? r2 : r1);
    r0 = r0 * v0;
    r0.xyz = r0.xyz * CBHDRFactor__packed0.xxx;
    oC0.w = r0.w;
    r0.x = rsqrt(r0.x);
    oC0.x = 1.0 / r0.x;
    r0.x = rsqrt(r0.y);
    r0.y = rsqrt(r0.z);
    oC0.z = 1.0 / r0.y;
    oC0.y = 1.0 / r0.x;
}

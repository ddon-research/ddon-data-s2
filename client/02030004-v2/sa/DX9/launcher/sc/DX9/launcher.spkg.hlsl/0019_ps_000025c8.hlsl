float4 CBHDRFactor__packed0 : register(c1);
sampler2D SSPoint__tBaseMap : register(s0);
float4 __tBaseMap__invsize : register(c2);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0 = tex2D(SSPoint__tBaseMap, v0);
    r0.xyz = r0.xyz * r0.xyz;
    r0.w = 1.0 / r0.w;
    r0.xyz = r0.www * r0.xyz;
    r1.xy = float2(0.0, 1.0);
    r1 = __tBaseMap__invsize.xyxy * r1.xyyx + v0.xyxy;
    r2 = tex2D(SSPoint__tBaseMap, r1.xy);
    r1 = tex2D(SSPoint__tBaseMap, r1.zw);
    r2.xyz = r2.xyz * r2.xyz;
    r0.w = 1.0 / r2.w;
    r2.xyz = r0.www * r2.xyz;
    r2.xyz = r2.xyz * CBHDRFactor__packed0.www;
    r0.xyz = r0.xyz * CBHDRFactor__packed0.www + r2.xyz;
    r1.xyz = r1.xyz * r1.xyz;
    r0.w = 1.0 / r1.w;
    r1.xyz = r0.www * r1.xyz;
    r0.xyz = r1.xyz * CBHDRFactor__packed0.www + r0.xyz;
    r1.xy = __tBaseMap__invsize.xy + v0;
    r1 = tex2D(SSPoint__tBaseMap, r1.xy);
    r1.xyz = r1.xyz * r1.xyz;
    r0.w = 1.0 / r1.w;
    r1.xyz = r0.www * r1.xyz;
    r0.xyz = r1.xyz * CBHDRFactor__packed0.www + r0.xyz;
    r0.xyz = r0.xyz * CBHDRFactor__packed0.zzz;
    r0.xyz = r0.xyz * float3(0.25, 0.25, 0.25);
    r1.x = max(r0.x, r0.y);
    r2.x = max(r1.x, r0.z);
    r0.w = r2.x + -1.0;
    r1.x = 1.0 / r2.x;
    r0.w = (r0.w >= 0 ? r1.x : 1.0);
    r1.x = max(r0.w, 0.01);
    r0.xyz = r0.xyz * r1.xxx;
    oC0.w = r1.x;
    r0.x = rsqrt(r0.x);
    oC0.x = 1.0 / r0.x;
    r0.x = rsqrt(r0.y);
    r0.y = rsqrt(r0.z);
    oC0.z = 1.0 / r0.y;
    oC0.y = 1.0 / r0.x;
}

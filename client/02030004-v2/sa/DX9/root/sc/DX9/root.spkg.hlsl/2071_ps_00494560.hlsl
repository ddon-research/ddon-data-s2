float4 CBRadialBlurFilter__packed2 : register(c2);
sampler2D SSFilter__tBaseMap : register(s1);
sampler2D SSRadialFilterClampLinear__tFilterTempMap1 : register(s0);
float4 fRadialBlurColor : register(c1);

void main(in float4 v0 : TEXCOORD0, in float4 v1 : TEXCOORD1, in float4 v2 : TEXCOORD2, in float2 v3 : TEXCOORD3, in float v4 : TEXCOORD4, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0 = tex2D(SSRadialFilterClampLinear__tFilterTempMap1, v3);
    r0.x = r0.y * v4;
    oC0.w = r0.x * fRadialBlurColor.w;
    r0 = tex2D(SSFilter__tBaseMap, v0.xy);
    r0.xyz = r0.xyz + -CBRadialBlurFilter__packed2.xxx;
    r1.xyz = max(r0.xyz, float3(0.0, 0.0, 0.0));
    r0 = tex2D(SSFilter__tBaseMap, v0.zw);
    r0.xyz = r0.xyz + -CBRadialBlurFilter__packed2.xxx;
    r2.xyz = max(r0.xyz, float3(0.0, 0.0, 0.0));
    r0.xyz = r1.xyz + r2.xyz;
    r1 = tex2D(SSFilter__tBaseMap, v1.xy);
    r1.xyz = r1.xyz + -CBRadialBlurFilter__packed2.xxx;
    r2.xyz = max(r1.xyz, float3(0.0, 0.0, 0.0));
    r0.xyz = r0.xyz + r2.xyz;
    r1 = tex2D(SSFilter__tBaseMap, v1.zw);
    r1.xyz = r1.xyz + -CBRadialBlurFilter__packed2.xxx;
    r2.xyz = max(r1.xyz, float3(0.0, 0.0, 0.0));
    r0.xyz = r0.xyz + r2.xyz;
    r1 = tex2D(SSFilter__tBaseMap, v2.xy);
    r1.xyz = r1.xyz + -CBRadialBlurFilter__packed2.xxx;
    r2.xyz = max(r1.xyz, float3(0.0, 0.0, 0.0));
    r0.xyz = r0.xyz + r2.xyz;
    r1 = tex2D(SSFilter__tBaseMap, v2.zw);
    r1.xyz = r1.xyz + -CBRadialBlurFilter__packed2.xxx;
    r2.xyz = max(r1.xyz, float3(0.0, 0.0, 0.0));
    r0.xyz = r0.xyz + r2.xyz;
    r0.xyz = r0.xyz * fRadialBlurColor.xyz;
    r0.x = rsqrt(r0.x);
    oC0.x = 1.0 / r0.x;
    r0.x = rsqrt(r0.y);
    r0.y = rsqrt(r0.z);
    oC0.z = 1.0 / r0.y;
    oC0.y = 1.0 / r0.x;
}

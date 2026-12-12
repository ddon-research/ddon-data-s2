float4 CBRadialBlurFilter__packed2 : register(c2);
sampler2D SSFilter__tBaseMap : register(s0);
float4 fRadialBlurColor : register(c1);

void main(in float4 v0 : TEXCOORD0, in float4 v1 : TEXCOORD1, in float4 v2 : TEXCOORD2, in float v3 : TEXCOORD3, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0 = tex2D(SSFilter__tBaseMap, v0.zw);
    r0.xyz = r0.xyz + -CBRadialBlurFilter__packed2.xxx;
    r1.xyz = r0.xyz * float3(0.8333333, 0.8333333, 0.8333333);
    r0.xyz = (r0.xyz >= 0 ? r1.xyz : float3(0.0, 0.0, 0.0));
    r1 = tex2D(SSFilter__tBaseMap, v0.xy);
    r1.xyz = r1.xyz + -CBRadialBlurFilter__packed2.xxx;
    r2.xyz = max(r1.xyz, float3(0.0, 0.0, 0.0));
    r0.xyz = r0.xyz + r2.xyz;
    r1 = tex2D(SSFilter__tBaseMap, v1.xy);
    r1.xyz = r1.xyz + -CBRadialBlurFilter__packed2.xxx;
    r2.xyz = r1.xyz * float3(0.6666667, 0.6666667, 0.6666667);
    r1.xyz = (r1.xyz >= 0 ? r2.xyz : float3(0.0, 0.0, 0.0));
    r0.xyz = r0.xyz + r1.xyz;
    r1 = tex2D(SSFilter__tBaseMap, v1.zw);
    r1.xyz = r1.xyz + -CBRadialBlurFilter__packed2.xxx;
    r2.xyz = r1.xyz * float3(0.5, 0.5, 0.5);
    r1.xyz = (r1.xyz >= 0 ? r2.xyz : float3(0.0, 0.0, 0.0));
    r0.xyz = r0.xyz + r1.xyz;
    r1 = tex2D(SSFilter__tBaseMap, v2.xy);
    r1.xyz = r1.xyz + -CBRadialBlurFilter__packed2.xxx;
    r2.xyz = r1.xyz * float3(0.33333334, 0.33333334, 0.33333334);
    r1.xyz = (r1.xyz >= 0 ? r2.xyz : float3(0.0, 0.0, 0.0));
    r0.xyz = r0.xyz + r1.xyz;
    r1 = tex2D(SSFilter__tBaseMap, v2.zw);
    r1.xyz = r1.xyz + -CBRadialBlurFilter__packed2.xxx;
    r2.xyz = r1.xyz * float3(0.16666667, 0.16666667, 0.16666667);
    r1.xyz = (r1.xyz >= 0 ? r2.xyz : float3(0.0, 0.0, 0.0));
    r0.xyz = r0.xyz + r1.xyz;
    r0.xyz = r0.xyz * fRadialBlurColor.xyz;
    r0.xyz = r0.xyz * v3.xxx;
    r0.x = rsqrt(r0.x);
    oC0.x = 1.0 / r0.x;
    r0.x = rsqrt(r0.y);
    r0.y = rsqrt(r0.z);
    oC0.z = 1.0 / r0.y;
    oC0.y = 1.0 / r0.x;
    oC0.w = fRadialBlurColor.w;
}

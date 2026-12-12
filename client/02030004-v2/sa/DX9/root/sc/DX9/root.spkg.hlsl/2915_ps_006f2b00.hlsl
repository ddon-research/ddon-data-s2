float4 CBGodRaysFilter__packed0 : register(c1);
float4 CBGodRaysFilter__packed2 : register(c2);
sampler2D SSBorderLinear__tBaseMap : register(s0);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0.x = v0.x * 1.0000001 + 0.5;
    r0.x = frac(r0.x);
    r0.x = r0.x * 6.2831855 + -3.1415927;
    r1.x = cos(r0.x);
    r1.y = sin(r0.x);
    r0.x = 1.0 + -v0.y;
    r0.x = r0.x + r0.x;
    r0.xy = r1.xy * r0.xx + CBGodRaysFilter__packed0.xy;
    r0 = tex2D(SSBorderLinear__tBaseMap, r0.xy);
    r0.xyz = r0.xyz * r0.xyz;
    r0.w = 1.0 / r0.w;
    r0.xyz = r0.www * r0.xyz;
    r0.w = dot(r0.xyz, float3(0.299, 0.587, 0.114));
    r0.w = -r0.w + CBGodRaysFilter__packed2.y;
    r0.xyz = (r0.www >= 0 ? float3(0.0, 0.0, 0.0) : r0.xyz);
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

float4 CBRadialBlurFilter__packed2 : register(c2);
sampler2D SSFilter__tBaseMap : register(s0);
float4 fRadialBlurColor : register(c1);

void main(in float4 v0 : TEXCOORD0, in float4 v1 : TEXCOORD1, in float4 v2 : TEXCOORD2, in float2 v3 : TEXCOORD3, in float v4 : TEXCOORD4, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0 = tex2D(SSFilter__tBaseMap, v0.zw);
    r0.xyz = r0.xyz + -CBRadialBlurFilter__packed2.xxx;
    r1.xyz = r0.xyz * float3(0.85714287, 0.85714287, 0.85714287);
    r0.xyz = (r0.xyz >= 0 ? r1.xyz : float3(0.0, 0.0, 0.0));
    r1 = tex2D(SSFilter__tBaseMap, v0.xy);
    r1.xyz = r1.xyz + -CBRadialBlurFilter__packed2.xxx;
    r2.xyz = max(r1.xyz, float3(0.0, 0.0, 0.0));
    r0.xyz = r0.xyz + r2.xyz;
    r1 = tex2D(SSFilter__tBaseMap, v1.xy);
    r1.xyz = r1.xyz + -CBRadialBlurFilter__packed2.xxx;
    r2.xyz = r1.xyz * float3(0.71428573, 0.71428573, 0.71428573);
    r1.xyz = (r1.xyz >= 0 ? r2.xyz : float3(0.0, 0.0, 0.0));
    r0.xyz = r0.xyz + r1.xyz;
    r1 = tex2D(SSFilter__tBaseMap, v1.zw);
    r1.xyz = r1.xyz + -CBRadialBlurFilter__packed2.xxx;
    r2.xyz = r1.xyz * float3(0.5714286, 0.5714286, 0.5714286);
    r1.xyz = (r1.xyz >= 0 ? r2.xyz : float3(0.0, 0.0, 0.0));
    r0.xyz = r0.xyz + r1.xyz;
    r1 = tex2D(SSFilter__tBaseMap, v2.xy);
    r1.xyz = r1.xyz + -CBRadialBlurFilter__packed2.xxx;
    r2.xyz = r1.xyz * float3(0.42857143, 0.42857143, 0.42857143);
    r1.xyz = (r1.xyz >= 0 ? r2.xyz : float3(0.0, 0.0, 0.0));
    r0.xyz = r0.xyz + r1.xyz;
    r1 = tex2D(SSFilter__tBaseMap, v2.zw);
    r1.xyz = r1.xyz + -CBRadialBlurFilter__packed2.xxx;
    r2.xyz = r1.xyz * float3(0.2857143, 0.2857143, 0.2857143);
    r1.xyz = (r1.xyz >= 0 ? r2.xyz : float3(0.0, 0.0, 0.0));
    r0.xyz = r0.xyz + r1.xyz;
    r1 = tex2D(SSFilter__tBaseMap, v3);
    r1.xyz = r1.xyz + -CBRadialBlurFilter__packed2.xxx;
    r2.xyz = r1.xyz * float3(0.14285715, 0.14285715, 0.14285715);
    r1.xyz = (r1.xyz >= 0 ? r2.xyz : float3(0.0, 0.0, 0.0));
    r0.xyz = r0.xyz + r1.xyz;
    r0.xyz = r0.xyz * fRadialBlurColor.xyz;
    r0.xyz = r0.xyz * v4.xxx;
    oC0.xyz = sqrt(r0.xyz);
    oC0.w = fRadialBlurColor.w;
}

sampler2D SSBorderPoint__tBaseMap : register(s0);
float4 fBloomGaussWeights[2] : register(c1);

void main(in float2 v0 : TEXCOORD0, in float4 v1 : TEXCOORD1, in float4 v2 : TEXCOORD2, in float4 v3 : TEXCOORD3, in float4 v4 : TEXCOORD4, in float4 v5 : TEXCOORD5, in float4 v6 : TEXCOORD6, in float4 v7 : TEXCOORD7, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0 = tex2D(SSBorderPoint__tBaseMap, v1.zw);
    r0.xyz = r0.xyz * r0.xyz;
    r1 = tex2D(SSBorderPoint__tBaseMap, v1.xy);
    r0.xyz = r1.xyz * r1.xyz + r0.xyz;
    r0.xyz = r0.xyz * fBloomGaussWeights[0].yyy;
    r1 = tex2D(SSBorderPoint__tBaseMap, v0);
    r1.xyz = r1.xyz * r1.xyz;
    r0.xyz = fBloomGaussWeights[0].xxx * r1.xyz + r0.xyz;
    r1 = tex2D(SSBorderPoint__tBaseMap, v2.zw);
    r1.xyz = r1.xyz * r1.xyz;
    r2 = tex2D(SSBorderPoint__tBaseMap, v2.xy);
    r1.xyz = r2.xyz * r2.xyz + r1.xyz;
    r0.xyz = fBloomGaussWeights[0].zzz * r1.xyz + r0.xyz;
    r1 = tex2D(SSBorderPoint__tBaseMap, v3.zw);
    r1.xyz = r1.xyz * r1.xyz;
    r2 = tex2D(SSBorderPoint__tBaseMap, v3.xy);
    r1.xyz = r2.xyz * r2.xyz + r1.xyz;
    r0.xyz = fBloomGaussWeights[0].www * r1.xyz + r0.xyz;
    r1 = tex2D(SSBorderPoint__tBaseMap, v4.zw);
    r1.xyz = r1.xyz * r1.xyz;
    r2 = tex2D(SSBorderPoint__tBaseMap, v4.xy);
    r1.xyz = r2.xyz * r2.xyz + r1.xyz;
    r0.xyz = fBloomGaussWeights[1].xxx * r1.xyz + r0.xyz;
    r1 = tex2D(SSBorderPoint__tBaseMap, v5.zw);
    r1.xyz = r1.xyz * r1.xyz;
    r2 = tex2D(SSBorderPoint__tBaseMap, v5.xy);
    r1.xyz = r2.xyz * r2.xyz + r1.xyz;
    r0.xyz = fBloomGaussWeights[1].yyy * r1.xyz + r0.xyz;
    r1 = tex2D(SSBorderPoint__tBaseMap, v6.zw);
    r1.xyz = r1.xyz * r1.xyz;
    r2 = tex2D(SSBorderPoint__tBaseMap, v6.xy);
    r1.xyz = r2.xyz * r2.xyz + r1.xyz;
    r0.xyz = fBloomGaussWeights[1].zzz * r1.xyz + r0.xyz;
    r1 = tex2D(SSBorderPoint__tBaseMap, v7.zw);
    r1.xyz = r1.xyz * r1.xyz;
    r2 = tex2D(SSBorderPoint__tBaseMap, v7.xy);
    r1.xyz = r2.xyz * r2.xyz + r1.xyz;
    r0.xyz = fBloomGaussWeights[1].www * r1.xyz + r0.xyz;
    oC0.xyz = sqrt(r0.xyz);
    oC0.w = 1.0;
}

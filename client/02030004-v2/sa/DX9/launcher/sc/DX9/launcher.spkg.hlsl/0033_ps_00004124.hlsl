float4 CBFilter__packed0 : register(c11);
sampler2D SSFilter__tBaseMap : register(s0);
float fFilterSampleOffsets[11] : register(c1);
float fFilterSampleWeights[11] : register(c6);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0.z = fFilterSampleOffsets[1] + v0.x;
    r0.yw = v0.yy;
    r1.xy = max(r0.zw, CBFilter__packed0.xy);
    r0.zw = min(CBFilter__packed0.zw, r1.xy);
    r1 = tex2D(SSFilter__tBaseMap, r0.zw);
    r1.xyz = r1.xyz * r1.xyz;
    r1 = r1 * fFilterSampleWeights[1].xxxx;
    r0.x = fFilterSampleOffsets[0] + v0.x;
    r2.xy = max(r0.xy, CBFilter__packed0.xy);
    r0.xy = min(CBFilter__packed0.zw, r2.xy);
    r0 = tex2D(SSFilter__tBaseMap, r0.xy);
    r0.xyz = r0.xyz * r0.xyz;
    r0 = r0 * fFilterSampleWeights[0].xxxx + r1;
    r1.x = fFilterSampleOffsets[2] + v0.x;
    r1.yw = v0.yy;
    r2.xy = max(r1.xy, CBFilter__packed0.xy);
    r1.xy = min(CBFilter__packed0.zw, r2.xy);
    r2 = tex2D(SSFilter__tBaseMap, r1.xy);
    r2.xyz = r2.xyz * r2.xyz;
    r0 = r2 * fFilterSampleWeights[2].xxxx + r0;
    r1.z = fFilterSampleOffsets[3] + v0.x;
    r2.xy = max(r1.zw, CBFilter__packed0.xy);
    r1.xy = min(CBFilter__packed0.zw, r2.xy);
    r1 = tex2D(SSFilter__tBaseMap, r1.xy);
    r1.xyz = r1.xyz * r1.xyz;
    r0 = r1 * fFilterSampleWeights[3].xxxx + r0;
    r1.x = fFilterSampleOffsets[4] + v0.x;
    r1.y = v0.y;
    r2.xy = max(r1.xy, CBFilter__packed0.xy);
    r1.xy = min(CBFilter__packed0.zw, r2.xy);
    r1 = tex2D(SSFilter__tBaseMap, r1.xy);
    r1.xyz = r1.xyz * r1.xyz;
    r0 = r1 * fFilterSampleWeights[4].xxxx + r0;
    oC0.xy = sqrt(r0.xy);
    r0.x = rsqrt(r0.z);
    oC0.w = r0.w;
    oC0.z = 1.0 / r0.x;
}

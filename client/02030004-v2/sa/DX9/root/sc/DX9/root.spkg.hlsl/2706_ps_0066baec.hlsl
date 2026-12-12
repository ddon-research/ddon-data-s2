sampler2D SSVariance__tBaseMap : register(s0);
float fFilterSampleOffsets[11] : register(c1);
float fFilterSampleWeights[11] : register(c4);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0.z = fFilterSampleOffsets[1] + v0.x;
    r0.yw = v0.yy;
    r1 = tex2D(SSVariance__tBaseMap, r0.zw);
    r0.zw = r1.xy * fFilterSampleWeights[1].xx;
    r0.x = fFilterSampleOffsets[0] + v0.x;
    r1 = tex2D(SSVariance__tBaseMap, r0.xy);
    r0.xy = r1.xy * fFilterSampleWeights[0].xx + r0.zw;
    r1.x = fFilterSampleOffsets[2] + v0.x;
    r1.y = v0.y;
    r1 = tex2D(SSVariance__tBaseMap, r1.xy);
    oC0.xy = r1.xy * fFilterSampleWeights[2].xx + r0.xy;
    oC0.zw = float2(0.0, 1.0);
}

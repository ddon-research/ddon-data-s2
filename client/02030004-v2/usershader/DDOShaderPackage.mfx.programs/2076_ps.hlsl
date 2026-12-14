float4 __reserved0 : register(c0);
float4 CBBloomFilter__packed0;
sampler2D SSPoint__tBaseMap;

float4 __impl_PS_BloomExtractionCTR(float4 svposition, float2 texcoord)
{
    float3 rgb = tex2D(SSPoint__tBaseMap, texcoord).xyz * 0.5;
    float r = saturate(rgb.x - CBBloomFilter__packed0.w) * 2.0;
    float g = saturate(rgb.y - CBBloomFilter__packed0.w) * 2.0;
    float b = saturate(rgb.z - CBBloomFilter__packed0.w) * 2.0;
    float y = saturate((r + g + b) * 2.0);
    rgb *= y;
    return float4(rgb, 1);
}

float4 PS_BloomExtractionCTR(float2 __vpos_svposition : VPOS, float2 texcoord : TEXCOORD) : COLOR
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_BloomExtractionCTR(svposition, texcoord);
}

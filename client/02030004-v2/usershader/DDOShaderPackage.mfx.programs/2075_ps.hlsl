float4 __reserved0 : register(c0);
float4 CBHDRFactor__packed0;
float4 CBBloomFilter__packed0;
sampler2D SSPoint__tBaseMap;

float4 __impl_PS_BloomExtraction(float4 svposition, float2 texcoord)
{
    float3 rgb = tex2D(SSPoint__tBaseMap, texcoord).xyz * CBHDRFactor__packed0.z;
    float y = max(max(rgb.x, rgb.y), rgb.z);
    float ty = y - CBBloomFilter__packed0.w;
    rgb *= max(ty, 0) / (y * max(ty, 1));
    return float4(rgb, 1);
}

float4 PS_BloomExtraction(float2 __vpos_svposition : VPOS, float2 texcoord : TEXCOORD) : COLOR
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_BloomExtraction(svposition, texcoord);
}

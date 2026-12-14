float4 __reserved0 : register(c0);
sampler2D SSLinear__tBaseMap;

float4 __impl_PS_BloomDownSample4(float4 svposition, float2 texcoord)
{
    return tex2D(SSLinear__tBaseMap, texcoord);
}

float4 PS_BloomDownSample4(float2 __vpos_svposition : VPOS, float2 texcoord : TEXCOORD) : COLOR
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_BloomDownSample4(svposition, texcoord);
}

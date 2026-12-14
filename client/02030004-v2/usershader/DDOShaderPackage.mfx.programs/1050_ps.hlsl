float4 __reserved0 : register(c0);
sampler2D SSSystemCopy__tBaseMap;

float4 FSystemCopy(float2 texcoord)
{
    float4 c = tex2D(SSSystemCopy__tBaseMap, texcoord);
    return c;
}

float4 __impl_PS_SystemCopy(float4 svposition, float2 texcoord)
{
    return FSystemCopy(texcoord);
}

float4 PS_SystemCopy(float2 __vpos_svposition : VPOS, float2 texcoord : TEXCOORD) : COLOR
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_SystemCopy(svposition, texcoord);
}

float4 __reserved0 : register(c0);
float fMipLevel;
float fTextureBlendFactor;
sampler2D SSLinearMipPoint__tTextureBlendSource0;
sampler2D SSLinearMipPoint__tTextureBlendSource1;

float4 __impl_PS_TextureBlend(float4 svposition, float2 texcoord)
{
    float4 col0 = tex2Dlod(SSLinearMipPoint__tTextureBlendSource0, float4(texcoord, 0, fMipLevel));
    float4 col1 = tex2Dlod(SSLinearMipPoint__tTextureBlendSource1, float4(texcoord, 0, fMipLevel));
    return lerp(col0, col1, fTextureBlendFactor);
}

float4 PS_TextureBlend(float2 __vpos_svposition : VPOS, float2 texcoord : TEXCOORD) : COLOR
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_TextureBlend(svposition, texcoord);
}

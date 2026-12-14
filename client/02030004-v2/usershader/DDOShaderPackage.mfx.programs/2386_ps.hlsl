float4 __reserved0 : register(c0);
float fMipLevel;
float fTextureBlendFactor;
samplerCUBE SSLinearMipPoint__tTextureBlendSourceCube0;
samplerCUBE SSLinearMipPoint__tTextureBlendSourceCube1;

float4 __impl_PS_TextureBlendCube(float4 svposition, float3 view)
{
    float4 col0 = texCUBElod(SSLinearMipPoint__tTextureBlendSourceCube0, float4(view, fMipLevel));
    float4 col1 = texCUBElod(SSLinearMipPoint__tTextureBlendSourceCube1, float4(view, fMipLevel));
    return lerp(col0, col1, fTextureBlendFactor);
}

float4 PS_TextureBlendCube(float2 __vpos_svposition : VPOS, float3 view : TEXCOORD) : COLOR
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_TextureBlendCube(svposition, view);
}

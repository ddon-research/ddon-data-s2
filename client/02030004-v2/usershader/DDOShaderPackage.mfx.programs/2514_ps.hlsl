float4 __reserved0 : register(c0);
sampler2D SSGrass__tGrassAlbedoMap;

float4 __impl_PS_GrassDummy(float4 position, float4 color, float2 uv_basemap = float2(0.0, 0.0))
{
    float4 diffuse = tex2D(SSGrass__tGrassAlbedoMap, uv_basemap.xy) * color;
    clip(diffuse.w - 0.5);
    return diffuse;
}

float4 PS_GrassDummy(float2 __vpos_position : VPOS, float4 color : TEXCOORD, float2 uv_basemap : TEXCOORD1 = float2(0.0, 0.0)) : COLOR
{
    float4 position = float4(__vpos_position, 0.0, 1.0);
    return __impl_PS_GrassDummy(position, color, uv_basemap);
}

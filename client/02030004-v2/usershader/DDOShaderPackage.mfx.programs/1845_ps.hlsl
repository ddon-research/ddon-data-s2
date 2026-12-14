float4 __reserved0 : register(c0);
float4 CBScreen__packed1;
sampler2D SSClampLinear__tIndirectLighting;

float4 FDeferredLightingEncodeOutput(float4 Output)
{
    return Output;
}

float4 __impl_PS_DeferredLighting_BilinearUpsampling(float4 position, float4 sposition)
{
    float3 svpos = position.xyz;
    float2 suv = svpos.xy * CBScreen__packed1.zw.xy;
    float3 samp = tex2D(SSClampLinear__tIndirectLighting, suv.xy).xyz;
    return FDeferredLightingEncodeOutput(float4(samp, 0.0));
}

float4 PS_DeferredLighting_BilinearUpsampling(float2 __vpos_position : VPOS, float4 sposition : TEXCOORD) : COLOR
{
    float4 position = float4(__vpos_position, 0.0, 1.0);
    return __impl_PS_DeferredLighting_BilinearUpsampling(position, sposition);
}

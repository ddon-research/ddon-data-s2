float4 __reserved0 : register(c0);
float4 fTattooBlendFactor;
float4 CBViewProjection__packed5;
sampler2D SSLinear__tBaseMap;

float4 FTattooOutput(float4 col)
{
    return col * fTattooBlendFactor;
}

float4 __impl_PS_Tattoo(float4 position, float3 wnormal, float4 pcoord = float4(0.0, 0.0, 0.0, 1.0))
{
    clip(dot(normalize(wnormal), -CBViewProjection__packed5.xyz).xxxx);
    float3 tpos = pcoord.xyz / pcoord.w;
    clip(tpos.xyzz);
    clip(1.0 - tpos.xyzz);
    return FTattooOutput(tex2D(SSLinear__tBaseMap, tpos.xy));
}

float4 PS_Tattoo(float2 __vpos_position : VPOS, float3 wnormal : TEXCOORD, float4 pcoord : TEXCOORD1 = float4(0.0, 0.0, 0.0, 1.0)) : COLOR
{
    float4 position = float4(__vpos_position, 0.0, 1.0);
    return __impl_PS_Tattoo(position, wnormal, pcoord);
}

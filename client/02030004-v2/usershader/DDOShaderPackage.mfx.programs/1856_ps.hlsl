float4 __reserved0 : register(c0);
float3 fAdhesionTangent;
float3 fAdhesionBinormal;
float4 CBAdhesion__packed8;
sampler2D SSAlbedoMap__tAlbedoMap;

void FAlphaTest(inout float alpha)
{
}

float4 __impl_PS_Adhesion(float4 position, float3 wposition = float3(0.0, 0.0, 0.0), float3 normal = float3(0.0, 0.0, 1.0), float direction = 0.0, float4 texcoord = float4(0.0, 0.0, 0.0, 1.0))
{
    float3 tex = texcoord.xyz / texcoord.w;
    clip(tex);
    clip(1.0 - tex);
    tex.xy = tex.xy * CBAdhesion__packed8.xy + CBAdhesion__packed8.zw;
    float4 albedo = tex2D(SSAlbedoMap__tAlbedoMap, tex.xy);
    FAlphaTest(albedo.w);
    float3 wn = normalize(normal);
    float3 wt;
    if (dot(fAdhesionBinormal, wn) < 0.1)
    {
        wt = normalize(cross(cross(fAdhesionTangent, wn), wn));
    }
    else
    {
        wt = normalize(cross(fAdhesionBinormal, wn));
    }
    float3 wb = cross(wn, wt);
    return 1;
}

float4 PS_Adhesion(float2 __vpos_position : VPOS, float3 wposition : TEXCOORD = float3(0.0, 0.0, 0.0), float3 normal : TEXCOORD1 = float3(0.0, 0.0, 1.0), float direction : TEXCOORD2 = 0.0, float4 texcoord : TEXCOORD3 = float4(0.0, 0.0, 0.0, 1.0)) : COLOR
{
    float4 position = float4(__vpos_position, 0.0, 1.0);
    return __impl_PS_Adhesion(position, wposition, normal, direction, texcoord);
}

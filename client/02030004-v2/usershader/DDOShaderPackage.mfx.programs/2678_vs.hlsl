float4 __reserved0 : register(c0);
struct OCCLUSION_QUERY_VS_OUTPUT
{
    float4 position : POSITION;
};
float4x4 fViewProj;
float3x4 fWorld;

float4 FViewProj(float3 wposition, float2 uv_unique = float2(0.0, 0.0))
{
    return mul(float4(wposition, 1), fViewProj);
}

OCCLUSION_QUERY_VS_OUTPUT VS_OcclusinQuery_Basic(float3 position : POSITION)
{
    OCCLUSION_QUERY_VS_OUTPUT O = (OCCLUSION_QUERY_VS_OUTPUT)0;
    float3 wpos = mul(fWorld, float4(position, 1));
    O.position = FViewProj(wpos);
    return O;
}


float4 __reserved0 : register(c0);
float4 CBWaterShadow__packed0;
float fWaterShadowMapScale;
sampler2D SSPoint__tWaterDepthMap;

float4 __impl_PS_WaterShadowMap(float4 svposition, float4 vposition)
{
    float3 pos = vposition.xyz / vposition.w;
    pos.x = pos.x * 0.5 + 0.5;
    pos.y = -pos.y * 0.5 + 0.5;
    float it = 0;
    clip(pos.xyzz);
    clip(float4(1, 1, 1, 1) - pos.xyzz);
    pos.y = pos.y * fWaterShadowMapScale + CBWaterShadow__packed0.w;
    float depth = tex2D(SSPoint__tWaterDepthMap, pos.xy).x;
    if (depth < pos.z)
    {
        it = 1;
    }
    return it.xxxx;
}

float4 PS_WaterShadowMap(float2 __vpos_svposition : VPOS, float4 vposition : TEXCOORD) : COLOR
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_WaterShadowMap(svposition, vposition);
}

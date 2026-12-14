float4 __reserved0 : register(c0);
float fMipLevel;
sampler2D SSLinearMipPoint__tBackParaboloidMap;
sampler2D SSLinearMipPoint__tFrontParaboloidMap;

float4 __impl_PS_DualParaboloid(float4 svposition, float3 view)
{
    float3 n = normalize(view);
    float4 col;
    if (n.z < 0)
    {
        float l = 0.5 / (1.0 - n.z);
        float2 tex = 0.5 - n.xy * l;
        col = tex2Dlod(SSLinearMipPoint__tBackParaboloidMap, float4(tex, 0, fMipLevel));
    }
    else
    {
        float l = 0.5 / (1.0 + n.z);
        float2 tex = 0.5 + n.xy * float2(+l, -l);
        col = tex2Dlod(SSLinearMipPoint__tFrontParaboloidMap, float4(tex, 0, fMipLevel));
    }
    return col;
}

float4 PS_DualParaboloid(float2 __vpos_svposition : VPOS, float3 view : TEXCOORD) : COLOR
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_DualParaboloid(svposition, view);
}

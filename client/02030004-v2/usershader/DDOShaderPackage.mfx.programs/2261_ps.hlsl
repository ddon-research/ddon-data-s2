float4 __reserved0 : register(c0);
struct FOG_OUT
{
    float3 addfactor;
    float3 mulfactor;
    float effect;
};
sampler2D SSWrapLinear__tBaseMap;

float4 FPrimitiveCloudColor(float4 tex_color, float3 amb, float3 dir)
{
    return tex_color;
}

float4 FPrimitiveCalcFogPS(float4 color, FOG_OUT fog)
{
    return color;
}

float4 __impl_PS_CloudPrimitive(float4 position, float4 color, float2 tex_coord, float3 cac, float3 cdc, FOG_OUT fog_out)
{
    float4 f_color = color;
    float2 uv = tex_coord;
    float4 f_tex = tex2D(SSWrapLinear__tBaseMap, uv);
    float4 base_color;
    base_color = f_color * f_tex;
    base_color = FPrimitiveCloudColor(base_color, cac, cdc);
    base_color = FPrimitiveCalcFogPS(base_color, fog_out);
    return base_color;
}

float4 PS_CloudPrimitive(float2 __vpos_position : VPOS, float4 color : COLOR, float2 tex_coord : TEXCOORD, float3 cac : TEXCOORD1, float3 cdc : TEXCOORD2, FOG_OUT fog_out : TEXCOORD3) : COLOR
{
    float4 position = float4(__vpos_position, 0.0, 1.0);
    return __impl_PS_CloudPrimitive(position, color, tex_coord, cac, cdc, fog_out);
}

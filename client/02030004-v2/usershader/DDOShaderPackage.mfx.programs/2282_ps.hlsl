float4 __reserved0 : register(c0);
struct PRIM_EYE_OUT
{
    float3 e_vector;
    float3 direction;
    float distance;
};
float4 CBScreen__packed1;

float2 FPrimitiveUVClamp(float2 uv)
{
    return uv;
}

float FPrimitivePSOcclusion(float alpha, float2 ouv, float2 ouvx, float2 ouvy, float2 od, float oz)
{
    return alpha;
}

float4 FPrimitiveSample(float2 uv, float2 dx, float2 dy)
{
    return float4(0.0, 0.0, 0.0, 0.0);
}

float FPrimitiveSampleAlphaMap(float alpha, float2 uv, float2 dx, float2 dy)
{
    return alpha;
}

float4 FPrimitiveSceneSampler(float4 color, float4 tex, float intensity, float2 ddxy, float3 zz)
{
    return tex;
}

float4 FPrimitiveColTexInfluenceDefault(float4 color, float4 tex)
{
    return color * tex;
}

float4 FPrimitiveMaskMap(float2 uv, float2 dx, float2 dy)
{
    return float4(1.0, 1.0, 1.0, 1.0);
}

float3 FPrimitiveCalcNormalMap(float3 normal, float3 tangent, float3 binormal, float2 uv, float2 dx, float2 dy)
{
    return float3(0.0, 0.0, 0.0);
}

float4 FPrimitiveCalcSpecular(float4 color, PRIM_EYE_OUT eye, float3 normal, float4 mask_map, float fresnel)
{
    return color;
}

float3 FPrimitiveToneMap(float3 color)
{
    return color;
}

float4 FPrimitiveLevelCorrection(float4 color)
{
    return color;
}

float4 FPrimitiveAlphaToColor(float4 col)
{
    return col;
}

void FAlphaTest(inout float alpha)
{
}

float4 __impl_PS_Primitive2D(float4 position, float4 color, float2 tex_coord, float intensity, float fresnel, float3 tangent, float3 binormal, float3 normal, float3 w_pos, float3 s_pos, float2 ouv, float2 ouvx, float2 ouvy, float2 od, float oz, float3 shade_pos)
{
    PRIM_EYE_OUT eye = (PRIM_EYE_OUT)0;
    float2 ddxy = position.xy * CBScreen__packed1.zw;
    float4 f_color = color;
    float2 uv = tex_coord;
    float4 f_tex = float4(0.0, 0.0, 0.0, 0.0);
    float4 base_color = float4(0.0, 0.0, 0.0, 0.0);
    float4 mask_map = float4(1.0, 1.0, 1.0, 1.0);
    float3 w_normal = float3(0.0, 0.0, 0.0);
    eye.e_vector = float3(0.0, 0.0, 0.0);
    eye.direction = float3(0.0, 0.0, -1.0);
    eye.distance = 1.0;
    uv = FPrimitiveUVClamp(uv);
    float2 dx = ddx(uv);
    float2 dy = ddy(uv);
    f_color.w = FPrimitivePSOcclusion(color.w, ouv, ouvx, ouvy, od, oz);
    f_tex = FPrimitiveSample(uv, dx, dy);
    f_tex.w = FPrimitiveSampleAlphaMap(f_tex.w, uv, dx, dy);
    f_tex = FPrimitiveSceneSampler(color, f_tex, intensity, ddxy, w_pos);
    base_color = FPrimitiveColTexInfluenceDefault(f_color, f_tex);
    mask_map = FPrimitiveMaskMap(uv, dx, dy);
    w_normal = FPrimitiveCalcNormalMap(normal, tangent, binormal, uv, dx, dy);
    base_color = FPrimitiveCalcSpecular(base_color, eye, w_normal, mask_map, intensity);
    base_color.xyz = FPrimitiveToneMap(base_color.xyz);
    base_color = FPrimitiveLevelCorrection(base_color);
    base_color = FPrimitiveAlphaToColor(base_color);
    FAlphaTest(base_color.w);
    return base_color;
}

float4 PS_Primitive2D(float2 __vpos_position : VPOS, float4 color : COLOR, float2 tex_coord : TEXCOORD, float intensity : TEXCOORD1, float fresnel : TEXCOORD2, float3 tangent : TEXCOORD3, float3 binormal : TEXCOORD4, float3 normal : TEXCOORD5, float3 w_pos : TEXCOORD6, float3 s_pos : TEXCOORD7, float2 ouv : TEXCOORD8, float2 ouvx : TEXCOORD9, float2 ouvy : COLOR1, float2 od : TEXCOORD10, float oz : TEXCOORD11, float3 shade_pos : TEXCOORD12) : COLOR
{
    float4 position = float4(__vpos_position, 0.0, 1.0);
    return __impl_PS_Primitive2D(position, color, tex_coord, intensity, fresnel, tangent, binormal, normal, w_pos, s_pos, ouv, ouvx, ouvy, od, oz, shade_pos);
}

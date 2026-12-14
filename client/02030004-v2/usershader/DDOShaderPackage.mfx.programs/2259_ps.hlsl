float4 __reserved0 : register(c0);
struct FOG_OUT
{
    float3 addfactor;
    float3 mulfactor;
    float effect;
};
struct PRIM_EYE_OUT
{
    float3 e_vector;
    float3 direction;
    float distance;
};
float4 CBScreen__packed1;

void FDepthTest(float4 svposition)
{
}

void FPrimitiveDepthComparison(float2 ddxy, float3 w_pos)
{
}

PRIM_EYE_OUT FPrimitiveCalcEye(float3 w_pos)
{
    PRIM_EYE_OUT O = (PRIM_EYE_OUT)0;
    return O;
}

float2 FPrimitiveUVClamp(float2 uv)
{
    return uv;
}

float FPrimitivePSOcclusion(float alpha, float2 ouv, float2 ouvx, float2 ouvy, float2 od, float oz)
{
    return alpha;
}

float2 FPrimitiveParallax(PRIM_EYE_OUT eye, float3 normal, float3 tangent, float3 binormal, float parallax_scale, float2 uv, inout float2 idx, inout float2 idy)
{
    return uv;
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

float4 FPrimitiveColTexInfluence(float4 color, float4 tex)
{
    return float4(tex.xyz, 1.0);
}

float4 FPrimitiveMaskMap(float2 uv, float2 dx, float2 dy)
{
    return float4(1.0, 1.0, 1.0, 1.0);
}

float3 FPrimitiveCalcNormalMap(float3 normal, float3 tangent, float3 binormal, float2 uv, float2 dx, float2 dy)
{
    return float3(0.0, 0.0, 0.0);
}

float3 FPrimitiveCalcDiffuse(float3 normal, float3 color)
{
    return color;
}

float FPrimitiveCalcVolumeBlendPS(float bm_alpha, float c_alpha, float2 ddxy, float3 s_pos, float depth_vol)
{
    return bm_alpha;
}

float4 FPrimitiveCalcSpecular(float4 color, PRIM_EYE_OUT eye, float3 normal, float4 mask_map, float fresnel)
{
    return color;
}

float3 FPrimitiveCalcShade(float3 color, float3 w_pos)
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

float4 FPrimitiveCalcFogPS(float4 color, FOG_OUT fog)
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

float4 __impl_PS_Primitive(float4 position, float4 color, float2 tex_coord, float intensity, float fresnel, float depth_vol, float3 tangent, float3 binormal, float3 normal, float3 w_pos, float3 s_pos, float parallax_scale, float2 ouv, float2 ouvx, float2 ouvy, float2 od, float oz, FOG_OUT fog_out)
{
    FDepthTest(position);
    float2 ddxy = position.xy * CBScreen__packed1.zw;
    FPrimitiveDepthComparison(ddxy, w_pos);
    float4 f_color = color;
    float2 uv = tex_coord;
    float4 f_tex = float4(0.0, 0.0, 0.0, 0.0);
    float4 base_color = float4(0.0, 0.0, 0.0, 0.0);
    float4 mask_map = float4(1.0, 1.0, 1.0, 1.0);
    float3 w_normal = float3(0.0, 0.0, 0.0);
    PRIM_EYE_OUT eye = FPrimitiveCalcEye(w_pos);
    uv = FPrimitiveUVClamp(uv);
    float2 dx = ddx(uv);
    float2 dy = ddy(uv);
    f_color.w = FPrimitivePSOcclusion(color.w, ouv, ouvx, ouvy, od, oz);
    uv = FPrimitiveParallax(eye, normal, tangent, binormal, parallax_scale, uv, dx, dy);
    f_tex = FPrimitiveSample(uv, dx, dy);
    f_tex.w = FPrimitiveSampleAlphaMap(f_tex.w, uv, dx, dy);
    f_tex = FPrimitiveSceneSampler(color, f_tex, intensity, ddxy, w_pos);
    base_color = FPrimitiveColTexInfluence(f_color, f_tex);
    mask_map = FPrimitiveMaskMap(uv, dx, dy);
    w_normal = FPrimitiveCalcNormalMap(normal, tangent, binormal, uv, dx, dy);
    base_color.xyz = FPrimitiveCalcDiffuse(w_normal, base_color.xyz);
    base_color.w = FPrimitiveCalcVolumeBlendPS(base_color.w, f_color.w, ddxy, s_pos, depth_vol);
    base_color = FPrimitiveCalcSpecular(base_color, eye, w_normal, mask_map, fresnel);
    base_color.xyz = FPrimitiveCalcShade(base_color.xyz, w_pos);
    base_color.xyz = FPrimitiveToneMap(base_color.xyz);
    base_color = FPrimitiveLevelCorrection(base_color);
    base_color = FPrimitiveCalcFogPS(base_color, fog_out);
    base_color = FPrimitiveAlphaToColor(base_color);
    FAlphaTest(base_color.w);
    return base_color;
}

float4 PS_Primitive(float2 __vpos_position : VPOS, float4 color : COLOR, float2 tex_coord : TEXCOORD, float intensity : TEXCOORD1, float fresnel : TEXCOORD2, float depth_vol : TEXCOORD3, float3 tangent : TEXCOORD4, float3 binormal : TEXCOORD5, float3 normal : TEXCOORD6, float3 w_pos : TEXCOORD7, float3 s_pos : TEXCOORD8, float parallax_scale : TEXCOORD9, float2 ouv : COLOR1, float2 ouvx : TEXCOORD10, float2 ouvy : TEXCOORD11, float2 od : TEXCOORD12, float oz : TEXCOORD13, FOG_OUT fog_out : TEXCOORD14) : COLOR
{
    float4 position = float4(__vpos_position, 0.0, 1.0);
    return __impl_PS_Primitive(position, color, tex_coord, intensity, fresnel, depth_vol, tangent, binormal, normal, w_pos, s_pos, parallax_scale, ouv, ouvx, ouvy, od, oz, fog_out);
}

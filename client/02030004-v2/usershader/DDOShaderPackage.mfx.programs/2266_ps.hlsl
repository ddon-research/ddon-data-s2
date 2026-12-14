float4 __reserved0 : register(c0);
struct FOG_OUT
{
    float3 addfactor;
    float3 mulfactor;
    float effect;
};
struct PRIMITIVE_DS_OUTPUT
{
    float4 position;
    float3 w_pos : TEXCOORD;
    float4 color : COLOR;
    float2 tex_coord : TEXCOORD1;
    float3 normal : TEXCOORD2;
    float3 tangent : TEXCOORD3;
    float3 binormal : TEXCOORD4;
    float3 s_pos : TEXCOORD5;
    float depth_vol : TEXCOORD6;
    float intensity : TEXCOORD7;
    float fresnel : TEXCOORD8;
    FOG_OUT fog : TEXCOORD10;
};
struct PRIM_EYE_OUT
{
    float3 e_vector;
    float3 direction;
    float distance;
};
float4 CBScreen__packed1;

PRIM_EYE_OUT FPrimitiveCalcEye(float3 w_pos)
{
    PRIM_EYE_OUT O = (PRIM_EYE_OUT)0;
    return O;
}

float2 FPrimitiveUVClamp(float2 uv)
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

float3 FPrimitiveCalcDiffuse(float3 normal, float3 color)
{
    return color;
}

float FPrimitiveCalcVolumeBlendPS(float bm_alpha, float c_alpha, float2 ddxy, float3 s_pos, float depth_vol)
{
    return bm_alpha;
}

float3 FPrimitiveToneMap(float3 color)
{
    return color;
}

float4 FPrimitiveCalcSpecular(float4 color, PRIM_EYE_OUT eye, float3 normal, float4 mask_map, float fresnel)
{
    return color;
}

float3 FPrimitiveCalcShade(float3 color, float3 w_pos)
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

float4 __impl_PS_PrimitiveTessellate(PRIMITIVE_DS_OUTPUT I)
{
    float2 ddxy = I.position.xy * CBScreen__packed1.zw;
    float4 f_color = I.color;
    float2 uv = I.tex_coord;
    float4 f_tex = float4(0.0, 0.0, 0.0, 0.0);
    float4 base_color = float4(0.0, 0.0, 0.0, 0.0);
    float4 mask_map = float4(1.0, 1.0, 1.0, 1.0);
    PRIM_EYE_OUT eye = FPrimitiveCalcEye(I.w_pos);
    uv = FPrimitiveUVClamp(uv);
    float2 dx = ddx(uv);
    float2 dy = ddy(uv);
    f_tex = FPrimitiveSample(uv, dx, dy);
    f_tex.w = FPrimitiveSampleAlphaMap(f_tex.w, uv, dx, dy);
    f_tex = FPrimitiveSceneSampler(f_color, f_tex, I.intensity, ddxy, I.w_pos);
    base_color = FPrimitiveColTexInfluenceDefault(f_color, f_tex);
    mask_map = FPrimitiveMaskMap(uv, dx, dy);
    float3 w_normal = FPrimitiveCalcNormalMap(I.normal, I.tangent, I.binormal, uv, dx, dy);
    base_color.xyz = FPrimitiveCalcDiffuse(w_normal, base_color.xyz);
    base_color.w = FPrimitiveCalcVolumeBlendPS(base_color.w, f_color.w, ddxy, I.s_pos, I.depth_vol);
    base_color.xyz = FPrimitiveToneMap(base_color.xyz);
    base_color = FPrimitiveCalcSpecular(base_color, eye, w_normal, mask_map, I.fresnel);
    base_color.xyz = FPrimitiveCalcShade(base_color.xyz, I.w_pos);
    base_color.xyz = FPrimitiveToneMap(base_color.xyz);
    base_color = FPrimitiveLevelCorrection(base_color);
    base_color = FPrimitiveCalcFogPS(base_color, I.fog);
    base_color = FPrimitiveAlphaToColor(base_color);
    return base_color;
}

struct __VPOS_PRIMITIVE_DS_OUTPUT
{
    float2 position : VPOS;
    float3 w_pos : TEXCOORD;
    float4 color : COLOR;
    float2 tex_coord : TEXCOORD1;
    float3 normal : TEXCOORD2;
    float3 tangent : TEXCOORD3;
    float3 binormal : TEXCOORD4;
    float3 s_pos : TEXCOORD5;
    float depth_vol : TEXCOORD6;
    float intensity : TEXCOORD7;
    float fresnel : TEXCOORD8;
    FOG_OUT fog : TEXCOORD10;
};
float4 PS_PrimitiveTessellate(__VPOS_PRIMITIVE_DS_OUTPUT __in_I) : COLOR
{
    PRIMITIVE_DS_OUTPUT I = (PRIMITIVE_DS_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.w_pos = __in_I.w_pos;
    I.color = __in_I.color;
    I.tex_coord = __in_I.tex_coord;
    I.normal = __in_I.normal;
    I.tangent = __in_I.tangent;
    I.binormal = __in_I.binormal;
    I.s_pos = __in_I.s_pos;
    I.depth_vol = __in_I.depth_vol;
    I.intensity = __in_I.intensity;
    I.fresnel = __in_I.fresnel;
    I.fog = __in_I.fog;
    return __impl_PS_PrimitiveTessellate(I);
}

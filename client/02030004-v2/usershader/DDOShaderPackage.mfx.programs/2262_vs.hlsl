float4 __reserved0 : register(c0);
struct PRIMITIVE_VS_INPUT
{
    float3 position : POSITION;
    float4 color : COLOR;
    float2 tex_coord : TEXCOORD;
    float zoffset : TEXCOORD1;
    float intensity : TEXCOORD2;
    float spr_scale : TEXCOORD3;
    float spr_rot : TEXCOORD4;
    float spr_w : TEXCOORD5;
    float spr_h : TEXCOORD6;
    float spr_ratio : TEXCOORD7;
    float spr_volume : TEXCOORD8;
    float nt_rot : TEXCOORD9;
    float2 nt_size : TEXCOORD10;
    float nt_volume : TEXCOORD11;
    float pln_w : TEXCOORD12;
    float3 pln_tangent : TEXCOORD13;
    float pln_volume : TEXCOORD14;
    float3 ply_normal : TEXCOORD15;
    float ply_binormal : COLOR1;
    float3 ply_tangent : COLOR2;
    float ply_volume : COLOR3;
    float prim_rot : COLOR4;
    float prim_vol : COLOR5;
    float prim_prscale : COLOR6;
    float cloud_aspect : COLOR7;
    float cloud_alpha : COLOR8;
    float cloud_size : COLOR9;
    float cloud_scale : COLOR10;
    float3 cloud_pos : COLOR11;
};
struct PRIMITIVE_HS_INPUT
{
    float3 position : Position;
    float4 color : Color;
    float2 tex_coord : TexCoord;
    float3 normal : Normal;
    float3 tangent : Tangent;
    float3 binormal : Binormal;
    float depth_vol : DepthVol;
    float intensity : Intensity;
    float fresnel : Fresnel;
};
struct PRIM_NTB_OUT
{
    float3 normal;
    float3 tangent;
    float3 binormal;
};
float4 CBViewProjection__packed4;

float3 FPrimitiveCalcPos(PRIMITIVE_VS_INPUT I)
{
    return I.position;
}

float3 FPrimitiveCalcPosVolumeBlendDepthVolume(float vol, float3 pos)
{
    return pos;
}

float FPrimitiveCalcDepthBlend(float3 pos, float alpha)
{
    return alpha;
}

float3 FPrimitiveCalcColorInt(PRIMITIVE_VS_INPUT I, float3 color)
{
    return color;
}

float2 FPrimitiveCalcTexCoord(float2 itc)
{
    return itc / 4096.0;
}

PRIM_NTB_OUT FPrimitiveCalcNTB(PRIMITIVE_VS_INPUT I)
{
    PRIM_NTB_OUT O = (PRIM_NTB_OUT)0;
    O.normal = float3(0.0, 0.0, 1.0);
    O.tangent = float3(1.0, 0.0, 0.0);
    O.binormal = float3(0.0, 1.0, 0.0);
    return O;
}

float FPrimitiveCalcVolumeBlend(float vol)
{
    return 0.0;
}

float FPrimitiveCalcIntensity(PRIMITIVE_VS_INPUT I)
{
    return 0.0;
}

float FPrimitiveCalcFresnel(float3 pos, float3 normal, float3 eye_pos)
{
    return 1.0;
}

PRIMITIVE_HS_INPUT __impl_VS_PrimitiveTessellate(PRIMITIVE_VS_INPUT I)
{
    PRIMITIVE_HS_INPUT O = (PRIMITIVE_HS_INPUT)0;
    O.position = FPrimitiveCalcPos(I);
    O.position = FPrimitiveCalcPosVolumeBlendDepthVolume(I.prim_vol, O.position);
    O.color = I.color;
    O.color.w = FPrimitiveCalcDepthBlend(O.position, O.color.w);
    O.color.xyz = FPrimitiveCalcColorInt(I, O.color.xyz);
    O.tex_coord = FPrimitiveCalcTexCoord(I.tex_coord);
    {
        PRIM_NTB_OUT ntb = FPrimitiveCalcNTB(I);
        O.normal = ntb.normal;
        O.tangent = ntb.tangent;
        O.binormal = ntb.binormal;
    }
    O.depth_vol = FPrimitiveCalcVolumeBlend(I.prim_vol);
    O.intensity = FPrimitiveCalcIntensity(I);
    O.fresnel = FPrimitiveCalcFresnel(O.position, O.normal, CBViewProjection__packed4.xyz);
    return O;
}

struct __OUT_PRIMITIVE_HS_INPUT
{
    float4 position : POSITION;
    float4 color : COLOR;
    float2 tex_coord : TEXCOORD;
    float3 normal : TEXCOORD1;
    float3 tangent : TEXCOORD2;
    float3 binormal : TEXCOORD3;
    float depth_vol : TEXCOORD4;
    float intensity : TEXCOORD5;
    float fresnel : TEXCOORD6;
};
__OUT_PRIMITIVE_HS_INPUT VS_PrimitiveTessellate(PRIMITIVE_VS_INPUT I)
{
    PRIMITIVE_HS_INPUT __o = __impl_VS_PrimitiveTessellate(I);
    __OUT_PRIMITIVE_HS_INPUT __out = (__OUT_PRIMITIVE_HS_INPUT)0;
    __out.position = float4(__o.position, 1.0);
    __out.color = __o.color;
    __out.tex_coord = __o.tex_coord;
    __out.normal = __o.normal;
    __out.tangent = __o.tangent;
    __out.binormal = __o.binormal;
    __out.depth_vol = __o.depth_vol;
    __out.intensity = __o.intensity;
    __out.fresnel = __o.fresnel;
    return __out;
}

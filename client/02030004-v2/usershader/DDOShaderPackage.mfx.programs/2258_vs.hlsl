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
struct FOG_OUT
{
    float3 addfactor;
    float3 mulfactor;
    float effect;
};
struct PRIMITIVE_VS_OUTPUT
{
    float4 position : SV_POSITION;
    float4 color : VertexColor;
    float2 tex_coord : UV_BASEMAP;
    float intensity : Intensity;
    float fresnel : Fresnel;
    float depth_vol : DepthVol;
    float3 tangent : Tangent;
    float3 binormal : Binormal;
    float3 normal : Normal;
    float3 w_pos : WrlPosition;
    float3 s_pos : ScrPosition;
    float parallax_scale : ParaScale;
    float2 ouv : OccUV;
    float2 ouvx : OccUVX;
    float2 ouvy : OccUVY;
    float2 od : OccDist;
    float oz : OccZ;
    float3 cac : CldAmb;
    float3 cdc : CldDir;
    FOG_OUT fog : Fog;
};
struct PRIM_FOG_OUT
{
    float4 color;
    FOG_OUT fog;
};
struct PRIM_NTB_OUT
{
    float3 normal;
    float3 tangent;
    float3 binormal;
};
float4x4 fViewProj;
float4 CBViewProjection__packed4;
float4x4 fViewI;
float4x4 fProj;

float FPrimitiveOcclusionFactor(inout float2 ouv, inout float2 ouvx, inout float2 ouvy, inout float2 od, inout float oz)
{
    return 1.0;
}

float3 FPrimitiveCalcPos(PRIMITIVE_VS_INPUT I)
{
    return I.position;
}

float3 FPrimitiveCalcPosVolumeBlendDepthVolume(float vol, float3 pos)
{
    return pos;
}

float4 FViewProj(float3 wposition, float2 uv_unique = float2(0.0, 0.0))
{
    return mul(float4(wposition, 1), fViewProj);
}

float calcZOffset(float3 pos, float ofs, float pers)
{
    float zofs = (ofs - 32768.0) * -1.0;
    float4 z_dir = float4(pos + fViewI[2].xyz * zofs, 1.0);
    float w = dot(z_dir, float4(fViewProj._m03, fViewProj._m13, fViewProj._m23, fViewProj._m33));
    return dot(z_dir, float4(fViewProj._m02, fViewProj._m12, fViewProj._m22, fViewProj._m32) * pers / w);
}

float calcScreenZtoViewDepth(float pos_z)
{
    return fProj._m32 * (1.0 / (pos_z + fProj._m22));
}

float FPrimitiveCalcDepthBlend(float3 pos, float alpha)
{
    return alpha;
}

float3 FPrimitiveCalcColorInt(PRIMITIVE_VS_INPUT I, float3 color)
{
    return color;
}

PRIM_FOG_OUT FPrimitiveCalcFog(float3 w_pos, float4 color, float4 sv_pos)
{
    PRIM_FOG_OUT O = (PRIM_FOG_OUT)0;
    O.color = color;
    return O;
}

float2 FPrimitiveCalcTexCoord(float2 itc)
{
    return itc / 4096.0;
}

float FPrimitiveCalcVolumeBlend(float vol)
{
    return 0.0;
}

PRIM_NTB_OUT FPrimitiveCalcNTB(PRIMITIVE_VS_INPUT I)
{
    PRIM_NTB_OUT O = (PRIM_NTB_OUT)0;
    O.normal = float3(0.0, 0.0, 1.0);
    O.tangent = float3(1.0, 0.0, 0.0);
    O.binormal = float3(0.0, 1.0, 0.0);
    return O;
}

float FPrimitiveCalcIntensity(PRIMITIVE_VS_INPUT I)
{
    return 0.0;
}

float FPrimitiveCalcFresnel(float3 pos, float3 normal, float3 eye_pos)
{
    return 1.0;
}

float FPrimitiveParallaxScale(PRIMITIVE_VS_INPUT I)
{
    return 0.0;
}

float FPrimitiveVSAlphaClip(float ww, float aa)
{
    return ww;
}

PRIMITIVE_VS_OUTPUT __impl_VS_Primitive(PRIMITIVE_VS_INPUT I)
{
    PRIMITIVE_VS_OUTPUT O = (PRIMITIVE_VS_OUTPUT)0;
    float occ_factor = FPrimitiveOcclusionFactor(O.ouv, O.ouvx, O.ouvy, O.od, O.oz);
    float3 c_pos = FPrimitiveCalcPos(I);
    O.w_pos = c_pos;
    c_pos = FPrimitiveCalcPosVolumeBlendDepthVolume(I.prim_vol, c_pos);
    O.position = FViewProj(c_pos);
    O.position.z = calcZOffset(c_pos, I.zoffset, O.position.w);
    O.s_pos = O.position.xyz;
    O.s_pos.z = calcScreenZtoViewDepth(O.position.z / O.position.w);
    O.color = I.color;
    O.color.w = FPrimitiveCalcDepthBlend(c_pos, O.color.w);
    O.color.xyz = FPrimitiveCalcColorInt(I, O.color.xyz);
    O.color.w *= occ_factor;
    {
        PRIM_FOG_OUT o_fog = FPrimitiveCalcFog(I.position, O.color, O.position);
        O.color = o_fog.color;
        O.fog = o_fog.fog;
    }
    O.tex_coord = FPrimitiveCalcTexCoord(I.tex_coord);
    O.depth_vol = FPrimitiveCalcVolumeBlend(I.prim_vol);
    {
        PRIM_NTB_OUT ntb = FPrimitiveCalcNTB(I);
        O.normal = ntb.normal;
        O.tangent = ntb.tangent;
        O.binormal = ntb.binormal;
    }
    O.intensity = FPrimitiveCalcIntensity(I);
    O.fresnel = FPrimitiveCalcFresnel(c_pos, O.normal, CBViewProjection__packed4.xyz);
    O.parallax_scale = FPrimitiveParallaxScale(I);
    O.position.w = FPrimitiveVSAlphaClip(O.position.w, O.color.w);
    return O;
}

struct __OUT_PRIMITIVE_VS_OUTPUT
{
    float4 __pos : POSITION;
    float4 __tc0 : TEXCOORD;
    float4 __tc1 : TEXCOORD1;
    float4 __tc2 : TEXCOORD2;
    float4 __tc3 : TEXCOORD3;
    float4 __tc4 : TEXCOORD4;
    float4 __tc5 : TEXCOORD5;
    float4 __tc6 : TEXCOORD6;
    float4 __tc7 : TEXCOORD7;
    float4 __tc8 : TEXCOORD8;
    float4 __tc9 : TEXCOORD9;
    float __psize : PSIZE;
};
__OUT_PRIMITIVE_VS_OUTPUT VS_Primitive(PRIMITIVE_VS_INPUT I)
{
    PRIMITIVE_VS_OUTPUT __o = __impl_VS_Primitive(I);
    __OUT_PRIMITIVE_VS_OUTPUT __out = (__OUT_PRIMITIVE_VS_OUTPUT)0;
    __out.__pos = __o.position;
    __out.__tc0 = float4(__o.color.x, __o.color.y, __o.color.z, __o.color.w);
    __out.__tc1 = float4(__o.tex_coord.x, __o.tex_coord.y, __o.intensity, __o.fresnel);
    __out.__tc2 = float4(__o.depth_vol, __o.tangent.x, __o.tangent.y, __o.tangent.z);
    __out.__tc3 = float4(__o.binormal.x, __o.binormal.y, __o.binormal.z, __o.normal.x);
    __out.__tc4 = float4(__o.normal.y, __o.normal.z, __o.w_pos.x, __o.w_pos.y);
    __out.__tc5 = float4(__o.w_pos.z, __o.s_pos.x, __o.s_pos.y, __o.s_pos.z);
    __out.__tc6 = float4(__o.parallax_scale, __o.ouv.x, __o.ouv.y, __o.ouvx.x);
    __out.__tc7 = float4(__o.ouvx.y, __o.ouvy.x, __o.ouvy.y, __o.od.x);
    __out.__tc8 = float4(__o.od.y, __o.oz, __o.fog.addfactor.x, __o.fog.addfactor.y);
    __out.__tc9 = float4(__o.fog.addfactor.z, __o.fog.mulfactor.x, __o.fog.mulfactor.y, __o.fog.mulfactor.z);
    __out.__psize = __o.fog.effect;
    return __out;
}

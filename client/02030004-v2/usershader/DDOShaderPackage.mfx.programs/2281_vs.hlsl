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
struct PRIM_NTB_OUT
{
    float3 normal;
    float3 tangent;
    float3 binormal;
};
float4 fPrimInvViewportSize;

float FPrimitiveOcclusionFactor(inout float2 ouv, inout float2 ouvx, inout float2 ouvy, inout float2 od, inout float oz)
{
    return 1.0;
}

float2 FPrimitive2DVirtualScreen(float2 pos)
{
    const float2 view_offset = float2(-1.0, 1.0);
    float2 vpsz_2 = 2.0 * fPrimInvViewportSize.xy;
    return pos * vpsz_2 + view_offset;
}

float4 FPrimitive2DCalcPos(PRIMITIVE_VS_INPUT I, float occ_scl)
{
    float2 pos = FPrimitive2DVirtualScreen(I.position.xy);
    return float4(pos, I.position.z, 1.0);
}

float calcZOffset2D(float ofs)
{
    return ofs - 32768.0;
}

float3 FPrimitiveCalcColorInt(PRIMITIVE_VS_INPUT I, float3 color)
{
    return color;
}

float3 FPrimitive2DLensFlareIntensity(float3 intensity)
{
    return intensity;
}

half2 FPrimitive2DCalcTexCoord(float2 itc)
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

float FPrimitiveCalcIntensity(PRIMITIVE_VS_INPUT I)
{
    return 0.0;
}

float FPrimitiveCalcFresnel(float3 pos, float3 normal, float3 eye_pos)
{
    return 1.0;
}

float FPrimitiveVSAlphaClip(float ww, float aa)
{
    return ww;
}

PRIMITIVE_VS_OUTPUT __impl_VS_Primitive2D(PRIMITIVE_VS_INPUT I)
{
    PRIMITIVE_VS_OUTPUT O = (PRIMITIVE_VS_OUTPUT)0;
    float occ_factor = FPrimitiveOcclusionFactor(O.ouv, O.ouvx, O.ouvy, O.od, O.oz);
    O.position = FPrimitive2DCalcPos(I, occ_factor);
    O.position.z += calcZOffset2D(I.zoffset);
    O.color = I.color;
    O.color.xyz = FPrimitiveCalcColorInt(I, O.color.xyz);
    O.color.xyz = FPrimitive2DLensFlareIntensity(O.color.xyz);
    O.color.w *= occ_factor;
    O.tex_coord = FPrimitive2DCalcTexCoord(I.tex_coord);
    {
        PRIM_NTB_OUT ntb = FPrimitiveCalcNTB(I);
        O.normal = ntb.normal;
        O.tangent = ntb.tangent;
        O.binormal = ntb.binormal;
    }
    O.intensity = FPrimitiveCalcIntensity(I);
    O.fresnel = FPrimitiveCalcFresnel(I.position, O.normal, float3(0.0, 0.0, -1.0));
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
    float2 __tc6 : TEXCOORD6;
};
__OUT_PRIMITIVE_VS_OUTPUT VS_Primitive2D(PRIMITIVE_VS_INPUT I)
{
    PRIMITIVE_VS_OUTPUT __o = __impl_VS_Primitive2D(I);
    __OUT_PRIMITIVE_VS_OUTPUT __out = (__OUT_PRIMITIVE_VS_OUTPUT)0;
    __out.__pos = __o.position;
    __out.__tc0 = float4(__o.color.x, __o.color.y, __o.color.z, __o.color.w);
    __out.__tc1 = float4(__o.tex_coord.x, __o.tex_coord.y, __o.intensity, __o.fresnel);
    __out.__tc2 = float4(__o.tangent.x, __o.tangent.y, __o.tangent.z, __o.binormal.x);
    __out.__tc3 = float4(__o.binormal.y, __o.binormal.z, __o.normal.x, __o.normal.y);
    __out.__tc4 = float4(__o.normal.z, __o.ouv.x, __o.ouv.y, __o.ouvx.x);
    __out.__tc5 = float4(__o.ouvx.y, __o.ouvy.x, __o.ouvy.y, __o.od.x);
    __out.__tc6 = float2(__o.od.y, __o.oz);
    return __out;
}

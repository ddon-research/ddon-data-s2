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
float4x4 fViewProj;

float3 FPrimitiveCalcPos(PRIMITIVE_VS_INPUT I)
{
    return I.position;
}

float4 FViewProj(float3 wposition, float2 uv_unique = float2(0.0, 0.0))
{
    return mul(float4(wposition, 1), fViewProj);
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

void FPrimitiveCloudEnv(out float3 amb, out float3 dir, float3 pos, float3 cpos)
{
    amb = float3(0.0, 0.0, 0.0);
    dir = float3(0.0, 0.0, 0.0);
}

PRIMITIVE_VS_OUTPUT __impl_VS_CloudPrimitive(PRIMITIVE_VS_INPUT I)
{
    PRIMITIVE_VS_OUTPUT O = (PRIMITIVE_VS_OUTPUT)0;
    float3 c_pos = FPrimitiveCalcPos(I);
    O.w_pos = c_pos;
    O.position = FViewProj(c_pos);
    O.color = float4(1, 1, 1, I.cloud_alpha / 32767.0);
    {
        PRIM_FOG_OUT o_fog = FPrimitiveCalcFog(I.position, O.color, O.position);
        O.color = o_fog.color;
        O.fog = o_fog.fog;
    }
    O.tex_coord = FPrimitiveCalcTexCoord(I.tex_coord);
    float3 amb;
    float3 dir;
    FPrimitiveCloudEnv(amb, dir, I.position, c_pos);
    O.cac = amb;
    O.cdc = dir;
    return O;
}

struct __OUT_PRIMITIVE_VS_OUTPUT
{
    float4 position : POSITION;
    float4 color : COLOR;
    float2 tex_coord : TEXCOORD;
    float3 w_pos : TEXCOORD1;
    float3 cac : TEXCOORD2;
    float3 cdc : TEXCOORD3;
    FOG_OUT fog : TEXCOORD4;
};
__OUT_PRIMITIVE_VS_OUTPUT VS_CloudPrimitive(PRIMITIVE_VS_INPUT I)
{
    PRIMITIVE_VS_OUTPUT __o = __impl_VS_CloudPrimitive(I);
    __OUT_PRIMITIVE_VS_OUTPUT __out = (__OUT_PRIMITIVE_VS_OUTPUT)0;
    __out.position = __o.position;
    __out.color = __o.color;
    __out.tex_coord = __o.tex_coord;
    __out.w_pos = __o.w_pos;
    __out.cac = __o.cac;
    __out.cdc = __o.cdc;
    __out.fog = __o.fog;
    return __out;
}

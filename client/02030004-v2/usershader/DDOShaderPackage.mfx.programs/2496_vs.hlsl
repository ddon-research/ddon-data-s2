float4 __reserved0 : register(c0);
struct FOG_OUT
{
    float3 addfactor;
    float3 mulfactor;
    float effect;
};
struct INSTANCING_INPUT
{
    float3x4 instance_wmat : TEXCOORD11;
    float4 instance_color : TEXCOORD14;
};
struct GRASS_INPUT
{
    float3 position : POSITION;
    float color_blend : TEXCOORD;
    float lightmap : TEXCOORD1;
    float2 cos_sin : TEXCOORD2;
    float vert_no : TEXCOORD3;
    float vno_cb : TEXCOORD4;
    float2 width_height : TEXCOORD5;
    float power : TEXCOORD6;
    float ambient_occlusion : TEXCOORD7;
    float angle : TEXCOORD8;
    float scaling : TEXCOORD9;
    float color_tweak : TEXCOORD10;
};
struct GRASS_OUTPUT
{
    float4 position : SV_POSITION;
    float4 color : GRASS_COLOR;
    float2 uv_basemap : UV_BASEMAP;
    float3 world_position : WORLD_POSITION;
    float3 world_normal : WORLD_NORMAL;
    float3 world_tangent : WORLD_TANGENT;
    float3 world_binormal : WORLD_BINORMAL;
    float2 origin : GRASS_ORIGIN;
    float4 reflection : REFLECTION;
    float3 diffuse : DIFFUSE;
    float3 specular : SPECULAR;
    float ambient_occlusion : AMBIENT_OCCLUSION;
    float color_tweak : COLOR_TWEAK;
    FOG_OUT fog : FOG;
};
float4 CBGrassCommon__packed2;
float4x4 fViewProj;
float4 CBViewProjection__packed4;

float4 FGrassPosition(int vert_no)
{
    return 0;
}

float3 FGrassNormal(int vert_no)
{
    return float3(0, 1, 0);
}

float3 FGrassTangent(int vert_no)
{
    return float3(1, 0, 0);
}

float2 FGrassUV(int vert_no)
{
    return 0;
}

float2 FGrassUVSwitch(float2 uv, float angle)
{
    angle = floor(angle * CBGrassCommon__packed2.y) * CBGrassCommon__packed2.z;
    uv.x = uv.x * CBGrassCommon__packed2.z + angle;
    return uv;
}

FOG_OUT FFogVTF(float3 wposition, float4 svposition)
{
    FOG_OUT O = (FOG_OUT)0;
    O.addfactor = float3(0, 0, 0);
    O.mulfactor = float3(1, 1, 1);
    O.effect = 0;
    return O;
}

GRASS_OUTPUT __impl_VS_GrassLowest(GRASS_INPUT I, INSTANCING_INPUT ISI)
{
    GRASS_OUTPUT O = (GRASS_OUTPUT)0;
    int vert_no = I.vert_no;
    float3 pos = FGrassPosition(vert_no);
    float3 normal = FGrassNormal(vert_no);
    float3 tangent = FGrassTangent(vert_no);
    float3 wpos = float3(ISI.instance_wmat[0].w, ISI.instance_wmat[1].w, ISI.instance_wmat[2].w);
    float2 uv = FGrassUV(vert_no);
    float2 t = mul(float4(wpos - CBViewProjection__packed4.xyz, 0), ISI.instance_wmat).xz;
    float angle = frac(atan2(t.x, t.y) * 0.15915494 + CBGrassCommon__packed2.w + 0.5);
    O.uv_basemap = FGrassUVSwitch(uv, angle);
    wpos += pos;
    O.position = mul(float4(wpos, 1), fViewProj);
    O.color = 1;
    O.diffuse = 1;
    O.specular = 0;
    O.reflection = 1;
    O.world_position = wpos;
    O.world_normal = normal;
    O.world_tangent = tangent;
    O.world_binormal = cross(tangent, normal);
    O.color_tweak = 0;
    O.origin = 0;
    O.fog = FFogVTF(wpos, O.position);
    return O;
}

struct __OUT_GRASS_OUTPUT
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
    float2 __tc9 : TEXCOORD9;
};
__OUT_GRASS_OUTPUT VS_GrassLowest(GRASS_INPUT I, INSTANCING_INPUT ISI)
{
    GRASS_OUTPUT __o = __impl_VS_GrassLowest(I, ISI);
    __OUT_GRASS_OUTPUT __out = (__OUT_GRASS_OUTPUT)0;
    __out.__pos = __o.position;
    __out.__tc0 = float4(__o.color.x, __o.color.y, __o.color.z, __o.color.w);
    __out.__tc1 = float4(__o.uv_basemap.x, __o.uv_basemap.y, __o.world_position.x, __o.world_position.y);
    __out.__tc2 = float4(__o.world_position.z, __o.world_normal.x, __o.world_normal.y, __o.world_normal.z);
    __out.__tc3 = float4(__o.world_tangent.x, __o.world_tangent.y, __o.world_tangent.z, __o.world_binormal.x);
    __out.__tc4 = float4(__o.world_binormal.y, __o.world_binormal.z, __o.origin.x, __o.origin.y);
    __out.__tc5 = float4(__o.reflection.x, __o.reflection.y, __o.reflection.z, __o.reflection.w);
    __out.__tc6 = float4(__o.diffuse.x, __o.diffuse.y, __o.diffuse.z, __o.specular.x);
    __out.__tc7 = float4(__o.specular.y, __o.specular.z, __o.color_tweak, __o.fog.addfactor.x);
    __out.__tc8 = float4(__o.fog.addfactor.y, __o.fog.addfactor.z, __o.fog.mulfactor.x, __o.fog.mulfactor.y);
    __out.__tc9 = float2(__o.fog.mulfactor.z, __o.fog.effect);
    return __out;
}

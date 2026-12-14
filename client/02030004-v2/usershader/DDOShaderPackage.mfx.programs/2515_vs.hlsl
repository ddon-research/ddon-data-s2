float4 __reserved0 : register(c0);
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
struct FOG_OUT
{
    float3 addfactor;
    float3 mulfactor;
    float effect;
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

GRASS_OUTPUT __impl_VS_GrassShadowDummy(GRASS_INPUT I)
{
    GRASS_OUTPUT O = (GRASS_OUTPUT)0;
    O.position = float4(-2.0, -2.0, -2.0, 1);
    return O;
}

struct __OUT_GRASS_OUTPUT
{
    float4 position : POSITION;
};
__OUT_GRASS_OUTPUT VS_GrassShadowDummy(GRASS_INPUT I)
{
    GRASS_OUTPUT __o = __impl_VS_GrassShadowDummy(I);
    __OUT_GRASS_OUTPUT __out = (__OUT_GRASS_OUTPUT)0;
    __out.position = __o.position;
    return __out;
}

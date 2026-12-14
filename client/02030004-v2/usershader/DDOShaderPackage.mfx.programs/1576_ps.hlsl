float4 __reserved0 : register(c0);
struct MATERIAL_OUTPUT
{
    float4 position;
    float3 wnormal : TEXCOORD;
    float3 wposition : TEXCOORD1;
    float3 wtangent : TEXCOORD2;
    float3 wbinormal : TEXCOORD3;
    float2 uv_primary : TEXCOORD4;
    float2 uv_secondary : TEXCOORD5;
    float2 uv_unique : TEXCOORD6;
    float2 uv_extend : TEXCOORD7;
    float4 vcolor : COLOR;
    float occlusion : TEXCOORD8;
    float4 attributes : TEXCOORD9;
};
float4x4 fView;

float4 __impl_PS_MaterialNull(MATERIAL_OUTPUT I, bool isfrontface = true)
{
    float x = fmod(floor(I.position.x / 16), 2);
    float y = fmod(floor(I.position.y / 16), 2);
    float v = x == 0 && y == 0 || x == 1 && y == 1 ? 0 : 1;
    v = v * 0.5 + 0.5;
    v *= saturate(0.1 + dot(normalize(mul(float4(normalize(I.wnormal), 0), fView).xyz), float3(0, 0, 1)));
    return float4(v, v, v, 1);
}

struct __VPOS_MATERIAL_OUTPUT
{
    float2 position : VPOS;
    float3 wnormal : TEXCOORD;
    float3 wposition : TEXCOORD1;
    float3 wtangent : TEXCOORD2;
    float3 wbinormal : TEXCOORD3;
    float2 uv_primary : TEXCOORD4;
    float2 uv_secondary : TEXCOORD5;
    float2 uv_unique : TEXCOORD6;
    float2 uv_extend : TEXCOORD7;
    float4 vcolor : COLOR;
    float occlusion : TEXCOORD8;
    float4 attributes : TEXCOORD9;
};
float4 PS_MaterialNull(__VPOS_MATERIAL_OUTPUT __in_I, bool isfrontface : VFACE = true) : COLOR
{
    MATERIAL_OUTPUT I = (MATERIAL_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.wnormal = __in_I.wnormal;
    I.wposition = __in_I.wposition;
    I.wtangent = __in_I.wtangent;
    I.wbinormal = __in_I.wbinormal;
    I.uv_primary = __in_I.uv_primary;
    I.uv_secondary = __in_I.uv_secondary;
    I.uv_unique = __in_I.uv_unique;
    I.uv_extend = __in_I.uv_extend;
    I.vcolor = __in_I.vcolor;
    I.occlusion = __in_I.occlusion;
    I.attributes = __in_I.attributes;
    return __impl_PS_MaterialNull(I, isfrontface);
}

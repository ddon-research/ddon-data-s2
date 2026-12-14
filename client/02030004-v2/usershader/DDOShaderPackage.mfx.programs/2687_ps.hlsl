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
struct MRTOutput3T
{
    float4 Target0 : COLOR;
    float4 Target1 : COLOR1;
    float4 Target2 : COLOR2;
};

MRTOutput3T __impl_PS_VertexOutput3T(MATERIAL_OUTPUT I, bool isfrontface = true)
{
    MRTOutput3T O = (MRTOutput3T)0;
    O.Target0.xy = I.wposition;
    O.Target2.x = I.wposition.z;
    O.Target2.y = I.wtangent.z;
    O.Target1.xy = I.wtangent.xy;
    return O;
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
MRTOutput3T PS_VertexOutput3T(__VPOS_MATERIAL_OUTPUT __in_I, bool isfrontface : VFACE = true)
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
    return __impl_PS_VertexOutput3T(I, isfrontface);
}

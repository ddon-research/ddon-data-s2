float4 __reserved0 : register(c0);
struct SHADOWCAST_OUTPUT
{
    float4 position;
    float3 wposition : TEXCOORD;
    float2 uv_primary : TEXCOORD1;
    float2 uv_secondary : TEXCOORD2;
    float2 uv_unique : TEXCOORD3;
    float2 uv_extend : TEXCOORD4;
    float4 vcolor : COLOR;
};

float4 FShadowCast(float4 position, float3 wposition)
{
    return (float4)0;
}

float4 __impl_PS_ShadowCast(SHADOWCAST_OUTPUT I)
{
    return FShadowCast(I.position, I.wposition);
}

struct __VPOS_SHADOWCAST_OUTPUT
{
    float2 position : VPOS;
    float3 wposition : TEXCOORD;
    float2 uv_primary : TEXCOORD1;
    float2 uv_secondary : TEXCOORD2;
    float2 uv_unique : TEXCOORD3;
    float2 uv_extend : TEXCOORD4;
    float4 vcolor : COLOR;
};
float4 PS_ShadowCast(__VPOS_SHADOWCAST_OUTPUT __in_I) : COLOR
{
    SHADOWCAST_OUTPUT I = (SHADOWCAST_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.wposition = __in_I.wposition;
    I.uv_primary = __in_I.uv_primary;
    I.uv_secondary = __in_I.uv_secondary;
    I.uv_unique = __in_I.uv_unique;
    I.uv_extend = __in_I.uv_extend;
    I.vcolor = __in_I.vcolor;
    return __impl_PS_ShadowCast(I);
}

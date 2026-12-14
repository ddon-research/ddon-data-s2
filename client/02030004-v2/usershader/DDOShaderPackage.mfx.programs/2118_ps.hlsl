float4 __reserved0 : register(c0);
struct FILTER_INPUT
{
    float4 svposition;
    float2 texcoord : TEXCOORD;
    float2 texcoord1 : TEXCOORD1;
    float2 sposition : TEXCOORD2;
    float viewdepth : TEXCOORD3;
    float screendepth : TEXCOORD4;
    float4 color : COLOR;
    float3 wposition : TEXCOORD5;
    float3 viewdir : TEXCOORD6;
    float viewdist : TEXCOORD7;
};
sampler2D SSWrapPoint__tBaseMap;

float4 __impl_PS_AverageCount(FILTER_INPUT I)
{
    float y = tex2D(SSWrapPoint__tBaseMap, I.texcoord).x;
    float threshold = I.texcoord1.x + I.texcoord1.y;
    clip(y - threshold);
    return float4(1, 1, 1, 1);
}

struct __VPOS_FILTER_INPUT
{
    float2 svposition : VPOS;
    float2 texcoord : TEXCOORD;
    float2 texcoord1 : TEXCOORD1;
    float2 sposition : TEXCOORD2;
    float viewdepth : TEXCOORD3;
    float screendepth : TEXCOORD4;
    float4 color : COLOR;
    float3 wposition : TEXCOORD5;
    float3 viewdir : TEXCOORD6;
    float viewdist : TEXCOORD7;
};
float4 PS_AverageCount(__VPOS_FILTER_INPUT __in_I) : COLOR
{
    FILTER_INPUT I = (FILTER_INPUT)0;
    I.svposition = float4(__in_I.svposition, 0.0, 1.0);
    I.texcoord = __in_I.texcoord;
    I.texcoord1 = __in_I.texcoord1;
    I.sposition = __in_I.sposition;
    I.viewdepth = __in_I.viewdepth;
    I.screendepth = __in_I.screendepth;
    I.color = __in_I.color;
    I.wposition = __in_I.wposition;
    I.viewdir = __in_I.viewdir;
    I.viewdist = __in_I.viewdist;
    return __impl_PS_AverageCount(I);
}

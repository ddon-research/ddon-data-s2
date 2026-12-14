float4 __reserved0 : register(c0);
struct SYSTEM_DEPTHOUT
{
    float4 color : COLOR;
    float depth : DEPTH;
};
struct FILTER_OUT
{
    float4 svposition;
    float2 texcoord : TEXCOORD;
    float2 texcoord1 : TEXCOORD1;
    float2 sposition : TEXCOORD2;
    float4 color : COLOR;
};
struct FILTER_INPUT
{
    float4 svposition : VPOS;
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
float4 CBViewProjection__packed4;
float4x4 fProj;
float4x4 fViewProjI;
sampler2D SSFilter__tBaseMap;
sampler2D SSPoint__tDepthMap;

float calcViewDepth(float sz)
{
    return fProj._m32 * (1.0 / (sz + fProj._m22));
}

float4 FFilterCopy(FILTER_INPUT I)
{
    return tex2D(SSFilter__tBaseMap, I.texcoord);
}

SYSTEM_DEPTHOUT __impl_PS_FilterDepth(FILTER_OUT I)
{
    FILTER_INPUT F = (FILTER_INPUT)0;
    F.svposition = I.svposition;
    F.texcoord = I.texcoord;
    F.texcoord1 = I.texcoord1;
    F.color = I.color;
    F.sposition = I.sposition;
    F.texcoord1 = I.texcoord1;
    float Z = tex2D(SSPoint__tDepthMap, I.texcoord);
    float4 wpos = mul(float4(I.sposition.xy, Z, 1), fViewProjI);
    F.wposition = wpos.xyz / wpos.w;
    F.screendepth = Z;
    F.viewdepth = calcViewDepth(Z);
    float3 ev = F.wposition - CBViewProjection__packed4.xyz;
    F.viewdist = length(ev);
    F.viewdir = normalize(ev);
    SYSTEM_DEPTHOUT O = (SYSTEM_DEPTHOUT)0;
    O.color = FFilterCopy(F);
    O.depth = Z;
    return O;
}

struct __VPOS_FILTER_OUT
{
    float2 svposition : VPOS;
    float2 texcoord : TEXCOORD;
    float2 texcoord1 : TEXCOORD1;
    float2 sposition : TEXCOORD2;
    float4 color : COLOR;
};
SYSTEM_DEPTHOUT PS_FilterDepth(__VPOS_FILTER_OUT __in_I)
{
    FILTER_OUT I = (FILTER_OUT)0;
    I.svposition = float4(__in_I.svposition, 0.0, 1.0);
    I.texcoord = __in_I.texcoord;
    I.texcoord1 = __in_I.texcoord1;
    I.sposition = __in_I.sposition;
    I.color = __in_I.color;
    return __impl_PS_FilterDepth(I);
}

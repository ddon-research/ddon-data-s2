float4 __reserved0 : register(c0);
struct MIRAGE_FILTER_PS_INPUT
{
    float4 svposition;
    float3 position : TEXCOORD;
    float3 w_pos : TEXCOORD1;
    float2 texcoord : TEXCOORD2;
};
float4 CBScreen__packed1;
float4x4 fViewProjI;
float4 CBMirageCommon__packed0;
float4 CBMirageCommon__packed1;
sampler2D SSPoint__tMirageSceneMap;
sampler2D SSPoint__tMirageDepthMap;

float FMirageClamp(float val)
{
    return val;
}

float2 FMirageRefract(float v_dist)
{
    return float2(0.0, 0.0);
}

float4 FMirageSampleScene(float2 uv)
{
    return tex2D(SSPoint__tMirageSceneMap, uv + CBScreen__packed1.zw);
}

float4 FMirageCalcOutput(float2 uv, float2 refr, float pstep)
{
    return FMirageSampleScene(uv + refr * pstep);
}

float4 FMirageDepthBlend(float2 uv, float4 col, float vd)
{
    return col;
}

float4 FMirageModColor(float4 col)
{
    return col;
}

float4 __impl_PS_Mirage(MIRAGE_FILTER_PS_INPUT I)
{
    float4 ret;
    float z_val = tex2Dlod(SSPoint__tMirageDepthMap, float4(I.texcoord + CBScreen__packed1.zw, 0, 0.0)).x;
    float4 pp = mul(float4(I.position.xy, z_val, 1.0), fViewProjI);
    float3 spos = pp.xyz / pp.w;
    float clamp_zp = FMirageClamp(spos.z);
    float diff_vd = clamp(spos.y, CBMirageCommon__packed0.z, CBMirageCommon__packed1.y);
    float vd_norm = diff_vd / (CBMirageCommon__packed1.y - CBMirageCommon__packed0.z);
    float max_step = step(CBMirageCommon__packed1.y, spos.y);
    float min_step = step(CBMirageCommon__packed0.z, spos.y);
    float wstep_val = 1.0 - max_step + min_step;
    float2 refr = FMirageRefract(vd_norm);
    wstep_val = wstep_val - 1.0;
    clip(wstep_val - 0.5);
    max_step = smoothstep(CBMirageCommon__packed1.x, CBMirageCommon__packed1.y, spos.y);
    min_step = smoothstep(CBMirageCommon__packed0.z, CBMirageCommon__packed0.w, spos.y);
    wstep_val = 1.0 - max_step + min_step;
    wstep_val = wstep_val - 1.0;
    ret = FMirageCalcOutput(I.texcoord, refr, wstep_val);
    ret = FMirageDepthBlend(I.texcoord, ret, clamp_zp);
    ret = FMirageModColor(ret);
    return ret;
}

struct __VPOS_MIRAGE_FILTER_PS_INPUT
{
    float2 svposition : VPOS;
    float3 position : TEXCOORD;
    float3 w_pos : TEXCOORD1;
    float2 texcoord : TEXCOORD2;
};
float4 PS_Mirage(__VPOS_MIRAGE_FILTER_PS_INPUT __in_I) : COLOR
{
    MIRAGE_FILTER_PS_INPUT I = (MIRAGE_FILTER_PS_INPUT)0;
    I.svposition = float4(__in_I.svposition, 0.0, 1.0);
    I.position = __in_I.position;
    I.w_pos = __in_I.w_pos;
    I.texcoord = __in_I.texcoord;
    return __impl_PS_Mirage(I);
}

float4 __reserved0 : register(c0);
struct AMBIENT_SHADOW_OUT
{
    float4 position;
};
float4 CBScreen__packed1;
float4x4 fAmbientShadowTextureProj;
float4 CBAmbientShadow__packed9;
sampler2D SSPoint__tDepthMap;

float FAmbientShadowImage(float2 tex)
{
    return 1.0;
}

float FAmbientShadowDecay(float4 tex)
{
    return 1;
}

float4 __impl_PS_AmbientShadowAlpha(AMBIENT_SHADOW_OUT I)
{
    float2 spos = I.position.xy * CBScreen__packed1.zw;
    float z = tex2D(SSPoint__tDepthMap, spos);
    float4 tex = mul(float4(spos, z, 1), fAmbientShadowTextureProj);
    tex.xyz /= tex.w;
    float it = FAmbientShadowImage(tex.xy);
    it *= FAmbientShadowDecay(tex);
    it *= CBAmbientShadow__packed9.y;
    return float4(1, 1, 1, it);
}

struct __VPOS_AMBIENT_SHADOW_OUT
{
    float2 position : VPOS;
};
float4 PS_AmbientShadowAlpha(__VPOS_AMBIENT_SHADOW_OUT __in_I) : COLOR
{
    AMBIENT_SHADOW_OUT I = (AMBIENT_SHADOW_OUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    return __impl_PS_AmbientShadowAlpha(I);
}

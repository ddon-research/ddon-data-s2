float4 __reserved0 : register(c0);
struct GRASS_SHADOWRECEIVE_OUTPUT
{
    float4 position;
    float3 wposition : TEXCOORD;
    float2 texcoord : TEXCOORD1;
    float4 t_near : TEXCOORD2;
    float4 t_middle : TEXCOORD3;
    float4 t_far : TEXCOORD4;
    float viewz : TEXCOORD5;
    float fade : TEXCOORD6;
};
sampler2D SSGrass__tGrassAlbedoMap;

void FAlphaTest(inout float alpha)
{
}

float4 __impl_PS_GrassShadowReceiveZPass(GRASS_SHADOWRECEIVE_OUTPUT I)
{
    float alpha = tex2D(SSGrass__tGrassAlbedoMap, I.texcoord).w * I.fade;
    FAlphaTest(alpha);
    return 0;
}

struct __VPOS_GRASS_SHADOWRECEIVE_OUTPUT
{
    float2 position : VPOS;
    float3 wposition : TEXCOORD;
    float2 texcoord : TEXCOORD1;
    float4 t_near : TEXCOORD2;
    float4 t_middle : TEXCOORD3;
    float4 t_far : TEXCOORD4;
    float viewz : TEXCOORD5;
    float fade : TEXCOORD6;
};
float4 PS_GrassShadowReceiveZPass(__VPOS_GRASS_SHADOWRECEIVE_OUTPUT __in_I) : COLOR
{
    GRASS_SHADOWRECEIVE_OUTPUT I = (GRASS_SHADOWRECEIVE_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.wposition = __in_I.wposition;
    I.texcoord = __in_I.texcoord;
    I.t_near = __in_I.t_near;
    I.t_middle = __in_I.t_middle;
    I.t_far = __in_I.t_far;
    I.viewz = __in_I.viewz;
    I.fade = __in_I.fade;
    return __impl_PS_GrassShadowReceiveZPass(I);
}

float4 __reserved0 : register(c0);
struct IMAGE_PLANE_FILTER_OUT
{
    float4 svposition;
    float2 texcoord1 : TEXCOORD1;
    float2 texcoord2 : TEXCOORD2;
    float3 texcoord3 : TEXCOORD3;
};
float4 fImagePlaneColor;
samplerCUBE SSFilter__tCubeMap;
sampler2D SSFilter__tFilterTempMap1;

float3 FImageBlend(float3 Pa, float3 Pb)
{
    return Pb;
}

float4 __impl_PS_ImagePlaneFilterCubeEx(IMAGE_PLANE_FILTER_OUT I)
{
    float4 c = texCUBE(SSFilter__tCubeMap, I.texcoord3) * fImagePlaneColor;
    float3 t = tex2D(SSFilter__tFilterTempMap1, I.texcoord1);
    float3 d = FImageBlend(c.xyz, t);
    return float4(lerp(t, d, c.w), 1);
}

struct __VPOS_IMAGE_PLANE_FILTER_OUT
{
    float2 svposition : VPOS;
    float2 texcoord1 : TEXCOORD1;
    float2 texcoord2 : TEXCOORD2;
    float3 texcoord3 : TEXCOORD3;
};
float4 PS_ImagePlaneFilterCubeEx(__VPOS_IMAGE_PLANE_FILTER_OUT __in_I) : COLOR
{
    IMAGE_PLANE_FILTER_OUT I = (IMAGE_PLANE_FILTER_OUT)0;
    I.svposition = float4(__in_I.svposition, 0.0, 1.0);
    I.texcoord1 = __in_I.texcoord1;
    I.texcoord2 = __in_I.texcoord2;
    I.texcoord3 = __in_I.texcoord3;
    return __impl_PS_ImagePlaneFilterCubeEx(I);
}

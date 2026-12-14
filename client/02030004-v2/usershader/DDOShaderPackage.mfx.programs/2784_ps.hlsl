float4 __reserved0 : register(c0);
struct CUBEMAP_FILTER_OUTPUT
{
    float4 position;
    float3 view : TEXCOORD;
};
float4 CBCubeMapFilter__packed1;
float4 fAppCubeMapColor;
float3 fAppCubeMapBaseColor;
samplerCUBE SSPoint__tCubeMap;
samplerCUBE SSPoint__tCubeBlendMap;

float4 __impl_PS_AppCubicBlend(CUBEMAP_FILTER_OUTPUT I)
{
    float4 col0 = texCUBElod(SSPoint__tCubeMap, float4(I.view, CBCubeMapFilter__packed1.y));
    float4 col1 = texCUBElod(SSPoint__tCubeBlendMap, float4(I.view, CBCubeMapFilter__packed1.y));
    float4 color = lerp(col0, col1, CBCubeMapFilter__packed1.z);
    color.xyz = color.xyz * fAppCubeMapBaseColor;
    color.xyz = color.xyz * lerp(1, fAppCubeMapColor.xyz, fAppCubeMapColor.w);
    return color;
}

struct __VPOS_CUBEMAP_FILTER_OUTPUT
{
    float2 position : VPOS;
    float3 view : TEXCOORD;
};
float4 PS_AppCubicBlend(__VPOS_CUBEMAP_FILTER_OUTPUT __in_I) : COLOR
{
    CUBEMAP_FILTER_OUTPUT I = (CUBEMAP_FILTER_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.view = __in_I.view;
    return __impl_PS_AppCubicBlend(I);
}

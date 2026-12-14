float4 __reserved0 : register(c0);
struct CUBEMAP_FILTER_OUTPUT
{
    float4 position;
    float3 view : TEXCOORD;
};
float4 CBCubeMapFilter__packed0;
float4 CBCubeMapFilter__packed1;
samplerCUBE SSPoint__tCubeMap;

float4 __impl_PS_CubicBlur(CUBEMAP_FILTER_OUTPUT I)
{
    float3 n = normalize(I.view);
    float3 t = normalize(cross(n, CBCubeMapFilter__packed0.xyz));
    float3 col = 0;
    float amount = 0;
    float3 texcoord = n - t * CBCubeMapFilter__packed0.w * 4;
    for (int i = 0; i < 9; ++i)
    {
        float3 present_col = texCUBElod(SSPoint__tCubeMap, float4(texcoord, CBCubeMapFilter__packed1.y)).xyz;
        float cos_theta_pow = pow(dot(normalize(texcoord), n), CBCubeMapFilter__packed1.x);
        col += present_col * cos_theta_pow;
        amount += cos_theta_pow;
        texcoord += t * CBCubeMapFilter__packed0.w;
    }
    col /= amount;
    return float4(col.xyz, 1);
}

struct __VPOS_CUBEMAP_FILTER_OUTPUT
{
    float2 position : VPOS;
    float3 view : TEXCOORD;
};
float4 PS_CubicBlur(__VPOS_CUBEMAP_FILTER_OUTPUT __in_I) : COLOR
{
    CUBEMAP_FILTER_OUTPUT I = (CUBEMAP_FILTER_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.view = __in_I.view;
    return __impl_PS_CubicBlur(I);
}

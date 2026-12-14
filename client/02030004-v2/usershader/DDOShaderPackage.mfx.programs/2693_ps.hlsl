float4 __reserved0 : register(c0);
struct MIRROR_OUTPUT
{
    float4 position;
    float4 projection : TEXCOORD;
    float2 texcoord : TEXCOORD1;
    float3 normal : TEXCOORD2;
};
struct MIRROR_FILTER
{
    float4 reflection_color;
    float2 reflection_uv;
    float2 texcoord;
    float3 normal;
};
sampler2D SSAlbedoMap__tBaseMap;

float4 FMirrorFilter(MIRROR_FILTER filter)
{
    return filter.reflection_color;
}

float4 __impl_PS_Mirror(MIRROR_OUTPUT I)
{
    float2 uv = I.projection.xy / I.projection.w;
    uv = uv * float2(0.5, -0.5) + 0.5;
    MIRROR_FILTER filter = (MIRROR_FILTER)0;
    filter.reflection_color = tex2D(SSAlbedoMap__tBaseMap, uv);
    filter.reflection_uv = uv;
    filter.texcoord = I.texcoord;
    filter.normal = I.normal;
    return FMirrorFilter(filter);
}

struct __VPOS_MIRROR_OUTPUT
{
    float2 position : VPOS;
    float4 projection : TEXCOORD;
    float2 texcoord : TEXCOORD1;
    float3 normal : TEXCOORD2;
};
float4 PS_Mirror(__VPOS_MIRROR_OUTPUT __in_I) : COLOR
{
    MIRROR_OUTPUT I = (MIRROR_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.projection = __in_I.projection;
    I.texcoord = __in_I.texcoord;
    I.normal = __in_I.normal;
    return __impl_PS_Mirror(I);
}

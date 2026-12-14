float4 __reserved0 : register(c0);
struct IA_FILTER1
{
    float2 position : POSITION;
    float2 texcoord0 : TEXCOORD;
    float4 color : COLOR;
};
struct CUBEMAP_VARIANCE_FILTER_OUTPUT
{
    float4 svposition : POSITION;
    float3 dir0 : TEXCOORD;
    float3 dir1 : TEXCOORD1;
};
float3x4 fWorld;

float3 makeDirectionFromUV(float2 texcoord)
{
    float2 uv = texcoord;
    uv *= 2.0;
    uv -= 1.0;
    float4 vec = float4(-uv.x, -uv.y, -1.0, 0.0);
    return mul(fWorld, vec);
}

float3 FCubeMapVarianceFilterDir(float2 texcoord)
{
    return makeDirectionFromUV(texcoord);
}

CUBEMAP_VARIANCE_FILTER_OUTPUT VS_CubeMapVarianceFilter(IA_FILTER1 I)
{
    CUBEMAP_VARIANCE_FILTER_OUTPUT O = (CUBEMAP_VARIANCE_FILTER_OUTPUT)0;
    O.svposition = float4(I.position, 0, 1);
    O.dir0 = makeDirectionFromUV(I.texcoord0);
    O.dir1 = FCubeMapVarianceFilterDir(I.texcoord0);
    return O;
}


float4 __reserved0 : register(c0);
struct IA_FILTER
{
    float2 position : POSITION;
    float2 texcoord0 : TEXCOORD;
    float2 texcoord1 : TEXCOORD1;
    float4 color : COLOR;
};
struct IMAGE_PLANE_FILTER_OUT
{
    float4 svposition : POSITION;
    float2 texcoord1 : TEXCOORD1;
    float2 texcoord2 : TEXCOORD2;
    float3 texcoord3 : TEXCOORD3;
};
float4x4 fImagePlaneUVTransform;
float3x4 fWorld;
float4 CBScreen__packed0;
float4 CBFilter__packed0;

IMAGE_PLANE_FILTER_OUT VS_ImagePlaneFilter(IA_FILTER I)
{
    IMAGE_PLANE_FILTER_OUT O = (IMAGE_PLANE_FILTER_OUT)0;
    float2 uv2d = mul(float4(I.texcoord0, 0, 1), fImagePlaneUVTransform).xy;
    float2 uv = I.texcoord0;
    uv *= 2.0;
    uv -= 1.0;
    float4 vec = float4(uv.x, -uv.y, -1.0, 0.0);
    float3 uvcube = mul(fWorld, vec);
    O.svposition = float4(I.position, 0, 1);
    O.texcoord1 = clamp((I.position + CBScreen__packed0.xy) * CBScreen__packed0.zw, CBFilter__packed0.xy, CBFilter__packed0.zw);
    O.texcoord2 = uv2d;
    O.texcoord3 = uvcube;
    return O;
}


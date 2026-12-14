float4 __reserved0 : register(c0);
struct SYSTEM_OUTPUT
{
    float4 position;
    float2 texcoord : TEXCOORD;
    float4 color : COLOR;
    float2 texcoord1 : TEXCOORD1;
    float2 texcoord2 : TEXCOORD2;
    float2 texcoord3 : TEXCOORD3;
};
sampler2D SSPoint__tDepthMap;

float4 __impl_PS_SystemOcclusionConvertZ(SYSTEM_OUTPUT I)
{
    float depth = tex2D(SSPoint__tDepthMap, I.texcoord).x;
    return float4(depth, 0.0, 0.0, 0.0);
}

struct __VPOS_SYSTEM_OUTPUT
{
    float2 position : VPOS;
    float2 texcoord : TEXCOORD;
    float4 color : COLOR;
    float2 texcoord1 : TEXCOORD1;
    float2 texcoord2 : TEXCOORD2;
    float2 texcoord3 : TEXCOORD3;
};
float4 PS_SystemOcclusionConvertZ(__VPOS_SYSTEM_OUTPUT __in_I) : COLOR
{
    SYSTEM_OUTPUT I = (SYSTEM_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.texcoord = __in_I.texcoord;
    I.color = __in_I.color;
    I.texcoord1 = __in_I.texcoord1;
    I.texcoord2 = __in_I.texcoord2;
    I.texcoord3 = __in_I.texcoord3;
    return __impl_PS_SystemOcclusionConvertZ(I);
}

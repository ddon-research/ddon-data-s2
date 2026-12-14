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
float4 CBHDRFactor__packed0;
float fHDREmphasis;
sampler2D SSLinear__tBaseMap;
sampler2D SSLinear__tBlendMap;
sampler2D SSPoint__tReductionBlendMap;

float4 __impl_PS_SystemDownSample4Emphansis(SYSTEM_OUTPUT I)
{
    float4 color = tex2D(SSLinear__tBaseMap, I.texcoord);
    float4 blend = tex2D(SSLinear__tBlendMap, I.texcoord);
    float4 reduction = tex2D(SSPoint__tReductionBlendMap, I.texcoord);
    color.xyz *= blend.w;
    color.xyz += blend.xyz;
    color.xyz *= reduction.w;
    color.xyz += reduction.xyz;
    float3 c = max(color.xyz * CBHDRFactor__packed0.z - 1, 0);
    c *= c;
    c *= c;
    color.xyz += c * CBHDRFactor__packed0.w * fHDREmphasis;
    return color;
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
float4 PS_SystemDownSample4Emphansis(__VPOS_SYSTEM_OUTPUT __in_I) : COLOR
{
    SYSTEM_OUTPUT I = (SYSTEM_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.texcoord = __in_I.texcoord;
    I.color = __in_I.color;
    I.texcoord1 = __in_I.texcoord1;
    I.texcoord2 = __in_I.texcoord2;
    I.texcoord3 = __in_I.texcoord3;
    return __impl_PS_SystemDownSample4Emphansis(I);
}

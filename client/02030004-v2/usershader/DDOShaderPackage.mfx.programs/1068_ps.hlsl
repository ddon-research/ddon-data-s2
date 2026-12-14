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
sampler2D SSLinear__tBaseMap;
sampler2D SSLinear__tBlendMap;
sampler2D SSLinear__tReductionBlendMap;

float4 __impl_PS_SystemDownSample16(SYSTEM_OUTPUT I)
{
    float4 c0 = tex2D(SSLinear__tBaseMap, I.texcoord);
    float4 c1 = tex2D(SSLinear__tBaseMap, I.texcoord1);
    float4 c2 = tex2D(SSLinear__tBaseMap, I.texcoord2);
    float4 c3 = tex2D(SSLinear__tBaseMap, I.texcoord3);
    float4 blend0 = tex2D(SSLinear__tBlendMap, I.texcoord);
    float4 blend1 = tex2D(SSLinear__tBlendMap, I.texcoord1);
    float4 blend2 = tex2D(SSLinear__tBlendMap, I.texcoord2);
    float4 blend3 = tex2D(SSLinear__tBlendMap, I.texcoord3);
    float4 reduction0 = tex2D(SSLinear__tReductionBlendMap, I.texcoord);
    float4 reduction1 = tex2D(SSLinear__tReductionBlendMap, I.texcoord1);
    float4 reduction2 = tex2D(SSLinear__tReductionBlendMap, I.texcoord2);
    float4 reduction3 = tex2D(SSLinear__tReductionBlendMap, I.texcoord3);
    c0.xyz *= blend0.w;
    c0.xyz += blend0.xyz;
    c1.xyz *= blend1.w;
    c1.xyz += blend1.xyz;
    c2.xyz *= blend2.w;
    c2.xyz += blend2.xyz;
    c3.xyz *= blend3.w;
    c3.xyz += blend3.xyz;
    c0.xyz *= reduction0.w;
    c0.xyz += reduction0.xyz;
    c1.xyz *= reduction1.w;
    c1.xyz += reduction1.xyz;
    c2.xyz *= reduction2.w;
    c2.xyz += reduction2.xyz;
    c3.xyz *= reduction3.w;
    c3.xyz += reduction3.xyz;
    return (c0 + c1 + c2 + c3) * 0.25;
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
float4 PS_SystemDownSample16(__VPOS_SYSTEM_OUTPUT __in_I) : COLOR
{
    SYSTEM_OUTPUT I = (SYSTEM_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.texcoord = __in_I.texcoord;
    I.color = __in_I.color;
    I.texcoord1 = __in_I.texcoord1;
    I.texcoord2 = __in_I.texcoord2;
    I.texcoord3 = __in_I.texcoord3;
    return __impl_PS_SystemDownSample16(I);
}

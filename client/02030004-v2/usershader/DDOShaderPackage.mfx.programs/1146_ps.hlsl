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
float4 CBScreen__packed1;
sampler2D SSLinear__tBaseMap;
float4 __tBaseMap__invsize;

float3 FxaaFilter(float4 posPos, float2 rcpFrame)
{
    float FXAA_REDUCE_MIN = 1.0 / 128.0;
    float FXAA_REDUCE_MUL = 1.0 / 8.0;
    float FXAA_SPAN_MAX = 8.0;
    float3 rgbNW = tex2Dlod(SSLinear__tBaseMap, float4(posPos.zw, 0, 0.0)).xyz;
    float3 rgbNE = tex2Dlod(SSLinear__tBaseMap, float4(posPos.zw + int2(1, 0) * __tBaseMap__invsize.xy, 0, 0.0)).xyz;
    float3 rgbSW = tex2Dlod(SSLinear__tBaseMap, float4(posPos.zw + int2(0, 1) * __tBaseMap__invsize.xy, 0, 0.0)).xyz;
    float3 rgbSE = tex2Dlod(SSLinear__tBaseMap, float4(posPos.zw + int2(1, 1) * __tBaseMap__invsize.xy, 0, 0.0)).xyz;
    float3 rgbM = tex2Dlod(SSLinear__tBaseMap, float4(posPos.xy, 0, 0.0)).xyz;
    float3 luma = float3(0.299, 0.587, 0.114);
    float lumaNW = dot(rgbNW, luma);
    float lumaNE = dot(rgbNE, luma);
    float lumaSW = dot(rgbSW, luma);
    float lumaSE = dot(rgbSE, luma);
    float lumaM = dot(rgbM, luma);
    float lumaMin = min(lumaM, min(min(lumaNW, lumaNE), min(lumaSW, lumaSE)));
    float lumaMax = max(lumaM, max(max(lumaNW, lumaNE), max(lumaSW, lumaSE)));
    float2 dir;
    dir.x = -(lumaNW + lumaNE - (lumaSW + lumaSE));
    dir.y = lumaNW + lumaSW - (lumaNE + lumaSE);
    float dirReduce = max((lumaNW + lumaNE + lumaSW + lumaSE) * (0.25 * FXAA_REDUCE_MUL), FXAA_REDUCE_MIN);
    float rcpDirMin = 1.0 / (min(abs(dir.x), abs(dir.y)) + dirReduce);
    dir = min(float2(FXAA_SPAN_MAX, FXAA_SPAN_MAX), max(float2(-FXAA_SPAN_MAX, -FXAA_SPAN_MAX), dir * rcpDirMin)) * rcpFrame.xy;
    float3 a0 = tex2Dlod(SSLinear__tBaseMap, float4(posPos.xy + dir * (1.0 / 3.0 - 0.5), 0, 0.0)).xyz;
    float3 a1 = tex2Dlod(SSLinear__tBaseMap, float4(posPos.xy + dir * (2.0 / 3.0 - 0.5), 0, 0.0)).xyz;
    float3 rgbA = 1.0 / 2.0 * (a0 + a1);
    float3 b0 = tex2Dlod(SSLinear__tBaseMap, float4(posPos.xy + dir * (0.0 / 3.0 - 0.5), 0, 0.0)).xyz;
    float3 b1 = tex2Dlod(SSLinear__tBaseMap, float4(posPos.xy + dir * (3.0 / 3.0 - 0.5), 0, 0.0)).xyz;
    float3 rgbB = rgbA * (1.0 / 2.0) + 1.0 / 4.0 * (b0 + b1);
    float lumaB = dot(rgbB, luma);
    if (lumaB < lumaMin || lumaB > lumaMax)
    {
        return rgbA;
    }
    else
    {
        return rgbB;
    }
}

float4 __impl_PS_FXAA(SYSTEM_OUTPUT I)
{
    float3 color = FxaaFilter(float4(I.texcoord.xy, I.texcoord1.xy), CBScreen__packed1.zw.xy);
    return float4(color, 1.0);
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
float4 PS_FXAA(__VPOS_SYSTEM_OUTPUT __in_I) : COLOR
{
    SYSTEM_OUTPUT I = (SYSTEM_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.texcoord = __in_I.texcoord;
    I.color = __in_I.color;
    I.texcoord1 = __in_I.texcoord1;
    I.texcoord2 = __in_I.texcoord2;
    I.texcoord3 = __in_I.texcoord3;
    return __impl_PS_FXAA(I);
}

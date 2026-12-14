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

half4 Fxaa3HQ(float2 pos, float4 posPos, float2 rcpFrame, float4 rcpFrameOpt)
{
    float lumaN = tex2Dlod(SSLinear__tBaseMap, float4(pos.xy + int2(0, -1) * __tBaseMap__invsize.xy, 0, 0.0)).w;
    float lumaW = tex2Dlod(SSLinear__tBaseMap, float4(pos.xy + int2(-1, 0) * __tBaseMap__invsize.xy, 0, 0.0)).w;
    float4 rgbyM = tex2Dlod(SSLinear__tBaseMap, float4(pos.xy, 0, 0.0));
    float lumaE = tex2Dlod(SSLinear__tBaseMap, float4(pos.xy + int2(1, 0) * __tBaseMap__invsize.xy, 0, 0.0)).w;
    float lumaS = tex2Dlod(SSLinear__tBaseMap, float4(pos.xy + int2(0, 1) * __tBaseMap__invsize.xy, 0, 0.0)).w;
    float lumaM = rgbyM.w;
    float rangeMin = min(lumaM, min(min(lumaN, lumaW), min(lumaS, lumaE)));
    float rangeMax = max(lumaM, max(max(lumaN, lumaW), max(lumaS, lumaE)));
    float range = rangeMax - rangeMin;
    if (range < max(1.0 / 12.0, rangeMax * (1.0 / 6.0)))
        return rgbyM;
    float lumaNW = tex2Dlod(SSLinear__tBaseMap, float4(pos.xy + int2(-1, -1) * __tBaseMap__invsize.xy, 0, 0.0)).w;
    float lumaNE = tex2Dlod(SSLinear__tBaseMap, float4(pos.xy + int2(1, -1) * __tBaseMap__invsize.xy, 0, 0.0)).w;
    float lumaSW = tex2Dlod(SSLinear__tBaseMap, float4(pos.xy + int2(-1, 1) * __tBaseMap__invsize.xy, 0, 0.0)).w;
    float lumaSE = tex2Dlod(SSLinear__tBaseMap, float4(pos.xy + int2(1, 1) * __tBaseMap__invsize.xy, 0, 0.0)).w;
    float FXAA_QUALITY_SUBPIX_TRIM_SCALE = 1.0 / (1.0 - 1.0 / 4.0);
    float lumaL = (lumaN + lumaW + lumaE + lumaS) * 0.25;
    float rangeL = abs(lumaL - lumaM);
    float blendL = saturate(rangeL / range - 1.0 / 4.0) * FXAA_QUALITY_SUBPIX_TRIM_SCALE;
    blendL = min(3.0 / 4.0, blendL);
    float edgeVert = abs(lumaNW + -2.0 * lumaN + lumaNE) + 2.0 * abs(lumaW + -2.0 * lumaM + lumaE) + abs(lumaSW + -2.0 * lumaS + lumaSE);
    float edgeHorz = abs(lumaNW + -2.0 * lumaW + lumaSW) + 2.0 * abs(lumaN + -2.0 * lumaM + lumaS) + abs(lumaNE + -2.0 * lumaE + lumaSE);
    bool horzSpan = edgeHorz >= edgeVert;
    float lengthSign = horzSpan ? -rcpFrame.y : -rcpFrame.x;
    if (!horzSpan)
        lumaN = lumaW;
    if (!horzSpan)
        lumaS = lumaE;
    float gradientN = abs(lumaN - lumaM);
    float gradientS = abs(lumaS - lumaM);
    lumaN = (lumaN + lumaM) * 0.5;
    lumaS = (lumaS + lumaM) * 0.5;
    bool pairN = gradientN >= gradientS;
    if (!pairN)
        lumaN = lumaS;
    if (!pairN)
        gradientN = gradientS;
    if (!pairN)
        lengthSign *= -1.0;
    float2 posN;
    posN.x = pos.x + (horzSpan ? 0.0 : lengthSign * 0.5);
    posN.y = pos.y + (horzSpan ? lengthSign * 0.5 : 0.0);
    int FXAA_SEARCH_STEPS = 6;
    float FXAA_SEARCH_THRESHOLD = 1.0 / 4.0;
    gradientN *= FXAA_SEARCH_THRESHOLD;
    float2 posP = posN;
    float2 offNP = horzSpan ? float2(rcpFrame.x, 0.0) : float2(0.0, rcpFrame.y);
    float lumaEndN;
    float lumaEndP;
    bool doneN = 0;
    bool doneP = 0;
    posN += offNP * -1.5;
    posP += offNP * 1.5;
    for (int i = 0; i < FXAA_SEARCH_STEPS; i++)
    {
        lumaEndN = tex2Dlod(SSLinear__tBaseMap, float4(posN.xy, 0, 0.0)).w;
        lumaEndP = tex2Dlod(SSLinear__tBaseMap, float4(posP.xy, 0, 0.0)).w;
        bool doneN2 = abs(lumaEndN - lumaN) >= gradientN;
        bool doneP2 = abs(lumaEndP - lumaN) >= gradientN;
        if (doneN2 && !doneN)
            posN += offNP;
        if (doneP2 && !doneP)
            posP -= offNP;
        if (doneN2 && doneP2)
            break;
        doneN = doneN2;
        doneP = doneP2;
        if (!doneN)
            posN -= offNP * 2.0;
        if (!doneP)
            posP += offNP * 2.0;
    }
    float dstN = horzSpan ? pos.x - posN.x : pos.y - posN.y;
    float dstP = horzSpan ? posP.x - pos.x : posP.y - pos.y;
    bool directionN = dstN < dstP;
    lumaEndN = directionN ? lumaEndN : lumaEndP;
    if (lumaM - lumaN < 0.0 == lumaEndN - lumaN < 0.0)
        lengthSign = 0.0;
    float spanLength = dstP + dstN;
    dstN = directionN ? dstN : dstP;
    float subPixelOffset = 0.5 + dstN * (-1.0 / spanLength);
    subPixelOffset += blendL * (1.0 / 8.0);
    subPixelOffset *= lengthSign;
    float3 rgbF = tex2Dlod(SSLinear__tBaseMap, float4(float2(pos.x + (horzSpan ? 0.0 : subPixelOffset), pos.y + (horzSpan ? subPixelOffset : 0.0)), 0, 0.0)).xyz;
    float lumaF = dot(rgbF, float3(0.299, 0.587, 0.114)) + 1.0 / (65536.0 * 256.0);
    float lumaB = lerp(lumaF, lumaL, blendL);
    float scale = min(4.0, lumaB / lumaF);
    rgbF *= scale;
    return float4(rgbF, lumaM);
}

float4 __impl_PS_FXAA3HQ(SYSTEM_OUTPUT I)
{
    float2 pos = I.texcoord.xy;
    float4 posPos = float4(I.texcoord1.xy, I.texcoord2.xy);
    float2 rcpFrame = CBScreen__packed1.zw.xy;
    float4 rcpFrameOpt = float4(2.0 * CBScreen__packed1.zw.xy, 0.5 * CBScreen__packed1.zw.xy);
    float4 color = Fxaa3HQ(pos, posPos, rcpFrame, rcpFrameOpt);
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
float4 PS_FXAA3HQ(__VPOS_SYSTEM_OUTPUT __in_I) : COLOR
{
    SYSTEM_OUTPUT I = (SYSTEM_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.texcoord = __in_I.texcoord;
    I.color = __in_I.color;
    I.texcoord1 = __in_I.texcoord1;
    I.texcoord2 = __in_I.texcoord2;
    I.texcoord3 = __in_I.texcoord3;
    return __impl_PS_FXAA3HQ(I);
}

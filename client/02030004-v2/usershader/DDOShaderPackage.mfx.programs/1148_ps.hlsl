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

half4 Fxaa3(float2 pos, float4 posPos, float2 rcpFrame, float4 rcpFrameOpt)
{
    half4 dir;
    dir.y = 0.0;
    half4 lumaNe = tex2Dlod(SSLinear__tBaseMap, float4(posPos.zy, 0, 0.0));
    lumaNe.w += half(1.0 / 384.0);
    dir.x = -lumaNe.w;
    dir.z = -lumaNe.w;
    half4 lumaSw = tex2Dlod(SSLinear__tBaseMap, float4(posPos.xw, 0, 0.0));
    dir.x += lumaSw.w;
    dir.z += lumaSw.w;
    half4 lumaNw = tex2Dlod(SSLinear__tBaseMap, float4(posPos.xy, 0, 0.0));
    dir.x -= lumaNw.w;
    dir.z += lumaNw.w;
    half4 lumaSe = tex2Dlod(SSLinear__tBaseMap, float4(posPos.zw, 0, 0.0));
    dir.x += lumaSe.w;
    dir.z -= lumaSe.w;
    half4 rgbyM = tex2Dlod(SSLinear__tBaseMap, float4(pos.xy, 0, 0.0));
    half lumaMin = min(min(lumaNw.w, lumaSw.w), min(lumaNe.w, lumaSe.w));
    half lumaMax = max(max(lumaNw.w, lumaSw.w), max(lumaNe.w, lumaSe.w));
    half lumaMinM = min(lumaMin, rgbyM.w);
    half lumaMaxM = max(lumaMax, rgbyM.w);
    if (lumaMaxM - lumaMinM < max(0.05, lumaMax * 0.125))
        return rgbyM;
    half4 dir1_pos;
    dir1_pos.xy = normalize(dir.xyz).xz;
    half dirAbsMinTimesC = min(abs(dir1_pos.x), abs(dir1_pos.y)) * half(8.0);
    half4 dir2_pos;
    dir2_pos.xy = clamp(dir1_pos.xy / dirAbsMinTimesC, half(-2.0), half(2.0));
    dir1_pos.zw = pos.xy;
    dir2_pos.zw = pos.xy;
    half4 temp1N;
    temp1N.xy = dir1_pos.zw - dir1_pos.xy * rcpFrameOpt.zw;
    temp1N = tex2Dlod(SSLinear__tBaseMap, float4(temp1N.xy, 0, 0.0));
    half4 rgby1;
    rgby1.xy = dir1_pos.zw + dir1_pos.xy * rcpFrameOpt.zw;
    rgby1 = tex2Dlod(SSLinear__tBaseMap, float4(rgby1.xy, 0, 0.0));
    rgby1 = (temp1N + rgby1) * 0.5;
    half4 temp2N;
    temp2N.xy = dir2_pos.zw - dir2_pos.xy * rcpFrameOpt.xy;
    temp2N = tex2Dlod(SSLinear__tBaseMap, float4(temp2N.xy, 0, 0.0));
    half4 rgby2;
    rgby2.xy = dir2_pos.zw + dir2_pos.xy * rcpFrameOpt.xy;
    rgby2 = tex2Dlod(SSLinear__tBaseMap, float4(rgby2.xy, 0, 0.0));
    rgby2 = (temp2N + rgby2) * 0.5;
    rgby2 = (rgby2 + rgby1) * 0.5;
    bool twoTapLt = rgby2.w < lumaMin;
    bool twoTapGt = rgby2.w > lumaMax;
    if (twoTapLt || twoTapGt)
        rgby2 = rgby1;
    return rgby2;
}

float4 __impl_PS_FXAA3(SYSTEM_OUTPUT I)
{
    float2 pos = I.texcoord.xy;
    float4 posPos = float4(I.texcoord1.xy, I.texcoord2.xy);
    float2 rcpFrame = CBScreen__packed1.zw.xy;
    float4 rcpFrameOpt = float4(2.0 * CBScreen__packed1.zw.xy, 0.5 * CBScreen__packed1.zw.xy);
    float4 color = Fxaa3(pos, posPos, rcpFrame, rcpFrameOpt);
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
float4 PS_FXAA3(__VPOS_SYSTEM_OUTPUT __in_I) : COLOR
{
    SYSTEM_OUTPUT I = (SYSTEM_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.texcoord = __in_I.texcoord;
    I.color = __in_I.color;
    I.texcoord1 = __in_I.texcoord1;
    I.texcoord2 = __in_I.texcoord2;
    I.texcoord3 = __in_I.texcoord3;
    return __impl_PS_FXAA3(I);
}

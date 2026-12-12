sampler2D SSShadowDepth__tShadowMapCombine : register(s0);
float4 __tShadowMapCombine__invsize : register(c24);
struct sShadowReceiveParam_t
{
    float4 __packed0;
    float4 __packed1;
    float4 fShadowRange;
    row_major float4x4 fShadowProjectNear;
    row_major float4x4 fShadowProjectMiddle;
    row_major float4x4 fShadowProjectFar;
    float4 __packed15;
    float4 __packed16;
    float4 fShadowMapSize;
    row_major float3x4 fShadowRangeMat;
    float4 __packed21;
    float4 __packed22;
};
sShadowReceiveParam_t sShadowReceiveParam : register(c1);

void main(in float4 v0 : TEXCOORD0, in float4 v1 : TEXCOORD1, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    float4 r3;
    float4 r4;
    float4 r5;
    float4 r6;
    float4 r7;
    float4 r8;
    float4 r9;
    float4 r10;
    float4 r11;
    r0.xyz = float3(0.0, 1.0, -1.0);
    [branch] if (-sShadowReceiveParam.__packed1.z < r0.x) {
        r0.w = 0.0;
    } else {
        r1.x = 1.0 / v0.w;
        r2.xyz = r1.xxx * v0.xyz;
        r1.yzw = (-r2.xyz >= 0 ? float3(0.0, 0.0, 0.0) : float3(1.0, 1.0, 1.0));
        r1.y = r1.z * r1.y;
        r1.y = r1.w * r1.y;
        r3.xyz = v0.xyz * r1.xxx + float3(-1.0, -1.0, -1.0);
        r3.xyz = (r3.xyz >= 0 ? float3(0.0, 0.0, 0.0) : float3(1.0, 1.0, 1.0));
        r1.z = r3.y * r3.x;
        r1.z = r3.z * r1.z;
        r1.y = r1.z * r1.y;
        [branch] if (r1.y != -r1.y) {
            r3.xy = v0.xy * r1.xx + -__tShadowMapCombine__invsize.xy;
            r3.zw = float2(0.0, 0.0);
            r3 = tex2Dlod(SSShadowDepth__tShadowMapCombine, r3);
            r4 = __tShadowMapCombine__invsize.xyxy * r0.zxzy + r2.xyxy;
            r5 = r4.xyxx * float4(1.0, 1.0, 0.0, 0.0);
            r5 = tex2Dlod(SSShadowDepth__tShadowMapCombine, r5);
            r4 = r4.zwxx * float4(1.0, 1.0, 0.0, 0.0);
            r4 = tex2Dlod(SSShadowDepth__tShadowMapCombine, r4);
            r6 = __tShadowMapCombine__invsize.xyxy * r0.xzxy + r2.xyxy;
            r7 = r6.xyxx * float4(1.0, 1.0, 0.0, 0.0);
            r7 = tex2Dlod(SSShadowDepth__tShadowMapCombine, r7);
            r2.w = 0.0;
            r8 = tex2Dlod(SSShadowDepth__tShadowMapCombine, r2.xyww);
            r6 = r6.zwxx * float4(1.0, 1.0, 0.0, 0.0);
            r6 = tex2Dlod(SSShadowDepth__tShadowMapCombine, r6);
            r9 = __tShadowMapCombine__invsize.xyxy * r0.yzyx + r2.xyxy;
            r10 = r9.xyxx * float4(1.0, 1.0, 0.0, 0.0);
            r10 = tex2Dlod(SSShadowDepth__tShadowMapCombine, r10);
            r9 = r9.zwxx * float4(1.0, 1.0, 0.0, 0.0);
            r9 = tex2Dlod(SSShadowDepth__tShadowMapCombine, r9);
            r11.xy = v0.xy * r1.xx + __tShadowMapCombine__invsize.xy;
            r11.zw = float2(0.0, 0.0);
            r11 = tex2Dlod(SSShadowDepth__tShadowMapCombine, r11);
            r3.y = r5.x;
            r3.z = r4.x;
            r1.yzw = v0.zzz * r1.xxx + -r3.xyz;
            r3.xyz = (r1.yzw >= 0 ? float3(1.0, 1.0, 1.0) : float3(0.0, 0.0, 0.0));
            r7.y = r8.x;
            r7.z = r6.x;
            r4.xyz = v0.zzz * r1.xxx + -r7.xyz;
            r4.xyz = (r4.xyz >= 0 ? float3(1.0, 1.0, 1.0) : float3(0.0, 0.0, 0.0));
            r10.y = r9.x;
            r10.z = r11.x;
            r5.xyz = v0.zzz * r1.xxx + -r10.xyz;
            r5.xyz = (r5.xyz >= 0 ? float3(1.0, 1.0, 1.0) : float3(0.0, 0.0, 0.0));
            r0.xy = r2.xy * sShadowReceiveParam.fShadowMapSize.xy;
            r0.xy = frac(r0.xy);
            r2.xyz = r3.xyz + r4.xyz;
            r1.xyz = (r1.yzw >= 0 ? float3(-1.0, -1.0, -1.0) : float3(-0.0, -0.0, -0.0));
            r1.xyz = r1.xyz + r5.xyz;
            r1.xyz = r1.xyz * r0.xxx + r2.xyz;
            r0.x = r1.y + r1.x;
            r1.x = -r1.x + r1.z;
            r0.x = r1.x * r0.y + r0.x;
            r0.w = r0.x * 0.25;
        } else {
            r0.w = 0.0;
        }
    }
    r1.w = sShadowReceiveParam.fShadowRange.w;
    r0.x = v1.w * r1.w + -sShadowReceiveParam.__packed22.y;
    r0.y = v1.w * sShadowReceiveParam.fShadowRange.w + r0.z;
    r0.y = saturate(r0.y * -5.0);
    r0.z = r0.y * -2.0 + 3.0;
    r0.y = r0.y * r0.y;
    r0.y = r0.y * r0.z;
    r0.x = (r0.x >= 0 ? r0.y : 0.0);
    oC0 = r0.xxxx * r0.wwww;
}

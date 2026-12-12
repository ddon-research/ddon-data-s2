sampler2D SSShadowDepth__tShadowMapCombine : register(s0);
float4 __tShadowMapCombine__invsize : register(c19);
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

void main(in float4 v0 : TEXCOORD0, in float3 v1 : TEXCOORD1, out float4 oC0 : COLOR0)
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
    r0.xyz = sShadowReceiveParam.__packed0.xyz + -v1;
    r0.x = dot(r0.xyz, r0.xyz);
    r0.x = rsqrt(r0.x);
    r0.x = r0.x * r0.y;
    [branch] if (r0.x < 0.0) {
        r0.x = 0.0;
    } else {
        r0.y = 1.0 / v0.w;
        r1.xyz = r0.yyy * v0.xyz;
        r2.xyz = (-r1.xyz >= 0 ? float3(0.0, 0.0, 0.0) : float3(1.0, 1.0, 1.0));
        r0.z = r2.y * r2.x;
        r0.z = r2.z * r0.z;
        r2.xyz = v0.xyz * r0.yyy + float3(-1.0, -1.0, -1.0);
        r2.xyz = (r2.xyz >= 0 ? float3(0.0, 0.0, 0.0) : float3(1.0, 1.0, 1.0));
        r0.w = r2.y * r2.x;
        r0.w = r2.z * r0.w;
        r0.z = r0.w * r0.z;
        [branch] if (r0.z != -r0.z) {
            r2.xy = v0.xy * r0.yy + -__tShadowMapCombine__invsize.xy;
            r2.zw = float2(0.0, 0.0);
            r2 = tex2Dlod(SSShadowDepth__tShadowMapCombine, r2);
            r3.xyz = float3(0.0, 1.0, -1.0);
            r4 = __tShadowMapCombine__invsize.xyxy * r3.zxzy + r1.xyxy;
            r5 = r4.xyxx * float4(1.0, 1.0, 0.0, 0.0);
            r5 = tex2Dlod(SSShadowDepth__tShadowMapCombine, r5);
            r4 = r4.zwxx * float4(1.0, 1.0, 0.0, 0.0);
            r4 = tex2Dlod(SSShadowDepth__tShadowMapCombine, r4);
            r6 = __tShadowMapCombine__invsize.xyxy * r3.xzxy + r1.xyxy;
            r7 = r6.xyxx * float4(1.0, 1.0, 0.0, 0.0);
            r7 = tex2Dlod(SSShadowDepth__tShadowMapCombine, r7);
            r1.w = 0.0;
            r8 = tex2Dlod(SSShadowDepth__tShadowMapCombine, r1.xyww);
            r6 = r6.zwxx * float4(1.0, 1.0, 0.0, 0.0);
            r6 = tex2Dlod(SSShadowDepth__tShadowMapCombine, r6);
            r3 = __tShadowMapCombine__invsize.xyxy * r3.yzyx + r1.xyxy;
            r9 = r3.xyxx * float4(1.0, 1.0, 0.0, 0.0);
            r9 = tex2Dlod(SSShadowDepth__tShadowMapCombine, r9);
            r3 = r3.zwxx * float4(1.0, 1.0, 0.0, 0.0);
            r3 = tex2Dlod(SSShadowDepth__tShadowMapCombine, r3);
            r10.xy = v0.xy * r0.yy + __tShadowMapCombine__invsize.xy;
            r10.zw = float2(0.0, 0.0);
            r10 = tex2Dlod(SSShadowDepth__tShadowMapCombine, r10);
            r2.y = r5.x;
            r2.z = r4.x;
            r2.xyz = v0.zzz * r0.yyy + -r2.xyz;
            r3.yzw = (r2.xyz >= 0 ? float3(1.0, 1.0, 1.0) : float3(0.0, 0.0, 0.0));
            r7.y = r8.x;
            r7.z = r6.x;
            r4.xyz = v0.zzz * r0.yyy + -r7.xyz;
            r4.xyz = (r4.xyz >= 0 ? float3(1.0, 1.0, 1.0) : float3(0.0, 0.0, 0.0));
            r9.y = r3.x;
            r9.z = r10.x;
            r0.yzw = v0.zzz * r0.yyy + -r9.xyz;
            r0.yzw = (r0.yzw >= 0 ? float3(1.0, 1.0, 1.0) : float3(0.0, 0.0, 0.0));
            r1.xy = r1.xy * sShadowReceiveParam.fShadowMapSize.xy;
            r1.xy = frac(r1.xy);
            r3.xyz = r3.yzw + r4.xyz;
            r2.xyz = (r2.xyz >= 0 ? float3(-1.0, -1.0, -1.0) : float3(-0.0, -0.0, -0.0));
            r0.yzw = r0.yzw + r2.xyz;
            r0.yzw = r0.yzw * r1.xxx + r3.xyz;
            r0.z = r0.z + r0.y;
            r0.y = -r0.y + r0.w;
            r0.y = r0.y * r1.y + r0.z;
            r0.x = r0.y * 0.25;
        } else {
            r0.x = 0.0;
        }
    }
    r0.yzw = -sShadowReceiveParam.__packed0.xyz + v1;
    r1.x = dot(r0.yzw, r0.yzw);
    r1.x = rsqrt(r1.x);
    r1.y = 1.0 / r1.x;
    r0.yzw = r0.yzw * r1.xxx;
    r1.xz = -sShadowReceiveParam.__packed15.yw + sShadowReceiveParam.__packed15.xz;
    r1.y = r1.y + -sShadowReceiveParam.__packed15.y;
    r1.x = 1.0 / r1.x;
    r1.x = saturate(r1.x * r1.y);
    r1.y = r1.x * -2.0 + 3.0;
    r1.x = r1.x * r1.x;
    r1.x = r1.x * r1.y;
    r0.y = dot(r0.yzw, sShadowReceiveParam.__packed1.yzw);
    r0.y = r0.y + -sShadowReceiveParam.__packed15.w;
    r0.z = 1.0 / r1.z;
    r0.y = saturate(r0.z * r0.y);
    r0.z = r0.y * -2.0 + 3.0;
    r0.y = r0.y * r0.y;
    r0.y = r0.y * r0.z;
    r0.y = r0.y * r1.x;
    oC0 = r0.yyyy * r0.xxxx;
}

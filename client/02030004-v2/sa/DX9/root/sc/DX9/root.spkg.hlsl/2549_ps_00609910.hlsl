sampler2D SSShadowVariance__tShadowMapCombine : register(s0);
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

void main(in float3 v0 : TEXCOORD0, in float3 v1 : TEXCOORD1, in float3 v2 : TEXCOORD2, in float4 v3 : TEXCOORD3, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    float4 r3;
    float4 r4;
    r0 = float4(0.0, 0.1, 0.9, 1.0);
    [branch] if (-sShadowReceiveParam.__packed1.z < r0.x) {
        r0.x = 0.0;
    } else {
        [branch] if (v3.w < sShadowReceiveParam.fShadowRange.z) {
            r1.xy = -sShadowReceiveParam.fShadowRange.xy + v3.ww;
            r2.xyz = v2;
            r1.yzw = (r1.yyy >= 0 ? r2.xyz : v1);
            r3.xyz = (r1.xxx >= 0 ? r1.yzw : v0);
            r2.xyz = (r1.xxx >= 0 ? r2.xzy : v1.xzy);
            r1.yz = r0.yy * sShadowReceiveParam.fShadowRange.xy;
            r0.yz = sShadowReceiveParam.fShadowRange.xy * -r0.zz + v3.ww;
            r4.x = 1.0 / r1.y;
            r4.y = 1.0 / r1.z;
            r0.yz = saturate(r0.yz * r4.xy);
            r3.w = 0.0;
            r2.w = 0.0;
            r1.yz = r0.yz * float2(-2.0, -2.0) + float2(3.0, 3.0);
            r0.yz = r0.yz * r0.yz;
            r0.yz = r0.yz * r1.yz;
            r0.y = (r1.x >= 0 ? r0.z : r0.y);
            r1 = tex2Dlod(SSShadowVariance__tShadowMapCombine, r3.xyww);
            r4 = tex2Dlod(SSShadowVariance__tShadowMapCombine, r2.xzww);
            r1.xz = r1.xy;
            r1.yw = r4.xy;
            r1.zw = r1.xy * -r1.xy + r1.zw;
            r2.zw = max(r1.zw, sShadowReceiveParam.__packed21.ww);
            r1.zw = min(r2.zw, float2(1.0, 1.0));
            r2.x = r3.z;
            r1.xy = -r1.xy + r2.xy;
            r2.xy = r1.xy * r1.xy + r1.zw;
            r3.x = 1.0 / r2.x;
            r3.y = 1.0 / r2.y;
            r1.zw = r1.zw * r3.xy;
            r1.xy = (r1.xy >= 0 ? float2(1.0, 1.0) : float2(0.0, 0.0));
            r2.x = log2(r1.z);
            r2.y = log2(r1.w);
            r1.zw = r2.xy * sShadowReceiveParam.__packed22.xx;
            r2.x = exp2(r1.z);
            r2.y = exp2(r1.w);
            r1.zw = -r2.xy + float2(1.0, 1.0);
            r0.z = r1.z * r1.x;
            r1.x = r1.y * r1.w + -r0.z;
            r0.x = r0.y * r1.x + r0.z;
        } else {
            r0.x = 0.0;
        }
    }
    r1.w = sShadowReceiveParam.fShadowRange.w;
    r0.y = v3.w * r1.w + -sShadowReceiveParam.__packed22.y;
    r0.z = v3.w * sShadowReceiveParam.fShadowRange.w + -r0.w;
    r0.z = saturate(r0.z * -5.0);
    r0.w = r0.z * -2.0 + 3.0;
    r0.z = r0.z * r0.z;
    r0.z = r0.z * r0.w;
    r0.y = (r0.y >= 0 ? r0.z : 0.0);
    oC0 = r0.yyyy * r0.xxxx;
}

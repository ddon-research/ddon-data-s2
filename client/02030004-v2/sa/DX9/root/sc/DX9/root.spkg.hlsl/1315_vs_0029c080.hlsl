float4 CBGrassPointShadow__packed0 : register(c34);
float4 fPointMapHalfSize : register(c35);
row_major float4x4 fPointViewProj : register(c23);
float4 fQuantOffset : register(c33);
float4 fQuantScale : register(c32);
float2 fScreenHalfPixelOffset : register(c31);
row_major float4x4 fView : register(c27);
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

void main(in float4 v0 : POSITION0, out float4 o0 : POSITION0, out float4 o1 : TEXCOORD0, out float4 o2 : TEXCOORD1)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0.x = CBGrassPointShadow__packed0.x;
    r0.x = r0.x + sShadowReceiveParam.__packed21.z;
    r1.xyz = fQuantScale.xyz;
    r0.yzw = v0.xyz * r1.xyz + fQuantOffset.xyz;
    r1.xyz = sShadowReceiveParam.__packed1.yzw * -r0.xxx + r0.yzw;
    r2 = r1.yyyy * sShadowReceiveParam.fShadowProjectNear[1];
    r2 = r1.xxxx * sShadowReceiveParam.fShadowProjectNear[0] + r2;
    r1 = r1.zzzz * sShadowReceiveParam.fShadowProjectNear[2] + r2;
    o1 = r1 + sShadowReceiveParam.fShadowProjectNear[3];
    r0.x = r0.z * fView[1].z;
    r0.x = r0.y * fView[0].z + r0.x;
    r0.x = r0.w * fView[2].z + r0.x;
    r0.x = r0.x + fView[3].z;
    o2.w = -r0.x;
    r1 = r0.zzzz * fPointViewProj[1];
    r1 = r0.yyyy * fPointViewProj[0] + r1;
    r1 = r0.wwww * fPointViewProj[2] + r1;
    o2.xyz = r0.yzw;
    r0 = r1 + fPointViewProj[3];
    r1.x = 1.0 / r0.w;
    r0 = r0 * r1.xxxx;
    r0.xy = r0.xy * fPointMapHalfSize.xy;
    o0.zw = r0.zw;
    r0.zw = frac(r0.xy);
    r0.xy = -r0.zw + r0.xy;
    r0.zw = fPointMapHalfSize.zw;
    o0.x = r0.x * r0.z + -fScreenHalfPixelOffset.x;
    o0.y = r0.y * r0.w + fScreenHalfPixelOffset.y;
}

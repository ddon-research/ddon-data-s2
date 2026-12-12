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

void main(in float4 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0.x = 0.0;
    [branch] if (-sShadowReceiveParam.__packed1.z < r0.x) {
        r0.x = 0.0;
    } else {
        r0.y = 1.0 / v0.w;
        r1.xyz = r0.yyy * v0.xyz;
        r1.xyz = (-r1.xyz >= 0 ? float3(0.0, 0.0, 0.0) : float3(1.0, 1.0, 1.0));
        r0.z = r1.y * r1.x;
        r0.z = r1.z * r0.z;
        r1.xyz = v0.xyz * r0.yyy + float3(-1.0, -1.0, -1.0);
        r1.xyz = (r1.xyz >= 0 ? float3(0.0, 0.0, 0.0) : float3(1.0, 1.0, 1.0));
        r0.w = r1.y * r1.x;
        r0.w = r1.z * r0.w;
        r0.z = r0.w * r0.z;
        [branch] if (r0.z != -r0.z) {
            r0.y = v0.z * -r0.y + 1.0;
            r0.x = (r0.y >= 0 ? 0.0 : 1.0);
        } else {
            r0.x = 0.0;
        }
    }
    oC0 = r0.xxxx;
}

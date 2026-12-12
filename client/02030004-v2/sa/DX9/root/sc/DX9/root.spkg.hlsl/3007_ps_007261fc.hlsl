float4 CBMotionBlur__packed0 : register(c10);
float4 CBScreen__packed0 : register(c9);
sampler2D SSPoint__tDepthMap : register(s0);
row_major float4x4 fProjI : register(c1);
row_major float4x4 fVelocityViewProjPF : register(c5);

void main(in float2 v0 : TEXCOORD0, in float2 v1 : TEXCOORD1, out float4 oC0 : COLOR0, out float oDepth : DEPTH)
{
    float4 r0;
    float4 r1;
    r0.xy = fProjI[1].zw * v1.yy;
    r0.xy = v1.xx * fProjI[0].zw + r0.xy;
    r1 = tex2D(SSPoint__tDepthMap, v0);
    r0.z = dot(r1.xyz, float3(1.0, 0.003921569, 1.53787e-5));
    r0.xy = r0.zz * fProjI[2].zw + r0.xy;
    r0.xy = r0.xy + fProjI[3].zw;
    r0.y = 1.0 / r0.y;
    r0.x = r0.y * r0.x;
    oC0.z = -r0.x * CBMotionBlur__packed0.x + -CBMotionBlur__packed0.y;
    r0.xyw = fVelocityViewProjPF[1].xyw * v1.yyy;
    r0.xyw = v1.xxx * fVelocityViewProjPF[0].xyw + r0.xyw;
    r0.xyw = r0.zzz * fVelocityViewProjPF[2].xyw + r0.xyw;
    oDepth = r0.z;
    r0.xyz = r0.xyw + fVelocityViewProjPF[3].xyw;
    r0.z = 1.0 / r0.z;
    r0.xy = r0.xy * r0.zz + CBScreen__packed0.xy;
    r0.xy = r0.xy * -CBScreen__packed0.zw + v0;
    r1.xy = max(r0.xy, -CBMotionBlur__packed0.zz);
    r0.xy = min(CBMotionBlur__packed0.zz, r1.xy);
    r0.w = CBMotionBlur__packed0.w;
    oC0.xy = r0.xy * r0.ww + float2(0.5019608, 0.5019608);
    oC0.w = 1.0;
}

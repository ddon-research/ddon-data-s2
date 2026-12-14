float4 CBPrimitiveEx__packed2 : register(c7);
float4 CBROPTest__packed0 : register(c6);
float4 CBScreen__packed1 : register(c5);
sampler2D SSLinear__tPrimSceneMap : register(s2);
sampler2D SSPoint__tPrimDepthMap : register(s1);
sampler2D SSWrapLinear__tBaseMap : register(s0);
float4 fPrimSceneUVClamp : register(c8);
row_major float4x4 fViewProj : register(c1);

void main(in float4 v0 : TEXCOORD0, in float4 v1 : TEXCOORD1, in float3 v2 : TEXCOORD2, in float2 v3 : TEXCOORD3, in float2 vPos : VPOS, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    float4 r3;
    float4 r4;
    r0.xy = float2(0.5, 0.5) + vPos;
    r1 = tex2D(SSWrapLinear__tBaseMap, v3);
    r4.zw = float2(0.5, 0.0);
    r0.zw = r1.xy * r1.xy + float2(-0.5, -0.5);
    r2.xy = fViewProj[1].zw * v2.yy;
    r2.xy = v2.xx * fViewProj[0].zw + r2.xy;
    r2.xy = v2.zz * fViewProj[2].zw + r2.xy;
    r2.xy = r2.xy + fViewProj[3].zw;
    r0.zw = r0.zw * v1.ww;
    r2.zw = r0.xy * CBScreen__packed1.zw + r0.zw;
    r3.xy = max(r2.zw, fPrimSceneUVClamp.xy);
    r4.xy = min(fPrimSceneUVClamp.zw, r3.xy);
    r3 = tex2Dlod(SSPoint__tPrimDepthMap, r4);
    r2.z = dot(r3.xyz, float3(1.0, 0.003921569, 1.53787e-5));
    r2.y = 1.0 / r2.y;
    r2.x = r2.x * -r2.y + r2.z;
    r2.x = r2.x + -CBPrimitiveEx__packed2.w;
    r0.zw = (r2.xx >= 0 ? r0.zw : float2(0.0, 0.0));
    r0.xy = r0.xy * CBScreen__packed1.zw + r0.zw;
    r2.xy = max(r0.xy, fPrimSceneUVClamp.xy);
    r0.xy = min(fPrimSceneUVClamp.zw, r2.xy);
    r0 = tex2D(SSLinear__tPrimSceneMap, r0.xy);
    r1.xyz = r0.xyz * r0.xyz;
    r0 = r1 * v0;
    r1.x = v0.w * -r1.w + CBROPTest__packed0.x;
    r1 = (r1.xxxx >= 0 ? float4(-1.0, -1.0, -1.0, -1.0) : float4(-0.0, -0.0, -0.0, -0.0));
    clip(r1.xyzw);
    oC0.xyz = sqrt(r0.xyz);
    oC0.w = r0.w;
}

float4 CBROPTest__packed0 : register(c6);
float4 CBScreen__packed1 : register(c5);
sampler2D SSLinear__tPrimSceneMap : register(s1);
sampler2D SSPoint__tPrimDepthMap : register(s2);
sampler2D SSWrapLinear__tBaseMap : register(s0);
float3 fPrimLvCorrValue : register(c8);
float4 fPrimSceneUVClamp : register(c7);
row_major float4x4 fProj : register(c1);

void main(in float4 v0 : TEXCOORD0, in float4 v1 : TEXCOORD1, in float4 v2 : TEXCOORD2, in float3 v3 : TEXCOORD3, in float2 v4 : TEXCOORD4, in float2 vPos : VPOS, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0.xy = float2(0.5, 0.5) + vPos;
    r0.xy = r0.xy * CBScreen__packed1.zw;
    r1 = tex2D(SSWrapLinear__tBaseMap, v4);
    r0.zw = r1.xy * r1.xy + float2(-0.5, -0.5);
    r0.zw = r0.zw * v1.ww + r0.xy;
    r2.xy = max(r0.zw, fPrimSceneUVClamp.xy);
    r0.zw = min(fPrimSceneUVClamp.zw, r2.xy);
    r2 = tex2D(SSLinear__tPrimSceneMap, r0.zw);
    r1.xyz = r2.xyz * r2.xyz;
    r1 = r1 * v0;
    r0 = tex2D(SSPoint__tPrimDepthMap, r0.xy);
    r0.x = dot(r0.xyz, float3(1.0, 0.003921569, 1.53787e-5));
    r0.x = r0.x + fProj[2].z;
    r0.x = 1.0 / r0.x;
    r0.x = fProj[3].z * r0.x + -v3.z;
    r0.x = abs(r0.x) * v2.w;
    r2.x = min(r0.x, 1.0);
    r0.x = r1.w * r2.x + -fPrimLvCorrValue.x;
    r0.y = -fPrimLvCorrValue.x + fPrimLvCorrValue.y;
    r0.y = 1.0 / r0.y;
    r0.x = saturate(r0.y * r0.x);
    r0.y = -r0.x + CBROPTest__packed0.x;
    r2 = (r0.yyyy >= 0 ? float4(-1.0, -1.0, -1.0, -1.0) : float4(-0.0, -0.0, -0.0, -0.0));
    clip(r2.xyzw);
    r0.y = rsqrt(r1.x);
    r0.z = rsqrt(r1.y);
    r0.w = rsqrt(r1.z);
    oC0.x = 1.0 / r0.y;
    oC0.y = 1.0 / r0.z;
    oC0.z = 1.0 / r0.w;
    oC0.w = r0.x;
}

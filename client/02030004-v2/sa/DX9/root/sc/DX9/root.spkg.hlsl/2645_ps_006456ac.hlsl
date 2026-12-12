float4 CBROPTest__packed0 : register(c2);
float4 CBScreen__packed1 : register(c1);
sampler2D SSLinear__tPrimSceneMap : register(s1);
sampler2D SSWrapLinear__tBaseMap : register(s0);
float3 fPrimLvCorrValue : register(c4);
float4 fPrimSceneUVClamp : register(c3);

void main(in float4 v0 : TEXCOORD0, in float4 v1 : TEXCOORD1, in float2 v2 : TEXCOORD2, in float2 vPos : VPOS, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0.xy = float2(0.5, 0.5) + vPos;
    r1 = tex2D(SSWrapLinear__tBaseMap, v2);
    r0.zw = r1.xy * float2(2.0, 2.0) + float2(-1.5, -1.5);
    r0.zw = r0.zw * v1.ww;
    r0.xy = r0.xy * CBScreen__packed1.zw + r0.zw;
    r1.xy = max(r0.xy, fPrimSceneUVClamp.xy);
    r0.xy = min(fPrimSceneUVClamp.zw, r1.xy);
    r0 = tex2D(SSLinear__tPrimSceneMap, r0.xy);
    r0.xyz = r0.xyz * r0.xyz;
    r0.xyz = r0.xyz * v0.xyz;
    r0.w = v0.w * r1.w + -fPrimLvCorrValue.x;
    r1.x = -fPrimLvCorrValue.x + fPrimLvCorrValue.y;
    r1.x = 1.0 / r1.x;
    r0.w = saturate(r0.w * r1.x);
    r0.w = r0.w * fPrimLvCorrValue.z;
    r0.w = r0.w * -5.77078;
    r0.w = exp2(r0.w);
    r0.w = -r0.w + 1.0;
    r1.x = -r0.w + CBROPTest__packed0.x;
    r1 = (r1.xxxx >= 0 ? float4(-1.0, -1.0, -1.0, -1.0) : float4(-0.0, -0.0, -0.0, -0.0));
    clip(r1.xyzw);
    r0.x = rsqrt(r0.x);
    r0.y = rsqrt(r0.y);
    r0.z = rsqrt(r0.z);
    oC0.x = 1.0 / r0.x;
    oC0.y = 1.0 / r0.y;
    oC0.z = 1.0 / r0.z;
    oC0.w = r0.w;
}

float4 CBHDRFactor__packed0 : register(c5);
float4 CBROPTest__packed0 : register(c7);
float4 CBScreen__packed1 : register(c6);
sampler2D SSPoint__tPrimDepthMap : register(s1);
sampler2D SSWrapLinear__tBaseMap : register(s0);
float3 fPrimLvCorrValue : register(c8);
row_major float4x4 fProj : register(c1);

void main(in float4 v0 : TEXCOORD0, in float3 v1 : TEXCOORD1, in float3 v2 : TEXCOORD2, in float4 v3 : TEXCOORD3, in float3 v4 : TEXCOORD4, in float2 v5 : TEXCOORD5, in float2 vPos : VPOS, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0.xy = float2(0.5, 0.5) + vPos;
    r0.xy = r0.xy * CBScreen__packed1.zw;
    r1 = tex2D(SSWrapLinear__tBaseMap, v5);
    r1.xyz = r1.xyz * r1.xyz;
    r1 = r1 * v0;
    r0 = tex2D(SSPoint__tPrimDepthMap, r0.xy);
    r0.x = dot(r0.xyz, float3(1.0, 0.003921569, 1.53787e-5));
    r0.x = r0.x + fProj[2].z;
    r0.x = 1.0 / r0.x;
    r0.x = fProj[3].z * r0.x + -v4.z;
    r0.xy = abs(r0.xx) * v3.ww + float2(-1.0, -0.5);
    r0.y = abs(r0.y) * -2.0 + 1.0;
    r0.y = r0.y * r1.w;
    r0.x = (r0.x >= 0 ? 0.0 : r0.y);
    r0.x = r0.x + -fPrimLvCorrValue.x;
    r0.y = -fPrimLvCorrValue.x + fPrimLvCorrValue.y;
    r0.y = 1.0 / r0.y;
    r0.x = saturate(r0.y * r0.x);
    r0.x = r0.x * fPrimLvCorrValue.z;
    r0.x = r0.x * -5.77078;
    r0.x = exp2(r0.x);
    r0.x = -r0.x + 1.0;
    r0.y = -r0.x + CBROPTest__packed0.x;
    r2 = (r0.yyyy >= 0 ? float4(-1.0, -1.0, -1.0, -1.0) : float4(-0.0, -0.0, -0.0, -0.0));
    clip(r2.xyzw);
    r0.yzw = min(v2, float3(1.0, 1.0, 1.0));
    r0.yzw = r1.xyz * r0.yzw + v1;
    r0.yzw = r0.yzw * CBHDRFactor__packed0.xxx;
    r0.y = rsqrt(r0.y);
    r0.z = rsqrt(r0.z);
    r0.w = rsqrt(r0.w);
    oC0.x = 1.0 / r0.y;
    oC0.y = 1.0 / r0.z;
    oC0.z = 1.0 / r0.w;
    oC0.w = r0.x;
}

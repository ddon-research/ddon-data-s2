float4 CBHDRFactor__packed0 : register(c1);
float4 CBROPTest__packed0 : register(c2);
sampler2D SSWrapLinear__tBaseMap : register(s0);
float3 fPrimLvCorrColorConst : register(c3);
float3 fPrimLvCorrValue : register(c4);

void main(in float4 v0 : TEXCOORD0, in float3 v1 : TEXCOORD1, in float3 v2 : TEXCOORD2, in float2 v3 : TEXCOORD3, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0 = tex2D(SSWrapLinear__tBaseMap, v3);
    r0.xyz = r0.xyz * r0.xyz;
    r0 = r0 * v0;
    r1.x = dot(fPrimLvCorrColorConst, r0.xyz);
    r1.x = r1.x + -fPrimLvCorrValue.x;
    r1.y = -fPrimLvCorrValue.x + fPrimLvCorrValue.y;
    r1.y = 1.0 / r1.y;
    r1.x = saturate(r1.y * r1.x);
    r1.x = -r1.x + 1.0;
    r1.x = r1.x * fPrimLvCorrValue.z;
    r1.x = r1.x * 5.77078;
    r1.x = exp2(r1.x);
    r1.y = r0.w * r1.x;
    r0.w = r0.w * -r1.x + CBROPTest__packed0.x;
    r2 = (r0.wwww >= 0 ? float4(-1.0, -1.0, -1.0, -1.0) : float4(-0.0, -0.0, -0.0, -0.0));
    clip(r2.xyzw);
    r1.xzw = min(v2, float3(1.0, 1.0, 1.0));
    r0.xyz = r0.xyz * r1.xzw + v1;
    r0.xyz = r0.xyz * CBHDRFactor__packed0.xxx;
    r0.x = rsqrt(r0.x);
    r0.y = rsqrt(r0.y);
    r0.z = rsqrt(r0.z);
    oC0.x = 1.0 / r0.x;
    oC0.y = 1.0 / r0.y;
    oC0.z = 1.0 / r0.z;
    oC0.w = r1.y;
}

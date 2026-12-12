float4 CBHDRFactor__packed0 : register(c1);
float4 CBROPTest__packed0 : register(c2);
sampler2D SSWrapLinear__tBaseMap : register(s0);
float4 fPrimLightColor : register(c4);
float4 fPrimLightEntity : register(c3);

void main(in float4 v0 : TEXCOORD0, in float3 v1 : TEXCOORD1, in float3 v2 : TEXCOORD2, in float3 v3 : TEXCOORD3, in float2 v4 : TEXCOORD4, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0 = tex2D(SSWrapLinear__tBaseMap, v4);
    r0.xyz = r0.xyz * r0.xyz;
    r1 = r0 * v0;
    r0.x = v0.w * -r0.w + CBROPTest__packed0.x;
    r0 = (r0.xxxx >= 0 ? float4(-1.0, -1.0, -1.0, -1.0) : float4(-0.0, -0.0, -0.0, -0.0));
    clip(r0.xyzw);
    r0.xyz = fPrimLightEntity.xyz + -v3;
    r0.x = dot(r0.xyz, r0.xyz);
    r0.x = rsqrt(r0.x);
    r0.x = 1.0 / r0.x;
    r0.x = r0.x + -fPrimLightEntity.w;
    r0.y = r0.x * fPrimLightColor.w;
    r0.y = r0.y * -1.442695;
    r0.y = exp2(r0.y);
    r0.x = (r0.x >= 0 ? r0.y : 1.0);
    r2.xyz = lerp(fPrimLightColor.xyz, r1.xyz, r0.xxx);
    r0.xyz = min(v2, float3(1.0, 1.0, 1.0));
    r0.xyz = r2.xyz * r0.xyz + v1;
    r0.xyz = r0.xyz * CBHDRFactor__packed0.xxx;
    r0.x = rsqrt(r0.x);
    r0.y = rsqrt(r0.y);
    r0.z = rsqrt(r0.z);
    oC0.x = 1.0 / r0.x;
    oC0.y = 1.0 / r0.y;
    oC0.z = 1.0 / r0.z;
    oC0.w = r1.w;
}

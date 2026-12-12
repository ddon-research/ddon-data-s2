float4 CBFog__packed0 : register(c5);
float4 CBFog__packed1 : register(c6);
float4 CBFog__packed2 : register(c7);
float4 CBFog__packed4 : register(c8);
float4 CBHDRFactor__packed0 : register(c1);
float4 CBMaterial__packed0 : register(c3);
float4 Globals__packed0 : register(c4);
sampler2D SSAlbedoMap__tAlbedoMap : register(s0);
float fGlobalTransparency : register(c2);
float3 fPrimLvCorrValue : register(c9);

void main(in float2 v0 : COLOR0, in float4 v1 : TEXCOORD0, in float4 v2 : TEXCOORD1, in float2 v3 : TEXCOORD2, in float2 v4 : TEXCOORD3, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0.x = -CBFog__packed1.z + v0.y;
    r0.x = saturate(r0.x * CBFog__packed1.w);
    r0.x = r0.x * CBFog__packed0.w;
    r0.y = -CBFog__packed1.x + v3.y;
    r0.y = saturate(r0.y * CBFog__packed1.y);
    r0.y = r0.y * CBFog__packed2.w;
    r0.xy = r0.xy * CBFog__packed4.yz;
    r1.x = max(r0.x, r0.y);
    r0 = tex2D(SSAlbedoMap__tAlbedoMap, v4);
    r0.w = r0.w * v1.w;
    r0.xyz = r0.xyz * r0.xyz;
    r0.xyz = r0.xyz * Globals__packed0.yzw;
    r0.w = r0.w * CBMaterial__packed0.w;
    r0.w = r0.w * fGlobalTransparency;
    r0.w = r1.x * -r0.w + r0.w;
    r0.w = r0.w + -fPrimLvCorrValue.x;
    r1.x = -fPrimLvCorrValue.x + fPrimLvCorrValue.y;
    r1.x = 1.0 / r1.x;
    r0.w = saturate(r0.w * r1.x);
    r0.w = r0.w * fPrimLvCorrValue.z;
    r0.w = r0.w * -5.77078;
    r0.w = exp2(r0.w);
    oC0.w = -r0.w + 1.0;
    r1.xyz = CBMaterial__packed0.xyz * v1.xyz;
    r1.xyz = r1.xyz * v2.www;
    r0.xyz = r0.xyz * r1.xyz;
    r0.xyz = r0.xyz * CBHDRFactor__packed0.xxx;
    r0.x = rsqrt(r0.x);
    oC0.x = 1.0 / r0.x;
    r0.x = rsqrt(r0.y);
    r0.y = rsqrt(r0.z);
    oC0.z = 1.0 / r0.y;
    oC0.y = 1.0 / r0.x;
}

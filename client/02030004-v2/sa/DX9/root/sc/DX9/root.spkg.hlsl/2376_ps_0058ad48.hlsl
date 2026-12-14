float4 CBAmbient__packed9 : register(c12);
float4 CBFog__packed0 : register(c13);
float4 CBFog__packed1 : register(c14);
float4 CBFog__packed2 : register(c15);
float4 CBFog__packed4 : register(c16);
float4 CBHDRFactor__packed0 : register(c7);
float4 CBMaterial__packed0 : register(c10);
float4 CBScreen__packed1 : register(c8);
float4 Globals__packed0 : register(c11);
sampler2D SSAlbedoMap__tAlbedoMap : register(s0);
sampler2D SSPoint__tLightAccumulationTexture0 : register(s1);
float fGlobalTransparency : register(c9);
struct sLightParamDL0_t
{
    float4 __packed0;
    float4 __packed1;
    float4 __packed2;
    float4 fAttenuation;
    float4 fAttenuation2;
    row_major float3x4 fLightRangeMat;
    row_major float4x4 fLightProjMat;
};
sLightParamDL0_t sLightParamDL0 : register(c1);
struct sLightParamDL1_t
{
    float4 __packed0;
    float4 __packed1;
    float4 __packed2;
    float4 fAttenuation;
    float4 fAttenuation2;
    row_major float3x4 fLightRangeMat;
    row_major float4x4 fLightProjMat;
};
sLightParamDL1_t sLightParamDL1 : register(c4);

void main(in float2 v0 : COLOR0, in float4 v1 : TEXCOORD0, in float4 v2 : TEXCOORD1, in float2 v3 : TEXCOORD2, in float2 v4 : TEXCOORD3, in float2 vPos : VPOS, in float vFace : VFACE, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    float4 r3;
    r0 = tex2D(SSAlbedoMap__tAlbedoMap, v4);
    r0.w = r0.w * v1.w;
    r0.xyz = r0.xyz * r0.xyz;
    r0.xyz = r0.xyz * Globals__packed0.yzw;
    r0.w = r0.w * CBMaterial__packed0.w;
    oC0.w = r0.w * fGlobalTransparency;
    r1.xy = float2(0.5, 0.5) + vPos;
    r1.xy = r1.xy * CBScreen__packed1.zw;
    r1 = tex2D(SSPoint__tLightAccumulationTexture0, r1.xy);
    r2.x = log2(r1.x);
    r2.y = log2(r1.y);
    r2.z = log2(r1.z);
    r1.xyz = min(-r2.xyz, float3(8.0, 8.0, 8.0));
    r2.xyz = sLightParamDL0.__packed2.www * sLightParamDL0.__packed2.xyz;
    r3.xyz = (vFace.xxx >= 0 ? -v2.xyz : v2.xyz);
    r0.w = dot(r3.xyz, sLightParamDL0.__packed1.xyz);
    r1.w = dot(r3.xyz, sLightParamDL1.__packed1.xyz);
    r2.xyz = r0.www * r2.xyz;
    r2.xyz = (r0.www >= 0 ? r2.xyz : float3(0.0, 0.0, 0.0));
    r1.xyz = r1.xyz * CBAmbient__packed9.xxx + r2.xyz;
    r2.xyz = sLightParamDL1.__packed2.www * sLightParamDL1.__packed2.xyz;
    r2.xyz = r1.www * r2.xyz;
    r2.xyz = (r1.www >= 0 ? r2.xyz : float3(0.0, 0.0, 0.0));
    r1.xyz = r1.xyz + r2.xyz;
    r1.xyz = r1.xyz + v1.xyz;
    r1.xyz = r1.xyz * CBMaterial__packed0.xyz;
    r1.xyz = r1.xyz * v2.www;
    r0.xyz = r0.xyz * r1.xyz;
    r1.xyz = r1.xyz * CBFog__packed4.xxx;
    r0.w = -CBFog__packed1.z + v0.y;
    r0.w = saturate(r0.w * CBFog__packed1.w);
    r0.w = r0.w * CBFog__packed0.w;
    r1.w = 1.0;
    r2.x = r0.w * -CBFog__packed4.y + r1.w;
    r0.w = r0.w * CBFog__packed4.y;
    r2.yzw = r0.www * CBFog__packed0.xyz;
    r0.w = -CBFog__packed1.x + v3.y;
    r0.w = saturate(r0.w * CBFog__packed1.y);
    r0.w = r0.w * CBFog__packed2.w;
    r1.w = r0.w * -CBFog__packed4.z + r1.w;
    r0.w = r0.w * CBFog__packed4.z;
    r3.xyz = lerp(r2.yzw, CBFog__packed2.xyz, r0.www);
    r1.xyz = r2.xxx * r1.www + r1.xyz;
    r2.xyz = min(r1.xyz, float3(1.0, 1.0, 1.0));
    r0.xyz = r0.xyz * r2.xyz + r3.xyz;
    r0.xyz = r0.xyz * CBHDRFactor__packed0.xxx;
    oC0.xyz = sqrt(r0.xyz);
}

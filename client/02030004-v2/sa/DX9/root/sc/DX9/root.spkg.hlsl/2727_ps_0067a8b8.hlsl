float4 CBFog__packed0 : register(c11);
float4 CBFog__packed1 : register(c12);
float4 CBFog__packed2 : register(c13);
float4 CBFog__packed4 : register(c14);
float4 CBHDRFactor__packed0 : register(c5);
float4 CBMaterial__packed0 : register(c8);
float4 CBMaterial__packed1 : register(c9);
float4 CBScreen__packed1 : register(c6);
float4 Globals__packed0 : register(c10);
sampler2D SSAlbedoMap__tAlbedoMap : register(s0);
sampler2D SSPoint__tDepthMap : register(s1);
float fGlobalTransparency : register(c7);
row_major float4x4 fProj : register(c1);

void main(in float2 v0 : COLOR0, in float4 v1 : TEXCOORD0, in float4 v2 : TEXCOORD1, in float2 v3 : TEXCOORD2, in float2 v4 : TEXCOORD3, in float2 vPos : VPOS, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0.xy = float2(0.5, 0.5) + vPos;
    r0.xy = r0.xy * CBScreen__packed1.zw;
    r0 = tex2D(SSPoint__tDepthMap, r0.xy);
    r0.x = dot(r0.xyz, float3(1.0, 0.003921569, 1.53787e-5));
    r0.x = r0.x + fProj[2].z;
    r0.x = 1.0 / r0.x;
    r0.x = fProj[3].z * r0.x + -v0.y;
    r0.x = abs(r0.x) / CBMaterial__packed1.w;
    r1.x = min(r0.x, 1.0);
    r0.x = -CBFog__packed1.z + v0.y;
    r0.x = saturate(r0.x * CBFog__packed1.w);
    r0.x = r0.x * CBFog__packed0.w;
    r0.y = -CBFog__packed1.x + v3.y;
    r0.y = saturate(r0.y * CBFog__packed1.y);
    r0.y = r0.y * CBFog__packed2.w;
    r0.xy = r0.xy * CBFog__packed4.yz;
    r1.y = max(r0.x, r0.y);
    r0 = tex2D(SSAlbedoMap__tAlbedoMap, v4);
    r0.w = r0.w * v1.w;
    r0.xyz = r0.xyz * r0.xyz;
    r0.xyz = r0.xyz * Globals__packed0.yzw;
    r0.w = r0.w * CBMaterial__packed0.w;
    r0.w = r0.w * fGlobalTransparency;
    r0.w = r1.y * -r0.w + r0.w;
    oC0.w = r1.x * r0.w;
    r1.xyz = CBMaterial__packed0.xyz * v1.xyz;
    r1.xyz = r1.xyz * v2.www;
    r0.xyz = r0.xyz * r1.xyz;
    r0.xyz = r0.xyz * CBHDRFactor__packed0.xxx;
    oC0.xyz = sqrt(r0.xyz);
}

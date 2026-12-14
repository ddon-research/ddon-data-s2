float4 CBFog__packed0 : register(c6);
float4 CBFog__packed1 : register(c7);
float4 CBFog__packed2 : register(c8);
float4 CBFog__packed4 : register(c9);
float4 CBHDRFactor__packed0 : register(c1);
float4 CBMaterial__packed0 : register(c4);
float4 CBViewProjection__packed5 : register(c3);
float4 Globals__packed0 : register(c5);
sampler2D SSAlbedoMap__tAlbedoMap : register(s0);
float fGlobalTransparency : register(c2);
float2 fPrimModelAlpha : register(c10);

void main(in float2 v0 : COLOR0, in float4 v1 : TEXCOORD0, in float4 v2 : TEXCOORD1, in float2 v3 : TEXCOORD2, in float2 v4 : TEXCOORD3, in float vFace : VFACE, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0.xyz = (vFace.xxx >= 0 ? -v2.xyz : v2.xyz);
    r1.xyz = normalize(r0.xyz).xyz;
    r0.x = dot(-CBViewProjection__packed5.xyz, r1.xyz);
    r0.x = r0.x + -fPrimModelAlpha.x;
    r0.y = -fPrimModelAlpha.x + fPrimModelAlpha.y;
    r0.x = saturate(r0.x / r0.y);
    r0.y = r0.x * -2.0 + 3.0;
    r0.x = r0.x * r0.x;
    r0.x = r0.x * r0.y;
    r0.y = -CBFog__packed1.z + v0.y;
    r0.y = saturate(r0.y * CBFog__packed1.w);
    r0.y = r0.y * CBFog__packed0.w;
    r0.z = -CBFog__packed1.x + v3.y;
    r0.z = saturate(r0.z * CBFog__packed1.y);
    r0.z = r0.z * CBFog__packed2.w;
    r0.yz = r0.yz * CBFog__packed4.yz;
    r1.x = max(r0.y, r0.z);
    r2 = tex2D(SSAlbedoMap__tAlbedoMap, v4);
    r0.y = r2.w * v1.w;
    r1.yzw = r2.xyz * r2.xyz;
    r1.yzw = r1.yzw * Globals__packed0.yzw;
    r0.y = r0.y * CBMaterial__packed0.w;
    r0.y = r0.y * fGlobalTransparency;
    r0.y = r1.x * -r0.y + r0.y;
    oC0.w = r0.x * r0.y;
    r0.xyz = CBMaterial__packed0.xyz * v1.xyz;
    r0.xyz = r0.xyz * v2.www;
    r0.xyz = r0.xyz * r1.yzw;
    r0.xyz = r0.xyz * CBHDRFactor__packed0.xxx;
    oC0.xyz = sqrt(r0.xyz);
}

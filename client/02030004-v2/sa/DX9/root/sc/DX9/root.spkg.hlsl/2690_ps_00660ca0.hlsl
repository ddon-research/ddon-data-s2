float4 CBFog__packed0 : register(c5);
float4 CBFog__packed1 : register(c6);
float4 CBFog__packed2 : register(c7);
float4 CBFog__packed4 : register(c8);
float4 CBHDRFactor__packed0 : register(c1);
float4 CBMaterial__packed0 : register(c3);
float4 Globals__packed0 : register(c4);
sampler2D SSAlbedoMap__tAlbedoMap : register(s0);
sampler2D SSTransparencyMap__tTransparencyMap : register(s1);
float fGlobalTransparency : register(c2);

void main(in float2 v0 : COLOR0, in float4 v1 : TEXCOORD0, in float4 v2 : TEXCOORD1, in float2 v3 : TEXCOORD2, in float2 v4 : TEXCOORD3, in float4 v5 : TEXCOORD4, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    float4 r3;
    r0 = tex2D(SSTransparencyMap__tTransparencyMap, v5.zw);
    r1 = tex2D(SSAlbedoMap__tAlbedoMap, v4);
    r0.x = r1.w * v1.w;
    r1.xyz = r1.xyz * r1.xyz;
    r1.xyz = r1.xyz * Globals__packed0.yzw;
    r0.x = r0.y * r0.x;
    r0.x = r0.x * CBMaterial__packed0.w;
    oC0.w = r0.x * fGlobalTransparency;
    r0.xyz = CBMaterial__packed0.xyz * v1.xyz;
    r0.xyz = r0.xyz * v2.www;
    r1.xyz = r0.xyz * r1.xyz;
    r0.xyz = r0.xyz * CBFog__packed4.xxx;
    r0.w = -CBFog__packed1.z + v0.y;
    r0.w = saturate(r0.w * CBFog__packed1.w);
    r0.w = r0.w * CBFog__packed0.w;
    r1.w = r0.w * CBFog__packed4.y;
    r2.yz = CBFog__packed4.yz;
    r0.w = r0.w * -r2.y + 1.0;
    r2.xyw = r1.www * CBFog__packed0.xyz;
    r1.w = -CBFog__packed1.x + v3.y;
    r1.w = saturate(r1.w * CBFog__packed1.y);
    r1.w = r1.w * CBFog__packed2.w;
    r3.x = r1.w * CBFog__packed4.z;
    r1.w = r1.w * -r2.z + 1.0;
    r0.xyz = r0.www * r1.www + r0.xyz;
    r3.yzw = min(r0.xyz, float3(1.0, 1.0, 1.0));
    r0.xyz = lerp(r2.xyw, CBFog__packed2.xyz, r3.xxx);
    r0.xyz = r1.xyz * r3.yzw + r0.xyz;
    r0.xyz = r0.xyz * CBHDRFactor__packed0.xxx;
    oC0.xyz = sqrt(r0.xyz);
}

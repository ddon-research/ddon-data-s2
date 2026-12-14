float4 CBFog__packed0 : register(c6);
float4 CBFog__packed1 : register(c7);
float4 CBFog__packed2 : register(c8);
float4 CBFog__packed4 : register(c9);
float4 CBHDRFactor__packed0 : register(c1);
float4 CBMaterial__packed0 : register(c3);
float4 Globals__packed0 : register(c4);
sampler2D SSAlbedoMap__tAlbedoBlendMap : register(s1);
sampler2D SSAlbedoMap__tAlbedoMap : register(s0);
sampler2D SSTransparencyMap__tTransparencyMap : register(s2);
float4 fAlbedoBlendColor : register(c5);
float fGlobalTransparency : register(c2);

void main(in float2 v0 : COLOR0, in float4 v1 : TEXCOORD0, in float4 v2 : TEXCOORD1, in float2 v3 : TEXCOORD2, in float4 v4 : TEXCOORD3, in float4 v5 : TEXCOORD4, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0.x = -CBFog__packed1.z + v0.y;
    r0.x = saturate(r0.x * CBFog__packed1.w);
    r0.x = r0.x * CBFog__packed0.w;
    r0.y = -CBFog__packed1.x + v3.y;
    r0.y = saturate(r0.y * CBFog__packed1.y);
    r0.y = r0.y * CBFog__packed2.w;
    r0.xy = r0.xy * CBFog__packed4.yz;
    r1.x = max(r0.x, r0.y);
    r0 = tex2D(SSTransparencyMap__tTransparencyMap, v5.zw);
    r2 = tex2D(SSAlbedoMap__tAlbedoMap, v4.xy);
    r0.x = r2.w * v1.w;
    r1.yzw = r2.xyz * r2.xyz;
    r0.x = r0.y * r0.x;
    r0.x = r0.x * CBMaterial__packed0.w;
    r0.x = r0.x * fGlobalTransparency;
    oC0.w = r1.x * -r0.x + r0.x;
    r0 = tex2D(SSAlbedoMap__tAlbedoBlendMap, v4.zw);
    r0.xyz = r0.xyz * r0.xyz;
    r0.xyz = r0.xyz * fAlbedoBlendColor.xyz;
    r0.xyz = r0.xyz * fAlbedoBlendColor.www;
    r0.xyz = r0.www * r0.xyz;
    r0.xyz = r1.yzw * Globals__packed0.yzw + r0.xyz;
    r1.xyz = CBMaterial__packed0.xyz * v1.xyz;
    r1.xyz = r1.xyz * v2.www;
    r0.xyz = r0.xyz * r1.xyz;
    r0.xyz = r0.xyz * CBHDRFactor__packed0.xxx;
    oC0.xyz = sqrt(r0.xyz);
}

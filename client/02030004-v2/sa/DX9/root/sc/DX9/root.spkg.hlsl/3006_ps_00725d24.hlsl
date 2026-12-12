float4 CBBurnCommon__packed0 : register(c4);
float4 CBDissolve__packed0 : register(c8);
float4 CBMaterial__packed0 : register(c3);
float4 CBROPTest__packed0 : register(c1);
sampler2D SSAlbedoMap__tAlbedoBurnMap : register(s1);
sampler2D SSAlbedoMap__tAlbedoMap : register(s0);
sampler2D SSDisolveMap__tNoise : register(s2);
float3 fAppClipMask : register(c7);
float fGlobalTransparency : register(c2);
float3 fPlaneNormal : register(c5);
float3 fPlanePoint : register(c6);

void main(in float2 v0 : COLOR0, in float4 v1 : TEXCOORD0, in float3 v2 : TEXCOORD1, in float2 v3 : TEXCOORD2, in float2 vPos : VPOS, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0 = tex2D(SSAlbedoMap__tAlbedoMap, v3);
    r1 = tex2D(SSAlbedoMap__tAlbedoBurnMap, v3);
    r1 = r1.wwww + -CBBurnCommon__packed0.wwww;
    clip(r1.xyzw);
    r0.x = r0.w * v1.w;
    r0.y = r0.x * CBMaterial__packed0.w;
    r1.xyz = fAppClipMask.yyy * v2;
    r2.xyz = fPlanePoint;
    r1.xyz = r2.xyz * fAppClipMask.xxx + r1.xyz;
    r1.xyz = r1.xyz + -fPlanePoint;
    r1 = dot(r1.xyz, fPlaneNormal);
    clip(r1.xyzw);
    r0.w = CBMaterial__packed0.w;
    r0.x = r0.x * -r0.w + CBROPTest__packed0.x;
    r1 = (r0.xxxx >= 0 ? float4(-1.0, -1.0, -1.0, -1.0) : float4(-0.0, -0.0, -0.0, -0.0));
    clip(r1.xyzw);
    r0.xz = float2(0.5, 0.5) + vPos;
    r0.xz = r0.xz * CBDissolve__packed0.xy;
    r1 = tex2D(SSDisolveMap__tNoise, r0.xz);
    r0.x = r0.y * fGlobalTransparency + -r1.x;
    r0.x = r0.x + -CBDissolve__packed0.z;
    r0 = r0.xxxx + float4(1.0, 1.0, 1.0, 1.0);
    clip(r0.xyzw);
    r0.x = 1.0 / v0.y;
    r0.x = r0.x * v0.x;
    r0.xyz = r0.xxx * float3(1.0, 255.0, 65025.0);
    r0.xyz = frac(r0.xyz);
    oC0.xyz = r0.yzz * float3(-0.003921569, -0.003921569, -0.0) + r0.xyz;
    oC0.w = CBROPTest__packed0.y;
}

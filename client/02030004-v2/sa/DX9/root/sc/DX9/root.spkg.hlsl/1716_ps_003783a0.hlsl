float4 CBBurnCommon__packed0 : register(c6);
float4 CBDissolve__packed0 : register(c10);
float4 CBMaterial__packed0 : register(c3);
float4 CBROPTest__packed0 : register(c1);
float4 Globals__packed8 : register(c5);
sampler2D SSAlbedoMap__tAlbedoBurnMap : register(s2);
sampler2D SSAlbedoMap__tAlbedoMap : register(s1);
sampler2D SSDisolveMap__tNoise : register(s3);
sampler2D SSWrapLinear__tIndirectMap : register(s0);
float3 fAppClipMask : register(c9);
float3 fDDMaterialFactor : register(c4);
float fGlobalTransparency : register(c2);
float3 fPlaneNormal : register(c7);
float3 fPlanePoint : register(c8);

void main(in float2 v0 : COLOR0, in float4 v1 : TEXCOORD0, in float3 v2 : TEXCOORD1, in float4 v3 : TEXCOORD2, in float2 vPos : VPOS, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    float4 r3;
    float4 r4;
    float4 r5;
    r0.xy = abs(fDDMaterialFactor.yz);
    r1.x = 0.0;
    [branch] if (fDDMaterialFactor.y == r1.x) {
        r2.xyz = v2;
        r2.w = v1.w;
        r3 = v3;
        r1.yzw = vPos.xyx * float3(1.0, 1.0, 0.0) + float3(0.5, 0.5, 1.0);
    } else {
        r2 = float4(0.0, 0.0, 0.0, 0.0);
        r3 = float4(0.0, 0.0, 0.0, 0.0);
        r1.yzw = float3(0.0, 0.0, 0.0);
    }
    r4.xyz = v2;
    r4.w = v1.w;
    r2 = (-r0.xxxx >= 0 ? r2 : r4);
    r3 = (-r0.xxxx >= 0 ? r3 : v3);
    r4.xyz = vPos.xyx * float3(1.0, 1.0, 0.0) + float3(0.5, 0.5, 1.0);
    r4.xyw = (-r0.xxx >= 0 ? r1.yzw : r4.xyz);
    r5 = tex2D(SSWrapLinear__tIndirectMap, r3.zw);
    r0.xz = r5.yy * Globals__packed8.zw + Globals__packed8.xy;
    r0.xz = r0.xz + r3.xy;
    r5 = tex2D(SSAlbedoMap__tAlbedoMap, r0.xz);
    r3 = tex2D(SSAlbedoMap__tAlbedoBurnMap, r3.xy);
    r3 = r3.yyyy + -CBBurnCommon__packed0.wwww;
    clip(r3.xyzw);
    r0.x = r2.w * r5.w;
    r4.z = r0.x * CBMaterial__packed0.w;
    [branch] if (fDDMaterialFactor.z == r1.x) {
        r1 = r4;
        r0.xzw = r2.xyz;
    } else {
        r1 = float4(0.0, 0.0, 0.0, 0.0);
        r0.xzw = float3(0.0, 0.0, 0.0);
    }
    r1 = (-r0.yyyy >= 0 ? r1 : r4);
    r0.xyz = (-r0.yyy >= 0 ? r0.xzw : r2.xyz);
    r0.xyz = r0.xyz * fAppClipMask.yyy;
    r2.xyz = fPlanePoint;
    r0.xyz = r2.xyz * fAppClipMask.xxx + r0.xyz;
    r0.xyz = r0.xyz + -fPlanePoint;
    r0 = dot(r0.xyz, fPlaneNormal);
    clip(r0.xyzw);
    r0.x = -r1.z + CBROPTest__packed0.x;
    r0 = (r0.xxxx >= 0 ? float4(-1.0, -1.0, -1.0, -1.0) : float4(-0.0, -0.0, -0.0, -0.0));
    clip(r0.xyzw);
    r0.x = r1.z * fGlobalTransparency;
    r0.yz = r1.xy * CBDissolve__packed0.xy;
    r2 = tex2D(SSDisolveMap__tNoise, r0.yz);
    r0.x = r0.x * r1.w + -r2.x;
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

float4 CBBurnCommon__packed0 : register(c4);
float4 CBMaterial__packed0 : register(c2);
float4 CBROPTest__packed0 : register(c1);
sampler2D SSAlbedoMap__tAlbedoBurnMap : register(s1);
sampler2D SSAlbedoMap__tAlbedoMap : register(s0);
float3 fAppClipMask : register(c7);
float3 fDDMaterialFactor : register(c3);
float3 fPlaneNormal : register(c5);
float3 fPlanePoint : register(c6);

void main(in float2 v0 : COLOR0, in float4 v1 : TEXCOORD0, in float3 v2 : TEXCOORD1, in float2 v3 : TEXCOORD2, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    float4 r3;
    float4 r4;
    r0.xy = abs(fDDMaterialFactor.yz);
    r1.x = 0.0;
    [branch] if (fDDMaterialFactor.y == r1.x) {
        r1.yzw = v2;
        r2.xy = v3;
        r2.z = v1.w;
    } else {
        r1.yzw = float3(0.0, 0.0, 0.0);
        r2.xyz = float3(0.0, 0.0, 0.0);
    }
    r3.xyz = (-r0.xxx >= 0 ? r1.yzw : v2);
    r4.xy = v3;
    r4.z = v1.w;
    r0.xzw = (-r0.xxx >= 0 ? r2.xyz : r4.xyz);
    r2 = tex2D(SSAlbedoMap__tAlbedoMap, r0.xz);
    r4 = tex2D(SSAlbedoMap__tAlbedoBurnMap, r0.xz);
    r4 = r4.yyyy + -CBBurnCommon__packed0.wwww;
    clip(r4.xyzw);
    r0.x = r0.w * r2.w;
    r3.w = r0.x * CBMaterial__packed0.w;
    [branch] if (fDDMaterialFactor.z == r1.x) {
        r1 = r3;
    } else {
        r1 = float4(0.0, 0.0, 0.0, 0.0);
    }
    r0 = (-r0.yyyy >= 0 ? r1 : r3);
    r0.xyz = r0.xyz * fAppClipMask.yyy;
    r1.xyz = fPlanePoint;
    r0.xyz = r1.xyz * fAppClipMask.xxx + r0.xyz;
    r0.xyz = r0.xyz + -fPlanePoint;
    r1 = dot(r0.xyz, fPlaneNormal);
    clip(r1.xyzw);
    r0.x = -r0.w + CBROPTest__packed0.x;
    r0 = (r0.xxxx >= 0 ? float4(-1.0, -1.0, -1.0, -1.0) : float4(-0.0, -0.0, -0.0, -0.0));
    clip(r0.xyzw);
    r0.x = 1.0 / v0.y;
    r0.x = r0.x * v0.x;
    r0.xyz = r0.xxx * float3(1.0, 255.0, 65025.0);
    r0.xyz = frac(r0.xyz);
    oC0.xyz = r0.yzz * float3(-0.003921569, -0.003921569, -0.0) + r0.xyz;
    oC0.w = CBROPTest__packed0.y;
}

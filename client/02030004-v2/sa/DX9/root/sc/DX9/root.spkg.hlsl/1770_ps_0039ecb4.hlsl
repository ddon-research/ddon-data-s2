float4 CBBurnCommon__packed0 : register(c9);
float4 CBDissolve__packed0 : register(c13);
float4 CBMaterial__packed0 : register(c6);
float4 CBROPTest__packed0 : register(c4);
sampler2D SSAlbedoMap__tAlbedoBurnMap : register(s3);
sampler2D SSAlbedoMap__tAlbedoMap : register(s2);
sampler2D SSDisolveMap__tNoise : register(s4);
sampler2D SSNormalMap__tDDMaterialNormalMapEx : register(s1);
sampler2D SSNormalMap__tNormalMap : register(s0);
float3 fAppClipMask : register(c12);
float3 fDDMaterialFactor : register(c7);
float3 fDDMaterialUV : register(c8);
float fGlobalTransparency : register(c5);
float3 fPlaneNormal : register(c10);
float3 fPlanePoint : register(c11);
row_major float4x4 fView : register(c1);

void main(in float2 v0 : COLOR0, in float4 v1 : TEXCOORD0, in float3 v2 : TEXCOORD1, in float3 v3 : TEXCOORD2, in float3 v4 : TEXCOORD3, in float3 v5 : TEXCOORD4, in float2 v6 : TEXCOORD5, in float2 vPos : VPOS, in float vFace : VFACE, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    float4 r3;
    float4 r4;
    float4 r5;
    float4 r6;
    r0.xyz = (vFace.xxx >= 0 ? -v2 : v2);
    r1.xy = abs(fDDMaterialFactor.yz);
    r2.x = 0.0;
    [branch] if (fDDMaterialFactor.y == r2.x) {
        r2.yzw = vPos.xyx * float3(1.0, 1.0, 0.0) + float3(0.5, 0.5, 1.0);
        r3.xyz = v3;
        r4.xyz = r0.xyz;
        r5.xy = v6;
        r5.z = v1.w;
    } else {
        r2.yzw = float3(0.0, 0.0, 0.0);
        r3.xyz = float3(0.0, 0.0, 0.0);
        r4.xyz = float3(0.0, 0.0, 0.0);
        r5.xyz = float3(0.0, 0.0, 0.0);
    }
    r6 = tex2D(SSNormalMap__tNormalMap, v6);
    r1.zw = r6.wy + float2(-0.49803922, -0.49803922);
    r6.xy = v6 * fDDMaterialUV.zz + fDDMaterialUV.xy;
    r6 = tex2D(SSNormalMap__tDDMaterialNormalMapEx, r6.xy);
    r6.xy = r6.wy + float2(-0.49803922, -0.49803922);
    r6.xy = r6.xy * fDDMaterialFactor.yy;
    r6.xy = r6.xy + r6.xy;
    r1.zw = r1.zw * float2(2.0, 2.0) + r6.xy;
    r0.w = r1.z * -r1.z + 1.0;
    r0.w = r1.w * -r1.w + r0.w;
    r3.w = max(r0.w, 0.0);
    r0.w = sqrt(r3.w);
    r6.xyz = r1.www * v5;
    r6.xyz = v4 * r1.zzz + r6.xyz;
    r0.xyz = r0.xyz * r0.www + r6.xyz;
    r6.xyz = normalize(r0.xyz).xyz;
    r0.xyz = vPos.xyx * float3(1.0, 1.0, 0.0) + float3(0.5, 0.5, 1.0);
    r0.xyw = (-r1.xxx >= 0 ? r2.yzw : r0.xyz);
    r2.yzw = (-r1.xxx >= 0 ? r3.xyz : v3);
    r3.xy = v6;
    r3.z = v1.w;
    r3.xyz = (-r1.xxx >= 0 ? r5.xyz : r3.xyz);
    r1.xzw = (-r1.xxx >= 0 ? r4.xyz : r6.xyz);
    r4.xyz = r1.zzz * fView[1].xyz;
    r4.xyz = r1.xxx * fView[0].xyz + r4.xyz;
    r1.xzw = r1.www * fView[2].xyz + r4.xyz;
    r1.w = dot(r1.xzw, r1.xzw);
    r1.w = rsqrt(r1.w);
    r1.xz = r1.ww * r1.xz;
    r4.xy = r1.xz * float2(0.5, 0.5) + float2(0.5, 0.5);
    r4.z = -r4.y + 1.0;
    r4 = tex2D(SSAlbedoMap__tAlbedoMap, r4.xz);
    r5 = tex2D(SSAlbedoMap__tAlbedoBurnMap, r3.xy);
    r5 = r5.yyyy + -CBBurnCommon__packed0.wwww;
    clip(r5.xyzw);
    r1.x = r3.z * r4.w;
    r0.z = r1.x * CBMaterial__packed0.w;
    [branch] if (fDDMaterialFactor.z == r2.x) {
        r3 = r0;
        r1.xzw = r2.yzw;
    } else {
        r3 = float4(0.0, 0.0, 0.0, 0.0);
        r1.xzw = float3(0.0, 0.0, 0.0);
    }
    r0 = (-r1.yyyy >= 0 ? r3 : r0);
    r1.xyz = (-r1.yyy >= 0 ? r1.xzw : r2.yzw);
    r1.xyz = r1.xyz * fAppClipMask.yyy;
    r2.xyz = fPlanePoint;
    r1.xyz = r2.xyz * fAppClipMask.xxx + r1.xyz;
    r1.xyz = r1.xyz + -fPlanePoint;
    r1 = dot(r1.xyz, fPlaneNormal);
    clip(r1.xyzw);
    r1.x = -r0.z + CBROPTest__packed0.x;
    r1 = (r1.xxxx >= 0 ? float4(-1.0, -1.0, -1.0, -1.0) : float4(-0.0, -0.0, -0.0, -0.0));
    clip(r1.xyzw);
    r0.z = r0.z * fGlobalTransparency;
    r0.xy = r0.xy * CBDissolve__packed0.xy;
    r1 = tex2D(SSDisolveMap__tNoise, r0.xy);
    r0.x = r0.z * r0.w + -r1.x;
    r0.x = r0.x + -CBDissolve__packed0.z;
    r0 = r0.xxxx + float4(1.0, 1.0, 1.0, 1.0);
    clip(r0.xyzw);
    r0.x = v0.x / v0.y;
    r0.xyz = r0.xxx * float3(1.0, 255.0, 65025.0);
    r0.xyz = frac(r0.xyz);
    oC0.xyz = r0.xyz - r0.yzz * float3(0.003921569, 0.003921569, 0.0);
    oC0.w = CBROPTest__packed0.y;
}

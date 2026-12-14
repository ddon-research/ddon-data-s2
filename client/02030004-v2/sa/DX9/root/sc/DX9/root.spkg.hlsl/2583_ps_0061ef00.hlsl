float4 CBDissolve__packed0 : register(c9);
float4 CBMaterial__packed0 : register(c7);
float4 CBMaterial__packed1 : register(c8);
float4 CBROPTest__packed0 : register(c5);
float4 CBShadowCast__packed0 : register(c10);
float4 CBShadowLight__packed0 : register(c11);
sampler2D SSAlbedoMap__tAlbedoMap : register(s0);
sampler2D SSDisolveMap__tNoise : register(s1);
float fGlobalTransparency : register(c6);
row_major float4x4 fProj : register(c1);

void main(in float2 v0 : COLOR0, in float4 v1 : TEXCOORD0, in float3 v2 : TEXCOORD1, in float2 v3 : TEXCOORD2, in float2 vPos : VPOS, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0 = tex2D(SSAlbedoMap__tAlbedoMap, v3);
    r0.x = r0.w * v1.w;
    r1.x = 1.0;
    r0.y = r1.x + fProj[2].z;
    r0.y = 1.0 / r0.y;
    r0.y = fProj[3].z * r0.y + -v0.y;
    r0.y = abs(r0.y) / CBMaterial__packed1.w;
    r1.x = min(r0.y, 1.0);
    r0.x = r0.x * r1.x;
    r0.y = r0.x * CBMaterial__packed0.w;
    r0.w = CBMaterial__packed0.w;
    r0.x = r0.x * -r0.w + CBROPTest__packed0.x;
    r1 = (r0.xxxx >= 0 ? float4(-1.0, -1.0, -1.0, -1.0) : float4(-0.0, -0.0, -0.0, -0.0));
    clip(r1.xyzw);
    r0.xz = float2(0.5, 0.5) + vPos;
    r0.xz = r0.xz * CBDissolve__packed0.xy;
    r1 = tex2D(SSDisolveMap__tNoise, r0.xz);
    r0.x = r0.y * fGlobalTransparency + -r1.x;
    r0.x = r0.x + -CBDissolve__packed0.z;
    r1 = r0.xxxx + float4(1.0, 1.0, 1.0, 1.0);
    clip(r1.xyzw);
    r0.z = CBDissolve__packed0.z;
    r0.x = saturate(r0.y * fGlobalTransparency + r0.z);
    r0 = r0.xxxx + -CBShadowCast__packed0.zzzz;
    clip(r0.xyzw);
    r0.xyz = CBShadowLight__packed0.xyz + -v2;
    r0.x = dot(r0.xyz, r0.xyz);
    r0.x = sqrt(r0.x);
    r0.x = r0.x * CBShadowLight__packed0.w;
    r0.y = r0.x * r0.x;
    oC0.xy = r0.xy;
    oC0.zw = float2(0.0, 1.0);
}

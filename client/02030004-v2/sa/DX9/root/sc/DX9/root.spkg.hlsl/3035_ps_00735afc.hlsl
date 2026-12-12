float4 CBDissolve__packed0 : register(c9);
float4 CBMaterial__packed0 : register(c7);
float4 CBROPTest__packed0 : register(c4);
float4 CBViewProjection__packed6 : register(c6);
float4 Globals__packed10 : register(c8);
sampler2D SSAlbedoMap__tAlbedoMap : register(s0);
sampler2D SSDisolveMap__tNoise : register(s1);
float fGlobalTransparency : register(c5);
float fLightGroup : register(c10);
row_major float4x4 fView : register(c1);

void main(in float2 v0 : COLOR0, in float4 v1 : TEXCOORD0, in float3 v2 : TEXCOORD1, in float2 v3 : TEXCOORD2, in float2 vPos : VPOS, in float vFace : VFACE, out float4 oC0 : COLOR0, out float4 oC1 : COLOR1)
{
    float4 r0;
    float4 r1;
    r0 = tex2D(SSAlbedoMap__tAlbedoMap, v3);
    r0.x = r0.w * v1.w;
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
    r0 = r0.xxxx + float4(1.0, 1.0, 1.0, 1.0);
    clip(r0.xyzw);
    r0.xyz = (vFace.xxx >= 0 ? -v2 : v2);
    r1.xyz = r0.yyy * fView[1].xyz;
    r0.xyw = r0.xxx * fView[0].xyz + r1.xyz;
    r0.xyz = r0.zzz * fView[2].xyz + r0.xyw;
    r0.z = r0.z * 8.0 + 8.0;
    r0.z = rsqrt(r0.z);
    r0.xy = r0.xy * r0.zz + float2(0.5, 0.5);
    r0.z = log2(Globals__packed10.w);
    oC0.z = saturate(r0.z * 0.0866434);
    r0.z = 1.0 + v0.y;
    r0.z = log2(r0.z);
    r0.z = r0.z * CBViewProjection__packed6.y;
    r0.zw = r0.zz * float2(1.0, 255.0);
    r0.zw = frac(r0.zw);
    oC1.xy = r0.ww * float2(-0.003921569, -0.0) + r0.zw;
    oC0.w = fLightGroup;
    oC0.xy = r0.xy;
    oC1.zw = r0.xy;
}

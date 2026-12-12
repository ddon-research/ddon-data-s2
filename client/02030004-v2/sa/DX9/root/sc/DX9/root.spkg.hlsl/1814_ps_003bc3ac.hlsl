float4 CBDissolve__packed0 : register(c7);
float4 CBMaterial__packed0 : register(c5);
float4 Globals__packed10 : register(c6);
sampler2D SSAlbedoMap__tAlbedoMap : register(s0);
sampler2D SSDisolveMap__tNoise : register(s1);
float fGlobalTransparency : register(c4);
row_major float4x4 fView : register(c1);

void main(in float4 v0 : TEXCOORD0, in float3 v1 : TEXCOORD1, in float2 v2 : TEXCOORD2, in float2 vPos : VPOS, in float vFace : VFACE, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0.xy = float2(0.5, 0.5) + vPos;
    r0.xy = r0.xy * CBDissolve__packed0.xy;
    r0 = tex2D(SSDisolveMap__tNoise, r0.xy);
    r1 = tex2D(SSAlbedoMap__tAlbedoMap, v2);
    r0.y = r1.w * v0.w;
    r0.y = r0.y * CBMaterial__packed0.w;
    r0.x = r0.y * fGlobalTransparency + -r0.x;
    r0.z = CBDissolve__packed0.z;
    oC0.w = saturate(r0.y * fGlobalTransparency + r0.z);
    r0.x = r0.x + -CBDissolve__packed0.z;
    r0 = r0.xxxx + float4(1.0, 1.0, 1.0, 1.0);
    clip(r0.xyzw);
    r0.xyz = (vFace.xxx >= 0 ? -v1 : v1);
    r1.xyz = r0.yyy * fView[1].xyz;
    r0.xyw = r0.xxx * fView[0].xyz + r1.xyz;
    r0.xyz = r0.zzz * fView[2].xyz + r0.xyw;
    r0.z = r0.z * 8.0 + 8.0;
    r0.z = rsqrt(r0.z);
    oC0.xy = r0.xy * r0.zz + float2(0.5, 0.5);
    r0.x = log2(Globals__packed10.w);
    oC0.z = saturate(r0.x * 0.0866434);
}

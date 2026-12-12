float4 CBDissolve__packed0 : register(c7);
float4 CBMaterial__packed0 : register(c6);
float4 Globals__packed10 : register(c5);
sampler2D SSAlbedoMap__tAlbedoMap : register(s1);
sampler2D SSDisolveMap__tNoise : register(s2);
sampler2D SSNormalMap__tNormalMap : register(s0);
float fGlobalTransparency : register(c4);
row_major float4x4 fView : register(c1);

void main(in float4 v0 : TEXCOORD0, in float3 v1 : TEXCOORD1, in float3 v2 : TEXCOORD2, in float3 v3 : TEXCOORD3, in float2 v4 : TEXCOORD4, in float2 vPos : VPOS, in float vFace : VFACE, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0.xy = float2(0.5, 0.5) + vPos;
    r0.xy = r0.xy * CBDissolve__packed0.xy;
    r0 = tex2D(SSDisolveMap__tNoise, r0.xy);
    r1 = tex2D(SSAlbedoMap__tAlbedoMap, v4);
    r0.y = r1.w * v0.w;
    r0.y = r0.y * CBMaterial__packed0.w;
    r0.x = r0.y * fGlobalTransparency + -r0.x;
    r0.z = CBDissolve__packed0.z;
    oC0.w = saturate(r0.y * fGlobalTransparency + r0.z);
    r0.x = r0.x + -CBDissolve__packed0.z;
    r0 = r0.xxxx + float4(1.0, 1.0, 1.0, 1.0);
    clip(r0.xyzw);
    r0 = tex2D(SSNormalMap__tNormalMap, v4);
    r0.xy = r0.wy + float2(-0.49803922, -0.49803922);
    r0.xy = r0.xy + r0.xy;
    r0.z = r0.x * -r0.x + 1.0;
    r0.z = r0.y * -r0.y + r0.z;
    r0.w = rsqrt(r0.z);
    r0.z = -r0.z + 0.0001;
    r0.w = 1.0 / r0.w;
    r0.z = (r0.z >= 0 ? 0.01 : r0.w);
    r1.xyz = (vFace.xxx >= 0 ? -v1 : v1);
    r2.xyz = r0.yyy * v3;
    r0.xyw = v2 * r0.xxx + r2.xyz;
    r0.xyz = r1.xyz * r0.zzz + r0.xyw;
    r1.xyz = normalize(r0.xyz).xyz;
    r0.xyz = r1.yyy * fView[1].xyz;
    r0.xyz = r1.xxx * fView[0].xyz + r0.xyz;
    r0.xyz = r1.zzz * fView[2].xyz + r0.xyz;
    r0.z = r0.z * 8.0 + 8.0;
    r0.z = rsqrt(r0.z);
    oC0.xy = r0.xy * r0.zz + float2(0.5, 0.5);
    r0.x = log2(Globals__packed10.w);
    oC0.z = saturate(r0.x * 0.0866434);
}

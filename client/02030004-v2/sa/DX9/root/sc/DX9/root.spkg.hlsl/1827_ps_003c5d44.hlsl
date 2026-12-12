float4 CBDissolve__packed0 : register(c7);
float4 Globals__packed10 : register(c6);
float4 Globals__packed2 : register(c5);
sampler2D SSDetailNormalMap__tDetailNormalMap : register(s1);
sampler2D SSDisolveMap__tNoise : register(s2);
sampler2D SSNormalMap__tNormalMap : register(s0);
float fGlobalTransparency : register(c4);
float fLightGroup : register(c8);
row_major float4x4 fView : register(c1);

void main(in float3 v0 : TEXCOORD0, in float3 v1 : TEXCOORD1, in float3 v2 : TEXCOORD2, in float4 v3 : TEXCOORD3, in float2 vPos : VPOS, in float vFace : VFACE, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0.xy = float2(0.5, 0.5) + vPos;
    r0.xy = r0.xy * CBDissolve__packed0.xy;
    r0 = tex2D(SSDisolveMap__tNoise, r0.xy);
    r0.x = -r0.x + fGlobalTransparency;
    r0.x = r0.x + -CBDissolve__packed0.z;
    r0 = r0.xxxx + float4(1.0, 1.0, 1.0, 1.0);
    clip(r0.xyzw);
    r0.xy = Globals__packed2.yy * v3.zw;
    r0 = tex2D(SSDetailNormalMap__tDetailNormalMap, r0.xy);
    r0.xy = r0.wy + float2(-0.49803922, -0.49803922);
    r0.xy = r0.xy * Globals__packed2.xx;
    r0.xy = r0.xy + r0.xy;
    r1 = tex2D(SSNormalMap__tNormalMap, v3.xy);
    r0.zw = r1.wy + float2(-0.49803922, -0.49803922);
    r0.xy = r0.zw * float2(2.0, 2.0) + r0.xy;
    r0.z = r0.x * -r0.x + 1.0;
    r0.z = r0.y * -r0.y + r0.z;
    r1.x = max(r0.z, 0.0);
    r0.z = rsqrt(r1.x);
    r0.z = 1.0 / r0.z;
    r1.xyz = r0.yyy * v2;
    r0.xyw = v1 * r0.xxx + r1.xyz;
    r1.xyz = (vFace.xxx >= 0 ? -v0 : v0);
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
    oC0.w = fLightGroup;
}

float4 CBDissolve__packed0 : register(c3);
float4 CBROPTest__packed0 : register(c1);
sampler2D SSDisolveMap__tNoise : register(s0);
float fGlobalTransparency : register(c2);

void main(in float2 v0 : COLOR0, in float4 v1 : TEXCOORD0, in float2 vPos : VPOS, out float4 oC0 : COLOR0)
{
    float4 r0;
    r0.xy = float2(0.5, 0.5) + vPos;
    r0.xy = r0.xy * CBDissolve__packed0.xy;
    r0 = tex2D(SSDisolveMap__tNoise, r0.xy);
    r0.x = fGlobalTransparency * v1.w + -r0.x;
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

float4 CBSkyAstralBody__packed8 : register(c13);
float4 CBViewProjection__packed4 : register(c10);
float3 fAstralBodyAxisX : register(c11);
float3 fAstralBodyAxisY : register(c12);
float2 fScreenHalfPixelOffset : register(c9);
row_major float4x4 fViewProj : register(c1);
row_major float4x4 fViewProjI : register(c5);

void main(in float4 v0 : POSITION0, in float4 v1 : NORMAL0, out float4 o0 : POSITION0, out float4 o1 : TEXCOORD0, out float4 o2 : TEXCOORD1, out float4 o3 : TEXCOORD2)
{
    float4 r0;
    float4 r1;
    r0 = fViewProj[1] * v0.yyyy;
    r0 = v0.xxxx * fViewProj[0] + r0;
    r0 = v0.zzzz * fViewProj[2] + r0;
    r0 = r0 + fViewProj[3];
    r0.y = CBSkyAstralBody__packed8.x * r0.w + r0.y;
    r1 = r0.yyyy * fViewProjI[1];
    r1 = r0.xxxx * fViewProjI[0] + r1;
    r1 = r0.zzzz * fViewProjI[2] + r1;
    r0 = r0.wwww * fViewProjI[3] + r1;
    r0.w = 1.0 / r0.w;
    r0.xyz = r0.xyz * -r0.www + v0.xyz;
    r0.x = dot(r0.xyz, r0.xyz);
    r0.x = rsqrt(r0.x);
    r0.x = 1.0 / r0.x;
    r1.x = v0.w;
    r1.y = v1.x;
    r0.yz = r1.xy * float2(2.0, 2.0) + float2(-1.0, -1.0);
    r1.xyz = r0.yyy * fAstralBodyAxisX;
    r0.yzw = -r0.zzz * fAstralBodyAxisY;
    r1.xyz = r1.xyz * r0.xxx + v0.xyz;
    r0.xyz = r0.yzw * r0.xxx + r1.xyz;
    o2.xyz = r0.xyz + -CBViewProjection__packed4.xyz;
    r1 = r0.yyyy * fViewProj[1];
    r1 = r0.xxxx * fViewProj[0] + r1;
    r0 = r0.zzzz * fViewProj[2] + r1;
    r0 = r0 + fViewProj[3];
    o0.x = fScreenHalfPixelOffset.x * -r0.w + r0.x;
    o0.y = fScreenHalfPixelOffset.y * r0.w + r0.y;
    o0.zw = r0.ww;
    o1 = r0;
    o2.w = 0.0;
    o3.x = v0.w;
    o3.y = v1.x;
    o3.zw = float2(0.0, 0.0);
}

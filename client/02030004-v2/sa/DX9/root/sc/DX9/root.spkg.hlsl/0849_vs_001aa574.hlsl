float4 CBSkyStar__packed4 : register(c6);
float4 CBSky__packed7 : register(c8);
float2 fScreenHalfPixelOffset : register(c5);
row_major float4x4 fSkyStarMatrix : register(c1);
float fSkyTwinklePhase : register(c7);

void main(in float4 v0 : POSITION0, in float4 v1 : NORMAL0, out float4 o0 : POSITION0, out float4 o1 : TEXCOORD0, out float4 o2 : TEXCOORD1)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0.x = v1.x;
    r0.x = r0.x + v0.w;
    r0.x = r0.x + v1.y;
    r0.x = r0.x + fSkyTwinklePhase;
    r0.x = r0.x * 1.0000001 + 0.5;
    r0.x = frac(r0.x);
    r0.x = r0.x * 6.2831855 + -3.1415927;
    r1.y = sin(r0.x);
    r0.y = 1.0;
    r0.x = r1.y * CBSkyStar__packed4.w + r0.y;
    r0.x = r0.x * CBSkyStar__packed4.z;
    r1.x = v0.w;
    r1.yz = v1.xy;
    o1.xyz = r0.xxx * r1.xyz;
    r1.xyz = float3(5000000.0, 5000000.0, 5000000.0) * v0.xyz;
    r0.xy = float2(1.0, 1.0) + v1.zw;
    r2.xyz = r1.yyy * fSkyStarMatrix[1].xyw;
    r1.xyw = r1.xxx * fSkyStarMatrix[0].xyw + r2.xyz;
    r1.xyz = r1.zzz * fSkyStarMatrix[2].xyw + r1.xyw;
    r1.xyz = r1.xyz + fSkyStarMatrix[3].xyw;
    r0.zw = r1.zz * CBSkyStar__packed4.xy;
    r0.xy = r0.xy * r0.zw + r1.xy;
    o0.x = fScreenHalfPixelOffset.x * -r1.z + r0.x;
    o0.y = fScreenHalfPixelOffset.y * r1.z + r0.y;
    o0.zw = r1.zz;
    o1.w = CBSky__packed7.w;
    o2 = v1.zwzz * float4(0.5, 0.5, 0.0, 0.0) + float4(0.5, 0.5, 0.0, 0.0);
}

float4 CBShadowCast__packed0 : register(c11);
float4 CBShadowLight__packed1 : register(c10);
float4 CBSkinning__packed0 : register(c8);
sampler2D SSPoint__tMatrixMap : register(s0);
float4 __tMatrixMap__invsize : register(c9);
float2 fScreenHalfPixelOffset : register(c7);
row_major float2x4 fUVTransform : register(c5);
row_major float4x4 fViewProj : register(c1);

void main(in float4 v0 : POSITION0, in float4 v1 : BINORMAL0, in float4 v2 : TEXCOORD0, out float4 o0 : POSITION0, out float2 o1 : COLOR0, out float4 o2 : TEXCOORD0, out float4 o3 : TEXCOORD1, out float4 o4 : TEXCOORD2)
{
    float4 r0;
    float4 r1;
    float4 r2;
    float4 r3;
    r1.x = floor(32768.0 * v0.w);
    r0.xyz = v1.xyx * float3(1.0, 1.0, 0.0) + float3(0.0, 0.0, 1.0);
    o4.x = dot(r0.xyz, fUVTransform[0].xyw);
    o4.y = dot(r0.xyz, fUVTransform[1].xyw);
    r2.yzw = float3(1.0, 0.0, 2.0);
    r3 = v0.xyzx * float4(1.0, 1.0, 1.0, 0.0) + float4(0.0, 0.0, 0.0, 1.0);
    o2 = float4(0.0, 0.0, 0.0, 1.0);
    r0.zw = float2(0.0, 0.0);
    r1.x = r1.x * CBSkinning__packed0.x + CBSkinning__packed0.y;
    r1.yzw = r2.yzz * CBSkinning__packed0.zzz;
    r0.xy = __tMatrixMap__invsize.xy * r2.yz + r1.xy;
    r0 = tex2Dlod(SSPoint__tMatrixMap, r0);
    r0.y = dot(r0, r3);
    r2.xy = __tMatrixMap__invsize.xy * r2.wz + r1.xy;
    r1 = tex2Dlod(SSPoint__tMatrixMap, r1);
    r0.x = dot(r1, r3);
    r2.zw = float2(0.0, 0.0);
    r1 = tex2Dlod(SSPoint__tMatrixMap, r2);
    r0.z = dot(r1, r3);
    r1.yzw = CBShadowLight__packed1.yzw;
    r0.xyz = r1.yzw * CBShadowCast__packed0.xxx + r0.xyz;
    r1 = r0.yyyy * fViewProj[1];
    r1 = r0.xxxx * fViewProj[0] + r1;
    r1 = r0.zzzz * fViewProj[2] + r1;
    o3.xyz = r0.xyz;
    r0 = r1 + fViewProj[3];
    o0.x = fScreenHalfPixelOffset.x * -r0.w + r0.x;
    o0.y = fScreenHalfPixelOffset.y * r0.w + r0.y;
    o0.zw = r0.zw;
    o1 = r0.zw;
    o3.w = 0.0;
    o4.zw = v2.xy;
}

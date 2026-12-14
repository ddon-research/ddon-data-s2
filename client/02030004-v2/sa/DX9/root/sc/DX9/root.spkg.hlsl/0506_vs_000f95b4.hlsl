float4 CBSkinning__packed0 : register(c6);
sampler2D SSPoint__tMatrixMap : register(s0);
float4 __tMatrixMap__invsize : register(c7);
float2 fScreenHalfPixelOffset : register(c5);
row_major float4x4 fViewProj : register(c1);

void main(in float4 v0 : POSITION0, in float4 v1 : NORMAL0, in float4 v2 : BINORMAL0, out float4 o0 : POSITION0, out float2 o1 : COLOR0, out float4 o2 : TEXCOORD0, out float4 o3 : TEXCOORD1, out float4 o4 : TEXCOORD2, out float4 o5 : TEXCOORD3)
{
    float4 r0;
    float4 r1;
    float4 r2;
    float4 r3;
    float4 r4;
    o3.w = v1.w * 2.0 + -1.0;
    r2.xyw = float3(2.0, -1.0, -0.0);
    r3.xyz = v1.xyz * float3(2.0, 2.0, 2.0) + float3(-1.0, -1.0, -1.0);
    o2 = float4(0.0, 0.0, 0.0, 1.0);
    r1.x = floor(32768.0 * v0.w);
    r0.zw = float2(0.0, 0.0);
    r1.x = r1.x * CBSkinning__packed0.x + CBSkinning__packed0.y;
    r1.yzw = -r2.yww * CBSkinning__packed0.zzz;
    r0.xy = __tMatrixMap__invsize.xy * -r2.yw + r1.xy;
    r0 = tex2Dlod(SSPoint__tMatrixMap, r0);
    r4.y = dot(r0.xyz, r3.xyz);
    r2.xy = __tMatrixMap__invsize.xy * abs(r2.xw) + r1.xy;
    r1 = tex2Dlod(SSPoint__tMatrixMap, r1);
    r2.zw = float2(0.0, 0.0);
    r2 = tex2Dlod(SSPoint__tMatrixMap, r2);
    r4.z = dot(r2.xyz, r3.xyz);
    r4.x = dot(r1.xyz, r3.xyz);
    o3.xyz = normalize(r4.xyz);
    r3 = v0.xyzx * float4(1.0, 1.0, 1.0, 0.0) + float4(0.0, 0.0, 0.0, 1.0);
    r0.y = dot(r0, r3);
    r4 = r0.yyyy * fViewProj[1];
    r0.x = dot(r1, r3);
    r0.z = dot(r2, r3);
    r1 = r0.xxxx * fViewProj[0] + r4;
    o4.xyz = r0.xyz;
    r0 = r0.zzzz * fViewProj[2] + r1;
    r0 = r0 + fViewProj[3];
    o0.x = fScreenHalfPixelOffset.x * -r0.w + r0.x;
    o0.y = fScreenHalfPixelOffset.y * r0.w + r0.y;
    o0.zw = r0.zw;
    o1 = r0.zw;
    o4.w = 0.0;
    o5 = v2.xyxy;
}

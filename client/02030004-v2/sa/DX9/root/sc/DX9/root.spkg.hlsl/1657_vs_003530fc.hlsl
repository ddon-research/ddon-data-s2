float4 CBSkinning__packed0 : register(c6);
sampler2D SSPoint__tMatrixMap : register(s0);
float4 __tMatrixMap__invsize : register(c7);
float2 fScreenHalfPixelOffset : register(c5);
row_major float4x4 fViewProj : register(c1);

void main(in float4 v0 : POSITION0, in float4 v1 : NORMAL0, in float4 v2 : TEXCOORD0, out float4 o0 : POSITION0, out float2 o1 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    float4 r3;
    float4 r4;
    float4 r5;
    float4 r6;
    r0.zw = float2(0.0, 0.0);
    r1.xy = v2.zw * CBSkinning__packed0.xx + CBSkinning__packed0.yy;
    r2.xyz = float3(1.0, 0.0, 2.0);
    r1.zw = r2.xy * CBSkinning__packed0.zz;
    r0.xy = __tMatrixMap__invsize.xy * r2.xy + r1.xz;
    r0 = tex2Dlod(SSPoint__tMatrixMap, r0);
    r3.zw = float2(0.0, 0.0);
    r3.xy = __tMatrixMap__invsize.xy * r2.xy + r1.yz;
    r3 = tex2Dlod(SSPoint__tMatrixMap, r3);
    r4 = lerp(r3, r0, v1.xxxx);
    r0 = v0.xyzx * float4(1.0, 1.0, 1.0, 0.0) + float4(0.0, 0.0, 0.0, 1.0);
    r2.x = dot(r4, r0);
    r3 = r2.xxxx * fViewProj[1];
    r4 = tex2Dlod(SSPoint__tMatrixMap, r1.xzww);
    r5 = tex2Dlod(SSPoint__tMatrixMap, r1.yzww);
    r6 = lerp(r5, r4, v1.xxxx);
    r1.w = dot(r6, r0);
    r3 = r1.wwww * fViewProj[0] + r3;
    r4.xy = __tMatrixMap__invsize.xy * r2.zy + r1.xz;
    r1.xy = __tMatrixMap__invsize.xy * r2.zy + r1.yz;
    r4.zw = float2(0.0, 0.0);
    r2 = tex2Dlod(SSPoint__tMatrixMap, r4);
    r1.zw = float2(0.0, 0.0);
    r1 = tex2Dlod(SSPoint__tMatrixMap, r1);
    r4 = lerp(r1, r2, v1.xxxx);
    r0.x = dot(r4, r0);
    r0 = r0.xxxx * fViewProj[2] + r3;
    r0 = r0 + fViewProj[3];
    o0.x = fScreenHalfPixelOffset.x * -r0.w + r0.x;
    o0.y = fScreenHalfPixelOffset.y * r0.w + r0.y;
    o0.zw = r0.zw;
    o1 = r0.zw;
}

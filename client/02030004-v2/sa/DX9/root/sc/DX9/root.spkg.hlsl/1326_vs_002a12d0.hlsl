float4 CBLatticeDeform__packed3 : register(c13);
float4 CBROPTest__packed0 : register(c11);
sampler2D SSPoint__tWcVtfPos : register(s0);
row_major float3x4 fSbNullWorldMatrix : register(c8);
float2 fScreenHalfPixelOffset : register(c12);
row_major float4x4 fViewProj : register(c1);
row_major float3x4 fWorld : register(c5);

void main(in float4 v0 : POSITION0, in float4 v1 : BINORMAL0, in float4 v2 : TEXCOORD0, in float4 v3 : TEXCOORD1, out float4 o0 : POSITION0, out float2 o1 : COLOR0, out float4 o2 : TEXCOORD0, out float4 o3 : TEXCOORD1)
{
    float4 r0;
    float4 r1;
    float4 r2;
    float4 r3;
    float4 r4;
    float4 r5;
    float4 r6;
    [branch] if (v3.z < -7000.0) {
        r0 = v0.xyzx * float4(1.0, 1.0, 1.0, 0.0) + float4(0.0, 0.0, 0.0, 1.0);
        r1.x = dot(fWorld[0], r0);
        r1.y = dot(fWorld[1], r0);
        r0.x = dot(fWorld[2], r0);
    } else {
        r0.yz = float2(2000.0, 2000.0) + v2.xz;
        r0.w = 1.0 / CBLatticeDeform__packed3.y;
        r1.zw = floor(r0.ww * r0.yz);
        r0.yz = CBLatticeDeform__packed3.yy * -r1.zw + r0.yz;
        r0.yz = r0.yz + float2(0.25, 0.25);
        r2.xy = r0.ww * r0.yz;
        r0.yz = r1.zw + float2(0.25, 0.25);
        r1.z = 1.0 / CBLatticeDeform__packed3.z;
        r3.xy = r0.yz * r1.zz;
        r2.zw = r3.xx * float2(1.0, 0.0);
        r4 = tex2Dlod(SSPoint__tWcVtfPos, r2.xzww);
        r3.zw = r2.yw;
        r2 = tex2Dlod(SSPoint__tWcVtfPos, r3.zyww);
        r2.w = 1.0;
        r3.zw = float2(0.0, 0.0);
        r0.y = 2000.0 + v3.x;
        r0.z = floor(r0.w * r0.y);
        r0.y = CBLatticeDeform__packed3.y * -r0.z + r0.y;
        r0.y = r0.y + 0.25;
        r3.x = r0.w * r0.y;
        r0.y = r0.z + 0.25;
        r3.y = r1.z * r0.y;
        r3 = tex2Dlod(SSPoint__tWcVtfPos, r3);
        r0.yzw = -r4.zxy + r3.zxy;
        r5.xyz = -r4.yzx + r2.yzx;
        r6.xyz = r0.yzw * r5.xyz;
        r0.yzw = r0.wyz * r5.yzx + -r6.xyz;
        r5.xyz = normalize(r0.yzw).xyz;
        r0.yzw = r2.xyz + r4.xyz;
        r0.yzw = r3.xyz + r0.yzw;
        r5.xyz = r5.xyz * float3(5.0, 5.0, 5.0);
        r0.yzw = r0.yzw * float3(0.33333334, 0.33333334, 0.33333334) + r5.xyz;
        r1.z = v2.w + v2.y;
        r1.z = r1.z + v3.y;
        r1.z = -r1.z + 1.0;
        r2.xyz = r2.xyz * v2.www;
        r2.xyz = r4.xyz * v2.yyy + r2.xyz;
        r2.xyz = r3.xyz * v3.yyy + r2.xyz;
        r2.xyz = r0.yzw * r1.zzz + r2.xyz;
        r1.x = dot(fSbNullWorldMatrix[0], r2);
        r1.y = dot(fSbNullWorldMatrix[1], r2);
        r0.x = dot(fSbNullWorldMatrix[2], r2);
    }
    r2 = r1.yyyy * fViewProj[1];
    r1 = r1.xxxx * fViewProj[0] + r2;
    r0 = r0.xxxx * fViewProj[2] + r1;
    r0 = r0 + fViewProj[3];
    o0.x = fScreenHalfPixelOffset.x * -r0.w + r0.x;
    o0.y = fScreenHalfPixelOffset.y * r0.w + r0.y;
    o0.z = r0.z + CBROPTest__packed0.z;
    o0.w = r0.w;
    o1 = r0.zw;
    o2 = float4(0.0, 0.0, 0.0, 1.0);
    o3 = v1.xyxy;
}

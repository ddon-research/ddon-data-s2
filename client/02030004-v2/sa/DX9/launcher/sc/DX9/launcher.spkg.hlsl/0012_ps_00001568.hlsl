int4 CBDevelopFlags__packed0 : register(c1);
sampler2D SSDevelop__tBaseMap : register(s0);
float4 __tBaseMap__invsize : register(c2);

void main(in float4 v0 : TEXCOORD0, in float2 v1 : TEXCOORD1, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    float4 r3;
    float4 r4;
    float4 r5;
    float4 r6;
    float4 r7;
    float4 r8;
    float4 r9;
    r0 = float4(-1.0, -3.0, -2.0, 2.0);
    r0.xyz = r0.xyz + CBDevelopFlags__packed0.zzz;
    r1.xy = v1 * float2(2.0, 2.0) + float2(-1.0, -1.0);
    r1.x = dot(r1.xy, -r1.xy) + 1.0;
    r1.x = (r1.x >= 0 ? 1.0 : 0.0);
    r2 = tex2D(SSDevelop__tBaseMap, v1);
    r3.xyz = float3(1.0, 0.0, -1.0);
    r4 = __tBaseMap__invsize.xyxy * r3.zyxy + v1.xyxy;
    r5 = tex2D(SSDevelop__tBaseMap, r4.xy);
    r4 = tex2D(SSDevelop__tBaseMap, r4.zw);
    r6 = __tBaseMap__invsize.xyxy * r3.yzyx + v1.xyxy;
    r7 = tex2D(SSDevelop__tBaseMap, r6.xy);
    r6 = tex2D(SSDevelop__tBaseMap, r6.zw);
    r1.yz = __tBaseMap__invsize.xy * r3.zx + v1;
    r3 = tex2D(SSDevelop__tBaseMap, r1.yz);
    r1.yz = __tBaseMap__invsize.xy + v1;
    r8 = tex2D(SSDevelop__tBaseMap, r1.yz);
    r1.yz = -__tBaseMap__invsize.xy + v1;
    r9 = tex2D(SSDevelop__tBaseMap, r1.yz);
    r1.y = r4.x + r5.x;
    r1.y = r7.x + r1.y;
    r1.y = r6.x + r1.y;
    r1.y = r3.x + r1.y;
    r1.y = r8.x + r1.y;
    r1.y = r9.x + r1.y;
    r1.y = r3.x + r1.y;
    r1.y = r1.y * 0.5;
    r3.x = min(r1.y, 1.0);
    r4.w = max(r3.x, r2.x);
    r4.xyz = r2.xxx;
    r2 = (-abs(r0.zzzz) >= 0 ? r4 : r2);
    r1 = (-abs(r0.yyyy) >= 0 ? r1.xxxx : r2);
    r1 = (-abs(r0.xxxx) >= 0 ? float4(1.0, 1.0, 1.0, 1.0) : r1);
    [branch] if (CBDevelopFlags__packed0.x == r0.w) {
        r0 = r1.xxxx * float4(1.0, 1.0, 1.0, 0.0) + float4(0.0, 0.0, 0.0, 1.0);
    } else {
        r2.x = CBDevelopFlags__packed0.x;
        r3 = r2.xxxx + float4(-3.0, -4.0, -5.0, -1.0);
        r2 = r2.xxxx + float4(-6.0, -7.0, -8.0, -10.0);
        r4 = r1.xxxx * float4(0.0, 0.0, 0.0, 1.0) + float4(1.0, 1.0, 1.0, 0.0);
        r4 = (-abs(r2.wwww) >= 0 ? r4 : r1);
        r5 = r1.xyzx * float4(0.5, 0.5, 0.5, 0.0) + float4(0.5, 0.5, 0.5, 1.0);
        r4 = (-abs(r2.zzzz) >= 0 ? r5 : r4);
        r5 = r1.xyzx * float4(1.0, 1.0, 1.0, 0.0) + float4(0.0, 0.0, 0.0, 1.0);
        r4 = (-abs(r2.yyyy) >= 0 ? r5 : r4);
        r2 = (-abs(r2.xxxx) >= 0 ? r5 : r4);
        r2 = (-abs(r3.wwww) >= 0 ? r5 : r2);
        r1 = r1.wwwx * float4(1.0, 1.0, 1.0, 0.0) + float4(0.0, 0.0, 0.0, 1.0);
        r1 = (-abs(r3.zzzz) >= 0 ? r1 : r2);
        r1 = (-abs(r3.yyyy) >= 0 ? r5.zzzw : r1);
        r0 = (-abs(r3.xxxx) >= 0 ? r5.yyyw : r1);
    }
    r0 = r0 * v0;
    r0.x = rsqrt(r0.x);
    r0.y = rsqrt(r0.y);
    r0.z = rsqrt(r0.z);
    oC0.x = 1.0 / r0.x;
    oC0.y = 1.0 / r0.y;
    oC0.z = 1.0 / r0.z;
    oC0.w = r0.w;
}

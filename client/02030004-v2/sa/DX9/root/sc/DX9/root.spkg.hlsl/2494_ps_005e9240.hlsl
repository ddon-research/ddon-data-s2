float4 CBSky__packed0 : register(c1);
float4 CBSky__packed1 : register(c2);
float4 CBSky__packed4 : register(c3);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    float4 r3;
    r0.w = CBSky__packed4.w;
    r0.y = v0.x * CBSky__packed0.w + r0.w;
    r0.z = v0.y * 2.0 + -1.0;
    r1.x = r0.z * -r0.z + 1.0;
    r1.x = rsqrt(r1.x);
    r1.x = 1.0 / r1.x;
    r0.w = r0.w + CBSky__packed0.w;
    r1.z = dot(r0.yy, r0.zz) + 0.0;
    r0.w = r0.w * r0.w;
    r0.w = r0.y * r0.y + -r0.w;
    r0.w = r0.w * 4.0;
    r0.w = r1.z * r1.z + -r0.w;
    r1.z = rsqrt(r0.w);
    r1.z = 1.0 / r1.z;
    r0.z = dot(r0.yy, -r0.zz) + r1.z;
    r0.z = r0.z * 0.015625;
    r0.z = (r0.w >= 0 ? r0.z : -0.03125);
    r1.y = v0.y * 2.0 + -1.0;
    r0.x = 0.0;
    r0.xy = r1.xy * r0.zz + r0.xy;
    r0.w = dot(r0.xy, r0.xy) + 0.0;
    r0.w = rsqrt(r0.w);
    r0.w = 1.0 / r0.w;
    r0.w = r0.w + -CBSky__packed4.w;
    r0.w = (r0.w >= 0 ? -r0.w : -0.0);
    r1.z = 1.0 / CBSky__packed1.w;
    r0.w = r0.w * r1.z;
    r0.w = r0.w * 1.442695;
    r0.w = exp2(r0.w);
    r2.x = 0.0;
    r2.yzw = r0.wxy;
    [loop] for (int i0 = 0; i0 < 32; i0++) {
        r2.zw = r1.xy * r0.zz + r2.zw;
        r1.w = dot(r2.zw, r2.zw) + 0.0;
        r1.w = rsqrt(r1.w);
        r1.w = 1.0 / r1.w;
        r1.w = r1.w + -CBSky__packed4.w;
        r1.w = (r1.w >= 0 ? -r1.w : -0.0);
        r1.w = r1.z * r1.w;
        r1.w = r1.w * 1.442695;
        r3.y = exp2(r1.w);
        r1.w = r2.y + r3.y;
        r3.x = r1.w * 0.5 + r2.x;
        r2.xy = r3.xy;
    }
    oC0.xyz = r0.zzz * r2.xxx;
    oC0.w = 1.0;
}

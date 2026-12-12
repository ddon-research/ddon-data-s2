sampler2D SSDevelop__tBaseMap : register(s0);
float4 __tBaseMap__invsize : register(c1);

void main(in float4 v0 : TEXCOORD0, in float2 v1 : TEXCOORD1, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0.xy = __tBaseMap__invsize.xy;
    r1 = r0.xyxy * float4(-1.0, 0.0, 1.0, 0.0) + v1.xyxy;
    r2 = tex2D(SSDevelop__tBaseMap, r1.xy);
    r1 = tex2D(SSDevelop__tBaseMap, r1.zw);
    r0.z = r1.y + r2.y;
    r1 = r0.xyxy * float4(0.0, -1.0, 0.0, 1.0) + v1.xyxy;
    r2 = tex2D(SSDevelop__tBaseMap, r1.xy);
    r1 = tex2D(SSDevelop__tBaseMap, r1.zw);
    r0.z = r0.z + r2.y;
    r0.z = r1.y + r0.z;
    r0.xy = r0.xy * float2(-1.0, 1.0) + v1;
    r1 = tex2D(SSDevelop__tBaseMap, r0.xy);
    r0.x = r0.z + r1.y;
    r0.yz = __tBaseMap__invsize.xy + v1;
    r2 = tex2D(SSDevelop__tBaseMap, r0.yz);
    r0.x = r0.x + r2.y;
    r0.yz = -__tBaseMap__invsize.xy + v1;
    r2 = tex2D(SSDevelop__tBaseMap, r0.yz);
    r0.x = r0.x + r2.y;
    r0.x = r1.y + r0.x;
    r0.x = r0.x * 0.5;
    r1.x = min(r0.x, 1.0);
    r0 = tex2D(SSDevelop__tBaseMap, v1);
    r2.w = max(r1.x, r0.y);
    r2.xyz = r0.yyy;
    r0 = r2 * v0;
    r0.x = rsqrt(r0.x);
    oC0.x = 1.0 / r0.x;
    r0.x = rsqrt(r0.y);
    oC0.y = 1.0 / r0.x;
    r0.x = rsqrt(r0.z);
    oC0.w = r0.w;
    oC0.z = 1.0 / r0.x;
}

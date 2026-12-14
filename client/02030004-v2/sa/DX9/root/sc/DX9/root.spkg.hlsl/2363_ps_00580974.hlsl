float4 CBGodRaysFilter__packed2 : register(c2);
float4 CBScreen__packed1 : register(c1);
sampler2D SSClampPoint__tBaseMap : register(s0);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    float4 r3;
    r0.xyz = float3(0.0, 1.0, 0.5);
    r0.zw = CBScreen__packed1.ww * r0.xz + v0;
    r1 = tex2D(SSClampPoint__tBaseMap, r0.zw);
    r1.xyz = r1.xyz * r1.xyz;
    r0.z = 1.0 / r1.w;
    r1.xyz = r0.zzz * r1.xyz;
    r0.xy = r0.xy * CBScreen__packed1.ww;
    r2 = r0.xyxy + float4(2.0, 0.0, 3.0, 0.0);
    r0.xy = r0.xy + float2(4.0, 0.0);
    r0.xy = float2(0.0, 2.0) * r0.xy + v0;
    r0 = tex2D(SSClampPoint__tBaseMap, r0.xy);
    r2 = float4(0.0, 1.0, 0.0, 1.5) * r2 + v0.xyxy;
    r3 = tex2D(SSClampPoint__tBaseMap, r2.xy);
    r2 = tex2D(SSClampPoint__tBaseMap, r2.zw);
    r3.xyz = r3.xyz * r3.xyz;
    r3.xyz = r3.xyz / r3.w;
    r1.w = CBGodRaysFilter__packed2.x * CBGodRaysFilter__packed2.x;
    r3.xyz = r3.xyz * r1.www;
    r1.xyz = r1.xyz * CBGodRaysFilter__packed2.xxx + r3.xyz;
    r2.xyz = r2.xyz * r2.xyz;
    r2.xyz = r2.xyz / r2.w;
    r2.xyz = r1.www * r2.xyz;
    r1.w = r1.w * r1.w;
    r1.xyz = r2.xyz * CBGodRaysFilter__packed2.xxx + r1.xyz;
    r0.xyz = r0.xyz * r0.xyz;
    r0.xyz = r0.xyz / r0.w;
    r0.xyz = r0.xyz * r1.www + r1.xyz;
    r0.xyz = r0.xyz * float3(0.25, 0.25, 0.25);
    r1.x = max(r0.x, r0.y);
    r2.x = max(r1.x, r0.z);
    r0.w = r2.x - 1.0;
    r1.x = 1.0 / r2.x;
    r0.w = (r0.w >= 0 ? r1.x : 1.0);
    r1.x = max(r0.w, 0.01);
    r0.xyz = r0.xyz * r1.xxx;
    oC0.w = r1.x;
    oC0.xyz = sqrt(r0.xyz);
}

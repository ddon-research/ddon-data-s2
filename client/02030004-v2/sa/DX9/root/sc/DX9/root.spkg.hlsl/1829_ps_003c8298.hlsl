float4 CBScreen__packed0 : register(c1);

void main(in float4 v0 : TEXCOORD0, in float4 v1 : TEXCOORD1, out float4 oC0 : COLOR0)
{
    float4 r0;
    r0.x = 1.0 / v1.w;
    r0.xy = r0.xx * v1.xy;
    r0.z = 1.0 / v0.w;
    r0.xy = v0.xy * r0.zz + -r0.xy;
    r0.xy = r0.xy * CBScreen__packed0.zw;
    oC0.xy = r0.xy * float2(4.0, 4.0) + float2(0.5019608, 0.5019608);
    oC0.zw = v0.zz * float2(1.0, 0.0) + float2(0.0, 1.0);
}

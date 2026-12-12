float4 CBHDRFactor__packed0 : register(c4);
row_major float4x4 fView : register(c1);

void main(in float3 v0 : TEXCOORD0, in float2 vPos : VPOS, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0.xy = float2(0.5, 0.5) + vPos;
    r0.xy = r0.xy * float2(0.0625, 0.0625);
    r0.zw = frac(r0.xy);
    r0.xy = -r0.zw + r0.xy;
    r0.zw = r0.xy * float2(0.5, 0.5);
    r0.zw = frac(abs(r0.zw));
    r0.xy = (r0.xy >= 0 ? r0.zw : -r0.zw);
    r0.zw = r0.xy + r0.xy;
    r0.xy = r0.xy * float2(2.0, 2.0) + float2(-1.0, -1.0);
    r0.yw = (-abs(r0.yw) >= 0 ? float2(1.0, 1.0) : float2(0.0, 0.0));
    r0.xz = (-abs(r0.xz) >= 0 ? r0.yw : float2(0.0, 0.0));
    r0.x = r0.x + r0.z;
    r0.x = (-r0.x >= 0 ? 1.0 : 0.5);
    r1.xyz = normalize(v0).xyz;
    r0.yzw = r1.yyy * fView[1].xyz;
    r0.yzw = r1.xxx * fView[0].xyz + r0.yzw;
    r0.yzw = r1.zzz * fView[2].xyz + r0.yzw;
    r0.y = dot(r0.yzw, r0.yzw);
    r0.y = rsqrt(r0.y);
    r0.y = saturate(r0.w * r0.y + 0.1);
    r0.x = r0.y * r0.x;
    r0.x = r0.x * CBHDRFactor__packed0.x;
    r0.x = rsqrt(r0.x);
    oC0.xyz = 1.0 / r0.x;
    oC0.w = 1.0;
}

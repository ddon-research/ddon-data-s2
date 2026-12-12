float2 fStencilRoutingIndex : register(c1);

void main(in float2 vPos : VPOS, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0.xy = float2(0.5, 0.5) + vPos;
    r0.zw = frac(r0.xy);
    r0.xy = -r0.zw + r0.xy;
    r0.zw = r0.xy * float2(0.5, 0.5);
    r0.zw = frac(abs(r0.zw));
    r0.xy = (r0.xy >= 0 ? r0.zw : -r0.zw);
    r1.y = 2.0;
    r0.xy = r0.xy * r1.yy + -fStencilRoutingIndex;
    r0.xy = (-abs(r0.xy) >= 0 ? float2(0.0, 0.0) : float2(1.0, 1.0));
    r0.x = r0.y + r0.x;
    r0 = (-r0.xxxx >= 0 ? float4(-0.0, -0.0, -0.0, -0.0) : float4(-1.0, -1.0, -1.0, -1.0));
    clip(r0.xyzw);
    oC0 = float4(0.0, 0.0, 0.0, 0.0);
}

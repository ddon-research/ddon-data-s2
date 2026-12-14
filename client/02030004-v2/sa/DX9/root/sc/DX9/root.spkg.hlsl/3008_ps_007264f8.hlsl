float4 CBROPTest__packed0 : register(c1);
sampler2D SSGUI__tGUIAlphaMap : register(s0);

void main(in float4 v0 : TEXCOORD0, in float4 v1 : TEXCOORD1, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0 = tex2D(SSGUI__tGUIAlphaMap, v1.zw);
    r0.y = r0.x * v0.w;
    r0.x = v0.w * -r0.x + CBROPTest__packed0.x;
    r1 = (r0.xxxx >= 0 ? float4(-1.0, -1.0, -1.0, -1.0) : float4(-0.0, -0.0, -0.0, -0.0));
    clip(r1.xyzw);
    oC0.xyz = sqrt(v0.xyz);
    oC0.w = r0.y;
}

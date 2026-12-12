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
    r0.x = rsqrt(v0.x);
    r0.z = rsqrt(v0.y);
    r0.w = rsqrt(v0.z);
    oC0.x = 1.0 / r0.x;
    oC0.y = 1.0 / r0.z;
    oC0.z = 1.0 / r0.w;
    oC0.w = r0.y;
}

sampler2D SSGUI__tGUIAlphaMap : register(s0);

void main(in float4 v0 : TEXCOORD0, in float4 v1 : TEXCOORD1, out float4 oC0 : COLOR0)
{
    float4 r0;
    r0 = tex2D(SSGUI__tGUIAlphaMap, v1.zw);
    oC0.w = r0.x * v0.w;
    r0.x = rsqrt(v0.x);
    oC0.x = 1.0 / r0.x;
    r0.x = rsqrt(v0.y);
    oC0.y = 1.0 / r0.x;
    r0.x = rsqrt(v0.z);
    oC0.z = 1.0 / r0.x;
}

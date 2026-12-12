void main(in float4 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    r0.x = rsqrt(v0.x);
    oC0.x = 1.0 / r0.x;
    r0.x = rsqrt(v0.y);
    oC0.y = 1.0 / r0.x;
    r0.x = rsqrt(v0.z);
    oC0.z = 1.0 / r0.x;
    oC0.w = v0.w;
}

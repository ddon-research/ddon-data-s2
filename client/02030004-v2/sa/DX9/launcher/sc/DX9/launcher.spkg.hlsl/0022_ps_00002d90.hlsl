float4 fDummyColor : register(c1);

void main(out float4 oC0 : COLOR0)
{
    float4 r0;
    r0.x = rsqrt(fDummyColor.x);
    oC0.x = 1.0 / r0.x;
    r0.x = rsqrt(fDummyColor.y);
    oC0.y = 1.0 / r0.x;
    r0.x = rsqrt(fDummyColor.z);
    oC0.z = 1.0 / r0.x;
    oC0.w = fDummyColor.w;
}

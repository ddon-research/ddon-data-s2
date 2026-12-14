float4 fDummyColor : register(c1);

void main(out float4 oC0 : COLOR0)
{
    float4 r0;
    oC0.xyz = sqrt(fDummyColor.xyz);
    oC0.w = fDummyColor.w;
}

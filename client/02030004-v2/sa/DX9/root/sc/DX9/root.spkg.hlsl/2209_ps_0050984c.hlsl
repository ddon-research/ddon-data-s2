float4 CBHDRFactor__packed0 : register(c1);
float4 CBROPTest__packed0 : register(c2);

void main(in float4 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    r0.x = CBROPTest__packed0.x + -v0.w;
    r0 = (r0.xxxx >= 0 ? float4(-1.0, -1.0, -1.0, -1.0) : float4(-0.0, -0.0, -0.0, -0.0));
    clip(r0.xyzw);
    r0.xyz = CBHDRFactor__packed0.xxx * v0.xyz;
    oC0.xyz = sqrt(r0.xyz);
    oC0.w = v0.w;
}

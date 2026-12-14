void main(in float4 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    oC0.xyz = sqrt(v0.xyz);
    oC0.w = v0.w;
}

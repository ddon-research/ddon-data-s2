float4 CBROPTest__packed0 : register(c1);
sampler2D SSWrapPoint__tBaseMap : register(s0);

void main(in float4 v0 : TEXCOORD0, in float2 v1 : TEXCOORD1, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0 = tex2D(SSWrapPoint__tBaseMap, v1);
    r1 = r0.yyyy * v0;
    r0.x = v0.w * -r0.y + CBROPTest__packed0.x;
    r0 = (r0.xxxx >= 0 ? float4(-1.0, -1.0, -1.0, -1.0) : float4(-0.0, -0.0, -0.0, -0.0));
    clip(r0.xyzw);
    oC0.xyz = sqrt(r1.xyz);
    oC0.w = r1.w;
}

float4 CBROPTest__packed0 : register(c1);
sampler2D SSWrapLinear__tBaseMap : register(s0);

void main(in float4 v0 : TEXCOORD0, in float2 v1 : TEXCOORD1, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0 = tex2D(SSWrapLinear__tBaseMap, v1);
    r0.x = r0.w * v0.w;
    r0.y = v0.w * -r0.w + CBROPTest__packed0.x;
    r1 = (r0.yyyy >= 0 ? float4(-1.0, -1.0, -1.0, -1.0) : float4(-0.0, -0.0, -0.0, -0.0));
    clip(r1.xyzw);
    oC0.xyz = float3(0.0, 0.0, 0.0);
    oC0.w = r0.x;
}

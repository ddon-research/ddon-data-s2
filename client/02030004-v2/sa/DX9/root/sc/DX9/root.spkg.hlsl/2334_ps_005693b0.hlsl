sampler2D SSPoint__tSoftBodySrcTex1 : register(s0);
sampler2D SSPoint__tSoftBodySrcTex2 : register(s1);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0 = float4(1.0, 1.0, 0.0, 0.0) * v0.xyxx;
    r1 = tex2Dlod(SSPoint__tSoftBodySrcTex1, r0);
    r0 = tex2Dlod(SSPoint__tSoftBodySrcTex2, r0);
    oC0.w = r0.w;
    oC0.xyz = r1.xyz;
}

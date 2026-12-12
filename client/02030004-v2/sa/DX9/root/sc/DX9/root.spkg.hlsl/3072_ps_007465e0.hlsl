sampler2D SSPoint__tSoftBodySrcTex1 : register(s0);
row_major float3x4 fSbDiffMatrixInv : register(c1);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0 = float4(1.0, 1.0, 0.0, 0.0) * v0.xyxx;
    r0 = tex2Dlod(SSPoint__tSoftBodySrcTex1, r0);
    r1 = r0.xyzx * float4(1.0, 1.0, 1.0, 0.0) + float4(0.0, 0.0, 0.0, 1.0);
    oC0.w = r0.w;
    oC0.x = dot(fSbDiffMatrixInv[0], r1);
    oC0.y = dot(fSbDiffMatrixInv[1], r1);
    oC0.z = dot(fSbDiffMatrixInv[2], r1);
}

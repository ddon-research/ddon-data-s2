float4 CBSoftBodyQuad__packed0 : register(c1);
float4 CBSoftBodyRtParam__packed0 : register(c2);
sampler2D SSPoint__tSoftBodySrcTex1 : register(s0);
sampler2D SSPoint__tSoftBodySrcTex2 : register(s1);
sampler2D SSPoint__tSoftBodySrcTex4 : register(s2);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    float4 r3;
    float4 r4;
    r0 = float4(1.0, 1.0, 0.0, 0.0) * v0.xyxx;
    r1 = tex2Dlod(SSPoint__tSoftBodySrcTex1, r0);
    r2 = tex2Dlod(SSPoint__tSoftBodySrcTex2, r0);
    [branch] if (r1.x >= 0.0) {
        r0 = tex2Dlod(SSPoint__tSoftBodySrcTex4, r0);
        r0.w = 1.0 / CBSoftBodyQuad__packed0.y;
        r1.y = r0.w * r1.x;
        r3.x = frac(r1.y);
        r1.y = r1.y + -r3.x;
        r1.x = CBSoftBodyQuad__packed0.y * -r1.y + r1.x;
        r1.x = r1.x + CBSoftBodyQuad__packed0.x;
        r3.x = r0.w * r1.x;
        r0.w = r1.y + CBSoftBodyQuad__packed0.x;
        r1.x = 1.0 / CBSoftBodyQuad__packed0.z;
        r3.y = r0.w * r1.x;
        r3.zw = float2(0.0, 0.0);
        r4 = tex2Dlod(SSPoint__tSoftBodySrcTex2, r3.xyww);
        r3 = tex2Dlod(SSPoint__tSoftBodySrcTex4, r3);
        r4.xyz = r2.xyz + -r4.xyz;
        r0.w = dot(r4.xyz, r4.xyz);
        r0.xyz = r0.xyz + -r3.xyz;
        r0.x = dot(r0.xyz, r0.xyz);
        r0.y = r1.z * 10.0 + abs(r2.w);
        r0.z = r1.w * 10.0 + abs(r4.w);
        r1.x = -r0.x + r0.w;
        r1.x = r0.y * r1.x;
        r1.y = r0.x + r0.w;
        r0.z = r0.z * r1.y;
        r0.y = r0.y * r1.y + r0.z;
        r0.y = 1.0 / r0.y;
        r0.y = r0.y * r1.x;
        r1.xyz = r0.yyy * r4.xyz;
        oC0.xyz = -r1.xyz * CBSoftBodyRtParam__packed0.xxx + r2.xyz;
        r0.x = r0.x * 20.0 + -r0.w;
        oC0.w = (r0.x >= 0 ? abs(r2.w) : -abs(r2.w));
    } else {
        oC0 = r2;
    }
}

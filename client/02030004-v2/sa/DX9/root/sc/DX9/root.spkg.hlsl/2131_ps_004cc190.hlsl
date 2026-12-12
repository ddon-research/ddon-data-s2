sampler2D SSPoint__tBaseMap : register(s0);
float4 fColorCorrectColor : register(c5);
float3 fColorCorrectGamma : register(c6);
row_major float4x4 fColorCorrectMatrix : register(c1);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0 = tex2D(SSPoint__tBaseMap, v0);
    r0.xyz = r0.xyz * r0.xyz;
    oC0.w = r0.w;
    r1.xyz = r0.yyy * fColorCorrectMatrix[1].xyz;
    r1.xyz = r0.xxx * fColorCorrectMatrix[0].xyz + r1.xyz;
    r1.xyz = r0.zzz * fColorCorrectMatrix[2].xyz + r1.xyz;
    r1.xyz = r1.xyz + fColorCorrectMatrix[3].xyz;
    r2.xyz = lerp(r0.xyz, r1.xyz, fColorCorrectColor.www);
    r0.xyz = max(r2.xyz, float3(0.0, 0.0, 0.0));
    r1.x = log2(r0.x);
    r1.y = log2(r0.y);
    r1.z = log2(r0.z);
    r0.xyz = r1.xyz * fColorCorrectGamma;
    r0.x = exp2(r0.x);
    r0.x = rsqrt(r0.x);
    oC0.x = 1.0 / r0.x;
    r0.x = exp2(r0.y);
    r0.y = exp2(r0.z);
    r0.y = rsqrt(r0.y);
    oC0.z = 1.0 / r0.y;
    r0.x = rsqrt(r0.x);
    oC0.y = 1.0 / r0.x;
}

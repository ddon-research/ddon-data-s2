sampler2D SSPoint__tBaseMap : register(s0);
sampler2D SSPoint__tColorCorrectTableMap : register(s1);
float4 fColorCorrectColor : register(c5);
row_major float4x4 fColorCorrectMatrix : register(c1);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    float4 r3;
    r0 = tex2D(SSPoint__tBaseMap, v0);
    r0.xyz = r0.xyz * r0.xyz;
    oC0.w = r0.w;
    r1.xyz = r0.yyy * fColorCorrectMatrix[1].xyz;
    r1.xyz = r0.xxx * fColorCorrectMatrix[0].xyz + r1.xyz;
    r1.xyz = r0.zzz * fColorCorrectMatrix[2].xyz + r1.xyz;
    r1.xyz = r1.xyz + fColorCorrectMatrix[3].xyz;
    r2 = tex2D(SSPoint__tColorCorrectTableMap, r1.xx);
    r2.x = r2.x * r2.x;
    r3 = tex2D(SSPoint__tColorCorrectTableMap, r1.yy);
    r1 = tex2D(SSPoint__tColorCorrectTableMap, r1.zz);
    r2.z = r1.z * r1.z;
    r2.y = r3.y * r3.y;
    r1.xyz = lerp(r0.xyz, r2.xyz, fColorCorrectColor.www);
    r0.x = rsqrt(r1.x);
    oC0.x = 1.0 / r0.x;
    r0.x = rsqrt(r1.y);
    r0.y = rsqrt(r1.z);
    oC0.z = 1.0 / r0.y;
    oC0.y = 1.0 / r0.x;
}

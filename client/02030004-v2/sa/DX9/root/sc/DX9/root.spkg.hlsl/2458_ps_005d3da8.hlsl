float4 CBROPTest__packed0 : register(c1);
sampler2D SSGUI__tGUIAlphaMap : register(s2);
sampler2D SSGUI__tGUIBaseMap : register(s0);
sampler2D SSGUI__tGUIBlendMap : register(s1);
float4 fGUIAmbientColor : register(c3);
float4 fGUIColorScale : register(c2);
float4 fGUISaturationParam : register(c4);

void main(in float4 v0 : TEXCOORD0, in float4 v1 : TEXCOORD1, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    float4 r3;
    r0 = tex2D(SSGUI__tGUIBaseMap, v1.xy);
    r0.xyz = r0.xyz * r0.xyz;
    r1 = tex2D(SSGUI__tGUIBlendMap, v1.zw);
    r2 = r1.xzxz + float4(-0.482353, -0.482353, -0.482353, -0.482353);
    r1.xz = saturate(r2.xw * float2(1.402, 1.772) + r1.ww);
    r3.x = pow(r1.x, 2.2);
    r1.x = r2.y * -0.34414 + r1.w;
    r1.x = saturate(r2.z * -0.71414 + r1.x);
    r3.y = pow(r1.x, 2.2);
    r3.z = pow(r1.z, 2.2);
    r0 = r0 * v0;
    r3.w = r1.y;
    r0 = r0 * r3;
    r1 = fGUIColorScale;
    r0 = r0 * r1 + fGUIAmbientColor;
    r1.x = dot(r0.xyz, float3(0.2989, 0.5866, 0.1145));
    r2 = lerp(r0, r1.xxxx, fGUISaturationParam);
    r0 = tex2D(SSGUI__tGUIAlphaMap, v1.zw);
    r0.y = r0.x * r2.w;
    r0.x = r2.w * -r0.x + CBROPTest__packed0.x;
    r1 = (r0.xxxx >= 0 ? float4(-1.0, -1.0, -1.0, -1.0) : float4(-0.0, -0.0, -0.0, -0.0));
    clip(r1.xyzw);
    r0.x = rsqrt(r2.x);
    r0.z = rsqrt(r2.y);
    r0.w = rsqrt(r2.z);
    oC0.x = 1.0 / r0.x;
    oC0.y = 1.0 / r0.z;
    oC0.z = 1.0 / r0.w;
    oC0.w = r0.y;
}

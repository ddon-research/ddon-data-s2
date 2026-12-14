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
    float4 r4;
    r0 = tex2D(SSGUI__tGUIBaseMap, v1.xy);
    r1 = r0.xzxz + float4(-0.482353, -0.482353, -0.482353, -0.482353);
    r0.xz = saturate(r1.xw * float2(1.402, 1.772) + r0.ww);
    r2.x = pow(r0.x, 2.2);
    r2.z = pow(r0.z, 2.2);
    r0.x = r0.w - r1.y * 0.34414;
    r0.x = saturate(r0.x - r1.z * 0.71414);
    r2.y = pow(r0.x, 2.2);
    r1 = tex2D(SSGUI__tGUIBlendMap, v1.zw);
    r3 = r1.xzxz + float4(-0.482353, -0.482353, -0.482353, -0.482353);
    r0.xz = saturate(r3.xw * float2(1.402, 1.772) + r1.ww);
    r4.x = pow(r0.x, 2.2);
    r4.z = pow(r0.z, 2.2);
    r0.x = r1.w - r3.y * 0.34414;
    r0.x = saturate(r0.x - r3.z * 0.71414);
    r4.y = pow(r0.x, 2.2);
    r2.w = r0.y;
    r0 = r2 * v0;
    r4.w = r1.y;
    r0 = r0 * r4;
    r1 = fGUIColorScale;
    r0 = r0 * r1 + fGUIAmbientColor;
    r1.x = dot(r0.xyz, float3(0.2989, 0.5866, 0.1145));
    r2 = lerp(r0, r1.xxxx, fGUISaturationParam);
    r0 = tex2D(SSGUI__tGUIAlphaMap, v1.zw);
    r0.y = r0.x * r2.w;
    r0.x = r2.w * -r0.x + CBROPTest__packed0.x;
    r1 = (r0.xxxx >= 0 ? float4(-1.0, -1.0, -1.0, -1.0) : float4(-0.0, -0.0, -0.0, -0.0));
    clip(r1.xyzw);
    oC0.xyz = sqrt(r2.xyz);
    oC0.w = r0.y;
}

float4 CBROPTest__packed0 : register(c1);
sampler2D SSGUI__tGUIAlphaMap : register(s1);
sampler2D SSGUI__tGUIBaseMap : register(s0);
float4 fGUIAmbientColor : register(c4);
float4 fGUIColorScale : register(c3);
float4 fGUISaturationParam : register(c5);
float4 fGUIUVClamp : register(c2);

void main(in float4 v0 : TEXCOORD0, in float4 v1 : TEXCOORD1, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0.xy = -fGUIUVClamp.xy + fGUIUVClamp.zw;
    r1.x = 1.0 / r0.x;
    r1.y = 1.0 / r0.y;
    r0.xy = r1.xy * v1.xy;
    r0.zw = frac(abs(r0.xy));
    r0.xy = (r0.xy >= 0 ? r0.zw : -r0.zw);
    r1.xy = lerp(fGUIUVClamp.xy, fGUIUVClamp.zw, r0.xy);
    r0 = tex2D(SSGUI__tGUIBaseMap, r1.xy);
    r1 = r0.xzxz + float4(-0.482353, -0.482353, -0.482353, -0.482353);
    r0.xz = saturate(r1.xw * float2(1.402, 1.772) + r0.ww);
    r2.x = pow(r0.x, 2.2);
    r0.x = r1.y * -0.34414 + r0.w;
    r0.x = saturate(r1.z * -0.71414 + r0.x);
    r2.y = pow(r0.x, 2.2);
    r2.z = pow(r0.z, 2.2);
    r2.w = r0.y;
    r0 = r2 * v0;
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

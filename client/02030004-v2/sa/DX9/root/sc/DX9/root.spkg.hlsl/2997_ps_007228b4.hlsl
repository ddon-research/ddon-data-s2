float4 fGUIAmbientColor : register(c2);
float4 fGUIColorScale : register(c1);
float4 fGUISaturationParam : register(c3);

void main(in float4 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0 = fGUIColorScale;
    r0 = v0 * r0 + fGUIAmbientColor;
    r1.x = dot(r0.xyz, float3(0.2989, 0.5866, 0.1145));
    r2 = lerp(r0, r1.xxxx, fGUISaturationParam);
    r0.x = rsqrt(r2.x);
    oC0.x = 1.0 / r0.x;
    r0.x = rsqrt(r2.y);
    oC0.y = 1.0 / r0.x;
    r0.x = rsqrt(r2.z);
    oC0.w = r2.w;
    oC0.z = 1.0 / r0.x;
}

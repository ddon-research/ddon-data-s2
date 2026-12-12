sampler2D SSGUI__tGUIAlphaMap : register(s0);
float4 fGUISaturationParam : register(c1);

void main(in float4 v0 : TEXCOORD0, in float4 v1 : TEXCOORD1, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0 = tex2D(SSGUI__tGUIAlphaMap, v1.zw);
    r0.y = dot(v0.xyz, float3(0.2989, 0.5866, 0.1145));
    r1 = lerp(v0, r0.yyyy, fGUISaturationParam);
    oC0.w = r0.x * r1.w;
    r0.x = rsqrt(r1.x);
    oC0.x = 1.0 / r0.x;
    r0.x = rsqrt(r1.y);
    r0.y = rsqrt(r1.z);
    oC0.z = 1.0 / r0.y;
    oC0.y = 1.0 / r0.x;
}

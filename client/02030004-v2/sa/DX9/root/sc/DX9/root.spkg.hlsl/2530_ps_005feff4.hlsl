float4 fGUISaturationParam : register(c1);

void main(in float4 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0.x = dot(v0.xyz, float3(0.2989, 0.5866, 0.1145));
    r1 = lerp(v0, r0.xxxx, fGUISaturationParam);
    r0.x = rsqrt(r1.x);
    oC0.x = 1.0 / r0.x;
    r0.x = rsqrt(r1.y);
    oC0.y = 1.0 / r0.x;
    r0.x = rsqrt(r1.z);
    oC0.w = r1.w;
    oC0.z = 1.0 / r0.x;
}

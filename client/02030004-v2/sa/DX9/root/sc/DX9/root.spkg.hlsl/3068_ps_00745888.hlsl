float4 CBROPTest__packed0 : register(c1);
float4 fGUISaturationParam : register(c2);

void main(in float4 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0.x = dot(v0.xyz, float3(0.2989, 0.5866, 0.1145));
    r1 = lerp(v0, r0.xxxx, fGUISaturationParam);
    r0.x = -r1.w + CBROPTest__packed0.x;
    r0 = (r0.xxxx >= 0 ? float4(-1.0, -1.0, -1.0, -1.0) : float4(-0.0, -0.0, -0.0, -0.0));
    clip(r0.xyzw);
    r0.x = rsqrt(r1.x);
    r0.y = rsqrt(r1.y);
    r0.z = rsqrt(r1.z);
    oC0.x = 1.0 / r0.x;
    oC0.y = 1.0 / r0.y;
    oC0.z = 1.0 / r0.z;
    oC0.w = r1.w;
}

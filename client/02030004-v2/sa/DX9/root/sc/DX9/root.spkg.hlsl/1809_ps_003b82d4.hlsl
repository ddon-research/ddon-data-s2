float4 CBROPTest__packed0 : register(c1);
sampler2D SSGUI__tGUIAlphaMap : register(s0);
float4 fGUISaturationParam : register(c2);

void main(in float4 v0 : TEXCOORD0, in float4 v1 : TEXCOORD1, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0.x = dot(v0.xyz, float3(0.2989, 0.5866, 0.1145));
    r1 = lerp(v0, r0.xxxx, fGUISaturationParam);
    r0 = tex2D(SSGUI__tGUIAlphaMap, v1.zw);
    r0.y = r0.x * r1.w;
    r0.x = r1.w * -r0.x + CBROPTest__packed0.x;
    r2 = (r0.xxxx >= 0 ? float4(-1.0, -1.0, -1.0, -1.0) : float4(-0.0, -0.0, -0.0, -0.0));
    clip(r2.xyzw);
    oC0.xyz = sqrt(r1.xyz);
    oC0.w = r0.y;
}

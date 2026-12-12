sampler2D SSLinear__tYUVDecoderU : register(s1);
sampler2D SSLinear__tYUVDecoderV : register(s2);
sampler2D SSLinear__tYUVDecoderY : register(s0);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0 = tex2D(SSLinear__tYUVDecoderV, v0);
    r0.x = r0.w + -0.5;
    r0.xy = r0.xx * float2(1.596, 0.813);
    r1 = tex2D(SSLinear__tYUVDecoderU, v0);
    r0.z = r1.w + -0.5;
    r0.y = r0.z * -0.391 + -r0.y;
    r0.z = r0.z * 2.018;
    r1 = tex2D(SSLinear__tYUVDecoderY, v0);
    r0.w = r1.w + -0.0625;
    r1.y = r0.w * 1.164 + r0.y;
    r1.x = r0.w * 1.164 + r0.x;
    r1.z = r0.w * 1.164 + r0.z;
    r0.xyz = r1.xyz + float3(0.055, 0.055, 0.055);
    r0.xyz = r0.xyz * float3(0.9478673, 0.9478673, 0.9478673);
    r2.x = log2(r0.x);
    r2.y = log2(r0.y);
    r2.z = log2(r0.z);
    r0.xyz = r2.xyz * float3(2.4, 2.4, 2.4);
    r2.x = exp2(r0.x);
    r2.y = exp2(r0.y);
    r2.z = exp2(r0.z);
    r0.xyz = -r1.xyz + float3(0.003131, 0.003131, 0.003131);
    r1.xyz = r1.xyz * float3(0.07739938, 0.07739938, 0.07739938);
    r0.xyz = (r0.xyz >= 0 ? r1.xyz : r2.xyz);
    r0.x = rsqrt(r0.x);
    oC0.x = 1.0 / r0.x;
    r0.x = rsqrt(r0.y);
    r0.y = rsqrt(r0.z);
    oC0.z = 1.0 / r0.y;
    oC0.y = 1.0 / r0.x;
    oC0.w = 1.0;
}

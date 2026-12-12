float4 CBROPTest__packed0 : register(c1);
sampler2D SSWrapLinear__tBaseMap : register(s0);
float3 fPrimLvCorrValue : register(c2);

void main(in float4 v0 : TEXCOORD0, in float3 v1 : TEXCOORD1, in float3 v2 : TEXCOORD2, in float2 v3 : TEXCOORD3, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0 = tex2D(SSWrapLinear__tBaseMap, v3);
    r0.xyz = r0.xyz * r0.xyz;
    r0.xyz = r0.xyz * v0.xyz;
    r0.w = v0.w * r0.w + -fPrimLvCorrValue.x;
    r1.x = -fPrimLvCorrValue.x + fPrimLvCorrValue.y;
    r1.x = 1.0 / r1.x;
    r0.w = saturate(r0.w * r1.x);
    r1.x = -r0.w + CBROPTest__packed0.x;
    r1 = (r1.xxxx >= 0 ? float4(-1.0, -1.0, -1.0, -1.0) : float4(-0.0, -0.0, -0.0, -0.0));
    clip(r1.xyzw);
    r1.xyz = min(v2, float3(1.0, 1.0, 1.0));
    oC0.xyz = r0.xyz * r1.xyz + v1;
    oC0.w = r0.w;
}

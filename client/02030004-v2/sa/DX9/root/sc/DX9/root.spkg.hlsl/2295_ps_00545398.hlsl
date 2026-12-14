float4 CBDOFFilter__packed9 : register(c2);
float4 CBHDRFactor__packed0 : register(c1);
sampler2D SSFilter__tBaseMap : register(s1);
sampler2D SSPoint__tDepthMap : register(s0);

void main(in float2 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    r0 = tex2D(SSPoint__tDepthMap, v0);
    r0.x = dot(r0.xyz, float3(1.0, 0.003921569, 1.53787e-5));
    r0.y = -r0.x + CBDOFFilter__packed9.w;
    oC0.w = (r0.y >= 0 ? r0.x : 1.0);
    r0 = tex2D(SSFilter__tBaseMap, v0);
    r0.xyz = r0.xyz * r0.xyz;
    r0.xyz = r0.xyz / r0.w;
    r0.xyz = r0.xyz * CBHDRFactor__packed0.www;
    oC0.xyz = sqrt(r0.xyz);
}

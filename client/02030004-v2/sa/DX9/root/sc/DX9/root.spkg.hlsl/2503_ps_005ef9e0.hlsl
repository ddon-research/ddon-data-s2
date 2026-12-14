float4 CBROPTest__packed0 : register(c1);
sampler2D SSGUI__tGUIBaseMap : register(s0);
float4 fGUIUVClamp : register(c2);

void main(in float4 v0 : TEXCOORD0, in float2 v1 : TEXCOORD1, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    r0.xy = fGUIUVClamp.xy + v1;
    r0.xy = (v1 >= 0 ? r0.xy : fGUIUVClamp.xy);
    r1.xy = min(fGUIUVClamp.zw, r0.xy);
    r0 = tex2D(SSGUI__tGUIBaseMap, r1.xy);
    r0.xyz = r0.xyz * r0.xyz;
    r1 = r0 * v0;
    r0.x = r0.w * -v0.w + CBROPTest__packed0.x;
    r0 = (r0.xxxx >= 0 ? float4(-1.0, -1.0, -1.0, -1.0) : float4(-0.0, -0.0, -0.0, -0.0));
    clip(r0.xyzw);
    oC0.xyz = sqrt(r1.xyz);
    oC0.w = r1.w;
}

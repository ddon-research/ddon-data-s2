float4 fGUIAmbientColor : register(c2);
float4 fGUIColorScale : register(c1);

void main(in float4 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    r0 = fGUIColorScale;
    r0 = v0 * r0 + fGUIAmbientColor;
    oC0.xy = sqrt(r0.xy);
    r0.x = rsqrt(r0.z);
    oC0.w = r0.w;
    oC0.z = 1.0 / r0.x;
}

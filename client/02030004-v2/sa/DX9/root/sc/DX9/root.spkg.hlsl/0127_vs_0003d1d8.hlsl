float4 fGUIAlphaMaskRect : register(c13);
float2 fGUIInvTextureSize : register(c11);
row_major float4x4 fGUIMatrix : register(c1);
float4 fGUIStaticColor : register(c12);
row_major float4x4 fGUIWMatrix : register(c10);
row_major float4x4 fProj : register(c5);
float2 fScreenHalfPixelOffset : register(c9);

void main(in float4 v0 : POSITION0, in float4 v1 : TANGENT0, out float4 o0 : POSITION0, out float4 o1 : TEXCOORD0, out float4 o2 : TEXCOORD1)
{
    float4 r0;
    float4 r1;
    r0.z = fGUIMatrix[3].z;
    r1.zw = fProj[2].zw;
    r0.xy = -r0.zz * r1.zw + fProj[3].zw;
    r0.y = 1.0 / r0.y;
    r0.x = r0.y * r0.x;
    o0.z = min(r0.x, 1.0);
    o2.xy = fGUIInvTextureSize * v1.xy;
    r0.x = log2(fGUIStaticColor.x);
    r0.y = log2(fGUIStaticColor.y);
    r0.z = log2(fGUIStaticColor.z);
    r0.xyz = r0.xyz * float3(2.2, 2.2, 2.2);
    o1.x = exp2(r0.x);
    o1.y = exp2(r0.y);
    o1.z = exp2(r0.z);
    r0.xy = fGUIMatrix[1].xy * v0.yy;
    r0.xy = v0.xx * fGUIMatrix[0].xy + r0.xy;
    r0.xy = v0.zz * fGUIMatrix[2].xy + r0.xy;
    r0.xy = r0.xy + fGUIMatrix[3].xy;
    r0.xy = r0.xy * fGUIWMatrix[0].xy + fGUIWMatrix[0].zw;
    r0.zw = r0.xy + float2(1.0, 1.0);
    r0.z = r0.z * fGUIAlphaMaskRect.z;
    r0.w = r0.w * -0.5 + 1.0;
    r1.w = r0.w * fGUIAlphaMaskRect.w;
    r1.z = r0.z * 0.5;
    o2.zw = r1.zw + fGUIAlphaMaskRect.xy;
    o0.x = r0.x + -fScreenHalfPixelOffset.x;
    o0.y = r0.y + fScreenHalfPixelOffset.y;
    o0.w = 1.0;
    o1.w = fGUIStaticColor.w;
}

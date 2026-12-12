float4 CBFilter__packed0 : register(c3);
float4 CBRadialBlurFilter__packed0 : register(c2);
sampler2D SSPoint__tOcclusionMap : register(s0);
float2 fScreenHalfPixelOffset : register(c1);

void main(in float4 v0 : POSITION0, out float4 o0 : POSITION0, out float4 o1 : TEXCOORD0, out float4 o2 : TEXCOORD1, out float4 o3 : TEXCOORD2, out float4 o4 : TEXCOORD3, out float4 o5 : TEXCOORD4, out float4 o6 : TEXCOORD5, out float4 o7 : TEXCOORD6)
{
    float4 r0;
    float4 r1;
    float4 r2;
    float4 r3;
    r0.xy = lerp(CBRadialBlurFilter__packed0.xy, v0.zw, CBRadialBlurFilter__packed0.zz);
    r0.xy = max(r0.xy, CBFilter__packed0.xy);
    o1.xy = min(r0.xy, CBFilter__packed0.zw);
    r0.zw = CBRadialBlurFilter__packed0.zw;
    r1 = r0.wwww * float4(0.09090909, 0.18181819, 0.27272728, 0.36363637) + r0.zzzz;
    r2 = lerp(CBRadialBlurFilter__packed0.xyxy, v0.zwzw, r1.xxyy);
    r3 = lerp(CBRadialBlurFilter__packed0.xyxy, v0.zwzw, r1.zzww);
    r1 = max(r3, CBFilter__packed0.xyxy);
    r2 = max(r2, CBFilter__packed0.xyxy);
    o1.zw = min(r2.xy, CBFilter__packed0.zw);
    o2.xy = min(r2.zw, CBFilter__packed0.zw);
    o2.zw = min(r1.xy, CBFilter__packed0.zw);
    o3.xy = min(r1.zw, CBFilter__packed0.zw);
    r1 = r0.wwww * float4(0.45454547, 0.54545456, 0.6363636, 0.72727275) + r0.zzzz;
    r2 = lerp(CBRadialBlurFilter__packed0.xyxy, v0.zwzw, r1.xxyy);
    r3 = lerp(CBRadialBlurFilter__packed0.xyxy, v0.zwzw, r1.zzww);
    r1 = max(r3, CBFilter__packed0.xyxy);
    r2 = max(r2, CBFilter__packed0.xyxy);
    o3.zw = min(r2.xy, CBFilter__packed0.zw);
    o4.xy = min(r2.zw, CBFilter__packed0.zw);
    o4.zw = min(r1.xy, CBFilter__packed0.zw);
    o5.xy = min(r1.zw, CBFilter__packed0.zw);
    r0 = r0.wwww * float4(0.8181818, 0.8181818, 0.90909094, 0.90909094) + r0.zzzz;
    r1 = lerp(CBRadialBlurFilter__packed0.xyxy, v0.zwzw, r0);
    r0 = max(r1, CBFilter__packed0.xyxy);
    o5.zw = min(r0.xy, CBFilter__packed0.zw);
    r0.x = CBRadialBlurFilter__packed0.w + CBRadialBlurFilter__packed0.z;
    r1.xy = lerp(CBRadialBlurFilter__packed0.xy, v0.zw, r0.xx);
    r0.xy = max(r1.xy, CBFilter__packed0.xy);
    o6 = min(r0.zwxy, CBFilter__packed0.zwzw);
    o0.x = -fScreenHalfPixelOffset.x + v0.x;
    o0.y = fScreenHalfPixelOffset.y + v0.y;
    o0.zw = float2(0.0, 1.0);
    r0 = tex2Dlod(SSPoint__tOcclusionMap, float4(0.0, 0.0, 0.0, 0.0));
    o7.x = r0.x;
    o7.yzw = float3(0.0, 0.0, 0.0);
}

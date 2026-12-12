float4 CBFilter__packed0 : register(c3);
float4 CBRadialBlurFilter__packed0 : register(c2);
sampler2D SSPoint__tOcclusionMap : register(s0);
float2 fScreenHalfPixelOffset : register(c1);

void main(in float4 v0 : POSITION0, out float4 o0 : POSITION0, out float4 o1 : TEXCOORD0, out float4 o2 : TEXCOORD1, out float4 o3 : TEXCOORD2, out float4 o4 : TEXCOORD3)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0.xy = lerp(CBRadialBlurFilter__packed0.xy, v0.zw, CBRadialBlurFilter__packed0.zz);
    r0.xy = max(r0.xy, CBFilter__packed0.xy);
    o1.xy = min(r0.xy, CBFilter__packed0.zw);
    r0.zw = CBRadialBlurFilter__packed0.zw;
    r0.xyz = r0.www * float3(0.25, 0.5, 0.75) + r0.zzz;
    r1 = lerp(CBRadialBlurFilter__packed0.xyxy, v0.zwzw, r0.xxyy);
    r2.xy = lerp(CBRadialBlurFilter__packed0.xy, v0.zw, r0.zz);
    r0.xy = max(r2.xy, CBFilter__packed0.xy);
    o2.zw = min(r0.xy, CBFilter__packed0.zw);
    r0 = max(r1, CBFilter__packed0.xyxy);
    o1.zw = min(r0.xy, CBFilter__packed0.zw);
    o2.xy = min(r0.zw, CBFilter__packed0.zw);
    r0.x = CBRadialBlurFilter__packed0.w + CBRadialBlurFilter__packed0.z;
    r1.xy = lerp(CBRadialBlurFilter__packed0.xy, v0.zw, r0.xx);
    r0.xy = max(r1.xy, CBFilter__packed0.xy);
    o3.xy = min(r0.xy, CBFilter__packed0.zw);
    o0.x = -fScreenHalfPixelOffset.x + v0.x;
    o0.y = fScreenHalfPixelOffset.y + v0.y;
    o0.zw = float2(0.0, 1.0);
    o3.zw = float2(0.0, 0.0);
    r0 = tex2Dlod(SSPoint__tOcclusionMap, float4(0.0, 0.0, 0.0, 0.0));
    o4.x = r0.x;
    o4.yzw = float3(0.0, 0.0, 0.0);
}

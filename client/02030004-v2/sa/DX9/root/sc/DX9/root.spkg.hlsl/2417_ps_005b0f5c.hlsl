float4 CBCubeMapFilter__packed1 : register(c1);
samplerCUBE SSPoint__tCubeMap : register(s0);
float3 fAppCubeMapBaseColor : register(c3);
float4 fAppCubeMapColor : register(c2);

void main(in float3 v0 : TEXCOORD0, out float4 oC0 : COLOR0)
{
    float4 r0;
    float4 r1;
    float4 r2;
    r0.xyz = v0;
    r0.w = CBCubeMapFilter__packed1.y;
    r0 = texCUBElod(SSPoint__tCubeMap, r0);
    r1.xyz = r0.xyz * r0.xyz;
    r0.xyz = r0.xyz * -r0.xyz + float3(1.0, 1.0, 1.0);
    r0.xyz = CBCubeMapFilter__packed1.zzz * r0.xyz + r1.xyz;
    r0.xyz = r0.xyz * fAppCubeMapBaseColor;
    r1.xy = float2(1.0, -1.0);
    r1.yzw = r1.yyy + fAppCubeMapColor.xyz;
    r1.xyz = fAppCubeMapColor.www * r1.yzw + r1.xxx;
    r0.xyz = r0.xyz * r1.xyz;
    r1.x = max(r0.x, r0.y);
    r2.x = max(r1.x, r0.z);
    r0.w = r2.x + -1.0;
    r1.x = 1.0 / r2.x;
    r0.w = (r0.w >= 0 ? r1.x : 1.0);
    r1.x = max(r0.w, 0.01);
    oC0.xyz = r0.xyz * r1.xxx;
    oC0.w = r1.x;
}

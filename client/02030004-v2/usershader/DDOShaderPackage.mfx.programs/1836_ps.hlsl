float4 __reserved0 : register(c0);
struct RSM_PARAM
{
    float3 normal;
    float3 wpos;
    float3 flux;
};
float4x4 fWorldToRSM;
float4x4 fRSMToWorld;
float4 fRSMSize;
float4 CBRSMIndirectLighting__packed9;
float4 CBRSMIndirectLighting__packed10;
float4 CBViewProjection__packed4;
float4 CBViewProjection__packed5;
float4 CBScreen__packed1;
sampler2D SSClampPoint__tReflectiveShadowMap0;
sampler2D SSClampPoint__tReflectiveShadowMap1;
sampler2D SSClampPoint__tGBuffer;

RSM_PARAM FDecodeRSMParameter(float2 uv)
{
    RSM_PARAM o = (RSM_PARAM)0;
    float4 v0 = tex2Dlod(SSClampPoint__tReflectiveShadowMap0, float4(uv, 0, 0));
    float4 v1 = tex2Dlod(SSClampPoint__tReflectiveShadowMap1, float4(uv, 0, 0));
    o.normal.xyz = normalize(2.0 * v0.xyz - 1.0);
    o.flux.xyz = v1.xyz;
    float viewDepth = dot(float2(v0.w, v1.w), float2(1.0, 1.0 / 255.0));
    float4 wpos = mul(float4(uv, viewDepth, 1.0), fRSMToWorld);
    o.wpos = wpos.xyz / wpos.w;
    return o;
}

float3 FRSMComputeIndirectLighting(float2 uv, float3 wpos, float3 normal)
{
    RSM_PARAM rsmp = FDecodeRSMParameter(uv);
    float3 v = wpos - rsmp.wpos;
    float len = length(v) + CBRSMIndirectLighting__packed10.z;
    float invLength = 1.0 / len;
    v = v * invLength;
    float c0 = max(0.0, dot(rsmp.normal, v));
    float c1 = max(0.0, dot(normal, -v));
    float distAttn = saturate(invLength * invLength);
    distAttn *= c0 * c1;
    return rsmp.flux * distAttn * CBRSMIndirectLighting__packed10.w;
}

float3 FRSMGatherIndirectLighting(float2 tc, float3 wposition, float3 normal)
{
    const float size = 5.0;
    const float step = 2.0;
    float3 diffuse = float3(0.0, 0.0, 0.0);
    float2 uv;
    uv.y = tc.y + fRSMSize.w * -size;
    for (float _row = -size; _row < size + 1.0; _row += step)
    {
        uv.x = tc.x + fRSMSize.z * -size;
        for (float col = -size; col < size + 1.0; col += step)
        {
            diffuse += FRSMComputeIndirectLighting(uv, wposition, normal);
            uv.x += fRSMSize.z * step;
        }
        uv.y += fRSMSize.w * step;
    }
    return diffuse;
}

void FRSMGetIndirectLighting(out float3 diffuse, float3 normal, float vz, float2 suv, float3 eye_ray)
{
    if (CBRSMIndirectLighting__packed10.y <= vz)
    {
        diffuse = float3(0.0, 0.0, 0.0);
    }
    else
    {
        float ratio = dot(CBViewProjection__packed5.xyz, eye_ray);
        eye_ray = eye_ray / ratio;
        float3 wposition = CBViewProjection__packed4.xyz + vz * eye_ray;
        float4 lpos = mul(float4(wposition, 1.0), fWorldToRSM);
        float2 tc = lpos.xy / lpos.w;
        diffuse = FRSMGatherIndirectLighting(tc, wposition, normal);
        float viewAttn = saturate(1.0 - smoothstep(0.5 * CBRSMIndirectLighting__packed10.y, CBRSMIndirectLighting__packed10.y, vz));
        diffuse *= CBRSMIndirectLighting__packed9.xyz * viewAttn;
    }
}

float4 __impl_PS_DeferredLighting_IndirectLighting(float4 position, float4 sposition, float3 eye_ray)
{
    float3 svpos = position.xyz;
    float2 suv = svpos.xy * CBScreen__packed1.zw.xy;
    float4 encoded = tex2D(SSClampPoint__tGBuffer, suv.xy).xyzw;
    float3 normal = encoded.xyz;
    float viewDepth = CBRSMIndirectLighting__packed10.y * encoded.w;
    float3 diffuse;
    FRSMGetIndirectLighting(diffuse, normal, viewDepth, suv, eye_ray);
    return float4(diffuse, 0.0);
}

float4 PS_DeferredLighting_IndirectLighting(float2 __vpos_position : VPOS, float4 sposition : TEXCOORD, float3 eye_ray : TEXCOORD1) : COLOR
{
    float4 position = float4(__vpos_position, 0.0, 1.0);
    return __impl_PS_DeferredLighting_IndirectLighting(position, sposition, eye_ray);
}

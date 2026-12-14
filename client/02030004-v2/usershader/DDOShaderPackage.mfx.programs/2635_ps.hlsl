float4 __reserved0 : register(c0);
struct SKY_OUT
{
    float4 position;
    float3 dir : TEXCOORD;
    float2 texcoord : TEXCOORD1;
};
float4 CBSky__packed6;
float4 CBSky__packed7;
float4 CBSky__packed8;
float4 CBSky__packed9;
sampler2D SSPoint__tRayleighScatterMap;
float4 __tRayleighScatterMap__invsize;
sampler2D SSPoint__tMieScatterMap;
float4 __tMieScatterMap__invsize;
sampler2D SSPoint__tCloudScatterMap;
float4 __tCloudScatterMap__invsize;
sampler1D SSLinear__tStarrySkyMap;

float4 getRayleighScatter(float2 uv)
{
    float4 sc0 = tex2Dlod(SSPoint__tRayleighScatterMap, float4(uv, 0, 0));
    float4 sc1 = tex2Dlod(SSPoint__tRayleighScatterMap, float4(uv + int2(1, 0) * __tRayleighScatterMap__invsize.xy, 0, 0));
    float4 sc2 = tex2Dlod(SSPoint__tRayleighScatterMap, float4(uv + int2(0, 1) * __tRayleighScatterMap__invsize.xy, 0, 0));
    float4 sc3 = tex2Dlod(SSPoint__tRayleighScatterMap, float4(uv + int2(1, 1) * __tRayleighScatterMap__invsize.xy, 0, 0));
    float2 st = frac(uv * CBSky__packed8.xy);
    float4 sc = lerp(lerp(sc0, sc1, st.x), lerp(sc2, sc3, st.x), st.y);
    return sc;
}

float4 getMieScatter(float2 uv)
{
    float4 sc0 = tex2Dlod(SSPoint__tMieScatterMap, float4(uv, 0, 0));
    float4 sc1 = tex2Dlod(SSPoint__tMieScatterMap, float4(uv + int2(1, 0) * __tMieScatterMap__invsize.xy, 0, 0));
    float4 sc2 = tex2Dlod(SSPoint__tMieScatterMap, float4(uv + int2(0, 1) * __tMieScatterMap__invsize.xy, 0, 0));
    float4 sc3 = tex2Dlod(SSPoint__tMieScatterMap, float4(uv + int2(1, 1) * __tMieScatterMap__invsize.xy, 0, 0));
    float2 st = frac(uv * CBSky__packed8.xy);
    float4 sc = lerp(lerp(sc0, sc1, st.x), lerp(sc2, sc3, st.x), st.y);
    return sc;
}

float4 getCloudScatter(float2 uv)
{
    float4 sc0 = tex2Dlod(SSPoint__tCloudScatterMap, float4(uv, 0, 0));
    float4 sc1 = tex2Dlod(SSPoint__tCloudScatterMap, float4(uv + int2(1, 0) * __tCloudScatterMap__invsize.xy, 0, 0));
    float4 sc2 = tex2Dlod(SSPoint__tCloudScatterMap, float4(uv + int2(0, 1) * __tCloudScatterMap__invsize.xy, 0, 0));
    float4 sc3 = tex2Dlod(SSPoint__tCloudScatterMap, float4(uv + int2(1, 1) * __tCloudScatterMap__invsize.xy, 0, 0));
    float2 st = frac(uv * CBSky__packed8.xy);
    float4 sc = lerp(lerp(sc0, sc1, st.x), lerp(sc2, sc3, st.x), st.y);
    return sc;
}

float3 FSkyFinalCombiner(float3 col, float3 dir)
{
    return col;
}

float4 __impl_PS_Sky(SKY_OUT I)
{
    float3 dir = normalize(I.dir);
    float cos_t = dot(CBSky__packed7.xyz, dir);
    float cos2t_1 = 1.0 + cos_t * cos_t;
    float rayleigh_phase = cos2t_1;
    float mie_phase = pow(CBSky__packed8.zw.x + CBSky__packed8.zw.y * cos_t, -1.5);
    float cloud_phase = pow(CBSky__packed9.xy.x + CBSky__packed9.xy.y * cos_t, -1.5);
    float3 rayleigh_scatter = getRayleighScatter(I.texcoord).xyz;
    float3 mie_scatter = getMieScatter(I.texcoord).xyz;
    float3 cloud_scatter = getCloudScatter(I.texcoord).xyz;
    float3 scatter = rayleigh_scatter * rayleigh_phase + mie_scatter * mie_phase + cloud_scatter * cloud_phase;
    float3 starry_sky_color = tex1D(SSLinear__tStarrySkyMap, dir.y).xyz * CBSky__packed6.w * CBSky__packed7.w;
    return float4(FSkyFinalCombiner(max(0, CBSky__packed6.xyz * scatter + starry_sky_color), dir), 1);
}

struct __VPOS_SKY_OUT
{
    float2 position : VPOS;
    float3 dir : TEXCOORD;
    float2 texcoord : TEXCOORD1;
};
float4 PS_Sky(__VPOS_SKY_OUT __in_I) : COLOR
{
    SKY_OUT I = (SKY_OUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.dir = __in_I.dir;
    I.texcoord = __in_I.texcoord;
    return __impl_PS_Sky(I);
}

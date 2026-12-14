float4 __reserved0 : register(c0);
float4 CBSky__packed6;
float4 CBSky__packed7;
float4 CBSky__packed8;
float4 CBSky__packed9;
float3 fAstralBodyColor;
float3 fAstralBodyAxisX;
float3 fAstralBodyAxisY;
float4 CBSkyAstralBody__packed7;
float4 CBSkyAstralBody__packed8;
float3 fSunDirforMoon;
sampler2D SSPoint__tRayleighScatterMap;
float4 __tRayleighScatterMap__invsize;
sampler2D SSPoint__tMieScatterMap;
float4 __tMieScatterMap__invsize;
sampler2D SSPoint__tCloudScatterMap;
float4 __tCloudScatterMap__invsize;
sampler1D SSLinear__tStarrySkyMap;
sampler2D SSLinear__tBaseMap;

float3 FSkyCorrectHorizon(out float2 correct_spos, float3 dir, float2 spos)
{
    correct_spos = spos;
    return dir;
}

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

float3 getAstralScattering(float2 sposition, float3 dir)
{
    dir = normalize(dir);
    float cos_t = dot(CBSky__packed7.xyz, dir);
    float cos2t_1 = 1.0 + cos_t * cos_t;
    float rayleigh_phase = cos2t_1;
    float mie_phase = pow(CBSky__packed8.zw.x + CBSky__packed8.zw.y * cos_t, -1.5);
    float cloud_phase = pow(CBSky__packed9.xy.x + CBSky__packed9.xy.y * cos_t, -1.5);
    float2 stex = sposition;
    stex.x = stex.x * 0.5 + 0.5;
    stex.y = -stex.y * 0.5 + 0.5;
    float3 rayleigh_scatter = getRayleighScatter(stex).xyz;
    float3 mie_scatter = getMieScatter(stex).xyz;
    float3 cloud_scatter = getCloudScatter(stex).xyz;
    float3 scatter = rayleigh_scatter * rayleigh_phase + mie_scatter * mie_phase + cloud_scatter * cloud_phase;
    float3 starry_sky_color = tex1D(SSLinear__tStarrySkyMap, dir.y).xyz * CBSky__packed6.w * CBSky__packed7.w;
    return CBSky__packed6.xyz * scatter + starry_sky_color;
}

float4 __impl_PS_SkyMoonBody(float4 svposition, float2 texcoord, float3 dir, float4 sposition)
{
    float4 col = tex2D(SSLinear__tBaseMap, texcoord);
    float3 ln;
    ln.x = texcoord.x * 2.0 - 1.0;
    ln.y = -(texcoord.y * 2.0 - 1.0);
    ln.z = sqrt(1.0 - ln.x * ln.x - ln.y * ln.y);
    float3 wn = fAstralBodyAxisX * ln.x + fAstralBodyAxisY * ln.y + CBSkyAstralBody__packed7.xyz * ln.z;
    float shade = max(0, dot(fSunDirforMoon, wn));
    float2 correct_spos;
    dir = FSkyCorrectHorizon(correct_spos, normalize(dir), sposition.xy / sposition.w);
    float3 scatter = getAstralScattering(correct_spos, dir);
    return float4(scatter + (fAstralBodyColor * shade + CBSkyAstralBody__packed8.yzw) * col.xyz, col.w);
}

float4 PS_SkyMoonBody(float2 __vpos_svposition : VPOS, float2 texcoord : TEXCOORD, float3 dir : TEXCOORD1, float4 sposition : TEXCOORD2) : COLOR
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_SkyMoonBody(svposition, texcoord, dir, sposition);
}

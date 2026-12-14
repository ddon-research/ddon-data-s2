float4 __reserved0 : register(c0);
struct SKY_MAP_VS_OUT
{
    float4 position;
    float3 wposition : TEXCOORD;
    float2 sposition : TEXCOORD1;
};
float4 CBSky__packed0;
float4 CBSky__packed1;
float4 CBSky__packed2;
float4 CBSky__packed3;
float4 CBSky__packed4;
float4 CBSky__packed5;
float4 CBSky__packed7;
float4 CBSky__packed9;
float4 CBSky__packed10;
float4 CBViewProjection__packed4;
sampler2D SSPoint__tRayleighDepthMap;
float4 __tRayleighDepthMap__invsize;
sampler2D SSPoint__tMieDepthMap;
float4 __tMieDepthMap__invsize;

float3 FSkyCorrectHorizon(out float2 correct_spos, float3 dir, float2 spos)
{
    correct_spos = spos;
    return dir;
}

float4 FSkyMapBeginEnd(float camera_height, float3 dir, float2 dir2)
{
    return 0;
}

int FSampleCount()
{
    return 0;
}

float2 getCrossPoint(float2 begin, float2 dir, float r)
{
    float a = 1;
    float b = 2.0 * dot(begin, dir);
    float c = dot(begin, begin) - r * r;
    float d = b * b - 4.0 * a * c;
    float srd = sqrt(d);
    float2 t;
    t.x = (-b - srd) / (2.0 * a);
    t.y = (-b + srd) / (2.0 * a);
    t = d < 0 ? -1 : t;
    return t;
}

float3 getCloudDepth2(float h, float2 dir2)
{
    float2 cp = float2(0, CBSky__packed4.w + h);
    float2 t_hi = getCrossPoint(cp, dir2, CBSky__packed4.w + CBSky__packed9.z);
    float2 t_lo = getCrossPoint(cp, dir2, CBSky__packed4.w + CBSky__packed9.w);
    float2 t;
    float t_lh = t_lo.x < 0 ? t_hi.y : t_lo.x;
    t = t_hi.x < 0 ? 0 : float2(t_hi.x, t_lh);
    t = h > CBSky__packed9.z ? t : float2(0, t_lh);
    t = h < CBSky__packed9.w ? float2(t_lo.y, t_hi.y) : t;
    float l = max(0, t.y - t.x);
    return float3(l, t);
}

float3 getCloudDepth(float h, float cos_t)
{
    return getCloudDepth2(h, float2(sqrt(1.0 - cos_t * cos_t), cos_t));
}

float getAtmosphereDepth(float h, float dot_dir)
{
    float atm_h = h / CBSky__packed0.w;
    float2 atm_uv = float2(atm_h, dot_dir * 0.5 + 0.5);
    float h0 = tex2Dlod(SSPoint__tRayleighDepthMap, float4(atm_uv, 0, 0)).x;
    float h1 = tex2Dlod(SSPoint__tRayleighDepthMap, float4(atm_uv + int2(1, 0) * __tRayleighDepthMap__invsize.xy, 0, 0)).x;
    float h2 = tex2Dlod(SSPoint__tRayleighDepthMap, float4(atm_uv + int2(0, 1) * __tRayleighDepthMap__invsize.xy, 0, 0)).x;
    float h3 = tex2Dlod(SSPoint__tRayleighDepthMap, float4(atm_uv + int2(1, 1) * __tRayleighDepthMap__invsize.xy, 0, 0)).x;
    float2 st = frac(atm_uv * CBSky__packed5.w);
    float fh = lerp(lerp(h0, h1, st.x), lerp(h2, h3, st.x), st.y);
    return fh;
}

float getAerosolDepth(float h, float dot_dir)
{
    float ars_h = h / CBSky__packed2.w;
    float2 ars_uv = float2(ars_h, dot_dir * 0.5 + 0.5);
    float h0 = tex2Dlod(SSPoint__tMieDepthMap, float4(ars_uv, 0, 0)).x;
    float h1 = tex2Dlod(SSPoint__tMieDepthMap, float4(ars_uv + int2(1, 0) * __tMieDepthMap__invsize.xy, 0, 0)).x;
    float h2 = tex2Dlod(SSPoint__tMieDepthMap, float4(ars_uv + int2(0, 1) * __tMieDepthMap__invsize.xy, 0, 0)).x;
    float h3 = tex2Dlod(SSPoint__tMieDepthMap, float4(ars_uv + int2(1, 1) * __tMieDepthMap__invsize.xy, 0, 0)).x;
    float2 st = frac(ars_uv * CBSky__packed5.w);
    float fh = lerp(lerp(h0, h1, st.x), lerp(h2, h3, st.x), st.y);
    return fh;
}

float4 getOpticalDepthMap(float h, float n_sun, float n_dir)
{
    float4 depth;
    depth.x = getAtmosphereDepth(h, n_sun);
    depth.y = getAerosolDepth(h, n_sun);
    depth.z = getAtmosphereDepth(h, n_dir);
    depth.w = getAerosolDepth(h, n_dir);
    return depth;
}

float2 updateCloudDepth(inout float2 cloud_depth_prev, float h, float n_sun, float n_dir)
{
    float2 cloud_depth_cur = float2(getCloudDepth(h, n_sun).x, getCloudDepth(h, n_dir).x);
    float2 cloud_depth = (cloud_depth_prev + cloud_depth_cur) * 0.5;
    cloud_depth_prev = cloud_depth_cur;
    return cloud_depth;
}

float4 updateDepth(inout float4 depth_prev, float h, float n_sun, float n_dir)
{
    float4 depth_cur = getOpticalDepthMap(h, n_sun, n_dir);
    float4 depth = (depth_cur + depth_prev) * 0.5;
    depth_prev = depth_cur;
    return depth;
}

float2 updateDensity(inout float2 density_prev, float2 rh)
{
    float2 density_cur = exp(rh);
    float2 density = (density_cur + density_prev) * 0.5;
    density_prev = density_cur;
    return density;
}

void calcScatter(inout float3 rayleigh_scatter, inout float3 mie_scatter, inout float3 cloud_scatter, float3 depth, float2 density, float3 pv_depth)
{
    float3 in_depth = CBSky__packed0.xyz * depth.x + CBSky__packed2.xyz * depth.y + CBSky__packed10.x * depth.z;
    float3 in_scatter = exp(-in_depth);
    float3 r_in_2nd = in_scatter * density.x * CBSky__packed4.xyz;
    float3 m_in_2nd = in_scatter * density.y * CBSky__packed5.xyz;
    float3 c_in_2nd = in_scatter * CBSky__packed10.z;
    float3 out_depth = CBSky__packed0.xyz * pv_depth.x;
    out_depth += CBSky__packed2.xyz * pv_depth.y;
    out_depth += CBSky__packed10.x.xxx * pv_depth.z;
    float3 out_scatter = exp(-out_depth);
    float3 r_sc = (in_scatter * density.x + r_in_2nd) * out_scatter;
    float3 m_sc = (in_scatter * density.y + m_in_2nd) * out_scatter;
    float3 c_sc = (in_scatter + c_in_2nd) * out_scatter;
    rayleigh_scatter += r_sc;
    mie_scatter += m_sc;
    cloud_scatter += c_sc;
}

float2 calcScattering(out float3 rayleigh_scatter, out float3 mie_scatter, out float3 cloud_scatter, float3 pa, float t, float3 dir)
{
    float rev_dir = dir.y < 0 ? -1 : 1;
    float pa_h = length(pa) - CBSky__packed4.w;
    float ds = t / (float)FSampleCount();
    float3 step = dir * ds;
    float3 pa_n = normalize(pa);
    float pa_n_dir = dot(pa_n, dir);
    float2 iave_h = -1.0 / float2(CBSky__packed1.w, CBSky__packed3.w);
    float2 density_prev = exp(iave_h * pa_h);
    float pa_n_sun = dot(pa_n, CBSky__packed7.xyz);
    float pa_cloud_depth = getCloudDepth(pa_h, pa_n_dir).x;
    float2 cloud_depth_prev = float2(getCloudDepth(pa_h, pa_n_sun).x, pa_cloud_depth);
    pa_n_dir *= rev_dir;
    float4 depth_prev;
    depth_prev = getOpticalDepthMap(pa_h, pa_n_sun, pa_n_dir);
    float2 papb_depth = depth_prev.zw;
    rayleigh_scatter = 0;
    mie_scatter = 0;
    cloud_scatter = 0;
    float3 p = pa;
    [isolate] for (int i = 0; i < FSampleCount(); ++i)
    {
        p += step;
        float h = max(0, length(p) - CBSky__packed4.w);
        float3 n = normalize(p);
        float n_sun = dot(n, CBSky__packed7.xyz);
        float n_dir = dot(n, dir);
        float2 cloud_depth = updateCloudDepth(cloud_depth_prev, h, n_sun, n_dir);
        n_dir *= rev_dir;
        float4 depth = updateDepth(depth_prev, h, n_sun, n_dir);
        float2 pv_depth = abs(papb_depth - depth.zw);
        float2 density = updateDensity(density_prev, iave_h * h);
        calcScatter(rayleigh_scatter, mie_scatter, cloud_scatter, float3(depth.xy, cloud_depth.x), density, float3(pv_depth, max(0, pa_cloud_depth - cloud_depth.y)));
    }
    rayleigh_scatter = CBSky__packed1.xyz * rayleigh_scatter * ds;
    mie_scatter = CBSky__packed3.xyz * mie_scatter * ds;
    cloud_scatter = t > 0 ? CBSky__packed10.y * cloud_scatter * ds : 0;
    float2 pb_depth = abs(papb_depth - depth_prev.zw);
    return pb_depth;
}

float4 FSkyMapOutputSelect(float4 r, float4 m, float4 c)
{
    return float4(0, 0, 0, 0);
}

float4 __impl_PS_SkyMap(SKY_MAP_VS_OUT I)
{
    float3 dir = normalize(I.wposition - CBViewProjection__packed4.xyz);
    float2 dummy_spos;
    float3 adir = FSkyCorrectHorizon(dummy_spos, dir, I.sposition);
    float c_h = (CBViewProjection__packed4.xyz.y + CBSky__packed10.w) * 0.01;
    float xz_length = sqrt(1.0 - adir.y * adir.y);
    float2 dir2 = float2(xz_length, adir.y);
    float4 pl = FSkyMapBeginEnd(c_h, adir, dir2);
    float3 pa = pl.xyz;
    float t = pl.w;
    float3 rayleigh_scatter = 0;
    float3 mie_scatter = 0;
    float3 cloud_scatter = 0;
    calcScattering(rayleigh_scatter, mie_scatter, cloud_scatter, pa, t, adir);
    float4 o_rayleigh_scatter = float4(rayleigh_scatter, 1);
    float4 o_mie_scatter = float4(mie_scatter, 1);
    float4 o_cloud_scatter = float4(cloud_scatter, 1);
    float4 Output = FSkyMapOutputSelect(o_rayleigh_scatter, o_mie_scatter, o_cloud_scatter);
    return Output;
}

struct __VPOS_SKY_MAP_VS_OUT
{
    float2 position : VPOS;
    float3 wposition : TEXCOORD;
    float2 sposition : TEXCOORD1;
};
float4 PS_SkyMap(__VPOS_SKY_MAP_VS_OUT __in_I) : COLOR
{
    SKY_MAP_VS_OUT I = (SKY_MAP_VS_OUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.wposition = __in_I.wposition;
    I.sposition = __in_I.sposition;
    return __impl_PS_SkyMap(I);
}

float4 __reserved0 : register(c0);
struct LIGHT_PARAM
{
    float3 fLightPos;
    float fLightMask0;
    float3 fLightDir;
    float fLightMask1;
    float3 fLightColor;
    float fLightBalance;
    float4 fAttenuation;
    float4 fAttenuation2;
    float3x4 fLightRangeMat;
    float4x4 fLightProjMat;
};
struct LIGHT_OUTPUT
{
    bool diffuse_enable;
    bool specular_enable;
    float3 direction;
    float3 diffuse;
    float3 specular;
    bool diffuse_back_enable;
    float3 diffuse_back;
};
struct DEFERRED_LIGHTING_GEOMETRY_PARAMETER
{
    float3 normal;
    float specularPower;
    float lightGroup;
    float HalfLambert;
};
struct DEFERRED_LIGHTING_LIGHT_VOLUME_MRT_PS_OUTPUT
{
    float4 color0 : COLOR;
    float4 color1 : COLOR1;
};
float4 CBViewProjection__packed4;
float4 CBViewProjection__packed5;
float4x4 fViewI;
float4x4 fProj;
float4 CBScreen__packed1;
float fLightGroupDisable;
LIGHT_PARAM sLightParam0;
float4 CBAmbient__packed9;
float fLightGroup;
sampler2D SSBorderPoint__tGBuffer;
sampler2D SSBorderPoint__tComparisonTexture;
sampler2D SSPoint__tDepthMap;
sampler2D SSWrapLinear__tSpotLightTexture0;
samplerCUBE SSLinear__tPointLightTexture0;

float3 FDeferredLightingDecodeNormal(float2 enc)
{
    float2 fenc = enc * 4 - 2;
    float f = dot(fenc, fenc);
    float g = sqrt(1 - f / 4);
    float3 n;
    n.xy = fenc * g;
    n.z = 1 - f / 2;
    n = mul(float4(n, 0), fViewI).xyz;
    n = normalize(n);
    return n;
}

DEFERRED_LIGHTING_GEOMETRY_PARAMETER FDeferredLightingDecodeParameter(float4 encoded)
{
    DEFERRED_LIGHTING_GEOMETRY_PARAMETER o = (DEFERRED_LIGHTING_GEOMETRY_PARAMETER)0;
    o.normal.xyz = FDeferredLightingDecodeNormal(encoded.xy);
    o.specularPower = exp(encoded.z * 8.0);
    o.lightGroup = encoded.w;
    o.HalfLambert = 0.0;
    return o;
}

void FDeferredLightingGetLightingParameter(out DEFERRED_LIGHTING_GEOMETRY_PARAMETER param, out float2 suv, float4 position, float4 sposition)
{
    float3 svpos = position.xyz;
    suv = svpos.xy * CBScreen__packed1.zw.xy;
    float4 encodedParam = tex2D(SSBorderPoint__tGBuffer, suv.xy).xyzw;
    param = FDeferredLightingDecodeParameter(encodedParam);
}

void FDepthBoundsTest(float2 suv)
{
}

float FDeferredLightingCompareEqualLightGroup(float lightGroup0, float lightGroup1, float hLambert)
{
    float2 g;
    g.x = lightGroup1 - 128.0 / 255.0 * hLambert;
    g.x = lightGroup1;
    g.y = lightGroup0;
    g.xy = g.xy * (255.0 / 256.0);
    g.xy += 0.5 / 256.0;
    float cmp = saturate(tex2D(SSBorderPoint__tComparisonTexture, g.xy).y + fLightGroupDisable);
    return cmp;
}

float calcViewDepth(float sz)
{
    return fProj._m32 * (1.0 / (sz + fProj._m22));
}

float FReconstructViewDepthFromDepth(float2 suv)
{
    float depth = tex2D(SSPoint__tDepthMap, suv.xy);
    float viewDepth = calcViewDepth(depth);
    return viewDepth;
}

float3 FReconstructWorldPosition(out float viewDepth, float4 sposition, float2 suv, float3 eye_ray)
{
    viewDepth = FReconstructViewDepthFromDepth(suv);
    float3 wpos = CBViewProjection__packed4.xyz + viewDepth * eye_ray;
    return wpos;
}

float2 FDeferredLightingLightVolumeLightMask(float4 position, float3 wpos, float3 wn, float viewz)
{
    return float2(0, 0);
}

LIGHT_PARAM FDeferredLightingGetLightParam()
{
    return sLightParam0;
}

LIGHT_OUTPUT FDynamicLight0(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

void FBRDFDeferredLighting(inout float3 diffuse, inout float3 specular, float3 normal, float3 tangent, float3 binormal, float3 eye_dir, float specularPow, float hlambert, LIGHT_OUTPUT light_param)
{
    float d = dot(normal, light_param.direction);
    diffuse += light_param.diffuse * lerp(max(0, d), pow(d * 0.5 + 0.5, 2.7), hlambert * CBAmbient__packed9.y);
    float3 h = normalize(light_param.direction - eye_dir);
    specular += light_param.specular * pow(max(dot(normal, h), 1e-5), specularPow);
}

void FDynamicLightingDeferredLighting(out float3 diffuse, out float3 specular, float3 wpos, float3 normal, float3 tangent, float3 binormal, float3 eye_dir, float2 mask, float specularpow, float hlambert)
{
    diffuse = 0.0;
    specular = 0.0;
    LIGHT_PARAM param = FDeferredLightingGetLightParam();
    LIGHT_OUTPUT O = FDynamicLight0(param, wpos, mask);
    if (O.diffuse_enable || O.specular_enable)
    {
        float4 texcoord = mul(float4(wpos, 1), param.fLightProjMat);
        float3 spot_proj_col = tex2Dlod(SSWrapLinear__tSpotLightTexture0, float4(texcoord.xy / texcoord.w, 0, 0.0)).xyz;
        float3 dir = mul(float4(wpos - param.fLightPos, 1), param.fLightProjMat);
        float3 point_proj_col = texCUBElod(SSLinear__tPointLightTexture0, float4(dir, 0.0)).xyz;
        float3 pcol = spot_proj_col * point_proj_col;
        O.diffuse *= pcol;
        O.specular *= pcol;
        FBRDFDeferredLighting(diffuse, specular, normal, tangent, binormal, eye_dir, specularpow, hlambert, O);
    }
}

void FDeferredLightingGetLightingResult(out float3 diffuse, out float3 specular, float4 position, float4 sposition, DEFERRED_LIGHTING_GEOMETRY_PARAMETER param, float2 suv, float3 eye_ray)
{
    float ratio = dot(CBViewProjection__packed5.xyz, eye_ray);
    eye_ray = eye_ray / ratio;
    float vz;
    float3 wposition = FReconstructWorldPosition(vz, sposition, suv, eye_ray);
    float3 eye_dir = normalize(eye_ray);
    float2 light_mask = FDeferredLightingLightVolumeLightMask(position, wposition, param.normal, vz);
    FDynamicLightingDeferredLighting(diffuse, specular, wposition, param.normal, float3(0, 0, 0), float3(0, 0, 0), eye_dir, light_mask, param.specularPower, param.HalfLambert);
}

float4 FDeferredLightingEncodeOutput(float4 Output)
{
    return Output;
}

DEFERRED_LIGHTING_LIGHT_VOLUME_MRT_PS_OUTPUT __impl_PS_DeferredLighting_LightVolume_MRT(float4 position, float4 sposition, float3 eye_ray)
{
    DEFERRED_LIGHTING_GEOMETRY_PARAMETER p = (DEFERRED_LIGHTING_GEOMETRY_PARAMETER)0;
    float2 suv;
    FDeferredLightingGetLightingParameter(p, suv, position, sposition);
    FDepthBoundsTest(suv);
    DEFERRED_LIGHTING_LIGHT_VOLUME_MRT_PS_OUTPUT o = (DEFERRED_LIGHTING_LIGHT_VOLUME_MRT_PS_OUTPUT)0;
    if (FDeferredLightingCompareEqualLightGroup(fLightGroup, p.lightGroup, p.HalfLambert) <= 0.5)
    {
        o.color0 = 0.0;
        o.color1 = 0.0;
        discard;
        return o;
    }
    else
    {
        float3 diffuse;
        float3 specular;
        FDeferredLightingGetLightingResult(diffuse, specular, position, sposition, p, suv, eye_ray);
        o.color0 = FDeferredLightingEncodeOutput(diffuse.xyzz);
        o.color1 = FDeferredLightingEncodeOutput(specular.xyzz);
        return o;
    }
}

DEFERRED_LIGHTING_LIGHT_VOLUME_MRT_PS_OUTPUT PS_DeferredLighting_LightVolume_MRT(float2 __vpos_position : VPOS, float4 sposition : TEXCOORD, float3 eye_ray : TEXCOORD1)
{
    float4 position = float4(__vpos_position, 0.0, 1.0);
    return __impl_PS_DeferredLighting_LightVolume_MRT(position, sposition, eye_ray);
}

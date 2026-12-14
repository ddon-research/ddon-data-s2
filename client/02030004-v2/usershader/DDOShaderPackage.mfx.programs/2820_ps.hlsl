float4 __reserved0 : register(c0);
struct MATERIAL_CONTEXT
{
    float4 svposition;
    float3 wposition;
    float3 normal;
    float3 tangent;
    float3 binormal;
    float3 eye_dir;
    float3 reflect_dir;
    float2 uv_primary;
    float2 uv_secondary;
    float2 uv_unique;
    float2 uv_extend;
    float2 uv_screen;
    float2 light_mask;
    float3 vertex_color;
    float3 vertex_normal;
    float transparency;
    float shininess;
    float fresnel;
    float ambient_occlusion;
    float occlusion;
    float3 albedo;
    float3 diffuse;
    float3 specular;
    float3 diffuse2;
    float3 specular2;
    float3 diffuse3;
    float3 tangent_primary;
    float3 tangent_secondary;
    float global_transparency;
    float4 attributes;
};
struct FOG_OUT
{
    float3 addfactor;
    float3 mulfactor;
    float effect;
};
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
struct DD_MATERIAL_OUTPUT
{
    float4 position;
    float3 wnormal : TEXCOORD;
    float3 wposition : TEXCOORD1;
    float3 wtangent : TEXCOORD2;
    float3 wbinormal : TEXCOORD3;
    float2 uv_primary : TEXCOORD4;
    float2 uv_secondary : TEXCOORD5;
    float2 uv_unique : TEXCOORD6;
    float2 uv_extend : TEXCOORD7;
    float4 vcolor : COLOR;
    float occlusion : TEXCOORD8;
    float4 attributes : TEXCOORD9;
    float3 lposition : COLOR1;
};
float4 CBViewProjection__packed4;
float4 CBScreen__packed1;
float4 Globals__packed0;
float4 Globals__packed10;
LIGHT_PARAM sLightParam0;
LIGHT_PARAM sLightParam1;
LIGHT_PARAM sLightParam2;
LIGHT_PARAM sLightParam3;
LIGHT_PARAM sLightParam4;
LIGHT_PARAM sLightParam5;
LIGHT_PARAM sLightParam6;
LIGHT_PARAM sLightParam7;
float4 CBAmbient__packed0;
float4 CBMaterial__packed0;
float3 fPlaneNormal;
float3 fPlanePoint;
float3 fAppClipMask;
float4 fOutlineOuterColor;
float4 fOutlineInnerColor;
float3 fOutlineBalance;
float4 fOutlineBlendMask;
float fGlobalTransparency;
float3 fDDMaterialFactor;
sampler2D SSWrapLinear__tSpotLightTexture0;
samplerCUBE SSLinear__tPointLightTexture0;
sampler2D SSWrapLinear__tSpotLightTexture1;
samplerCUBE SSLinear__tPointLightTexture1;
sampler2D SSWrapLinear__tSpotLightTexture2;
samplerCUBE SSLinear__tPointLightTexture2;
sampler2D SSWrapLinear__tSpotLightTexture3;
samplerCUBE SSLinear__tPointLightTexture3;
sampler2D SSWrapLinear__tSpotLightTexture4;
samplerCUBE SSLinear__tPointLightTexture4;
sampler2D SSWrapLinear__tSpotLightTexture5;
samplerCUBE SSLinear__tPointLightTexture5;
sampler2D SSWrapLinear__tSpotLightTexture6;
samplerCUBE SSLinear__tPointLightTexture6;
sampler2D SSWrapLinear__tSpotLightTexture7;
samplerCUBE SSLinear__tPointLightTexture7;

float3 FFrontFaceNormal(float3 normal, bool isfrontface)
{
    if (!isfrontface)
        normal *= -1;
    return normal;
}

MATERIAL_CONTEXT initMaterialContext(float4 svposition, float3 wposition, float3 normal, float3 tangent, float3 binormal, float2 uv_primary, float2 uv_secondary, float2 uv_unique, float2 uv_extend)
{
    MATERIAL_CONTEXT mc = (MATERIAL_CONTEXT)0;
    mc.svposition = svposition;
    mc.wposition = wposition;
    mc.normal = normal;
    mc.vertex_normal = normal;
    mc.tangent = tangent;
    mc.binormal = binormal;
    mc.uv_primary = uv_primary;
    mc.uv_secondary = uv_secondary;
    mc.uv_unique = uv_unique;
    mc.uv_extend = uv_extend;
    mc.eye_dir = normalize(wposition - CBViewProjection__packed4.xyz);
    mc.reflect_dir = reflect(mc.eye_dir, normal);
    mc.albedo = 1;
    mc.shininess = 1;
    mc.transparency = 1;
    mc.ambient_occlusion = 1;
    mc.occlusion = 1;
    mc.fresnel = 1;
    mc.uv_screen = svposition.xy * CBScreen__packed1.zw;
    mc.global_transparency = 1;
    mc.tangent_primary = tangent;
    mc.tangent_secondary = tangent;
    return mc;
}

MATERIAL_CONTEXT FDefaultTransparency(MATERIAL_CONTEXT mc)
{
    return mc;
}

MATERIAL_CONTEXT createDDMaterialContext(DD_MATERIAL_OUTPUT I, bool isfrontface = true)
{
    I.wnormal = FFrontFaceNormal(I.wnormal, isfrontface);
    MATERIAL_CONTEXT mc = initMaterialContext(I.position, I.wposition, I.wnormal, I.wtangent, I.wbinormal, I.uv_primary, I.uv_secondary, I.uv_unique, I.uv_extend);
    mc.occlusion = I.occlusion;
    mc.vertex_color = I.vcolor.xyz;
    mc.transparency = I.vcolor.w;
    mc.attributes = I.attributes;
    mc = FDefaultTransparency(mc);
    return mc;
}

MATERIAL_CONTEXT FLightMask(MATERIAL_CONTEXT mc)
{
    return mc;
}

MATERIAL_CONTEXT FAmbientMask(MATERIAL_CONTEXT mc)
{
    return mc;
}

MATERIAL_CONTEXT FOcclusion(MATERIAL_CONTEXT mc) : Occlusion
{
    return mc;
}

MATERIAL_CONTEXT FBump(MATERIAL_CONTEXT mc) : Bump
{
    return mc;
}

MATERIAL_CONTEXT FDDMaterialBump(MATERIAL_CONTEXT mc, float3 lposition) : DDBump
{
    return FBump(mc);
}

MATERIAL_CONTEXT FAlbedo(MATERIAL_CONTEXT mc) : Albedo
{
    mc.albedo *= Globals__packed0.yzw;
    return mc;
}

MATERIAL_CONTEXT FDDMaterialAlbedo(MATERIAL_CONTEXT mc, float3 lposition) : DDAlbedo
{
    return FAlbedo(mc);
}

float FTransparency(MATERIAL_CONTEXT mc) : Transparency
{
    return 1;
}

float FShininess(MATERIAL_CONTEXT mc) : Shininess
{
    return Globals__packed10.w;
}

LIGHT_OUTPUT FDynamicLight0(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

MATERIAL_CONTEXT FBRDF(MATERIAL_CONTEXT mc, LIGHT_OUTPUT light_param) : BRDF
{
    if (light_param.diffuse_enable)
    {
        mc.diffuse += light_param.diffuse * max(0, dot(mc.normal, light_param.direction));
    }
    if (light_param.specular_enable)
    {
        float3 h = normalize(light_param.direction - mc.eye_dir);
        mc.specular += light_param.specular * pow(max(dot(mc.normal, h), 1e-5), mc.shininess);
    }
    if (light_param.diffuse_enable && light_param.diffuse_back_enable)
    {
        float EL = saturate(dot(mc.eye_dir, light_param.direction));
        EL = EL * EL;
        EL = EL * EL;
        float NL = saturate(dot(-mc.normal, light_param.direction));
        mc.diffuse2 += light_param.diffuse_back * EL;
        mc.diffuse3 += light_param.diffuse_back * NL;
    }
    return mc;
}

LIGHT_OUTPUT FDynamicLight1(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

LIGHT_OUTPUT FDynamicLight2(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

LIGHT_OUTPUT FDynamicLight3(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

LIGHT_OUTPUT FDynamicLight4(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

LIGHT_OUTPUT FDynamicLight5(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

LIGHT_OUTPUT FDynamicLight6(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

LIGHT_OUTPUT FDynamicLight7(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

MATERIAL_CONTEXT FLighting(MATERIAL_CONTEXT mc) : Lighting
{
    {
        LIGHT_PARAM param = sLightParam0;
        LIGHT_OUTPUT O = FDynamicLight0(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            float4 texcoord = mul(float4(mc.wposition, 1), param.fLightProjMat);
            float3 spot_proj_col = tex2D(SSWrapLinear__tSpotLightTexture0, texcoord.xy / texcoord.w).xyz;
            float3 dir = mul(float4(mc.wposition - param.fLightPos, 1), param.fLightProjMat).xyz;
            float3 point_proj_col = texCUBE(SSLinear__tPointLightTexture0, dir).xyz;
            float3 pcol = spot_proj_col * point_proj_col;
            O.diffuse *= pcol;
            O.specular *= pcol;
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam1;
        LIGHT_OUTPUT O = FDynamicLight1(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            float4 texcoord = mul(float4(mc.wposition, 1), param.fLightProjMat);
            float3 spot_proj_col = tex2D(SSWrapLinear__tSpotLightTexture1, texcoord.xy / texcoord.w).xyz;
            float3 dir = mul(float4(mc.wposition - param.fLightPos, 1), param.fLightProjMat).xyz;
            float3 point_proj_col = texCUBE(SSLinear__tPointLightTexture1, dir).xyz;
            float3 pcol = spot_proj_col * point_proj_col;
            O.diffuse *= pcol;
            O.specular *= pcol;
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam2;
        LIGHT_OUTPUT O = FDynamicLight2(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            float4 texcoord = mul(float4(mc.wposition, 1), param.fLightProjMat);
            float3 spot_proj_col = tex2D(SSWrapLinear__tSpotLightTexture2, texcoord.xy / texcoord.w).xyz;
            float3 dir = mul(float4(mc.wposition - param.fLightPos, 1), param.fLightProjMat).xyz;
            float3 point_proj_col = texCUBE(SSLinear__tPointLightTexture2, dir).xyz;
            float3 pcol = spot_proj_col * point_proj_col;
            O.diffuse *= pcol;
            O.specular *= pcol;
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam3;
        LIGHT_OUTPUT O = FDynamicLight3(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            float4 texcoord = mul(float4(mc.wposition, 1), param.fLightProjMat);
            float3 spot_proj_col = tex2D(SSWrapLinear__tSpotLightTexture3, texcoord.xy / texcoord.w).xyz;
            float3 dir = mul(float4(mc.wposition - param.fLightPos, 1), param.fLightProjMat).xyz;
            float3 point_proj_col = texCUBE(SSLinear__tPointLightTexture3, dir).xyz;
            float3 pcol = spot_proj_col * point_proj_col;
            O.diffuse *= pcol;
            O.specular *= pcol;
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam4;
        LIGHT_OUTPUT O = FDynamicLight4(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            float4 texcoord = mul(float4(mc.wposition, 1), param.fLightProjMat);
            float3 spot_proj_col = tex2D(SSWrapLinear__tSpotLightTexture4, texcoord.xy / texcoord.w).xyz;
            float3 dir = mul(float4(mc.wposition - param.fLightPos, 1), param.fLightProjMat).xyz;
            float3 point_proj_col = texCUBE(SSLinear__tPointLightTexture4, dir).xyz;
            float3 pcol = spot_proj_col * point_proj_col;
            O.diffuse *= pcol;
            O.specular *= pcol;
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam5;
        LIGHT_OUTPUT O = FDynamicLight5(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            float4 texcoord = mul(float4(mc.wposition, 1), param.fLightProjMat);
            float3 spot_proj_col = tex2D(SSWrapLinear__tSpotLightTexture5, texcoord.xy / texcoord.w).xyz;
            float3 dir = mul(float4(mc.wposition - param.fLightPos, 1), param.fLightProjMat).xyz;
            float3 point_proj_col = texCUBE(SSLinear__tPointLightTexture5, dir).xyz;
            float3 pcol = spot_proj_col * point_proj_col;
            O.diffuse *= pcol;
            O.specular *= pcol;
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam6;
        LIGHT_OUTPUT O = FDynamicLight6(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            float4 texcoord = mul(float4(mc.wposition, 1), param.fLightProjMat);
            float3 spot_proj_col = tex2D(SSWrapLinear__tSpotLightTexture6, texcoord.xy / texcoord.w).xyz;
            float3 dir = mul(float4(mc.wposition - param.fLightPos, 1), param.fLightProjMat).xyz;
            float3 point_proj_col = texCUBE(SSLinear__tPointLightTexture6, dir).xyz;
            float3 pcol = spot_proj_col * point_proj_col;
            O.diffuse *= pcol;
            O.specular *= pcol;
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam7;
        LIGHT_OUTPUT O = FDynamicLight7(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            float4 texcoord = mul(float4(mc.wposition, 1), param.fLightProjMat);
            float3 spot_proj_col = tex2D(SSWrapLinear__tSpotLightTexture7, texcoord.xy / texcoord.w).xyz;
            float3 dir = mul(float4(mc.wposition - param.fLightPos, 1), param.fLightProjMat).xyz;
            float3 point_proj_col = texCUBE(SSLinear__tPointLightTexture7, dir).xyz;
            float3 pcol = spot_proj_col * point_proj_col;
            O.diffuse *= pcol;
            O.specular *= pcol;
            mc = FBRDF(mc, O);
        }
    }
    return mc;
}

float3 FAmbient(MATERIAL_CONTEXT mc) : Ambient
{
    return CBAmbient__packed0.xyz * mc.ambient_occlusion;
}

MATERIAL_CONTEXT FDiffuse(MATERIAL_CONTEXT mc) : Diffuse
{
    mc.diffuse = (mc.diffuse + FAmbient(mc)) * CBMaterial__packed0.xyz * mc.occlusion;
    return mc;
}

float3 FReflect(MATERIAL_CONTEXT mc) : Reflect
{
    return 0;
}

float3 FFresnel(MATERIAL_CONTEXT mc) : Fresnel
{
    return 1;
}

MATERIAL_CONTEXT FSpecular(MATERIAL_CONTEXT mc) : Specular
{
    mc.specular = (mc.specular * Globals__packed10.xyz + FReflect(mc)) * mc.occlusion;
    mc.fresnel = FFresnel(mc);
    return mc;
}

MATERIAL_CONTEXT FDDMaterialSpecular(MATERIAL_CONTEXT mc, float3 lposition) : DDSpecular
{
    return FSpecular(mc);
}

float3 FEmission(MATERIAL_CONTEXT mc) : Emission
{
    return 0;
}

MATERIAL_CONTEXT FDistortion(MATERIAL_CONTEXT mc) : Distortion
{
    return mc;
}

MATERIAL_CONTEXT FAppClip(MATERIAL_CONTEXT mc, float3 lposition) : AppClip
{
    float3 vec = fPlanePoint * fAppClipMask[0] + mc.wposition * fAppClipMask[1] + lposition * fAppClipMask[2] - fPlanePoint;
    clip(dot(vec, fPlaneNormal));
    return mc;
}

float FIntegratedOutlineFactor(MATERIAL_CONTEXT mc)
{
    return saturate(pow(max(0.0001, 1 - dot(mc.normal, -mc.eye_dir)), fOutlineBalance.z) * fOutlineBalance.y - fOutlineBalance.x);
}

float4 FIntegratedOutlineColor(MATERIAL_CONTEXT mc) : IntegratedOutline
{
    float factor = FIntegratedOutlineFactor(mc);
    float4 icolor = fOutlineInnerColor;
    float4 ocolor = fOutlineOuterColor;
    float4 tmp = lerp(icolor, ocolor, factor);
    return float4(tmp.xyz * tmp.w, tmp.w);
}

MATERIAL_CONTEXT FAppOutline(MATERIAL_CONTEXT mc) : AppOutline
{
    float4 color = FIntegratedOutlineColor(mc);
    float coef = color.w;
    float rev_coef = 1 - coef;
    float3 diffuse = mc.diffuse * mc.albedo + mc.specular * mc.fresnel;
    mc.diffuse = mc.diffuse * fOutlineBlendMask[0] + (diffuse * rev_coef + color) * fOutlineBlendMask[1] + diffuse * fOutlineBlendMask[2] + diffuse * fOutlineBlendMask[3];
    mc.albedo = mc.albedo * fOutlineBlendMask[0] + 1 * fOutlineBlendMask[1] + 1 * fOutlineBlendMask[2] + (color.xyz + rev_coef) * fOutlineBlendMask[3];
    mc.specular = mc.specular * fOutlineBlendMask[0] + color.xyz * fOutlineBlendMask[2];
    mc.fresnel = mc.fresnel * fOutlineBlendMask[0] + 1 * fOutlineBlendMask[2];
    return mc;
}

void FDepthTest(float4 svposition)
{
}

void FAlphaTest(inout float alpha)
{
}

FOG_OUT FFog(float3 wposition, float4 svposition)
{
    FOG_OUT O = (FOG_OUT)0;
    O.addfactor = float3(0, 0, 0);
    O.mulfactor = float3(1, 1, 1);
    O.effect = 0;
    return O;
}

float4 FBlendFog(float4 color, FOG_OUT I, float3 diffuse = float3(0.0, 0.0, 0.0))
{
    return float4(color.xyz * I.mulfactor + I.addfactor, color.w);
}

void FDissolve(inout float alpha, MATERIAL_CONTEXT mc)
{
}

float4 FColorModifier(MATERIAL_CONTEXT mc, float4 color)
{
    return color;
}

float4 FFinalCombiner(MATERIAL_CONTEXT mc)
{
    FDepthTest(mc.svposition);
    FAlphaTest(mc.transparency);
    float4 color = float4(mc.albedo * mc.diffuse + mc.specular * mc.fresnel, mc.transparency * fGlobalTransparency * mc.global_transparency);
    FOG_OUT fog = FFog(mc.wposition, mc.svposition);
    color = FBlendFog(color, fog, mc.diffuse);
    FDissolve(color.w, mc);
    color = FColorModifier(mc, color);
    return color;
}

float4 FDDMaterialFinalCombiner(MATERIAL_CONTEXT mc) : DDFinalCombiner
{
    return FFinalCombiner(mc);
}

float4 __impl_PS_DDMaterialStdEstObj(DD_MATERIAL_OUTPUT I, bool isfrontface = true)
{
    MATERIAL_CONTEXT mc = createDDMaterialContext(I, isfrontface);
    float SpecificationAvoid = fDDMaterialFactor.x;
    mc = FLightMask(mc);
    mc = FAmbientMask(mc);
    mc = FOcclusion(mc);
    mc = FDDMaterialBump(mc, I.lposition);
    mc = FDDMaterialAlbedo(mc, I.lposition);
    mc.transparency = FTransparency(mc);
    mc.shininess = FShininess(mc);
    mc = FLighting(mc);
    mc = FDiffuse(mc);
    mc = FDDMaterialSpecular(mc, I.lposition);
    mc.diffuse += FEmission(mc);
    mc = FDistortion(mc);
    mc = FAppClip(mc, I.lposition);
    mc = FAppOutline(mc);
    return FDDMaterialFinalCombiner(mc);
}

struct __VPOS_DD_MATERIAL_OUTPUT
{
    float2 position : VPOS;
    float3 wnormal : TEXCOORD;
    float3 wposition : TEXCOORD1;
    float3 wtangent : TEXCOORD2;
    float3 wbinormal : TEXCOORD3;
    float2 uv_primary : TEXCOORD4;
    float2 uv_secondary : TEXCOORD5;
    float2 uv_unique : TEXCOORD6;
    float2 uv_extend : TEXCOORD7;
    float4 vcolor : COLOR;
    float occlusion : TEXCOORD8;
    float4 attributes : TEXCOORD9;
    float3 lposition : COLOR1;
};
float4 PS_DDMaterialStdEstObj(__VPOS_DD_MATERIAL_OUTPUT __in_I, bool isfrontface : VFACE = true) : COLOR
{
    DD_MATERIAL_OUTPUT I = (DD_MATERIAL_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.wnormal = __in_I.wnormal;
    I.wposition = __in_I.wposition;
    I.wtangent = __in_I.wtangent;
    I.wbinormal = __in_I.wbinormal;
    I.uv_primary = __in_I.uv_primary;
    I.uv_secondary = __in_I.uv_secondary;
    I.uv_unique = __in_I.uv_unique;
    I.uv_extend = __in_I.uv_extend;
    I.vcolor = __in_I.vcolor;
    I.occlusion = __in_I.occlusion;
    I.attributes = __in_I.attributes;
    I.lposition = __in_I.lposition;
    return __impl_PS_DDMaterialStdEstObj(I, isfrontface);
}

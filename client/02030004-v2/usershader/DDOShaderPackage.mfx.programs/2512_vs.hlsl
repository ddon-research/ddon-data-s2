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
struct GRASS_INPUT
{
    float3 position : POSITION;
    float color_blend : TEXCOORD;
    float lightmap : TEXCOORD1;
    float2 cos_sin : TEXCOORD2;
    float vert_no : TEXCOORD3;
    float vno_cb : TEXCOORD4;
    float2 width_height : TEXCOORD5;
    float power : TEXCOORD6;
    float ambient_occlusion : TEXCOORD7;
    float angle : TEXCOORD8;
    float scaling : TEXCOORD9;
    float color_tweak : TEXCOORD10;
};
struct GRASS_OUTPUT
{
    float4 position : SV_POSITION;
    float4 color : GRASS_COLOR;
    float2 uv_basemap : UV_BASEMAP;
    float3 world_position : WORLD_POSITION;
    float3 world_normal : WORLD_NORMAL;
    float3 world_tangent : WORLD_TANGENT;
    float3 world_binormal : WORLD_BINORMAL;
    float2 origin : GRASS_ORIGIN;
    float4 reflection : REFLECTION;
    float3 diffuse : DIFFUSE;
    float3 specular : SPECULAR;
    float ambient_occlusion : AMBIENT_OCCLUSION;
    float color_tweak : COLOR_TWEAK;
    FOG_OUT fog : FOG;
};
struct GRASS_REFLECTION
{
    float3 diffuse;
    float3 specular;
    float2 lightmask;
};
struct GRASS_OUTSOURCING_INPUT
{
    float3 os_position : TEXCOORD11;
};
float4x4 fViewProj;
float4 CBViewProjection__packed4;
float4 fAmbientOcclusionFactor;
float4 fFadeParams;
float4 CBGrassCommon__packed2;
LIGHT_PARAM sLightParam0;
LIGHT_PARAM sLightParam1;
LIGHT_PARAM sLightParam2;
LIGHT_PARAM sLightParam3;
LIGHT_PARAM sLightParam4;
LIGHT_PARAM sLightParam5;
LIGHT_PARAM sLightParam6;
LIGHT_PARAM sLightParam7;
float4 fSHCoef[7];
float4 CBGrassMaterial__packed0;
float4 fGrassColor[2];
float4 fQuantScale;
float4 fQuantOffset;
float4x4 fPointViewProj;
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

float FGrassFade(float3 world_position)
{
    float camera_distance = length(world_position - CBViewProjection__packed4.xyz);
    float fade = saturate(fFadeParams.x + camera_distance * fFadeParams.y);
    if (CBGrassCommon__packed2.x > camera_distance)
        fade = -1;
    return fade;
}

float2 FDynamicEditMapCoordinate(float3 world_position)
{
    return float2(0, 0);
}

float FDynamicEditMapFade(float fade, float2 uv)
{
    return fade;
}

float2 FGrassLightMask(float3 world_position, float2 sv_position)
{
    return 0;
}

void FGrassAdjustNormal(inout float3 normal, float3 eye_dir)
{
    if (dot(eye_dir, normal) > 0)
        normal = -normal;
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

float3 getSHdiffuse(float3 vN)
{
    float4 vNormal = half4(vN, 1);
    float3 x1 = {dot(fSHCoef[0], vNormal), dot(fSHCoef[1], vNormal), dot(fSHCoef[2], vNormal)};
    float4 vB = vNormal.xyzz * vNormal.yzzx;
    float3 x2 = {dot(fSHCoef[3], vB), dot(fSHCoef[4], vB), dot(fSHCoef[5], vB)};
    float fC = vNormal.x * vNormal.x - vNormal.y * vNormal.y;
    float3 x3 = fSHCoef[6].xyz * fC;
    return x1 + x2 + x3;
}

GRASS_REFLECTION FGrassIllumination(float3 world_position, float3 world_normal, float2 mask)
{
    GRASS_REFLECTION ret = (GRASS_REFLECTION)0;
    MATERIAL_CONTEXT mc = (MATERIAL_CONTEXT)0;
    mc.wposition = world_position;
    mc.normal = normalize(world_normal);
    mc.eye_dir = normalize(world_position - CBViewProjection__packed4.xyz);
    mc.shininess = CBGrassMaterial__packed0.w;
    mc.light_mask = mask;
    FGrassAdjustNormal(mc.normal, mc.eye_dir);
    mc = FLighting(mc);
    ret.diffuse += mc.diffuse;
    ret.specular += mc.specular;
    ret.diffuse += getSHdiffuse(world_normal);
    ret.lightmask = mask;
    return ret;
}

GRASS_REFLECTION FGrassPerVertexShading(float3 world_position, float3 world_normal, float2 sv_position, float occlusion)
{
    float2 mask = FGrassLightMask(world_position, sv_position);
    GRASS_REFLECTION reflection = FGrassIllumination(world_position, world_normal, mask);
    reflection.diffuse *= occlusion;
    reflection.specular *= occlusion;
    return reflection;
}

float3 FGrassDiffuse(float color_factor)
{
    return fGrassColor[1] * color_factor + fGrassColor[0];
}

float2 FGrassUV(int vert_no)
{
    return 0;
}

FOG_OUT FFog(float3 wposition, float4 svposition)
{
    FOG_OUT O = (FOG_OUT)0;
    O.addfactor = float3(0, 0, 0);
    O.mulfactor = float3(1, 1, 1);
    O.effect = 0;
    return O;
}

GRASS_OUTPUT __impl_VS_GrassOutsourceing(GRASS_INPUT I, GRASS_OUTSOURCING_INPUT OI)
{
    GRASS_OUTPUT O = (GRASS_OUTPUT)0;
    float3 wpos = I.position * fQuantScale + fQuantOffset;
    O.color.w = FGrassFade(wpos);
    float2 mpos = FDynamicEditMapCoordinate(wpos);
    O.color.w = FDynamicEditMapFade(O.color.w, mpos);
    [branch] if (O.color.w > 0)
    {
        int vert_no = I.vert_no * 15.5;
        float4 vpw = mul(float4(wpos, 1), fPointViewProj);
        float2 ppos = vpw.xy / vpw.w;
        wpos += OI.os_position;
        O.ambient_occlusion = I.ambient_occlusion * fAmbientOcclusionFactor.x + fAmbientOcclusionFactor.y;
        GRASS_REFLECTION reflection = FGrassPerVertexShading(wpos + float3(0.0, 0.125, 0.0), float3(0, 1, 0), ppos, O.ambient_occlusion);
        reflection.diffuse += I.lightmap * fAmbientOcclusionFactor.z + fAmbientOcclusionFactor.w;
        O.position = mul(float4(wpos, 1), fViewProj);
        O.color.xyz = FGrassDiffuse(I.color_blend);
        O.uv_basemap = FGrassUV(vert_no);
        O.diffuse = reflection.diffuse;
        O.specular = reflection.specular;
        O.reflection.xyz = O.diffuse * O.color.xyz + O.specular;
        O.reflection.w = O.color.w;
        O.world_position = wpos;
        O.world_normal = float3(0, 1, 0);
        O.world_tangent = float3(1, 0, 0);
        O.world_binormal = float3(0, 0, 1);
        O.origin = ppos;
        O.fog = FFog(wpos, O.position);
    }
    return O;
}

struct __OUT_GRASS_OUTPUT
{
    float4 __pos : POSITION;
    float4 __tc0 : TEXCOORD;
    float4 __tc1 : TEXCOORD1;
    float4 __tc2 : TEXCOORD2;
    float4 __tc3 : TEXCOORD3;
    float4 __tc4 : TEXCOORD4;
    float4 __tc5 : TEXCOORD5;
    float4 __tc6 : TEXCOORD6;
    float4 __tc7 : TEXCOORD7;
    float4 __tc8 : TEXCOORD8;
    float2 __tc9 : TEXCOORD9;
};
__OUT_GRASS_OUTPUT VS_GrassOutsourceing(GRASS_INPUT I, GRASS_OUTSOURCING_INPUT OI)
{
    GRASS_OUTPUT __o = __impl_VS_GrassOutsourceing(I, OI);
    __OUT_GRASS_OUTPUT __out = (__OUT_GRASS_OUTPUT)0;
    __out.__pos = __o.position;
    __out.__tc0 = float4(__o.color.x, __o.color.y, __o.color.z, __o.color.w);
    __out.__tc1 = float4(__o.uv_basemap.x, __o.uv_basemap.y, __o.world_position.x, __o.world_position.y);
    __out.__tc2 = float4(__o.world_position.z, __o.world_normal.x, __o.world_normal.y, __o.world_normal.z);
    __out.__tc3 = float4(__o.world_tangent.x, __o.world_tangent.y, __o.world_tangent.z, __o.world_binormal.x);
    __out.__tc4 = float4(__o.world_binormal.y, __o.world_binormal.z, __o.origin.x, __o.origin.y);
    __out.__tc5 = float4(__o.reflection.x, __o.reflection.y, __o.reflection.z, __o.reflection.w);
    __out.__tc6 = float4(__o.diffuse.x, __o.diffuse.y, __o.diffuse.z, __o.specular.x);
    __out.__tc7 = float4(__o.specular.y, __o.specular.z, __o.ambient_occlusion, __o.fog.addfactor.x);
    __out.__tc8 = float4(__o.fog.addfactor.y, __o.fog.addfactor.z, __o.fog.mulfactor.x, __o.fog.mulfactor.y);
    __out.__tc9 = float2(__o.fog.mulfactor.z, __o.fog.effect);
    return __out;
}

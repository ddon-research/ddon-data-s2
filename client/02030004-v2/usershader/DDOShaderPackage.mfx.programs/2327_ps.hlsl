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
struct WATER_OUTPUT
{
    float4 svposition;
    float4 vposition : TEXCOORD;
    float3 normal : TEXCOORD1;
    float3 tangent : TEXCOORD2;
    float3 binormal : TEXCOORD3;
    float3 wposition : TEXCOORD4;
    float height : TEXCOORD5;
    float2 texcoord : TEXCOORD6;
    float3 vcolor : COLOR;
    float valpha : COLOR1;
    float2 unit_texcoord : TEXCOORD7;
    float bubble_mask : TEXCOORD8;
};
float4 CBWaterRipple__packed0;
float4x4 fWaterRippleProjection;
float4 CBWater__packed0;
float4 CBWater__packed1;
float4 CBWater__packed2;
float4 CBWater__packed3;
float4 CBViewProjection__packed4;
float4x4 fView;
float4x4 fViewProjI;
LIGHT_PARAM sLightParam0;
LIGHT_PARAM sLightParam1;
LIGHT_PARAM sLightParam2;
LIGHT_PARAM sLightParam3;
LIGHT_PARAM sLightParam4;
LIGHT_PARAM sLightParam5;
LIGHT_PARAM sLightParam6;
LIGHT_PARAM sLightParam7;
float4 CBScreen__packed0;
float4 CBScreen__packed1;
float4 CBWaterShadow__packed0;
sampler2D SSLinear__tWaterRipple;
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
sampler2D SSLinear__tWaterReflection;
sampler2D SSLinear__tWaterRefraction;
sampler2D SSLinear__tWaterShadow;
sampler2D SSPoint__tWaterDepthMap;

float3 FWaterNormal(WATER_OUTPUT I)
{
    return float3(0, 0, 1);
}

float3 FWaterRipple(float3 wpos)
{
    float4 spos = mul(float4(wpos.x, CBWaterRipple__packed0.x, wpos.z, 1), fWaterRippleProjection);
    spos.xy /= spos.w;
    float2 tex = spos.xy * float2(0.5, -0.5) + 0.5;
    float2 edge_scale = smoothstep(1.0, 0.5, abs(spos.xy));
    float2 nrm = tex2D(SSLinear__tWaterRipple, tex).xy * edge_scale.x * edge_scale.y;
    return float3(nrm, 0);
}

float2 calcFluctuation(float2 vpos, float vw, float3 view, float3 ref)
{
    float2 edge_factor = saturate((1.0 - abs(vpos)) * 10.0);
    float dist_factor = CBWater__packed3.z / vw;
    float2 view_rl = mul(float4(view.x, -view.y, view.z, 0), fView).xy;
    float2 ref_rl = mul(float4(ref, 0), fView).xy;
    float2 flu = (ref_rl - view_rl) * edge_factor * dist_factor;
    return flu;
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

float3 FWaterReflection(float3 ref, float2 vpos, float2 flu)
{
    float2 tex = (float2(vpos.x, -vpos.y) + CBScreen__packed0.xy) * CBScreen__packed0.zw;
    float2 rl_flu = flu * CBWater__packed0.x;
    float2 rl_tex = clamp(tex + rl_flu, CBWater__packed1.xy, CBWater__packed1.zw);
    float3 rl_col = tex2D(SSLinear__tWaterReflection, rl_tex).xyz;
    return rl_col * CBWater__packed2.xyz;
}

float3 FWaterRefraction(float2 texcoord, float3 water_pos, float3 geom_pos, float dist, float2 flu, float flu_factor)
{
    float2 rr_flu = -flu * CBWater__packed0.y * flu_factor;
    float2 rr_tex = clamp(texcoord + rr_flu, CBWater__packed1.xy, CBWater__packed1.zw);
    float3 rr_col = tex2D(SSLinear__tWaterRefraction, rr_tex).xyz;
    return rr_col;
}

float3 FWaterShadow(float3 rr_col, float2 texcoord)
{
    float2 _shadow = tex2D(SSLinear__tWaterShadow, texcoord).zw;
    float shadow = max(_shadow.x, _shadow.y);
    rr_col = lerp(rr_col, CBWaterShadow__packed0.xyz, shadow);
    return rr_col;
}

float3 FWaterBubble(float3 col, float3 wposition, float2 uv, float dist, float height, float fl_factor, float3 wn, float2 unit_texcoord, float bubble_mask)
{
    return col;
}

FOG_OUT FFog(float3 wposition, float4 svposition)
{
    FOG_OUT O = (FOG_OUT)0;
    O.addfactor = float3(0, 0, 0);
    O.mulfactor = float3(1, 1, 1);
    O.effect = 0;
    return O;
}

float FWaterVolumeBlend(float value)
{
    return value;
}

float4 FBlendFog(float4 color, FOG_OUT I, float3 diffuse = float3(0.0, 0.0, 0.0))
{
    return float4(color.xyz * I.mulfactor + I.addfactor, color.w);
}

float4 __impl_PS_Water(WATER_OUTPUT I)
{
    float3 detail_nrm = FWaterNormal(I);
    float3 ripple_nrm = FWaterRipple(I.wposition);
    float3 wn = normalize(I.normal);
    float3 wt = normalize(I.tangent);
    float3 wb = normalize(I.binormal);
    float3 nrm_t = detail_nrm + ripple_nrm;
    float3 nrm = normalize(wt * nrm_t.x + wb * nrm_t.y + wn * nrm_t.z);
    float3 eye = I.wposition - CBViewProjection__packed4.xyz;
    float3 view = normalize(eye);
    float3 vpos = I.vposition.xyz / I.vposition.w;
    float2 vtex = I.svposition.xy * CBScreen__packed1.zw;
    float depth = tex2D(SSPoint__tWaterDepthMap, vtex).x;
    float4 wpos = mul(float4(vpos.xy, depth, 1), fViewProjI);
    wpos.xyz /= wpos.w;
    float dist = max(0, dot(view, wpos.xyz - I.wposition));
    float fl_factor = saturate(CBWater__packed0.zw.x * dist + CBWater__packed0.zw.y) * I.valpha;
    float3 ref = reflect(view, nrm);
    float2 flu = calcFluctuation(vpos.xy, I.vposition.w, view, ref);
    MATERIAL_CONTEXT mc = (MATERIAL_CONTEXT)0;
    mc.wposition = I.wposition;
    mc.normal = nrm;
    mc.eye_dir = view;
    mc.reflect_dir = ref;
    mc.shininess = CBWater__packed3.w;
    mc = FLighting(mc);
    float3 rl_col = FWaterReflection(ref, vpos.xy, flu) + mc.specular;
    float3 rr_col = FWaterRefraction(vtex, I.wposition, wpos.xyz, dist, flu, fl_factor);
    rr_col = FWaterShadow(rr_col, vtex);
    float fresnel = saturate(pow(1.0 - dot(nrm, -view), CBWater__packed2.w) * CBWater__packed3.x + CBWater__packed3.y);
    float3 combine_col = lerp(rr_col, rl_col, fresnel);
    combine_col *= I.vcolor;
    combine_col = FWaterBubble(combine_col, I.wposition, I.texcoord, dist, I.height, fl_factor, wn, I.unit_texcoord, I.bubble_mask);
    FOG_OUT fog = FFog(I.wposition, I.svposition);
    return FBlendFog(float4(combine_col, FWaterVolumeBlend(fl_factor)), fog);
}

struct __VPOS_WATER_OUTPUT
{
    float2 svposition : VPOS;
    float4 vposition : TEXCOORD;
    float3 normal : TEXCOORD1;
    float3 tangent : TEXCOORD2;
    float3 binormal : TEXCOORD3;
    float3 wposition : TEXCOORD4;
    float height : TEXCOORD5;
    float2 texcoord : TEXCOORD6;
    float3 vcolor : COLOR;
    float valpha : COLOR1;
    float2 unit_texcoord : TEXCOORD7;
    float bubble_mask : TEXCOORD8;
};
float4 PS_Water(__VPOS_WATER_OUTPUT __in_I) : COLOR
{
    WATER_OUTPUT I = (WATER_OUTPUT)0;
    I.svposition = float4(__in_I.svposition, 0.0, 1.0);
    I.vposition = __in_I.vposition;
    I.normal = __in_I.normal;
    I.tangent = __in_I.tangent;
    I.binormal = __in_I.binormal;
    I.wposition = __in_I.wposition;
    I.height = __in_I.height;
    I.texcoord = __in_I.texcoord;
    I.vcolor = __in_I.vcolor;
    I.valpha = __in_I.valpha;
    I.unit_texcoord = __in_I.unit_texcoord;
    I.bubble_mask = __in_I.bubble_mask;
    return __impl_PS_Water(I);
}

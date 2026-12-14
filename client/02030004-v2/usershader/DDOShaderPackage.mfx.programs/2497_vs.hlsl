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
struct GRASS_INFOMATION
{
    float3 position;
    float3 normal;
    float3 tangent;
    float weight;
};
struct GRASS_REFLECTION
{
    float3 diffuse;
    float3 specular;
    float2 lightmask;
};
float4x4 fViewProj;
float4 CBViewProjection__packed4;
float4 fAmbientOcclusionFactor;
float4 fFadeParams;
float4 CBGrassCommon__packed2;
float4x4 fDynamicEditMapViewProj;
float fGrassLightMaskBlendFactor;
float4 fMarkNum;
float4 fMarkParams[8];
float4 fMark[8];
float3 fBillboardDirection;
float4 fBillboard[4];
float2 fBillboardUV[4];
float4 CBGrassPointShadow__packed0;
float4 fPointMapHalfSize;
float4x4 fPointViewProj;
float4 fSHCoef[7];
float4 CBAmbient__packed9;
LIGHT_PARAM sLightParam0;
LIGHT_PARAM sLightParam1;
LIGHT_PARAM sLightParam2;
LIGHT_PARAM sLightParam3;
LIGHT_PARAM sLightParam4;
LIGHT_PARAM sLightParam5;
LIGHT_PARAM sLightParam6;
LIGHT_PARAM sLightParam7;
float4 CBGrassMaterial__packed0;
float4 fGrassColor[2];
float4 fQuantScale;
float4 fQuantOffset;
sampler2D SSPoint__tDynamicEditMap;
float4 __tDynamicEditMap__invsize;
sampler2D SSPoint__tLightMaskMap;
float4 __tLightMaskMap__invsize;

float FGrassFade(float3 world_position)
{
    float camera_distance = length(world_position - CBViewProjection__packed4.xyz);
    float fade = saturate(fFadeParams.x + camera_distance * fFadeParams.y);
    if (CBGrassCommon__packed2.x > camera_distance)
        fade = -1;
    return fade;
}

float2 FDynamicEditMapCoordinateEnable(float3 world_position)
{
    float4 dmvp = mul(float4(world_position, 1), fDynamicEditMapViewProj);
    dmvp.xy /= dmvp.w;
    dmvp.xy = dmvp.xy * float2(0.5, -0.5) + 0.5;
    return dmvp.xy;
}

float FDynamicEditMapFadeEnable(float fade, float2 uv)
{
    float4 state = tex2Dlod(SSPoint__tDynamicEditMap, float4(uv + int2(0, 0) * __tDynamicEditMap__invsize.xy, 0, 0));
    fade *= saturate(state.x);
    return fade;
}

float3 FMarkPoint(float3 world_position, int no)
{
    float att = distance(world_position, fMark[no].xyz) / fMark[no].w;
    return saturate(float3(pow(att, fMarkParams[no].x), pow(att, fMarkParams[no].y), pow(att, fMarkParams[no].z)));
}

float3 FMarkLoopPoint(float3 world_position)
{
    float3 fade = 1;
    int i;
    for (i = fMarkNum.x; i < fMarkNum.y; i++)
    {
        fade *= FMarkPoint(world_position, i);
    }
    return fade;
}

void FGrassCompressedInput(inout GRASS_INPUT I)
{
    float value = I.vno_cb * 16;
    I.vert_no = floor(value);
    I.color_blend = frac(value);
}

float4 FGrassBillboardPosition(int vert_no)
{
    return fBillboard[vert_no];
}

float3 FGrassBillboardNormal(int vert_no)
{
    return float3(0, 1, 0);
}

float3 FGrassBillboardTangent(int vert_no)
{
    return float3(1, 0, 0);
}

float2 FGrassCosSinFromAngle(float2 cos_sin, float angle)
{
    float2 curve;
    sincos(angle * 6.2831855, curve.x, curve.y);
    return curve;
}

float3 FDynamicEditMapLyingEnable(float3 shape, float2 uv)
{
    float2 cos_sin;
    float4 state = tex2Dlod(SSPoint__tDynamicEditMap, float4(uv + int2(0, 0) * __tDynamicEditMap__invsize.xy, 0, 0));
    sincos(1.5707964 * state.z, cos_sin.x, cos_sin.y);
    shape.xy = float2(dot(float2(cos_sin.x, -cos_sin.y), shape.xy), dot(cos_sin.yx, shape.xy));
    return shape;
}

float3 FGrassXZRotateEnable(float3 pt, float2 cos_sin)
{
    pt.xz = float2(dot(float2(cos_sin.y, -cos_sin.x), pt.xz), dot(cos_sin.xy, pt.xz));
    return pt;
}

float3 FGrassGlobalWind_Disable(float3 quant_position, float3 world_position)
{
    return float3(0, 0, 0);
}

float3 FLocalWindDisable(float3 world_position)
{
    return 0;
}

float3 FGrassConstraintBillboard(float3 movement)
{
    return fBillboardDirection * movement;
}

float3 FDynamicEditMapScalingEnable(float3 shape, float3 scale, float2 uv)
{
    float4 state = tex2Dlod(SSPoint__tDynamicEditMap, float4(uv + int2(0, 0) * __tDynamicEditMap__invsize.xy, 0, 0));
    return shape * min(scale, state.y * 0.8 + 0.2);
}

float4 FQuaternionRotationArc(float3 norm_from, float3 norm_to)
{
    float4 quat = float4(0.0, 0.0, 0.0, 1.0);
    float d = dot(norm_from, norm_to);
    {
        float rhs = rsqrt(2.0 + d * 2.0);
        float3 c = cross(norm_to, norm_from);
        quat.xyz = c * rhs;
        quat.w = 0.5 / rhs;
    }
    return quat;
}

GRASS_INFOMATION FGrassInfoWithNormal(int no, float3 wpos, float2 mpos, GRASS_INPUT I)
{
    GRASS_INFOMATION info = (GRASS_INFOMATION)0;
    float4 pw = FGrassBillboardPosition(no);
    info.position = pw.xyz;
    info.weight = pw.w;
    info.normal = FGrassBillboardNormal(no);
    info.tangent = FGrassBillboardTangent(no);
    float2 cos_sin = FGrassCosSinFromAngle(I.cos_sin, I.angle);
    info.position = FDynamicEditMapLyingEnable(info.position, mpos);
    info.position = FGrassXZRotateEnable(info.position, cos_sin);
    info.normal = FGrassXZRotateEnable(info.normal, cos_sin);
    float3 from = normalize(info.position);
    float len = length(info.position);
    float3 movement = 0;
    movement = FGrassGlobalWind_Disable(I.position, wpos);
    movement += FLocalWindDisable(wpos);
    info.position.xz += FGrassConstraintBillboard(movement).xz * info.weight;
    float3 to = normalize(info.position);
    info.position = len * to;
    info.position = FDynamicEditMapScalingEnable(info.position, I.width_height.xyx, mpos);
    {
        float4 q = FQuaternionRotationArc(from, to);
        float3x3 m = float3x3(1.0 - 2.0 * (q.y * q.y + q.z * q.z), 2.0 * (q.x * q.y - q.w * q.z), 2.0 * (q.x * q.z + q.w * q.y), 2.0 * (q.x * q.y + q.w * q.z), 1.0 - 2.0 * (q.x * q.x + q.z * q.z), 2.0 * (q.y * q.z - q.w * q.x), 2.0 * (q.x * q.z - q.w * q.y), 2.0 * (q.y * q.z + q.w * q.x), 1.0 - 2.0 * (q.x * q.x + q.y * q.y));
        info.normal = mul(info.normal, m);
        info.tangent = mul(info.tangent, m);
    }
    return info;
}

float2 FGrassBillboardUV(int vert_no)
{
    return fBillboardUV[vert_no];
}

float2 FGrassUVSwitch(float2 uv, float angle)
{
    angle = floor(angle * CBGrassCommon__packed2.y) * CBGrassCommon__packed2.z;
    uv.x = uv.x * CBGrassCommon__packed2.z + angle;
    return uv;
}

float2 FGrassUVMixerEnable(float2 uv, float3 pos, GRASS_INPUT I)
{
    float2 cos_sin = FGrassCosSinFromAngle(I.cos_sin, I.angle);
    float2 t = FGrassXZRotateEnable(pos - CBViewProjection__packed4.xyz, cos_sin).xz;
    float angle = frac(atan2(t.x, t.y) * 0.15915494 + CBGrassCommon__packed2.w);
    return FGrassUVSwitch(uv, angle);
}

float2 FFixedCoordinate(float2 uv)
{
    return floor(fPointMapHalfSize.xy * uv) * fPointMapHalfSize.zw;
}

float2 FGrassPerVertexLightMask(float3 world_position, float2 sv_position)
{
    sv_position = FFixedCoordinate(sv_position);
    float2 uv = sv_position * float2(0.5, -0.5) + 0.5 + CBGrassPointShadow__packed0.yz;
    return tex2Dlod(SSPoint__tLightMaskMap, float4(uv + int2(0, 0) * __tLightMaskMap__invsize.xy, 0, 0)).zw * fGrassLightMaskBlendFactor;
}

void FGrassAdjustNormalDisable(inout float3 normal, float3 eye_dir)
{
}

LIGHT_OUTPUT FDynamicLight0(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

MATERIAL_CONTEXT FBRDFHalfLambert(MATERIAL_CONTEXT mc, LIGHT_OUTPUT light_param) : BRDF
{
    if (light_param.diffuse_enable)
    {
        float d = dot(mc.normal, light_param.direction);
        mc.diffuse += light_param.diffuse * lerp(max(0, d), pow(d * 0.5 + 0.5, 2.7), CBAmbient__packed9.y);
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

MATERIAL_CONTEXT FLightingVS(MATERIAL_CONTEXT mc) : LightingVS
{
    {
        LIGHT_PARAM param = sLightParam0;
        LIGHT_OUTPUT O = FDynamicLight0(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDFHalfLambert(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam1;
        LIGHT_OUTPUT O = FDynamicLight1(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDFHalfLambert(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam2;
        LIGHT_OUTPUT O = FDynamicLight2(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDFHalfLambert(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam3;
        LIGHT_OUTPUT O = FDynamicLight3(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDFHalfLambert(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam4;
        LIGHT_OUTPUT O = FDynamicLight4(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDFHalfLambert(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam5;
        LIGHT_OUTPUT O = FDynamicLight5(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDFHalfLambert(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam6;
        LIGHT_OUTPUT O = FDynamicLight6(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDFHalfLambert(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam7;
        LIGHT_OUTPUT O = FDynamicLight7(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDFHalfLambert(mc, O);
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
    FGrassAdjustNormalDisable(mc.normal, mc.eye_dir);
    mc = FLightingVS(mc);
    ret.diffuse += mc.diffuse;
    ret.specular += mc.specular;
    ret.diffuse += getSHdiffuse(world_normal);
    ret.lightmask = mask;
    return ret;
}

GRASS_REFLECTION FGrassPerVertexShading(float3 world_position, float3 world_normal, float2 sv_position, float occlusion)
{
    float2 mask = FGrassPerVertexLightMask(world_position, sv_position);
    GRASS_REFLECTION reflection = FGrassIllumination(world_position, world_normal, mask);
    reflection.diffuse *= occlusion;
    reflection.specular *= occlusion;
    return reflection;
}

float3 FGrassDiffuse(float color_factor)
{
    return fGrassColor[1] * color_factor + fGrassColor[0];
}

FOG_OUT FFogVTFNone(float3 wposition, float4 svposition)
{
    FOG_OUT O = (FOG_OUT)0;
    O.addfactor = float3(0, 0, 0);
    O.mulfactor = float3(1, 1, 1);
    O.effect = 0;
    return O;
}

GRASS_OUTPUT __impl_VS_Grass(GRASS_INPUT I)
{
    GRASS_OUTPUT O = (GRASS_OUTPUT)0;
    float3 wpos = I.position * fQuantScale + fQuantOffset;
    O.color.w = FGrassFade(wpos);
    float2 mpos = FDynamicEditMapCoordinateEnable(wpos);
    O.color.w = FDynamicEditMapFadeEnable(O.color.w, mpos);
    float3 mark = FMarkLoopPoint(wpos);
    O.color.w *= mark.x;
    [branch] if (O.color.w > 0)
    {
        I.width_height *= I.scaling;
        FGrassCompressedInput(I);
        int vert_no = I.vert_no;
        float4 vpw = mul(float4(wpos, 1), fPointViewProj);
        float2 ppos = vpw.xy / vpw.w;
        GRASS_INFOMATION grass = FGrassInfoWithNormal(vert_no, wpos, mpos, I);
        O.uv_basemap = FGrassUVMixerEnable(FGrassBillboardUV(vert_no), wpos, I);
        wpos += grass.position;
        O.ambient_occlusion = I.ambient_occlusion * fAmbientOcclusionFactor.x + fAmbientOcclusionFactor.y;
        GRASS_REFLECTION reflection = FGrassPerVertexShading(wpos + float3(0.0, 0.125, 0.0), grass.normal, ppos, O.ambient_occlusion);
        reflection.diffuse += I.lightmap * fAmbientOcclusionFactor.z + fAmbientOcclusionFactor.w;
        O.position = mul(float4(wpos, 1), fViewProj);
        O.color.xyz = FGrassDiffuse(I.color_blend);
        O.diffuse = reflection.diffuse;
        O.specular = reflection.specular;
        O.reflection.xyz = O.diffuse * O.color.xyz + O.specular;
        O.reflection.w = O.color.w;
        O.world_position = wpos;
        O.world_normal = grass.normal;
        O.world_tangent = grass.tangent;
        O.world_binormal = cross(grass.tangent, grass.normal);
        O.color_tweak = saturate(mark.z);
        O.origin = ppos;
        O.fog = FFogVTFNone(wpos, O.position);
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
    float3 __tc9 : TEXCOORD9;
};
__OUT_GRASS_OUTPUT VS_Grass(GRASS_INPUT I)
{
    GRASS_OUTPUT __o = __impl_VS_Grass(I);
    __OUT_GRASS_OUTPUT __out = (__OUT_GRASS_OUTPUT)0;
    __out.__pos = __o.position;
    __out.__tc0 = float4(__o.color.x, __o.color.y, __o.color.z, __o.color.w);
    __out.__tc1 = float4(__o.uv_basemap.x, __o.uv_basemap.y, __o.world_position.x, __o.world_position.y);
    __out.__tc2 = float4(__o.world_position.z, __o.world_normal.x, __o.world_normal.y, __o.world_normal.z);
    __out.__tc3 = float4(__o.world_tangent.x, __o.world_tangent.y, __o.world_tangent.z, __o.world_binormal.x);
    __out.__tc4 = float4(__o.world_binormal.y, __o.world_binormal.z, __o.origin.x, __o.origin.y);
    __out.__tc5 = float4(__o.reflection.x, __o.reflection.y, __o.reflection.z, __o.reflection.w);
    __out.__tc6 = float4(__o.diffuse.x, __o.diffuse.y, __o.diffuse.z, __o.specular.x);
    __out.__tc7 = float4(__o.specular.y, __o.specular.z, __o.ambient_occlusion, __o.color_tweak);
    __out.__tc8 = float4(__o.fog.addfactor.x, __o.fog.addfactor.y, __o.fog.addfactor.z, __o.fog.mulfactor.x);
    __out.__tc9 = float3(__o.fog.mulfactor.y, __o.fog.mulfactor.z, __o.fog.effect);
    return __out;
}

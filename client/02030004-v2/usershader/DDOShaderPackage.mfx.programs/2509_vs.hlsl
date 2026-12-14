float4 __reserved0 : register(c0);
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
struct FOG_OUT
{
    float3 addfactor;
    float3 mulfactor;
    float effect;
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
float4x4 fViewProj;
float4 CBViewProjection__packed4;
float4 fAmbientOcclusionFactor;
float4 fFadeParams;
float4 CBGrassCommon__packed2;
float4x4 fDynamicEditMapViewProj;
float3 fBillboardDirection;
float4 fBillboard[4];
float2 fBillboardUV[4];
float4 fGrassColor[2];
float4 fQuantScale;
float4 fQuantOffset;
float4x4 fPointViewProj;
sampler2D SSPoint__tDynamicEditMap;
float4 __tDynamicEditMap__invsize;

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

float3 FGrassDiffuse(float color_factor)
{
    return fGrassColor[1] * color_factor + fGrassColor[0];
}

GRASS_OUTPUT __impl_VS_Grass_Deferred(GRASS_INPUT I)
{
    GRASS_OUTPUT O = (GRASS_OUTPUT)0;
    float3 wpos = I.position * fQuantScale + fQuantOffset;
    O.color.w = FGrassFade(wpos);
    float2 mpos = FDynamicEditMapCoordinateEnable(wpos);
    O.color.w = FDynamicEditMapFadeEnable(O.color.w, mpos);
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
        O.position = mul(float4(wpos, 1), fViewProj);
        O.color.xyz = FGrassDiffuse(I.color_blend) * O.ambient_occlusion;
        O.world_position = wpos;
        O.world_normal = grass.normal;
        O.world_tangent = grass.tangent;
        O.world_binormal = cross(grass.tangent, grass.normal);
    }
    return O;
}

struct __OUT_GRASS_OUTPUT
{
    float4 position : POSITION;
    float4 color : TEXCOORD;
    float2 uv_basemap : TEXCOORD1;
    float3 world_position : TEXCOORD2;
    float3 world_normal : TEXCOORD3;
    float3 world_tangent : TEXCOORD4;
    float3 world_binormal : TEXCOORD5;
    float ambient_occlusion : TEXCOORD6;
};
__OUT_GRASS_OUTPUT VS_Grass_Deferred(GRASS_INPUT I)
{
    GRASS_OUTPUT __o = __impl_VS_Grass_Deferred(I);
    __OUT_GRASS_OUTPUT __out = (__OUT_GRASS_OUTPUT)0;
    __out.position = __o.position;
    __out.color = __o.color;
    __out.uv_basemap = __o.uv_basemap;
    __out.world_position = __o.world_position;
    __out.world_normal = __o.world_normal;
    __out.world_tangent = __o.world_tangent;
    __out.world_binormal = __o.world_binormal;
    __out.ambient_occlusion = __o.ambient_occlusion;
    return __out;
}

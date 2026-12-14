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
struct MATERIAL_OUTPUT
{
    float4 position : VPOS;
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
};
struct ShadowReceiveParam
{
    float3 fShadowLightPos;
    float fShadowLightRangeInverse;
    float fShadowDistanceBias;
    float3 fShadowLightDir;
    float4 fShadowRange;
    float4x4 fShadowProjectNear;
    float4x4 fShadowProjectMiddle;
    float4x4 fShadowProjectFar;
    float2 fShadowDistanceAttn;
    float2 fShadowAngularAttn;
    float2 fShadowCubeFaceOffset;
    float2 fShadowCubeFaceScale;
    float4 fShadowMapSize;
    float3x4 fShadowRangeMat;
    float fShadowFaceIncreaseAttn;
    float fShadowFaceDecreaseAttn;
    float fShadowDistanceScaledDepthBias;
    float fShadowVarianceEpsilon;
    float fShadowPmaxPower;
    float fShadowNearPlane;
    float fShadowAttn;
};
struct ShadowReceiveContext
{
    bool4 bShadowSelector;
};
struct SHADOWRECEIVE_OUTPUT
{
    float4 position;
    float3 wposition : TEXCOORD;
    float4 t_near : TEXCOORD1;
    float4 t_middle : TEXCOORD2;
    float4 t_far : TEXCOORD3;
    float2 uv_primary : TEXCOORD4;
    float2 uv_secondary : TEXCOORD5;
    float2 uv_unique : TEXCOORD6;
    float2 uv_extend : TEXCOORD7;
    float4 vcolor : COLOR;
    float3 wnormal : TEXCOORD8;
    float viewz : TEXCOORD9;
};
float4 CBViewProjection__packed4;
float4 CBScreen__packed1;
float4 Globals__packed0;
float fGlobalTransparency;
ShadowReceiveParam sShadowReceiveParam;
sampler2D SSShadowDepth__tShadowMapCombine0;
float4 __tShadowMapCombine0__invsize;
sampler2D SSShadowDepth__tShadowMapCombine1;
float4 __tShadowMapCombine1__invsize;
sampler2D SSShadowDepth__tShadowMapCombine2;
float4 __tShadowMapCombine2__invsize;
sampler2D SSShadowDepth__tShadowMapCombine3;
float4 __tShadowMapCombine3__invsize;
sampler2D SSShadowDepth__tShadowMapCombine;
float4 __tShadowMapCombine__invsize;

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

MATERIAL_CONTEXT createMaterialContext(MATERIAL_OUTPUT I, bool isfrontface = true)
{
    I.wnormal = FFrontFaceNormal(I.wnormal, isfrontface);
    float ln = max(1e-6, sqrt(dot(I.wnormal, I.wnormal)));
    float lt = max(1e-6, sqrt(dot(I.wtangent, I.wtangent)));
    float lb = max(1e-6, sqrt(dot(I.wbinormal, I.wbinormal)));
    MATERIAL_CONTEXT mc = initMaterialContext(I.position, I.wposition, I.wnormal / ln, I.wtangent / lt, I.wbinormal / lb, I.uv_primary, I.uv_secondary, I.uv_unique, I.uv_extend);
    mc.occlusion = I.occlusion;
    mc.vertex_color = I.vcolor.xyz;
    mc.transparency = I.vcolor.w;
    mc.attributes = I.attributes;
    mc = FDefaultTransparency(mc);
    return mc;
}

MATERIAL_CONTEXT FAlbedo(MATERIAL_CONTEXT mc) : Albedo
{
    mc.albedo *= Globals__packed0.yzw;
    return mc;
}

float FTransparency(MATERIAL_CONTEXT mc) : Transparency
{
    return 1;
}

void FDepthTest(float4 svposition)
{
}

void FAlphaTest(inout float alpha)
{
}

void FDissolve(inout float alpha, MATERIAL_CONTEXT mc)
{
}

float4 FColorModifier(MATERIAL_CONTEXT mc, float4 color)
{
    return color;
}

float4 FFinalCombinerNoFog(MATERIAL_CONTEXT mc)
{
    FDepthTest(mc.svposition);
    FAlphaTest(mc.transparency);
    float4 color = float4(mc.albedo * mc.diffuse + mc.specular * mc.fresnel, mc.transparency * fGlobalTransparency * mc.global_transparency);
    FDissolve(color.w, mc);
    color = FColorModifier(mc, color);
    return color;
}

bool FShadowIsOutOfRange(ShadowReceiveParam param, float3 wpos)
{
    return 0;
}

float FShadowLightFace(ShadowReceiveParam param, float3 wpos, float3 wn)
{
    return dot(-param.fShadowLightDir, wn);
}

float FShadowReceiveFaceAttn(ShadowReceiveParam param, float it, float dt)
{
    return it;
}

float sampleDepth(ShadowReceiveContext context, ShadowReceiveParam param, float2 uv, int2 offset = int2(0, 0))
{
    float r = 0.0;
    if (context.bShadowSelector.x)
    {
        r = tex2Dlod(SSShadowDepth__tShadowMapCombine0, float4(uv + offset * __tShadowMapCombine0__invsize.xy, 0, 0)).x;
    }
    else
        if (context.bShadowSelector.y)
        {
            r = tex2Dlod(SSShadowDepth__tShadowMapCombine1, float4(uv + offset * __tShadowMapCombine1__invsize.xy, 0, 0)).x;
        }
        else
            if (context.bShadowSelector.z)
            {
                r = tex2Dlod(SSShadowDepth__tShadowMapCombine2, float4(uv + offset * __tShadowMapCombine2__invsize.xy, 0, 0)).x;
            }
            else
                if (context.bShadowSelector.w)
                {
                    r = tex2Dlod(SSShadowDepth__tShadowMapCombine3, float4(uv + offset * __tShadowMapCombine3__invsize.xy, 0, 0)).x;
                }
                else
                {
                    r = tex2Dlod(SSShadowDepth__tShadowMapCombine, float4(uv + offset * __tShadowMapCombine__invsize.xy, 0, 0)).x;
                }
    return r;
}

float FShadowFilter(ShadowReceiveContext context, ShadowReceiveParam param, float2 uv, float z)
{
    float depth = sampleDepth(context, param, uv);
    return depth < z ? 1 : 0;
}

float FShadowReceive(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float3 t_pos = I.t_near.xyz / I.t_near.w;
    float it = 0;
    if (all(t_pos.xyz > 0) && all(t_pos.xyz < 1))
    {
        it = FShadowFilter(context, param, t_pos.xy, t_pos.z);
    }
    return it;
}

float FShadowReceiveAttn(ShadowReceiveParam param, float3 wpos, float viewz)
{
    return 1.0;
}

float4 __impl_PS_ShadowReceiveTransparent(SHADOWRECEIVE_OUTPUT I, bool isfrontface = true)
{
    MATERIAL_OUTPUT MO = (MATERIAL_OUTPUT)0;
    MO.position = I.position;
    MO.wnormal = I.wnormal;
    MO.wposition = 0;
    MO.wtangent = float3(1, 0, 0);
    MO.wbinormal = float3(0, 0, 1);
    MO.uv_primary = I.uv_primary;
    MO.uv_secondary = I.uv_secondary;
    MO.uv_unique = I.uv_unique;
    MO.uv_extend = I.uv_extend;
    MO.vcolor = I.vcolor;
    MO.occlusion = 0;
    MATERIAL_CONTEXT mc = createMaterialContext(MO, isfrontface);
    ShadowReceiveParam param = sShadowReceiveParam;
    ShadowReceiveContext context = (ShadowReceiveContext)0;
    context.bShadowSelector.xyzw = 0;
    mc = FAlbedo(mc);
    mc.transparency = FTransparency(mc);
    float alpha = FFinalCombinerNoFog(mc).w;
    FAlphaTest(alpha);
    float it;
    if (FShadowIsOutOfRange(param, I.wposition))
    {
        it = 0.0;
    }
    else
    {
        float lface = FShadowLightFace(param, I.wposition, mc.normal);
        if (lface < 0)
        {
            it = FShadowReceiveFaceAttn(param, 0, 0);
        }
        else
        {
            it = FShadowReceiveFaceAttn(param, FShadowReceive(context, param, I), lface);
        }
        it *= FShadowReceiveAttn(param, I.wposition, I.viewz * param.fShadowRange.w);
    }
    return it.xxxx;
}

struct __VPOS_SHADOWRECEIVE_OUTPUT
{
    float2 position : VPOS;
    float3 wposition : TEXCOORD;
    float4 t_near : TEXCOORD1;
    float4 t_middle : TEXCOORD2;
    float4 t_far : TEXCOORD3;
    float2 uv_primary : TEXCOORD4;
    float2 uv_secondary : TEXCOORD5;
    float2 uv_unique : TEXCOORD6;
    float2 uv_extend : TEXCOORD7;
    float4 vcolor : COLOR;
    float3 wnormal : TEXCOORD8;
    float viewz : TEXCOORD9;
};
float4 PS_ShadowReceiveTransparent(__VPOS_SHADOWRECEIVE_OUTPUT __in_I, bool isfrontface : VFACE = true) : COLOR
{
    SHADOWRECEIVE_OUTPUT I = (SHADOWRECEIVE_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.wposition = __in_I.wposition;
    I.t_near = __in_I.t_near;
    I.t_middle = __in_I.t_middle;
    I.t_far = __in_I.t_far;
    I.uv_primary = __in_I.uv_primary;
    I.uv_secondary = __in_I.uv_secondary;
    I.uv_unique = __in_I.uv_unique;
    I.uv_extend = __in_I.uv_extend;
    I.vcolor = __in_I.vcolor;
    I.wnormal = __in_I.wnormal;
    I.viewz = __in_I.viewz;
    return __impl_PS_ShadowReceiveTransparent(I, isfrontface);
}

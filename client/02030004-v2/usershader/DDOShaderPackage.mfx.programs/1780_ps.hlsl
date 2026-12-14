float4 __reserved0 : register(c0);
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
    float4 position : VPOS;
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
float4x4 fProj;
ShadowReceiveParam sShadowReceiveParam;
float4 CBScreen__packed1;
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
sampler2D SSPoint__tDepthMap;

float calcViewDepth(float sz)
{
    return fProj._m32 * (1.0 / (sz + fProj._m22));
}

bool FShadowIsOutOfRange(ShadowReceiveParam param, float3 wpos)
{
    return 0;
}

float FShadowLightFace(ShadowReceiveParam param, float3 wpos, float3 wn)
{
    return dot(-param.fShadowLightDir, wn);
}

float FShadowReceiveFaceAttnDecrease(ShadowReceiveParam param, float it, float dt)
{
    float shade = saturate(dt * param.fShadowFaceDecreaseAttn);
    return min(it, shade);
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

float FShadowReceiveRT(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float4 t_near = mul(float4(I.wposition, 1), param.fShadowProjectNear);
    float3 t_pos = t_near.xyz / t_near.w;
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

float getMaterialShadowRT(float3 wpos, float3 wn, float dist)
{
    SHADOWRECEIVE_OUTPUT S = (SHADOWRECEIVE_OUTPUT)0;
    S.wposition = wpos;
    S.wnormal = wn;
    S.viewz = dist;
    ShadowReceiveParam param = sShadowReceiveParam;
    ShadowReceiveContext context = (ShadowReceiveContext)0;
    context.bShadowSelector.xyzw = 0;
    float it;
    if (FShadowIsOutOfRange(param, wpos))
    {
        it = 0.0;
    }
    else
    {
        float lface = FShadowLightFace(param, wpos, wn);
        if (lface < 0)
        {
            it = FShadowReceiveFaceAttnDecrease(param, 0, 0);
        }
        else
        {
            it = FShadowReceiveFaceAttnDecrease(param, FShadowReceiveRT(context, param, S), lface);
        }
        it *= FShadowReceiveAttn(param, S.wposition, S.viewz * param.fShadowRange.w);
    }
    return it;
}

float4 __impl_PS_ShadowReceiveDeferredRectangle(float4 position, float4 sposition, float3 eye_ray)
{
    float3 svpos = position.xyz;
    float2 suv = svpos.xy * CBScreen__packed1.zw.xy;
    float depth = tex2D(SSPoint__tDepthMap, suv.xy);
    float viewDepth = calcViewDepth(depth);
    float3 wposition = CBViewProjection__packed4.xyz + viewDepth * eye_ray;
    float3 wnormal = 0.0;
    float it = getMaterialShadowRT(wposition, wnormal, viewDepth);
    return it.xxxx;
}

float4 PS_ShadowReceiveDeferredRectangle(float2 __vpos_position : VPOS, float4 sposition : TEXCOORD, float3 eye_ray : TEXCOORD1) : COLOR
{
    float4 position = float4(__vpos_position, 0.0, 1.0);
    return __impl_PS_ShadowReceiveDeferredRectangle(position, sposition, eye_ray);
}

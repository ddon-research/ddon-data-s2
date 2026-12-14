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
struct GRASS_SHADOWRECEIVE_OUTPUT
{
    float4 position : POSITION;
    float3 wposition : TEXCOORD;
    float2 texcoord : TEXCOORD1;
    float4 t_near : TEXCOORD2;
    float4 t_middle : TEXCOORD3;
    float4 t_far : TEXCOORD4;
    float viewz : TEXCOORD5;
    float fade : TEXCOORD6;
};
float4 CBGrassPointShadow__packed0;
float4 fPointMapHalfSize;
float4x4 fPointViewProj;
float4 fQuantScale;
float4 fQuantOffset;
ShadowReceiveParam sShadowReceiveParam;
float4x4 fView;

void FGrassInput(inout GRASS_INPUT I)
{
    I.vert_no *= 15.5;
}

float2 FDynamicEditMapCoordinate(float3 world_position)
{
    return float2(0, 0);
}

float2 FFixedCoordinate(float2 uv)
{
    return floor(fPointMapHalfSize.xy * uv) * fPointMapHalfSize.zw;
}

float4 FDynamicEditMapReject(float4 output_position, float2 uv)
{
    return output_position;
}

GRASS_SHADOWRECEIVE_OUTPUT VS_GrassPointMap(GRASS_INPUT I)
{
    GRASS_SHADOWRECEIVE_OUTPUT O = (GRASS_SHADOWRECEIVE_OUTPUT)0;
    FGrassInput(I);
    int vert_no = I.vert_no;
    float3 wpos = I.position * fQuantScale + fQuantOffset;
    float2 mpos = FDynamicEditMapCoordinate(wpos);
    O.position = mul(float4(wpos, 1), fPointViewProj);
    O.position.xyzw /= O.position.w;
    O.position.xy = FFixedCoordinate(O.position.xy);
    O.wposition = wpos;
    O.texcoord = 0;
    ShadowReceiveParam param = sShadowReceiveParam;
    float3 sloped_pos = wpos - O.position.w * param.fShadowLightDir * (CBGrassPointShadow__packed0.x + param.fShadowDistanceScaledDepthBias);
    O.t_near = mul(float4(sloped_pos, 1), param.fShadowProjectNear);
    O.t_middle = mul(float4(sloped_pos, 1), param.fShadowProjectMiddle);
    O.t_far = mul(float4(sloped_pos, 1), param.fShadowProjectFar);
    O.viewz = -mul(float4(wpos, 1), fView).z;
    O.position = FDynamicEditMapReject(O.position, mpos);
    return O;
}


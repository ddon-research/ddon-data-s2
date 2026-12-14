float4 __reserved0 : register(c0);
struct SKINNING_INPUT
{
    float weights[8];
    float joints[8];
};
struct MATERIAL_INPUT
{
    float3 position : Position;
    float3 normal : Normal;
    float4 tangent : Tangent;
    float2 uv_primary : UV_Primary;
    float2 uv_secondary : UV_Secondary;
    float2 uv_unique : UV_Unique;
    float2 uv_extend : UV_Extend;
    float weights[8] : Weight;
    float joints[8] : Joint;
    float3 vcolor : VertexColor;
    float valpha : VertexAlpha;
    float occlusion : Occlusion;
};
struct __IN_MATERIAL_INPUT
{
    float3 position : POSITION;
    float3 normal : NORMAL;
    float4 tangent : TANGENT;
    float2 uv_primary : TEXCOORD;
    float2 uv_secondary : TEXCOORD1;
    float2 uv_unique : TEXCOORD2;
    float2 uv_extend : TEXCOORD3;
    float4 weights__0 : BLENDWEIGHT;
    float4 weights__1 : BLENDWEIGHT1;
    float4 joints__0 : BLENDINDICES;
    float4 joints__1 : BLENDINDICES1;
    float3 vcolor : COLOR;
    float valpha : COLOR1;
    float occlusion : TEXCOORD4;
};
struct MORPH_INPUT
{
    float3 morphpos0 : TEXCOORD9;
    float3 morphpos1 : TEXCOORD10;
    float3 morphpos2 : TEXCOORD11;
    float3 morphpos3 : TEXCOORD12;
    float3 morphn0 : TEXCOORD13;
    float3 morphn1 : TEXCOORD14;
    float3 morphn2 : TEXCOORD15;
    float3 morphn3 : COLOR2;
};
struct SOFTBODY_INPUT
{
    float2 texcoord0 : COLOR3;
    float2 texcoord1 : COLOR4;
    float2 texcoord2 : COLOR5;
    float3 pos0 : COLOR6;
    float3 pos1 : COLOR7;
    float3 pos2 : COLOR8;
    float4 quat0 : COLOR9;
    float4 quat1 : COLOR10;
    float4 quat2 : COLOR11;
    float3 weight : COLOR12;
    float3 offset : COLOR13;
};
struct LATTICE_DEFORM_INPUT
{
    float2 vtx0 : COLOR14;
    float2 vtx1 : COLOR15;
    float2 vtx2 : POSITION1;
    float2 vtx3 : POSITION2;
    float2 vtx4 : POSITION3;
    float2 vtx5 : POSITION4;
    float2 vtx6 : POSITION5;
    float2 vtx7 : POSITION6;
};
struct SWING_INPUT
{
    float weight : TEXCOORD5;
    float3 origin : TEXCOORD6;
    float weight2 : TEXCOORD7;
    float3 origin2 : TEXCOORD8;
};
struct INSTANCING_INPUT
{
    float3x4 instance_wmat : POSITION7;
    float4 instance_color : POSITION10;
};
struct PROJECTION_INPUT
{
    float2 proj_idx : POSITION11;
};
struct WORLD_COORDINATE_INPUT
{
    float3 position;
    float3 normal;
    float4 tangent;
    float weights[8];
    float joints[8];
    SWING_INPUT SWI;
    MORPH_INPUT MI;
    SOFTBODY_INPUT SI;
    LATTICE_DEFORM_INPUT LDI;
    PROJECTION_INPUT VPI;
    INSTANCING_INPUT ISI;
    int instance_id;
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
struct SHADOWRECEIVE_OUTPUT
{
    float4 position : SV_POSITION;
    float3 wposition : WorldPosition;
    float4 t_near : TexcoordNear;
    float4 t_middle : TexcoordMiddle;
    float4 t_far : TexcoordFar;
    float2 uv_primary : UV_Primary;
    float2 uv_secondary : UV_Secondary;
    float2 uv_unique : UV_Unique;
    float2 uv_extend : UV_Extend;
    float4 vcolor : VertexColor;
    float3 wnormal : WorldNormal;
    float viewz : ViewZ;
};
float4x4 fViewProj;
float4x4 fView;
ShadowReceiveParam sShadowReceiveParam;

void FMorph(inout WORLD_COORDINATE_INPUT WI)
{
}

float3x4 FSkinning(SKINNING_INPUT I)
{
    return float3x4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0);
}

float3x4 FWorldMatrix(WORLD_COORDINATE_INPUT param)
{
    SKINNING_INPUT in_skin = (SKINNING_INPUT)0;
    in_skin.weights = param.weights;
    in_skin.joints = param.joints;
    return FSkinning(in_skin);
}

void FInstancingMultiply(inout float3x4 wmat, INSTANCING_INPUT ISI)
{
}

void FWorldCoordinate(out float3 wpos, out float3 wn, out float3 wt, out float3 wb, WORLD_COORDINATE_INPUT param)
{
    {
        FMorph(param);
        float3x4 wmat = FWorldMatrix(param);
        FInstancingMultiply(wmat, param.ISI);
        wpos = mul(wmat, float4(param.position, 1));
        wn = mul(wmat, float4(param.normal, 0));
        wt = mul(wmat, float4(param.tangent.xyz, 0));
        wb = cross(wt, wn) * param.tangent.w;
    }
}

void FVertexDisplacement(inout float3 wpos, inout float3 wn, float3 wt, inout float3 wb, float2 uv_primary, float2 uv_secondary, float2 uv_unique, float2 uv_extend, float tangent_w, float occlusion)
{
}

float4 FViewProj(float3 wposition, float2 uv_unique = float2(0.0, 0.0))
{
    return mul(float4(wposition, 1), fViewProj);
}

float2 FUVTransformPrimary(float2 uv) : UVTransform
{
    return uv;
}

float2 FUVTransformSecondary(float2 uv) : UVTransform
{
    return uv;
}

float2 FUVTransformUnique(float2 uv) : UVTransform
{
    return uv;
}

float2 FUVTransformExtend(float2 uv) : UVTransform
{
    return uv;
}

float3 FLinearColor(float3 color)
{
    return color;
}

SHADOWRECEIVE_OUTPUT __impl_VS_ShadowReceive(MATERIAL_INPUT I, SWING_INPUT SWI, MORPH_INPUT MI, SOFTBODY_INPUT SI, LATTICE_DEFORM_INPUT LDI, INSTANCING_INPUT ISI, PROJECTION_INPUT VPI, int instance_id = 0)
{
    SHADOWRECEIVE_OUTPUT O = (SHADOWRECEIVE_OUTPUT)0;
    float3 wpos = {0, 0, 0};
    float3 wn = {0, 0, 0};
    float3 wt = {0, 0, 0};
    float3 wb = {0, 0, 0};
    WORLD_COORDINATE_INPUT W = (WORLD_COORDINATE_INPUT)0;
    W.position = I.position;
    W.normal = I.normal;
    W.tangent = I.tangent;
    W.weights = I.weights;
    W.joints = I.joints;
    W.SWI = SWI;
    W.MI = MI;
    W.SI = SI;
    W.LDI = LDI;
    W.ISI = ISI;
    W.VPI = VPI;
    W.instance_id = instance_id;
    FWorldCoordinate(wpos, wn, wt, wb, W);
    FVertexDisplacement(wpos, wn, wt, wb, I.uv_primary, I.uv_secondary, I.uv_unique, I.uv_extend, I.tangent.w, I.occlusion);
    O.position = FViewProj(wpos, I.uv_unique);
    O.wnormal = normalize(wn);
    O.wposition = wpos;
    O.uv_primary = FUVTransformPrimary(I.uv_primary);
    O.uv_secondary = FUVTransformSecondary(I.uv_secondary);
    O.uv_unique = FUVTransformUnique(I.uv_unique);
    O.uv_extend = FUVTransformExtend(I.uv_extend);
    O.vcolor = float4(FLinearColor(I.vcolor), I.valpha);
    ShadowReceiveParam param = sShadowReceiveParam;
    float3 sloped_pos = wpos - O.position.w * param.fShadowLightDir * param.fShadowDistanceScaledDepthBias;
    O.t_near = mul(float4(sloped_pos, 1), param.fShadowProjectNear);
    O.t_middle = mul(float4(sloped_pos, 1), param.fShadowProjectMiddle);
    O.t_far = mul(float4(sloped_pos, 1), param.fShadowProjectFar);
    O.viewz = -mul(float4(wpos, 1), fView).z;
    return O;
}

struct __OUT_SHADOWRECEIVE_OUTPUT
{
    float4 __pos : POSITION;
    float4 __tc0 : TEXCOORD;
    float4 __tc1 : TEXCOORD1;
    float4 __tc2 : TEXCOORD2;
    float4 __tc3 : TEXCOORD3;
    float4 __tc4 : TEXCOORD4;
    float4 __tc5 : TEXCOORD5;
    float4 __tc6 : TEXCOORD6;
    float3 __tc7 : TEXCOORD7;
};
__OUT_SHADOWRECEIVE_OUTPUT VS_ShadowReceive(__IN_MATERIAL_INPUT __in_I, SWING_INPUT SWI, MORPH_INPUT MI, SOFTBODY_INPUT SI, LATTICE_DEFORM_INPUT LDI, INSTANCING_INPUT ISI, PROJECTION_INPUT VPI, int instance_id : POSITION12 = 0)
{
    MATERIAL_INPUT I = (MATERIAL_INPUT)0;
    I.position = __in_I.position;
    I.normal = __in_I.normal;
    I.tangent = __in_I.tangent;
    I.uv_primary = __in_I.uv_primary;
    I.uv_secondary = __in_I.uv_secondary;
    I.uv_unique = __in_I.uv_unique;
    I.uv_extend = __in_I.uv_extend;
    I.weights[0] = __in_I.weights__0.x;
    I.weights[1] = __in_I.weights__0.y;
    I.weights[2] = __in_I.weights__0.z;
    I.weights[3] = __in_I.weights__0.w;
    I.weights[4] = __in_I.weights__1.x;
    I.weights[5] = __in_I.weights__1.y;
    I.weights[6] = __in_I.weights__1.z;
    I.weights[7] = __in_I.weights__1.w;
    I.joints[0] = __in_I.joints__0.x;
    I.joints[1] = __in_I.joints__0.y;
    I.joints[2] = __in_I.joints__0.z;
    I.joints[3] = __in_I.joints__0.w;
    I.joints[4] = __in_I.joints__1.x;
    I.joints[5] = __in_I.joints__1.y;
    I.joints[6] = __in_I.joints__1.z;
    I.joints[7] = __in_I.joints__1.w;
    I.vcolor = __in_I.vcolor;
    I.valpha = __in_I.valpha;
    I.occlusion = __in_I.occlusion;
    SHADOWRECEIVE_OUTPUT __o = __impl_VS_ShadowReceive(I, SWI, MI, SI, LDI, ISI, VPI, instance_id);
    __OUT_SHADOWRECEIVE_OUTPUT __out = (__OUT_SHADOWRECEIVE_OUTPUT)0;
    __out.__pos = __o.position;
    __out.__tc0 = float4(__o.wposition.x, __o.wposition.y, __o.wposition.z, __o.t_near.x);
    __out.__tc1 = float4(__o.t_near.y, __o.t_near.z, __o.t_near.w, __o.t_middle.x);
    __out.__tc2 = float4(__o.t_middle.y, __o.t_middle.z, __o.t_middle.w, __o.t_far.x);
    __out.__tc3 = float4(__o.t_far.y, __o.t_far.z, __o.t_far.w, __o.uv_primary.x);
    __out.__tc4 = float4(__o.uv_primary.y, __o.uv_secondary.x, __o.uv_secondary.y, __o.uv_unique.x);
    __out.__tc5 = float4(__o.uv_unique.y, __o.uv_extend.x, __o.uv_extend.y, __o.vcolor.x);
    __out.__tc6 = float4(__o.vcolor.y, __o.vcolor.z, __o.vcolor.w, __o.wnormal.x);
    __out.__tc7 = float3(__o.wnormal.y, __o.wnormal.z, __o.viewz);
    return __out;
}

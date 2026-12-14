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
struct MATERIAL_VELOCITY_OUTPUT
{
    float4 position : POSITION;
    float4 velocity0 : TEXCOORD;
    float4 velocity1 : TEXCOORD1;
};
float fMaterialVelocityTick;
float4x4 fView;
float4x4 fProj;
float4x4 fViewPF;
float4x4 fProjPF;
float4 CBMotionBlur__packed0;
float4 CBMaterial__packed0;

MATERIAL_VELOCITY_OUTPUT VS_MaterialVelocityEdge(MATERIAL_INPUT I, const uniform bool stretch = false)
{
    MATERIAL_VELOCITY_OUTPUT O = (MATERIAL_VELOCITY_OUTPUT)0;
    SKINNING_INPUT in_skin = (SKINNING_INPUT)0;
    in_skin.weights = I.weights;
    in_skin.joints = I.joints;
    float3 wpos0 = I.position;
    float3 wpos1 = I.tangent;
    float3 normal = I.normal;
    float3 wn = I.normal;
    wpos0 += wn * fMaterialVelocityTick;
    wpos1 += wn * fMaterialVelocityTick;
    float3 vp0 = mul(float4(wpos0, 1.0), fView).xyz;
    float3 vp1 = mul(float4(wpos1, 1.0), fViewPF).xyz;
    float rz = min(-vp0.z * CBMotionBlur__packed0.x - CBMotionBlur__packed0.y, 1.0);
    float3 vn = mul(float4(wn, 0), fView).xyz;
    float4 sp0 = mul(float4(vp0, 1), fProj);
    float4 sp1 = mul(float4(vp1, 1), fProjPF);
    float2 sv0 = sp0.xy / sp0.w;
    float2 sv1 = sp1.xy / sp1.w;
    float rate = min(CBMotionBlur__packed0.z / length(sv0.xy - sv1.xy), 1.0);
    vp1 = lerp(vp0, vp1, rate);
    float3 motionVector = (vp0.xyz - vp1.xyz) * CBMotionBlur__packed0.w * (CBMaterial__packed0.w > 0.999 ? 1.0 : 0.0);
    vp1 = vp0 - motionVector;
    sp1 = mul(float4(vp1, 1), fProjPF);
    if (stretch)
    {
        bool select = dot(motionVector, vn) > 0;
        O.position = select ? sp0 : sp1;
        O.position.z -= 100 / sp0.w;
        O.velocity0 = sp0;
        O.velocity1 = sp1;
        O.velocity0.z = rz;
    }
    else
    {
        O.position = sp0;
        O.position.z -= 100 / sp0.w;
        O.velocity0 = sp0;
        O.velocity1 = sp1;
        O.velocity0.z = rz;
    }
    return O;
}

MATERIAL_VELOCITY_OUTPUT __impl_TMaterialVelocityEdge_NoStretch_VS_MaterialVelocityEdge(MATERIAL_INPUT I)
{
    return VS_MaterialVelocityEdge(I, 0);
}

MATERIAL_VELOCITY_OUTPUT TMaterialVelocityEdge_NoStretch_VS_MaterialVelocityEdge(__IN_MATERIAL_INPUT __in_I)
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
    return __impl_TMaterialVelocityEdge_NoStretch_VS_MaterialVelocityEdge(I);
}

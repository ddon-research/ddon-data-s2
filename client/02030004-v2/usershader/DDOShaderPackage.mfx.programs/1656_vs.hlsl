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
struct MATERIAL_VELOCITY_OUTPUT
{
    float4 position : POSITION;
    float4 velocity0 : TEXCOORD;
    float4 velocity1 : TEXCOORD1;
};
float4x4 fViewProj;
float4x4 fView;
float4x4 fProj;
float4x4 fViewPF;
float4x4 fProjPF;
float4 CBMotionBlur__packed0;
float4 CBMaterial__packed0;

float3x4 FSkinning(SKINNING_INPUT I)
{
    return float3x4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0);
}

float3x4 FSkinningPF(SKINNING_INPUT I)
{
    return float3x4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0);
}

void FMaterialVelocityWPosNml(out float3 wpos0, out float3 wpos1, out float3 wn, MATERIAL_INPUT I, LATTICE_DEFORM_INPUT LDI)
{
    SKINNING_INPUT in_skin = (SKINNING_INPUT)0;
    in_skin.weights = I.weights;
    in_skin.joints = I.joints;
    float3x4 wmat0 = FSkinning(in_skin);
    float3x4 wmat1 = FSkinningPF(in_skin);
    wpos0 = mul(wmat0, float4(I.position, 1));
    wpos1 = mul(wmat1, float4(I.position, 1));
    float3 normal = I.normal;
    wn = mul(wmat0, float4(normal, 0));
}

void FMaterialVlocityInflate(inout float4 sp0, inout float4 sp1, float3 vpn)
{
}

MATERIAL_VELOCITY_OUTPUT __impl_VS_MaterialVelocity2(MATERIAL_INPUT I, SWING_INPUT SWI, MORPH_INPUT MI, SOFTBODY_INPUT SI, LATTICE_DEFORM_INPUT LDI, INSTANCING_INPUT ISI, PROJECTION_INPUT VPI, int instance_id = 0)
{
    MATERIAL_VELOCITY_OUTPUT O = (MATERIAL_VELOCITY_OUTPUT)0;
    float3 wpos0 = {0, 0, 0};
    float3 wpos1 = {0, 0, 0};
    float3 wn = {0, 0, 0};
    FMaterialVelocityWPosNml(wpos0, wpos1, wn, I, LDI);
    float3 vp0 = mul(float4(wpos0, 1.0), fView).xyz;
    float3 vp1 = mul(float4(wpos1, 1.0), fViewPF).xyz;
    float rz = min(-vp0.z * CBMotionBlur__packed0.x - CBMotionBlur__packed0.y, 1.0);
    float3 vn = mul(float4(wn, 0), fView).xyz;
    float3 vpn = mul(float4(wn, 0), fViewProj).xyz;
    float4 sp0 = mul(float4(vp0, 1), fProj);
    float4 sp1 = mul(float4(vp1, 1), fProjPF);
    FMaterialVlocityInflate(sp0, sp1, vpn);
    float2 sv0 = sp0.xy / sp0.w;
    float2 sv1 = sp1.xy / sp1.w;
    float rate = min(CBMotionBlur__packed0.z / length(sv0.xy - sv1.xy), 1.0);
    vp1 = lerp(vp0, vp1, rate);
    float3 motionVector = (vp0.xyz - vp1.xyz) * CBMotionBlur__packed0.w * (CBMaterial__packed0.w > 0.999 ? 1.0 : 0.0);
    vp1 = vp0 - motionVector;
    sp1 = mul(float4(vp1, 1), fProjPF);
    bool select = dot(motionVector, vn) > 0;
    O.position = select ? sp0 : sp1;
    O.position.z -= 100 / sp0.w;
    O.velocity0 = sp0;
    O.velocity1 = sp1;
    O.velocity0.z = rz;
    return O;
}

MATERIAL_VELOCITY_OUTPUT VS_MaterialVelocity2(__IN_MATERIAL_INPUT __in_I, SWING_INPUT SWI, MORPH_INPUT MI, SOFTBODY_INPUT SI, LATTICE_DEFORM_INPUT LDI, INSTANCING_INPUT ISI, PROJECTION_INPUT VPI, int instance_id : POSITION12 = 0)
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
    return __impl_VS_MaterialVelocity2(I, SWI, MI, SI, LDI, ISI, VPI, instance_id);
}

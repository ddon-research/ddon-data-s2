float4 __reserved0 : register(c0);
struct SKINNING_INPUT
{
    float weights[8];
    float joints[8];
};
struct ADHESION_INPUT
{
    float3 position : Position;
    float3 normal : Normal;
    float joints[8] : Joint;
    float weights[8] : Weight;
};
struct __IN_ADHESION_INPUT
{
    float3 position : POSITION;
    float3 normal : NORMAL;
    float4 joints__0 : BLENDINDICES;
    float4 joints__1 : BLENDINDICES1;
    float4 weights__0 : BLENDWEIGHT;
    float4 weights__1 : BLENDWEIGHT1;
};
struct ADHESION_OUTPUT
{
    float4 position : POSITION;
    float3 wposition : TEXCOORD;
    float3 normal : TEXCOORD1;
    float direction : TEXCOORD2;
    float4 texcoord : TEXCOORD3;
};
float4x4 fViewProj;
float4x4 fAdhesionProjection;
float3 fAdhesionDir;

float3x4 FSkinning(SKINNING_INPUT I)
{
    return float3x4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0);
}

float4 FViewProj(float3 wposition, float2 uv_unique = float2(0.0, 0.0))
{
    return mul(float4(wposition, 1), fViewProj);
}

ADHESION_OUTPUT __impl_VS_Adhesion(ADHESION_INPUT I)
{
    ADHESION_OUTPUT O = (ADHESION_OUTPUT)0;
    SKINNING_INPUT in_skin = (SKINNING_INPUT)0;
    in_skin.weights = I.weights;
    in_skin.joints = I.joints;
    float3x4 wmat = FSkinning(in_skin);
    float3 wpos = mul(wmat, float4(I.position, 1));
    float3 normal = I.normal;
    float3 wn = mul(wmat, float4(normal, 0));
    O.position = FViewProj(wpos);
    O.normal = wn;
    O.wposition = wpos;
    O.texcoord = mul(float4(I.position, 1), fAdhesionProjection);
    O.direction = dot(fAdhesionDir, normal);
    return O;
}

ADHESION_OUTPUT VS_Adhesion(__IN_ADHESION_INPUT __in_I)
{
    ADHESION_INPUT I = (ADHESION_INPUT)0;
    I.position = __in_I.position;
    I.normal = __in_I.normal;
    I.joints[0] = __in_I.joints__0.x;
    I.joints[1] = __in_I.joints__0.y;
    I.joints[2] = __in_I.joints__0.z;
    I.joints[3] = __in_I.joints__0.w;
    I.joints[4] = __in_I.joints__1.x;
    I.joints[5] = __in_I.joints__1.y;
    I.joints[6] = __in_I.joints__1.z;
    I.joints[7] = __in_I.joints__1.w;
    I.weights[0] = __in_I.weights__0.x;
    I.weights[1] = __in_I.weights__0.y;
    I.weights[2] = __in_I.weights__0.z;
    I.weights[3] = __in_I.weights__0.w;
    I.weights[4] = __in_I.weights__1.x;
    I.weights[5] = __in_I.weights__1.y;
    I.weights[6] = __in_I.weights__1.z;
    I.weights[7] = __in_I.weights__1.w;
    return __impl_VS_Adhesion(I);
}

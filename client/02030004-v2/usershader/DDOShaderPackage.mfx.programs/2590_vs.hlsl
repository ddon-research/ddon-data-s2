float4 __reserved0 : register(c0);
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
struct TATTOO_OUTPUT
{
    float4 position : POSITION;
    float3 wnormal : TEXCOORD;
    float4 pcoord : TEXCOORD1;
};
float3x4 fWorld;
float4x4 fViewProj;

float2 FTattooUV(MATERIAL_INPUT I)
{
    return I.uv_primary;
}

TATTOO_OUTPUT __impl_VS_Tattoo(MATERIAL_INPUT I)
{
    TATTOO_OUTPUT O = (TATTOO_OUTPUT)0;
    float3 wpos = mul(fWorld, float4(I.position, 1));
    float2 uv = FTattooUV(I);
    O.position = float4(uv.x * 2.0 - 1.0, (1.0 - uv.y) * 2.0 - 1.0, 0, 1);
    O.wnormal = I.normal;
    O.pcoord = mul(float4(wpos, 1), fViewProj);
    return O;
}

TATTOO_OUTPUT VS_Tattoo(__IN_MATERIAL_INPUT __in_I)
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
    return __impl_VS_Tattoo(I);
}

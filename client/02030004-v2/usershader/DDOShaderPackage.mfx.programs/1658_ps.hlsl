float4 __reserved0 : register(c0);
struct MATERIAL_VELOCITY_OUTPUT
{
    float4 position;
    float4 velocity0 : TEXCOORD;
    float4 velocity1 : TEXCOORD1;
};
float4 CBScreen__packed0;

float4 __impl_PS_MaterialVelocity(MATERIAL_VELOCITY_OUTPUT I)
{
    return float4((I.velocity0.xy / I.velocity0.w - I.velocity1.xy / I.velocity1.w) * CBScreen__packed0.zw * 4.0 + 128.0 / 255.0, I.velocity0.z, 1);
}

struct __VPOS_MATERIAL_VELOCITY_OUTPUT
{
    float2 position : VPOS;
    float4 velocity0 : TEXCOORD;
    float4 velocity1 : TEXCOORD1;
};
float4 PS_MaterialVelocity(__VPOS_MATERIAL_VELOCITY_OUTPUT __in_I) : COLOR
{
    MATERIAL_VELOCITY_OUTPUT I = (MATERIAL_VELOCITY_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.velocity0 = __in_I.velocity0;
    I.velocity1 = __in_I.velocity1;
    return __impl_PS_MaterialVelocity(I);
}

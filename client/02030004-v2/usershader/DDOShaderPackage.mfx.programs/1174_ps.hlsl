float4 __reserved0 : register(c0);
struct COLLISION_OUT
{
    float4 position;
    float4 color : COLOR;
};

float4 __impl_FCollisionSimplePS(COLLISION_OUT I)
{
    return I.color;
}

struct __VPOS_COLLISION_OUT
{
    float2 position : VPOS;
    float4 color : COLOR;
};
float4 FCollisionSimplePS(__VPOS_COLLISION_OUT __in_I) : COLOR
{
    COLLISION_OUT I = (COLLISION_OUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.color = __in_I.color;
    return __impl_FCollisionSimplePS(I);
}

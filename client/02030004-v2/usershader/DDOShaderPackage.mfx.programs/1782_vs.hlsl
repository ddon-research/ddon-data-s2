float4 __reserved0 : register(c0);
struct DUAL_PARABOLOID_OUTPUT
{
    float4 svposition : POSITION;
    float3 view : TEXCOORD;
};
float4x4 fView;

DUAL_PARABOLOID_OUTPUT VS_DualParaboloid(float2 position : POSITION, float3 view : TEXCOORD)
{
    DUAL_PARABOLOID_OUTPUT O = (DUAL_PARABOLOID_OUTPUT)0;
    O.svposition = float4(position, 0, 1);
    O.view = mul(float4(view, 0), fView);
    return O;
}


float4 __reserved0 : register(c0);
struct AMBIENT_SHADOW_OUT
{
    float4 position : POSITION;
};
float4x4 fAmbientShadowProj;

AMBIENT_SHADOW_OUT VS_AmbientShadow(float4 position : POSITION)
{
    AMBIENT_SHADOW_OUT O = (AMBIENT_SHADOW_OUT)0;
    O.position = mul(position, fAmbientShadowProj);
    return O;
}


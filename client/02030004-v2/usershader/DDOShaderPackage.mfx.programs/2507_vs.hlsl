float4 __reserved0 : register(c0);
struct DYNAMICEDIT_INPUT
{
    float4 position : POSITION;
};
struct DYNAMICEDIT_OUTPUT
{
    float4 position : POSITION;
    float2 uv : TEXCOORD;
    float power : TEXCOORD1;
};
float4x4 fViewProj;

DYNAMICEDIT_OUTPUT VS_DynamicEdit(DYNAMICEDIT_INPUT I)
{
    DYNAMICEDIT_OUTPUT O = (DYNAMICEDIT_OUTPUT)0;
    int vert_no = floor(I.position.w);
    float power = frac(I.position.w);
    const float2 uv[4] = {float2(0, 1), float2(1, 1), float2(0, 0), float2(1, 0)};
    O.position = mul(float4(I.position.xyz, 1), fViewProj);
    O.uv = uv[vert_no];
    O.power = power;
    return O;
}


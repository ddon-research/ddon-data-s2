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

DYNAMICEDIT_OUTPUT VS_TransitionDynamicEdit(DYNAMICEDIT_INPUT I)
{
    DYNAMICEDIT_OUTPUT O = (DYNAMICEDIT_OUTPUT)0;
    O.position = float4(I.position.xy, 0, 1);
    O.uv = I.position.zw;
    return O;
}


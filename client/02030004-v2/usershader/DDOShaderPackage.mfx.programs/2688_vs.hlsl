float4 __reserved0 : register(c0);
struct TRIANGLE_INPUT
{
    float2 idx0 : TEXCOORD;
    float2 idx1 : TEXCOORD1;
    float2 idx2 : TEXCOORD2;
};
struct TRIANGLE_OUTPUT
{
    float4 position : POSITION;
    float2 idx0 : TEXCOORD;
    float2 idx1 : TEXCOORD1;
    float2 idx2 : TEXCOORD2;
};

float4 FOutputTexcoord(float2 uv)
{
    return float4(uv.x * 2.0 - 1.0, 1.0 - uv.y * 2.0, 0.1, 1);
}

TRIANGLE_OUTPUT FTriangleVertexSelector(TRIANGLE_INPUT I)
{
    TRIANGLE_OUTPUT O = (TRIANGLE_OUTPUT)0;
    O.position = FOutputTexcoord(I.idx0);
    O.idx0 = I.idx0;
    O.idx1 = I.idx1;
    O.idx2 = I.idx2;
    return O;
}

TRIANGLE_OUTPUT VS_ModelNormalize(TRIANGLE_INPUT I)
{
    return FTriangleVertexSelector(I);
}


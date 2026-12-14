float4 __reserved0 : register(c0);
struct SB_INPUT
{
    float2 XY : POSITION;
};
struct SB_OUTPUT
{
    float4 position : POSITION;
    float2 texCoord : TEXCOORD;
};
float4 CBSoftBodyQuad__packed0;

float SbPositionToTexCoordX(float x, float w)
{
    return 0.5 * (1 + x) + CBSoftBodyQuad__packed0.x / w;
}

float SbPositionToTexCoordY(float y, float h)
{
    return 0.5 * (1 - y) + CBSoftBodyQuad__packed0.x / h;
}

float2 SbPositionToTexCoord(float2 XY, float2 WH)
{
    return float2(SbPositionToTexCoordX(XY.x, WH.x), SbPositionToTexCoordY(XY.y, WH.y));
}

SB_OUTPUT SbPassThroughVS(SB_INPUT I)
{
    SB_OUTPUT O = (SB_OUTPUT)0;
    O.position = float4(I.XY, 0, 1);
    O.texCoord = SbPositionToTexCoord(I.XY, float2(CBSoftBodyQuad__packed0.y, CBSoftBodyQuad__packed0.z));
    return O;
}


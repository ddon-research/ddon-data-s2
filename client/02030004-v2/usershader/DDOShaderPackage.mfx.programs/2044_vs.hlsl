float4 __reserved0 : register(c0);
struct RADIAL_BLUR_OUTPUT
{
    float4 position : POSITION;
    float4 texcoord[8] : TEXCOORD;
    float occlusion : TEXCOORD8;
};
float4 CBRadialBlurFilter__packed0;
float4 CBFilter__packed0;

int FSampleCount()
{
    return 0;
}

float FFOcclusionFactor()
{
    return 1.0;
}

float FRadialBlurWidth(float occ)
{
    return CBRadialBlurFilter__packed0.w;
}

float FRadialBlurAlpha(float occ)
{
    return 1;
}

RADIAL_BLUR_OUTPUT VS_RadialBlurFilter(float2 position : POSITION, float2 texcoord : TEXCOORD, float2 maskuv : TEXCOORD1)
{
    RADIAL_BLUR_OUTPUT O = (RADIAL_BLUR_OUTPUT)0;
    O.position = float4(position, 0, 1);
    float n = 1.0 / (float)(FSampleCount() - 1);
    texcoord -= CBRadialBlurFilter__packed0.xy;
    float occ = FFOcclusionFactor();
    float blur = FRadialBlurWidth(occ);
    [unroll] for (int i = 0; i < FSampleCount(); i++)
    {
        float scale = CBRadialBlurFilter__packed0.z + blur * (float)(i * n);
        float2 uv = texcoord * scale + CBRadialBlurFilter__packed0.xy;
        uv = min(max(uv, CBFilter__packed0.xy), CBFilter__packed0.zw);
        O.texcoord[i / 2][0 + i % 2 * 2] = uv.x;
        O.texcoord[i / 2][1 + i % 2 * 2] = uv.y;
    }
    O.texcoord[FSampleCount() / 2][0 + FSampleCount() % 2 * 2] = maskuv.x;
    O.texcoord[FSampleCount() / 2][1 + FSampleCount() % 2 * 2] = maskuv.y;
    O.occlusion = FRadialBlurAlpha(occ);
    return O;
}


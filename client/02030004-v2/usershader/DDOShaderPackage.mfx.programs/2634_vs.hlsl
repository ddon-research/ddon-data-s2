float4 __reserved0 : register(c0);
struct SKY_OUT
{
    float4 position : POSITION;
    float3 dir : TEXCOORD;
    float2 texcoord : TEXCOORD1;
};
float4 CBViewProjection__packed4;
float4x4 fViewProjI;

float3 FSkyCorrectHorizon(out float2 correct_spos, float3 dir, float2 spos)
{
    correct_spos = spos;
    return dir;
}

SKY_OUT VS_Sky(float2 position : POSITION)
{
    SKY_OUT O = (SKY_OUT)0;
    float4 wp = mul(float4(position, 0, 1), fViewProjI);
    wp.xyz /= wp.w;
    float3 dir = normalize(wp.xyz - CBViewProjection__packed4.xyz);
    float2 correct_spos;
    float3 adir = FSkyCorrectHorizon(correct_spos, dir, position);
    O.position = float4(correct_spos, 1, 1);
    O.dir = adir;
    O.texcoord = float2(position.x * 0.5 + 0.5, -position.y * 0.5 + 0.5);
    return O;
}


float4 __reserved0 : register(c0);
struct INF_PARTICLE_VS_INPUT
{
    float4 position : POSITION;
    float4 color : COLOR;
    float2 scale : TEXCOORD;
    float2 life : TEXCOORD1;
    float4 attr0 : TEXCOORD2;
    float2 attr1 : TEXCOORD3;
};

INF_PARTICLE_VS_INPUT VS_InfParticle2(INF_PARTICLE_VS_INPUT I)
{
    return I;
}


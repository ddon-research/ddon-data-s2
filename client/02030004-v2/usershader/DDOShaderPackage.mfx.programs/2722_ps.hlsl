float4 __reserved0 : register(c0);
struct FOG_OUT
{
    float3 addfactor;
    float3 mulfactor;
    float effect;
};
struct INF_PARTICLE_PS_INPUT
{
    float4 position;
    float4 color : COLOR;
    float2 texcoord : TEXCOORD;
    FOG_OUT fog : TEXCOORD1;
};

float4 FInfParticleSample(float2 uv)
{
    return (float4)1.0;
}

float3 FGPUParticleToneMap(float3 color)
{
    return color;
}

float4 FGpuParticleLevelCorrection(float4 color)
{
    return color;
}

float4 FGPUParticleFogPS(float4 color, FOG_OUT fog)
{
    return color;
}

void FAlphaTest(inout float alpha)
{
}

float4 __impl_PS_InfParticle(INF_PARTICLE_PS_INPUT I)
{
    float4 o_color = I.color;
    float4 tex = FInfParticleSample(I.texcoord);
    o_color *= tex;
    o_color.xyz = FGPUParticleToneMap(o_color.xyz);
    o_color = FGpuParticleLevelCorrection(o_color);
    o_color = FGPUParticleFogPS(o_color, I.fog);
    FAlphaTest(o_color.w);
    return o_color;
}

struct __VPOS_INF_PARTICLE_PS_INPUT
{
    float2 position : VPOS;
    float4 color : COLOR;
    float2 texcoord : TEXCOORD;
    FOG_OUT fog : TEXCOORD1;
};
float4 PS_InfParticle(__VPOS_INF_PARTICLE_PS_INPUT __in_I) : COLOR
{
    INF_PARTICLE_PS_INPUT I = (INF_PARTICLE_PS_INPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.color = __in_I.color;
    I.texcoord = __in_I.texcoord;
    I.fog = __in_I.fog;
    return __impl_PS_InfParticle(I);
}

float4 __reserved0 : register(c0);
struct FOG_OUT
{
    float3 addfactor;
    float3 mulfactor;
    float effect;
};
struct GPU_PARTICLE_PS_INPUT
{
    float4 position;
    float4 color : COLOR;
    float2 texcoord : TEXCOORD;
    FOG_OUT fog : TEXCOORD1;
};

float4 FGPUParticleSample(float2 uv)
{
    return float4(0.0, 0.0, 0.0, 0.0);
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

float4 __impl_PS_GpuParticle(GPU_PARTICLE_PS_INPUT I)
{
    float4 o_color = I.color;
    float4 o_tex = FGPUParticleSample(I.texcoord);
    o_color *= o_tex;
    o_color.xyz = FGPUParticleToneMap(o_color.xyz);
    o_color = FGpuParticleLevelCorrection(o_color);
    o_color = FGPUParticleFogPS(o_color, I.fog);
    FAlphaTest(o_color.w);
    return o_color;
}

struct __VPOS_GPU_PARTICLE_PS_INPUT
{
    float2 position : VPOS;
    float4 color : COLOR;
    float2 texcoord : TEXCOORD;
    FOG_OUT fog : TEXCOORD1;
};
float4 PS_GpuParticle(__VPOS_GPU_PARTICLE_PS_INPUT __in_I) : COLOR
{
    GPU_PARTICLE_PS_INPUT I = (GPU_PARTICLE_PS_INPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.color = __in_I.color;
    I.texcoord = __in_I.texcoord;
    I.fog = __in_I.fog;
    return __impl_PS_GpuParticle(I);
}

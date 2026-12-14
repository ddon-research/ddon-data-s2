float4 __reserved0 : register(c0);
struct FOG_OUT
{
    float3 addfactor;
    float3 mulfactor;
    float effect;
};
struct GPU_PARTICLE_VS_INPUT
{
    float3 position : POSITION;
    float4 color : COLOR;
    float scale : TEXCOORD;
    float index : TEXCOORD1;
    float intensity : TEXCOORD2;
    float rotation : TEXCOORD3;
    float2 uv_scale : TEXCOORD4;
    float3 dir : TEXCOORD5;
    float width : TEXCOORD6;
    float2 uv : TEXCOORD7;
    float4 tangent : TANGENT;
};
struct GPU_PARTICLE_PS_INPUT
{
    float4 position : POSITION;
    float4 color : COLOR;
    float2 texcoord : TEXCOORD;
    FOG_OUT fog : TEXCOORD1;
};
float4x4 fViewProj;

float3 FGPUParticleCalcPos(GPU_PARTICLE_VS_INPUT I)
{
    return I.position;
}

float4 FViewProj(float3 wposition, float2 uv_unique = float2(0.0, 0.0))
{
    return mul(float4(wposition, 1), fViewProj);
}

float4 FGPUParticleIntensity(float intensity, float4 col)
{
    return col;
}

float FGPUParticleCalcDepthBlend(float3 pos, float alpha)
{
    return alpha;
}

float FGPUParticleVSAlphaClip(float ww, float aa)
{
    return ww;
}

FOG_OUT FGPUParticleFogVS(inout float4 color, float3 w_pos, float4 sv_pos)
{
    FOG_OUT O = (FOG_OUT)0;
    return O;
}

float2 FGPUParticleCalcTexCoord(GPU_PARTICLE_VS_INPUT I)
{
    return float2(0.0, 0.0);
}

GPU_PARTICLE_PS_INPUT VS_GpuParticle(GPU_PARTICLE_VS_INPUT I)
{
    GPU_PARTICLE_PS_INPUT O = (GPU_PARTICLE_PS_INPUT)0;
    float3 c_pos = FGPUParticleCalcPos(I);
    O.position = FViewProj(c_pos);
    O.color = FGPUParticleIntensity(I.intensity, I.color);
    O.color.w = FGPUParticleCalcDepthBlend(c_pos, O.color.w);
    O.position.w = FGPUParticleVSAlphaClip(O.position.w, O.color.w);
    O.fog = FGPUParticleFogVS(O.color, c_pos, O.position);
    O.texcoord = FGPUParticleCalcTexCoord(I);
    return O;
}


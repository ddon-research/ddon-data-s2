float4 __reserved0 : register(c0);
struct FOG_OUT
{
    float3 addfactor;
    float3 mulfactor;
    float effect;
};
struct INF_PARTICLE_VS_INPUT
{
    float4 position : POSITION;
    float4 color : COLOR;
    float2 scale : TEXCOORD;
    float2 life : TEXCOORD1;
    float4 attr0 : TEXCOORD2;
    float2 attr1 : TEXCOORD3;
};
struct INF_PARTICLE_PS_INPUT
{
    float4 position : POSITION;
    float4 color : COLOR;
    float2 texcoord : TEXCOORD;
    FOG_OUT fog : TEXCOORD1;
};
float4 CBInfParticleContext__packed8;
float4x4 fViewProj;
float4x4 fViewI;
float4 CBInfParticleTexture__packed2;

float calcParticleRatio(float birth, float life_time, float time_shift)
{
    float c_time = fmod(CBInfParticleContext__packed8.y + time_shift, CBInfParticleContext__packed8.x);
    float total_lt = birth + life_time;
    float rem_v = fmod(c_time, total_lt);
    return max(rem_v - birth, 0.0) / life_time;
}

float3 FInfParticleRandomizePos(float3 pos, float birth, float life_time, float time_shift, float sz)
{
    return pos;
}

float4 calcParticleRotation(float4 pos, float rot)
{
    float c_rot = rot / 127.5 - 1.0;
    c_rot *= 3.1415927 * 2.0;
    float sin_rz = sin(c_rot);
    float cos_rz = cos(c_rot);
    float4 posr = pos;
    posr.x = pos.x * cos_rz - pos.y * sin_rz;
    posr.y = pos.x * sin_rz + pos.y * cos_rz;
    return posr;
}

float3 FInfParticlePos(float3 pos, float ratio)
{
    return pos;
}

float4 FInfParticleColor(float4 clr, float ratio)
{
    return clr;
}

float4 calcParticleIntensity(float intensity, float4 col)
{
    float4 ret = col;
    ret.xyz *= intensity / 256.0 * CBInfParticleContext__packed8.z;
    return ret;
}

float4 FViewProj(float3 wposition, float2 uv_unique = float2(0.0, 0.0))
{
    return mul(float4(wposition, 1), fViewProj);
}

float FInfParticleVSAlphaClip(float aa)
{
    return 1.0;
}

FOG_OUT FGPUParticleFogVS(inout float4 color, float3 w_pos, float4 sv_pos)
{
    FOG_OUT O = (FOG_OUT)0;
    return O;
}

int FInfParticleTexturePattern(int ipn, int pat_num)
{
    int pnum = CBInfParticleTexture__packed2.z;
    int pcn = CBInfParticleTexture__packed2.w;
    return pcn % pnum;
}

float2 FInfParticleCalcTexCoord(int ipn, float2 scl)
{
    return (float2)0.0;
}

INF_PARTICLE_PS_INPUT VS_InfParticle(INF_PARTICLE_VS_INPUT I)
{
    INF_PARTICLE_PS_INPUT O = (INF_PARTICLE_PS_INPUT)0;
    int tc;
    float4 color;
    float ratio = calcParticleRatio(I.life[0], I.life[1], I.attr1.x);
    float3 rand_pos = FInfParticleRandomizePos(I.position.xyz, I.life[0], I.life[1], I.attr1.x, I.scale[0]);
    float4 pos = calcParticleRotation(float4(I.scale, 0.0, 0.0), I.attr0.y);
    float3 r_pos = FInfParticlePos(rand_pos, ratio);
    float3 c_pos = mul(pos, fViewI).xyz + r_pos;
    color = FInfParticleColor(I.color, ratio);
    O.color = calcParticleIntensity(I.attr1.y, color);
    O.position = FViewProj(c_pos);
    O.position.w *= step(1e-6, ratio) * FInfParticleVSAlphaClip(color.w);
    O.fog = FGPUParticleFogVS(O.color, r_pos, O.position);
    tc = FInfParticleTexturePattern((int)I.attr0.x, (int)I.attr0.w);
    O.texcoord = FInfParticleCalcTexCoord(tc, I.scale);
    return O;
}


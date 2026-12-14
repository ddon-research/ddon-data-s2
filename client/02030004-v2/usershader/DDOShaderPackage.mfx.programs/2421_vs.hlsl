float4 __reserved0 : register(c0);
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

GPU_PARTICLE_VS_INPUT __impl_VS_GpuParticle2(GPU_PARTICLE_VS_INPUT I)
{
    return I;
}

struct __OUT_GPU_PARTICLE_VS_INPUT
{
    float4 position : POSITION;
    float4 color : COLOR;
    float scale : TEXCOORD;
    float index : TEXCOORD1;
    float intensity : TEXCOORD2;
    float rotation : TEXCOORD3;
    float2 uv_scale : TEXCOORD4;
    float3 dir : TEXCOORD5;
    float width : TEXCOORD6;
    float2 uv : TEXCOORD7;
    float4 tangent : TEXCOORD8;
};
__OUT_GPU_PARTICLE_VS_INPUT VS_GpuParticle2(GPU_PARTICLE_VS_INPUT I)
{
    GPU_PARTICLE_VS_INPUT __o = __impl_VS_GpuParticle2(I);
    __OUT_GPU_PARTICLE_VS_INPUT __out = (__OUT_GPU_PARTICLE_VS_INPUT)0;
    __out.position = float4(__o.position, 1.0);
    __out.color = __o.color;
    __out.scale = __o.scale;
    __out.index = __o.index;
    __out.intensity = __o.intensity;
    __out.rotation = __o.rotation;
    __out.uv_scale = __o.uv_scale;
    __out.dir = __o.dir;
    __out.width = __o.width;
    __out.uv = __o.uv;
    __out.tangent = __o.tangent;
    return __out;
}

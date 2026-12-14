float4 __reserved0 : register(c0);
struct PROCEDURAL_TEXTURE_OUT
{
    float4 position;
    float2 texcoord : TEXCOORD;
};

float FProcedural1E(float2 v)
{
    return 0;
}

float2 FProcedural2E(float2 v)
{
    return 0;
}

float3 FProcedural3E(float2 v)
{
    return 0;
}

float4 FProcedural4E(float2 v)
{
    return 0;
}

float4 __impl_PS_ProceduralTextureSnorm(PROCEDURAL_TEXTURE_OUT I)
{
    float4 O = 0;
    O += float4(FProcedural1E(I.texcoord * 2 - 1), 0, 0, 0);
    O += float4(FProcedural2E(I.texcoord * 2 - 1), 0, 0);
    O += float4(FProcedural3E(I.texcoord * 2 - 1), 0);
    O += (float4)FProcedural4E(I.texcoord * 2 - 1);
    return O;
}

struct __VPOS_PROCEDURAL_TEXTURE_OUT
{
    float2 position : VPOS;
    float2 texcoord : TEXCOORD;
};
float4 PS_ProceduralTextureSnorm(__VPOS_PROCEDURAL_TEXTURE_OUT __in_I) : COLOR
{
    PROCEDURAL_TEXTURE_OUT I = (PROCEDURAL_TEXTURE_OUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.texcoord = __in_I.texcoord;
    return __impl_PS_ProceduralTextureSnorm(I);
}

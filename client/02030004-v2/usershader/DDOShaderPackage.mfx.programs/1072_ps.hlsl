float4 __reserved0 : register(c0);
struct SYSTEM_DEPTHOUT
{
    float4 color : COLOR;
    float depth : DEPTH;
};

SYSTEM_DEPTHOUT __impl_PS_SystemPS3ZcullReload(float4 svposition)
{
    SYSTEM_DEPTHOUT O = (SYSTEM_DEPTHOUT)1.0;
    return O;
}

SYSTEM_DEPTHOUT PS_SystemPS3ZcullReload(float2 __vpos_svposition : VPOS)
{
    float4 svposition = float4(__vpos_svposition, 0.0, 1.0);
    return __impl_PS_SystemPS3ZcullReload(svposition);
}

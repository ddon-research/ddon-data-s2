float4 __reserved0 : register(c0);
struct TANGENT_FILTER_OUT
{
    float4 position;
    float2 texcoord1 : TEXCOORD1;
};
float fTangentVelocityScale;
float4 CBScreen__packed1;
sampler2D SSFilter__tTangentMap;
sampler2D SSFilter__tBaseMap;

float4 __impl_PS_TangentFilter_Blur8(TANGENT_FILTER_OUT I)
{
    float2 texuv = I.texcoord1;
    float4 w_velocity = tex2D(SSFilter__tTangentMap, texuv);
    w_velocity = (w_velocity - 0.5) * 2.0 * fTangentVelocityScale;
    w_velocity.xy /= CBScreen__packed1.xy;
    float4 c0 = tex2D(SSFilter__tBaseMap, texuv);
    float4 c1 = tex2D(SSFilter__tBaseMap, texuv + w_velocity.xy * (1.0 / 7.0));
    float4 c2 = tex2D(SSFilter__tBaseMap, texuv + w_velocity.xy * (2.0 / 7.0));
    float4 c3 = tex2D(SSFilter__tBaseMap, texuv + w_velocity.xy * (3.0 / 7.0));
    float4 c4 = tex2D(SSFilter__tBaseMap, texuv + w_velocity.xy * (4.0 / 7.0));
    float4 c5 = tex2D(SSFilter__tBaseMap, texuv + w_velocity.xy * (5.0 / 7.0));
    float4 c6 = tex2D(SSFilter__tBaseMap, texuv + w_velocity.xy * (6.0 / 7.0));
    float4 c7 = tex2D(SSFilter__tBaseMap, texuv + w_velocity.xy * (7.0 / 7.0));
    float4 cout = (c0 + c1 + c2 + c3 + c4 + c5 + c6 + c7) * 0.125;
    return cout;
}

struct __VPOS_TANGENT_FILTER_OUT
{
    float2 position : VPOS;
    float2 texcoord1 : TEXCOORD1;
};
float4 PS_TangentFilter_Blur8(__VPOS_TANGENT_FILTER_OUT __in_I) : COLOR
{
    TANGENT_FILTER_OUT I = (TANGENT_FILTER_OUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.texcoord1 = __in_I.texcoord1;
    return __impl_PS_TangentFilter_Blur8(I);
}

float4 __reserved0 : register(c0);
struct IA_WATER_VCOLOR
{
    float3 position : POSITION;
    float2 texcoord : TEXCOORD;
    float3 vcolor : COLOR;
    float valpha : COLOR1;
};
struct WATER_OUTPUT
{
    float4 svposition : SV_Position;
    float4 vposition : ViewPosition;
    float3 normal : WorldNormal;
    float3 tangent : WorldTangent;
    float3 binormal : WorldBiNormal;
    float3 wposition : WorldPosition;
    float height : WaveHeight;
    float2 texcoord : TexCoord;
    float3 vcolor : VertexColor;
    float valpha : VertexAlpha;
    float2 unit_texcoord : UnitTexcoord;
    float bubble_mask : BubbleMask;
};
float3x4 fWorld;

float4 FWaterWPosProt(float3 ipos, float3 wpos)
{
    return float4(ipos.xz / 500.0, 0.5, 1.0);
}

WATER_OUTPUT __impl_VS_WaterWPosB(IA_WATER_VCOLOR I)
{
    WATER_OUTPUT O = (WATER_OUTPUT)0;
    O.wposition = mul(fWorld, float4(I.position, 1));
    (O.svposition = O.vposition) = FWaterWPosProt(I.position, O.wposition);
    O.texcoord = I.texcoord;
    return O;
}

struct __OUT_WATER_OUTPUT
{
    float4 svposition : POSITION;
    float4 vposition : TEXCOORD;
    float3 wposition : TEXCOORD1;
    float2 texcoord : TEXCOORD2;
};
__OUT_WATER_OUTPUT VS_WaterWPosB(IA_WATER_VCOLOR I)
{
    WATER_OUTPUT __o = __impl_VS_WaterWPosB(I);
    __OUT_WATER_OUTPUT __out = (__OUT_WATER_OUTPUT)0;
    __out.svposition = __o.svposition;
    __out.vposition = __o.vposition;
    __out.wposition = __o.wposition;
    __out.texcoord = __o.texcoord;
    return __out;
}

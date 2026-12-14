float4 __reserved0 : register(c0);
struct IA_WATER
{
    float3 position : POSITION;
    float2 texcoord : TEXCOORD;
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
float4 fWaterWaveDir0;
float4 fWaterWaveDir1;
float4 fWaterWaveDir2;
float4 fWaterWaveDir3;
float4 fWaterWaveHeight;
float4 fWaterWavePhase;
float4 fWaterWaveScale;
float4 CBWaterWave__packed7;
float3x4 fWorld;
float4x4 fViewProj;

float2 FWaterUnitProt(float3 ipos, float3 wpos)
{
    return ipos.xz * float2(0.001, -0.001) + 0.5;
}

void calcWavePhase(float3 wp, out float4 phase_x, out float4 phase_z)
{
    float4 dot_x;
    float4 dot_z;
    dot_x = fWaterWaveDir0 * wp.x + fWaterWaveDir1 * wp.z;
    dot_z = fWaterWaveDir2 * wp.x + fWaterWaveDir3 * wp.z;
    phase_x = fWaterWavePhase + dot_x * fWaterWaveScale;
    phase_z = fWaterWavePhase + dot_z * fWaterWaveScale;
}

float calcWaveHeight(float4 phase_x, float4 phase_z)
{
    float4 height = sin(phase_x) * sin(phase_z) * fWaterWaveHeight;
    return height.x + height.y + height.z + height.w;
}

void calcWavePlane(float3 wp, float center_h, out float3 n, out float3 t, out float3 b)
{
    float4 phase_x;
    float4 phase_z;
    float3 p0 = wp + float3(CBWaterWave__packed7.xy.x, 0, 0);
    float3 p1 = wp + float3(0, 0, CBWaterWave__packed7.xy.y);
    calcWavePhase(p0, phase_x, phase_z);
    float dx_h = calcWaveHeight(phase_x, phase_z) - center_h;
    calcWavePhase(p1, phase_x, phase_z);
    float dz_h = calcWaveHeight(phase_x, phase_z) - center_h;
    t = float3(CBWaterWave__packed7.xy.x, dx_h, 0);
    b = float3(0, dz_h, CBWaterWave__packed7.xy.y);
    n = cross(b, t);
}

void FWaterTransform(inout float3 wp, out float3 wn, out float3 wt, out float3 wb, float2 unit_texcoord, inout WATER_OUTPUT O)
{
    float4 phase_x;
    float4 phase_z;
    calcWavePhase(wp, phase_x, phase_z);
    float wave_height = calcWaveHeight(phase_x, phase_z);
    calcWavePlane(wp, wave_height, wn, wt, wb);
    wp.y += wave_height;
    O.bubble_mask = 1;
}

WATER_OUTPUT __impl_VS_WaterShadowMap(IA_WATER I)
{
    WATER_OUTPUT O = (WATER_OUTPUT)0;
    float3 wp = mul(fWorld, float4(I.position, 1));
    float3 wn = 0;
    float3 wt = 0;
    float3 wb = 0;
    float2 unit_texcoord = FWaterUnitProt(I.position, wp);
    FWaterTransform(wp, wn, wt, wb, unit_texcoord, O);
    O.svposition = mul(float4(wp, 1), fViewProj);
    O.vposition = O.svposition;
    return O;
}

struct __OUT_WATER_OUTPUT
{
    float4 svposition : POSITION;
    float4 vposition : TEXCOORD;
    float bubble_mask : TEXCOORD1;
};
__OUT_WATER_OUTPUT VS_WaterShadowMap(IA_WATER I)
{
    WATER_OUTPUT __o = __impl_VS_WaterShadowMap(I);
    __OUT_WATER_OUTPUT __out = (__OUT_WATER_OUTPUT)0;
    __out.svposition = __o.svposition;
    __out.vposition = __o.vposition;
    __out.bubble_mask = __o.bubble_mask;
    return __out;
}

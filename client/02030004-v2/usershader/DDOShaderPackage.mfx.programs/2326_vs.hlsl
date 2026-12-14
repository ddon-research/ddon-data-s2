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
bool bWaterNormalFlip;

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

float2 FWaterDetailCoodinate(float3 wp, float2 texcoord)
{
    return (float2)0;
}

WATER_OUTPUT __impl_VS_Water(IA_WATER_VCOLOR I)
{
    WATER_OUTPUT O = (WATER_OUTPUT)0;
    float3 wp = mul(fWorld, float4(I.position, 1));
    float3 wn = 0;
    float3 wt = 0;
    float3 wb = 0;
    O.height = wp.y;
    float2 unit_texcoord = FWaterUnitProt(I.position, wp);
    FWaterTransform(wp, wn, wt, wb, unit_texcoord, O);
    float4 vp = mul(float4(wp, 1), fViewProj);
    O.height = wp.y - O.height;
    O.wposition = wp;
    (O.svposition = O.vposition) = vp;
    if (bWaterNormalFlip)
    {
        wn = -wn;
    }
    O.normal = wn;
    O.tangent = wt;
    O.binormal = wb;
    O.texcoord = FWaterDetailCoodinate(wp, I.texcoord);
    O.vcolor = I.vcolor;
    O.valpha = I.valpha;
    O.unit_texcoord = unit_texcoord;
    return O;
}

struct __OUT_WATER_OUTPUT
{
    float4 __pos : POSITION;
    float4 __tc0 : TEXCOORD;
    float4 __tc1 : TEXCOORD1;
    float4 __tc2 : TEXCOORD2;
    float4 __tc3 : TEXCOORD3;
    float4 __tc4 : TEXCOORD4;
    float4 __tc5 : TEXCOORD5;
    float2 __tc6 : TEXCOORD6;
};
__OUT_WATER_OUTPUT VS_Water(IA_WATER_VCOLOR I)
{
    WATER_OUTPUT __o = __impl_VS_Water(I);
    __OUT_WATER_OUTPUT __out = (__OUT_WATER_OUTPUT)0;
    __out.__pos = __o.svposition;
    __out.__tc0 = float4(__o.vposition.x, __o.vposition.y, __o.vposition.z, __o.vposition.w);
    __out.__tc1 = float4(__o.normal.x, __o.normal.y, __o.normal.z, __o.tangent.x);
    __out.__tc2 = float4(__o.tangent.y, __o.tangent.z, __o.binormal.x, __o.binormal.y);
    __out.__tc3 = float4(__o.binormal.z, __o.wposition.x, __o.wposition.y, __o.wposition.z);
    __out.__tc4 = float4(__o.height, __o.texcoord.x, __o.texcoord.y, __o.vcolor.x);
    __out.__tc5 = float4(__o.vcolor.y, __o.vcolor.z, __o.valpha, __o.unit_texcoord.x);
    __out.__tc6 = float2(__o.unit_texcoord.y, __o.bubble_mask);
    return __out;
}

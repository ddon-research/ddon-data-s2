float4 __reserved0 : register(c0);
struct WATER_OUTPUT
{
    float4 svposition;
    float4 vposition : TEXCOORD;
    float3 normal : TEXCOORD1;
    float3 tangent : TEXCOORD2;
    float3 binormal : TEXCOORD3;
    float3 wposition : TEXCOORD4;
    float height : TEXCOORD5;
    float2 texcoord : TEXCOORD6;
    float3 vcolor : COLOR;
    float valpha : COLOR1;
    float2 unit_texcoord : TEXCOORD7;
    float bubble_mask : TEXCOORD8;
};
struct WATER_POSITION_OUTPUT
{
    float4 color0 : COLOR;
};
float4 fWaterWaveDir0;
float4 fWaterWaveDir1;
float4 fWaterWaveDir2;
float4 fWaterWaveDir3;
float4 fWaterWaveHeight;
float4 fWaterWavePhase;
float4 fWaterWaveScale;
float4 CBWaterWave__packed7;
float4 CBWaterBubble__packed1;
float4 CBWaterBubble__packed4;
sampler2D SSPoint__tWaterSurfaceMap;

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

WATER_POSITION_OUTPUT __impl_PS_WaterWPosB(WATER_OUTPUT I)
{
    float4 col = (float4)1;
    float3 wp = I.wposition;
    float3 wn = 0;
    float3 wt = 0;
    float3 wb = 0;
    float2 dummy = (float2)0;
    FWaterTransform(wp, wn, wt, wb, dummy, I);
    I.height = wp.y - I.wposition.y;
    I.texcoord = FWaterDetailCoodinate(wp, I.texcoord);
    col.xyz = wp;
    col.w = saturate(I.height * CBWaterBubble__packed1.xy.x + CBWaterBubble__packed1.xy.y);
    WATER_POSITION_OUTPUT O = (WATER_POSITION_OUTPUT)0;
    col.w = min(1.0, tex2D(SSPoint__tWaterSurfaceMap, I.vposition.xy * float2(0.5, -0.5) + 0.5).w * CBWaterBubble__packed4.w + col.w);
    O.color0 = col;
    return O;
}

struct __VPOS_WATER_OUTPUT
{
    float2 svposition : VPOS;
    float4 vposition : TEXCOORD;
    float3 normal : TEXCOORD1;
    float3 tangent : TEXCOORD2;
    float3 binormal : TEXCOORD3;
    float3 wposition : TEXCOORD4;
    float height : TEXCOORD5;
    float2 texcoord : TEXCOORD6;
    float3 vcolor : COLOR;
    float valpha : COLOR1;
    float2 unit_texcoord : TEXCOORD7;
    float bubble_mask : TEXCOORD8;
};
WATER_POSITION_OUTPUT PS_WaterWPosB(__VPOS_WATER_OUTPUT __in_I)
{
    WATER_OUTPUT I = (WATER_OUTPUT)0;
    I.svposition = float4(__in_I.svposition, 0.0, 1.0);
    I.vposition = __in_I.vposition;
    I.normal = __in_I.normal;
    I.tangent = __in_I.tangent;
    I.binormal = __in_I.binormal;
    I.wposition = __in_I.wposition;
    I.height = __in_I.height;
    I.texcoord = __in_I.texcoord;
    I.vcolor = __in_I.vcolor;
    I.valpha = __in_I.valpha;
    I.unit_texcoord = __in_I.unit_texcoord;
    I.bubble_mask = __in_I.bubble_mask;
    return __impl_PS_WaterWPosB(I);
}

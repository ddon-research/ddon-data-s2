float4 __reserved0 : register(c0);
struct LIGHTSHAFT_OUTPUT
{
    float4 position;
    float3 wposition : TEXCOORD;
    float4 vposition : TEXCOORD1;
    float3 texcoord : TEXCOORD2;
    float3 plane_dist0 : TEXCOORD3;
    float3 plane_dist1 : TEXCOORD4;
};
float4x4 fLightShaftProj;
float3 fLightShaftPos;
float3 fLightShaftDir;
float4 CBLightShaft__packed6;
float4 fLightShaftColor;
float3 fLightShaftEyeT0;
float3 fLightShaftEyeT1;
float4 CBViewProjection__packed4;
float4x4 fViewProjI;
float4 CBScreen__packed0;
sampler2D SSPoint__tDepthMap;
sampler2D SSLinear__tBaseMap;

float calcLightShaftSearchLength(float3 pt0, float3 pt1)
{
    float3 delta_t0;
    float3 delta_t1;
    delta_t0 = pt0 - fLightShaftEyeT0;
    delta_t1 = pt1 - fLightShaftEyeT1;
    float3 t0 = delta_t0 > 0 ? -pt0 / delta_t0 : 1000000000;
    float3 t1 = delta_t1 > 0 ? -pt1 / delta_t1 : 1000000000;
    t0 = min(t0, t1);
    return min(min(t0.x, t0.y), t0.z);
}

int FSampleCount1()
{
    return 1;
}

float4 __impl_PS_LightShaft(LIGHTSHAFT_OUTPUT I)
{
    float3 eye_vec = I.wposition - CBViewProjection__packed4.xyz;
    float eye_len = length(eye_vec);
    float3 eye_dir = eye_vec / eye_len;
    float dist = dot(fLightShaftDir, I.wposition - fLightShaftPos);
    float t = calcLightShaftSearchLength(I.plane_dist0, I.plane_dist1);
    float len = t * eye_len;
    float3 view = eye_dir * len;
    float3 end_pos = I.wposition + view;
    float3 end_tex = mul(float4(end_pos, 1), fLightShaftProj).xyw;
    float2 vpos = I.vposition.xy / I.vposition.w;
    float scene_depth = tex2D(SSPoint__tDepthMap, (vpos + CBScreen__packed0.xy) * CBScreen__packed0.zw);
    float4 scene_pos = mul(float4(vpos, scene_depth, 1), fViewProjI);
    float vz = dot(eye_dir, I.wposition);
    float scene_vz = dot(eye_dir, scene_pos.xyz / scene_pos.w);
    float dt = 1.0 / (float)FSampleCount1();
    float3 col = 0;
    float3 current_tex = I.texcoord;
    float3 delta_tex = (end_tex - current_tex) * dt;
    float2 current_decay = float2(dist, vz);
    float2 delta_decay = float2(dot(fLightShaftDir, view), dot(eye_dir, view)) * dt;
    current_tex += delta_tex * 0.5;
    current_decay += delta_decay * 0.5;
    float uc = (float)FSampleCount1() / len;
    float2 decay_scale = float2(CBLightShaft__packed6.xy.x, -uc);
    float2 decay_add = float2(CBLightShaft__packed6.xy.y, scene_vz * uc);
    for (int i = 0; i < FSampleCount1(); ++i)
    {
        float2 decay = saturate(current_decay * decay_scale + decay_add);
        float2 tex = current_tex.xy / current_tex.z;
        float3 c = tex2D(SSLinear__tBaseMap, tex).xyz;
        col += c * decay.x * decay.y;
        current_tex += delta_tex;
        current_decay += delta_decay;
    }
    col *= len / CBLightShaft__packed6.z;
    return float4(col * fLightShaftColor.xyz * dt, fLightShaftColor.w);
}

struct __VPOS_LIGHTSHAFT_OUTPUT
{
    float2 position : VPOS;
    float3 wposition : TEXCOORD;
    float4 vposition : TEXCOORD1;
    float3 texcoord : TEXCOORD2;
    float3 plane_dist0 : TEXCOORD3;
    float3 plane_dist1 : TEXCOORD4;
};
float4 PS_LightShaft(__VPOS_LIGHTSHAFT_OUTPUT __in_I) : COLOR
{
    LIGHTSHAFT_OUTPUT I = (LIGHTSHAFT_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.wposition = __in_I.wposition;
    I.vposition = __in_I.vposition;
    I.texcoord = __in_I.texcoord;
    I.plane_dist0 = __in_I.plane_dist0;
    I.plane_dist1 = __in_I.plane_dist1;
    return __impl_PS_LightShaft(I);
}

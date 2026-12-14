float4 __reserved0 : register(c0);
struct MATERIAL_CONTEXT
{
    float4 svposition;
    float3 wposition;
    float3 normal;
    float3 tangent;
    float3 binormal;
    float3 eye_dir;
    float3 reflect_dir;
    float2 uv_primary;
    float2 uv_secondary;
    float2 uv_unique;
    float2 uv_extend;
    float2 uv_screen;
    float2 light_mask;
    float3 vertex_color;
    float3 vertex_normal;
    float transparency;
    float shininess;
    float fresnel;
    float ambient_occlusion;
    float occlusion;
    float3 albedo;
    float3 diffuse;
    float3 specular;
    float3 diffuse2;
    float3 specular2;
    float3 diffuse3;
    float3 tangent_primary;
    float3 tangent_secondary;
    float global_transparency;
    float4 attributes;
};
struct MATERIAL_OUTPUT
{
    float4 position;
    float3 wnormal : TEXCOORD;
    float3 wposition : TEXCOORD1;
    float3 wtangent : TEXCOORD2;
    float3 wbinormal : TEXCOORD3;
    float2 uv_primary : TEXCOORD4;
    float2 uv_secondary : TEXCOORD5;
    float2 uv_unique : TEXCOORD6;
    float2 uv_extend : TEXCOORD7;
    float4 vcolor : COLOR;
    float occlusion : TEXCOORD8;
    float4 attributes : TEXCOORD9;
};
float4 CBViewProjection__packed4;
float4 CBScreen__packed1;
float4 fConstantColor;
sampler2D SSAlbedoMap__tAlbedoMap;

float3 FFrontFaceNormal(float3 normal, bool isfrontface)
{
    if (!isfrontface)
        normal *= -1;
    return normal;
}

MATERIAL_CONTEXT initMaterialContext(float4 svposition, float3 wposition, float3 normal, float3 tangent, float3 binormal, float2 uv_primary, float2 uv_secondary, float2 uv_unique, float2 uv_extend)
{
    MATERIAL_CONTEXT mc = (MATERIAL_CONTEXT)0;
    mc.svposition = svposition;
    mc.wposition = wposition;
    mc.normal = normal;
    mc.vertex_normal = normal;
    mc.tangent = tangent;
    mc.binormal = binormal;
    mc.uv_primary = uv_primary;
    mc.uv_secondary = uv_secondary;
    mc.uv_unique = uv_unique;
    mc.uv_extend = uv_extend;
    mc.eye_dir = normalize(wposition - CBViewProjection__packed4.xyz);
    mc.reflect_dir = reflect(mc.eye_dir, normal);
    mc.albedo = 1;
    mc.shininess = 1;
    mc.transparency = 1;
    mc.ambient_occlusion = 1;
    mc.occlusion = 1;
    mc.fresnel = 1;
    mc.uv_screen = svposition.xy * CBScreen__packed1.zw;
    mc.global_transparency = 1;
    mc.tangent_primary = tangent;
    mc.tangent_secondary = tangent;
    return mc;
}

MATERIAL_CONTEXT FDefaultTransparency(MATERIAL_CONTEXT mc)
{
    return mc;
}

MATERIAL_CONTEXT createMaterialContext(MATERIAL_OUTPUT I, bool isfrontface = true)
{
    I.wnormal = FFrontFaceNormal(I.wnormal, isfrontface);
    float ln = max(1e-6, sqrt(dot(I.wnormal, I.wnormal)));
    float lt = max(1e-6, sqrt(dot(I.wtangent, I.wtangent)));
    float lb = max(1e-6, sqrt(dot(I.wbinormal, I.wbinormal)));
    MATERIAL_CONTEXT mc = initMaterialContext(I.position, I.wposition, I.wnormal / ln, I.wtangent / lt, I.wbinormal / lb, I.uv_primary, I.uv_secondary, I.uv_unique, I.uv_extend);
    mc.occlusion = I.occlusion;
    mc.vertex_color = I.vcolor.xyz;
    mc.transparency = I.vcolor.w;
    mc.attributes = I.attributes;
    mc = FDefaultTransparency(mc);
    return mc;
}

float4 __impl_PS_MaterialConstant(MATERIAL_OUTPUT I, bool isfrontface = true)
{
    MATERIAL_CONTEXT mc = createMaterialContext(I, isfrontface);
    float4 c = tex2D(SSAlbedoMap__tAlbedoMap, mc.uv_primary);
    float3 v = mc.vertex_color * fConstantColor.xyz;
    v.x = v.x <= 0.03928 ? v.x / 12.92 : pow((v.x + 0.055) / 1.055, 2.4);
    v.y = v.y <= 0.03928 ? v.y / 12.92 : pow((v.y + 0.055) / 1.055, 2.4);
    v.z = v.z <= 0.03928 ? v.z / 12.92 : pow((v.z + 0.055) / 1.055, 2.4);
    c.xyz *= v;
    c.w *= mc.transparency * fConstantColor.w;
    return c;
}

struct __VPOS_MATERIAL_OUTPUT
{
    float2 position : VPOS;
    float3 wnormal : TEXCOORD;
    float3 wposition : TEXCOORD1;
    float3 wtangent : TEXCOORD2;
    float3 wbinormal : TEXCOORD3;
    float2 uv_primary : TEXCOORD4;
    float2 uv_secondary : TEXCOORD5;
    float2 uv_unique : TEXCOORD6;
    float2 uv_extend : TEXCOORD7;
    float4 vcolor : COLOR;
    float occlusion : TEXCOORD8;
    float4 attributes : TEXCOORD9;
};
float4 PS_MaterialConstant(__VPOS_MATERIAL_OUTPUT __in_I, bool isfrontface : VFACE = true) : COLOR
{
    MATERIAL_OUTPUT I = (MATERIAL_OUTPUT)0;
    I.position = float4(__in_I.position, 0.0, 1.0);
    I.wnormal = __in_I.wnormal;
    I.wposition = __in_I.wposition;
    I.wtangent = __in_I.wtangent;
    I.wbinormal = __in_I.wbinormal;
    I.uv_primary = __in_I.uv_primary;
    I.uv_secondary = __in_I.uv_secondary;
    I.uv_unique = __in_I.uv_unique;
    I.uv_extend = __in_I.uv_extend;
    I.vcolor = __in_I.vcolor;
    I.occlusion = __in_I.occlusion;
    I.attributes = __in_I.attributes;
    return __impl_PS_MaterialConstant(I, isfrontface);
}

float4 __reserved0 : register(c0);
struct IA_SYSTEM_COPY
{
    float2 position : Position;
    float2 texcoord : Texcoord;
};
struct IA_SYSTEM_CLEAR
{
    float3 position : Position;
    float4 color : Color;
};
struct SYSTEM_OUTPUT
{
    float4 position : POSITION;
    float2 texcoord : TexCoord;
    float4 color : Color;
    float2 texcoord1 : TexCoord1;
    float2 texcoord2 : TexCoord2;
    float2 texcoord3 : TexCoord3;
};
struct SYSTEM_DEPTHOUT
{
    float4 color : COLOR;
    float depth : DEPTH;
};
struct SYSTEM_MRT2
{
    float4 color0 : COLOR;
    float4 color1 : COLOR1;
};
struct SYSTEM_MRT3
{
    float4 color0 : COLOR;
    float4 color1 : COLOR1;
    float4 color2 : COLOR2;
};
struct SYSTEM_MRT4
{
    float4 color0 : COLOR;
    float4 color1 : COLOR1;
    float4 color2 : COLOR2;
    float4 color3 : COLOR3;
};
struct PROCEDURAL_TEXTURE_OUT
{
    float4 position : POSITION;
    float2 texcoord : TexCoord;
};
struct IA_DEVELOP_PRIM2D
{
    float2 position : Position;
    float4 color : Color;
    float2 texcoord : TexCoord;
};
struct IA_DEVELOP_PRIM3D
{
    float3 position : Position;
    float4 color : Color;
    float2 texcoord : TexCoord;
};
struct DEVELOP_OUTPUT
{
    float4 Pos : POSITION;
    float4 Color : Color;
    float2 TexCoord : TexCoord;
};
struct IA_COLLISION_VS_INPUT
{
    float3 position : Position;
    float4 color : Color;
};
struct COLLISION_OUT
{
    float4 position : POSITION;
    float4 color : Color;
};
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
struct IA_FILTER
{
    float2 position : Position;
    float2 texcoord0 : Texcoord;
    float2 texcoord1 : Texcoord1;
    float4 color : Color;
};
struct IA_FILTER0
{
    float2 position : Position;
    float4 color : Color;
};
struct IA_FILTER1
{
    float2 position : Position;
    float2 texcoord0 : Texcoord;
    float4 color : Color;
};
struct IA_FILTER2
{
    float2 position : Position;
    float2 texcoord0 : Texcoord;
};
struct FILTER_OUT
{
    float4 svposition : POSITION;
    float2 texcoord : TexCoord;
    float2 texcoord1 : TexCoord1;
    float2 sposition : ScreenPosition;
    float4 color : Color;
};
struct FILTER_INPUT
{
    float4 svposition : POSITION;
    float2 texcoord : TexCoord;
    float2 texcoord1 : TexCoord1;
    float2 sposition : ScreenPosition;
    float viewdepth : ViewDepth;
    float screendepth : ScreenDepth;
    float4 color : Color;
    float3 wposition : WorldPosition;
    float3 viewdir : ViewDirection;
    float viewdist : ViewDistance;
};
struct FILTER_OUTPUT_16
{
    float4 position : POSITION;
    float4 texcoord0 : TexCoord;
    float4 texcoord1 : TexCoord1;
    float4 texcoord2 : TexCoord2;
    float4 texcoord3 : TexCoord3;
    float4 texcoord4 : TexCoord4;
    float4 texcoord5 : TexCoord5;
    float4 texcoord6 : TexCoord6;
    float4 texcoord7 : TexCoord7;
};
struct FOG_OUT
{
    float3 addfactor;
    float3 mulfactor;
    float effect;
};
struct SKINNING_INPUT
{
    float weights[8];
    float joints[8];
};
struct LIGHT_PARAM
{
    float3 fLightPos;
    float fLightMask0;
    float3 fLightDir;
    float fLightMask1;
    float3 fLightColor;
    float fLightBalance;
    float4 fAttenuation;
    float4 fAttenuation2;
    float3x4 fLightRangeMat;
    float4x4 fLightProjMat;
};
struct LIGHT_OUTPUT
{
    bool diffuse_enable;
    bool specular_enable;
    float3 direction;
    float3 diffuse;
    float3 specular;
    bool diffuse_back_enable;
    float3 diffuse_back;
};
struct DEFERRED_LIGHTING_RESULT
{
    float4 diffuseAndSpecular;
    float3 diffuse;
    float3 specular;
};
struct MATERIAL_INPUT
{
    float3 position : Position;
    float3 normal : Normal;
    float4 tangent : Tangent;
    float2 uv_primary : UV_Primary;
    float2 uv_secondary : UV_Secondary;
    float2 uv_unique : UV_Unique;
    float2 uv_extend : UV_Extend;
    float weights[8] : Weight;
    float joints[8] : Joint;
    float3 vcolor : VertexColor;
    float valpha : VertexAlpha;
    float occlusion : Occlusion;
};
struct MORPH_INPUT
{
    float3 morphpos0 : MorphPosition;
    float3 morphpos1 : MorphPosition1;
    float3 morphpos2 : MorphPosition2;
    float3 morphpos3 : MorphPosition3;
    float3 morphn0 : MorphNormal;
    float3 morphn1 : MorphNormal1;
    float3 morphn2 : MorphNormal2;
    float3 morphn3 : MorphNormal3;
};
struct SOFTBODY_INPUT
{
    float2 texcoord0 : SbTexCoord;
    float2 texcoord1 : SbTexCoord1;
    float2 texcoord2 : SbTexCoord2;
    float3 pos0 : SbPos;
    float3 pos1 : SbPos1;
    float3 pos2 : SbPos2;
    float4 quat0 : SbQuat;
    float4 quat1 : SbQuat1;
    float4 quat2 : SbQuat2;
    float3 weight : SbWeight;
    float3 offset : SbOffset;
};
struct LATTICE_DEFORM_INPUT
{
    float2 vtx0 : LdVtx;
    float2 vtx1 : LdVtx1;
    float2 vtx2 : LdVtx2;
    float2 vtx3 : LdVtx3;
    float2 vtx4 : LdVtx4;
    float2 vtx5 : LdVtx5;
    float2 vtx6 : LdVtx6;
    float2 vtx7 : LdVtx7;
};
struct SWING_INPUT
{
    float weight : SWING_WEIGHT;
    float3 origin : SWING_ORIGIN;
    float weight2 : SWING_WEIGHT2;
    float3 origin2 : SWING_ORIGIN2;
};
struct INSTANCING_INPUT
{
    float3x4 instance_wmat : INSTANCE_MATRIX;
    float4 instance_color : INSTANCE_COLOR;
};
struct PROJECTION_INPUT
{
    float2 proj_idx : PROJECTION_INDEX;
};
struct MATERIAL_OUTPUT
{
    float4 position : POSITION;
    float3 wnormal : WorldNormal;
    float3 wposition : WorldPosition;
    float3 wtangent : WorldTangent;
    float3 wbinormal : WorldBiNormal;
    float2 uv_primary : UV_Primary;
    float2 uv_secondary : UV_Secondary;
    float2 uv_unique : UV_Unique;
    float2 uv_extend : UV_Extend;
    float4 vcolor : VertexColor;
    float occlusion : Occlusion;
    float4 attributes : Attributes;
};
struct MATERIAL_HS_INPUT
{
    float4 position : SVPosition;
    float3 wnormal : WorldNormal;
    float3 wposition : WorldPosition;
    float3 wtangent : WorldTangent;
    float3 wbinormal : WorldBiNormal;
    float2 uv_primary : UV_Primary;
    float2 uv_secondary : UV_Secondary;
    float2 uv_unique : UV_Unique;
    float2 uv_extend : UV_Extend;
    float4 vcolor : VertexColor;
    float occlusion : Occlusion;
};
struct MATERIAL_HS_OUTPUT
{
    float3 wnormal : WorldNormal;
    float3 wposition : WorldPosition;
    float3 wtangent : WorldTangent;
    float3 wbinormal : WorldBiNormal;
    float2 uv_primary : UV_Primary;
    float2 uv_secondary : UV_Secondary;
    float2 uv_unique : UV_Unique;
    float2 uv_extend : UV_Extend;
    float4 vcolor : VertexColor;
    float occlusion : Occlusion;
};
struct MATERIAL_OUTPUT_EX
{
    float4 position : POSITION;
    float3 wnormal : WorldNormal;
    float3 wposition : WorldPosition;
    float3 wtangent : WorldTangent;
    float3 wbinormal : WorldBiNormal;
    float2 uv_primary : UV_Primary;
    float2 uv_secondary : UV_Secondary;
    float2 uv_unique : UV_Unique;
    float2 uv_extend : UV_Extend;
    float4 vcolor : VertexColor;
    float occlusion : Occlusion;
    float3 eye_dir : EyeDir;
    float3 reflect_dir : ReflectDir;
};
struct IA_SWING
{
    float3 origin : SWING_ORIGIN;
    float weight : SWING_WEIGHT;
};
struct IA_SWING2
{
    float3 origin : SWING_ORIGIN2;
    float weight : SWING_WEIGHT2;
};
struct IA_SWING_HIGH_PRECISION
{
    float3 origin : SWING_ORIGIN;
    float weight : SWING_WEIGHT;
};
struct IA_SWING2_HIGH_PRECISION
{
    float3 origin : SWING_ORIGIN2;
    float weight : SWING_WEIGHT2;
};
struct SWING_INFO
{
    float3 wind;
    float3 origin;
};
struct IA_INSTANCING
{
    float3x4 INSTANCE_MATRIX : INSTANCE_MATRIX;
};
struct IA_INSTANCING_COLOR
{
    float3x4 INSTANCE_MATRIX : INSTANCE_MATRIX;
    float4 INSTANCE_COLOR : INSTANCE_COLOR;
};
struct IA_LATTICE_DEFORM
{
    float2 vtx0 : LdVtx;
    float2 vtx1 : LdVtx1;
    float2 vtx2 : LdVtx2;
    float2 vtx3 : LdVtx3;
    float2 vtx4 : LdVtx4;
    float2 vtx5 : LdVtx5;
    float2 vtx6 : LdVtx6;
    float2 vtx7 : LdVtx7;
};
struct IA_TETRA_DEFORM
{
    float2 vtx0 : LdVtx;
    float2 vtx1 : LdVtx1;
    float2 vtx2 : LdVtx2;
    float2 vtx3 : LdVtx3;
};
struct IA_TETRA_DEFORM2
{
    float2 vtx0 : LdVtx;
    float2 vtx1 : LdVtx1;
    float2 vtx2 : LdVtx2;
    float2 vtx3 : LdVtx3;
    float2 vtx4 : LdVtx4;
    float2 vtx5 : LdVtx5;
};
struct WORLD_COORDINATE_INPUT
{
    float3 position;
    float3 normal;
    float4 tangent;
    float weights[8];
    float joints[8];
    SWING_INPUT SWI;
    MORPH_INPUT MI;
    SOFTBODY_INPUT SI;
    LATTICE_DEFORM_INPUT LDI;
    PROJECTION_INPUT VPI;
    INSTANCING_INPUT ISI;
    int instance_id;
};
struct IA_SKIN_BRIDGE_1WT
{
    float3 qposition : Position;
    float joint : Joint;
    float3 normal : Normal;
};
struct IA_SKIN_BRIDGE_2WT
{
    float3 qposition : Position;
    float weights0 : Weight;
    float3 normal : Normal;
    float joints[2] : Joint;
};
struct IA_SKIN_BRIDGE_4WT
{
    float3 qposition : Position;
    float joints[4] : Joint;
    float weights[4] : Weight;
    float3 normal : Normal;
};
struct IA_SKIN_BRIDGE_8WT
{
    float3 qposition : Position;
    float joints[8] : Joint;
    float weights[8] : Weight;
    float3 normal : Normal;
};
struct IA_SKIN_BRIDGE_4WT_4M
{
    float3 qposition : Position;
    float joints[4] : Joint;
    float weights[4] : Weight;
    float3 normal : Normal;
    float3 morphpos0 : MorphPosition;
    float3 morphpos1 : MorphPosition1;
    float3 morphpos2 : MorphPosition2;
    float3 morphpos3 : MorphPosition3;
    float3 morphn0 : MorphNormal;
    float3 morphn1 : MorphNormal1;
    float3 morphn2 : MorphNormal2;
    float3 morphn3 : MorphNormal3;
};
struct IA_SKIN_TB_1WT
{
    float3 qposition : Position;
    float joints : Joint;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float2 texcoord : TexCoord;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmap : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_SKIN_TBN_1WT
{
    float3 qposition : Position;
    float joints : Joint;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float2 texcoord0 : TexCoord;
    float2 texcoord2 : TexCoord2;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmap : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_SKIN_TBC_1WT
{
    float3 qposition : Position;
    float joints : Joint;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float2 texcoord0 : TexCoord;
    float3 vcolor : VertexColor;
    float valpha : VertexAlpha;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmap : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_SKIN_TBNLA_1WT
{
    float3 qposition : Position;
    float joints : Joint;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float2 texcoord0 : TexCoord;
    float2 texcoord2 : TexCoord2;
    float2 texcoord1 : TexCoord1;
    float2 texcoord3 : TexCoord3;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmap : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_SKIN_TB_2WT
{
    float3 qposition : Position;
    float weight : Weight;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float2 texcoord : TexCoord;
    float2 joint : Joint;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmap : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_SKIN_TBN_2WT
{
    float3 qposition : Position;
    float weight : Weight;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float2 texcoord0 : TexCoord;
    float2 joint : Joint;
    float2 texcoord2 : TexCoord2;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmap : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_SKIN_TBC_2WT
{
    float3 qposition : Position;
    float weight : Weight;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float2 texcoord0 : TexCoord;
    float2 joint : Joint;
    float3 vcolor : VertexColor;
    float valpha : VertexAlpha;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmap : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_SKIN_TBNLA_2WT
{
    float3 qposition : Position;
    float weight : Weight;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float2 joint : Joint;
    float2 texcoord0 : TexCoord;
    float2 texcoord1 : TexCoord1;
    float2 texcoord2 : TexCoord2;
    float2 texcoord3 : TexCoord3;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmap : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_SKIN_TB_4WT
{
    float3 qposition : Position;
    float weight0 : Weight;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float joint[4] : Joint;
    float2 texcoord : TexCoord;
    float weights[2] : Weight;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmap : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_SKIN_TBN_4WT
{
    float3 qposition : Position;
    float weight0 : Weight;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float joint[4] : Joint;
    float2 texcoord0 : TexCoord;
    float weights[2] : Weight;
    float2 texcoord2 : TexCoord2;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmap : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_SKIN_TBC_4WT
{
    float3 qposition : Position;
    float weight0 : Weight;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float joint[4] : Joint;
    float2 texcoord0 : TexCoord;
    float weights[2] : Weight;
    float3 vcolor : VertexColor;
    float valpha : VertexAlpha;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmap : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_SKIN_TBNLA_4WT
{
    float3 qposition : Position;
    float weight0 : Weight;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float joint[4] : Joint;
    float2 texcoord0 : TexCoord;
    float weights[2] : Weight;
    float2 texcoord2 : TexCoord2;
    float2 texcoord1 : TexCoord1;
    float2 texcoord3 : TexCoord3;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmap : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_SKIN_TB_8WT
{
    float3 qposition : Position;
    float weight0 : Weight;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float weights[4] : Weight;
    float joints[8] : Joint;
    float2 texcoord : TexCoord;
    float weights2[2] : Weight;
    float4 tangent : Tangent;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmap : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_SKIN_TBN_8WT
{
    float3 qposition : Position;
    float weight0 : Weight;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float weights[4] : Weight;
    float joints[8] : Joint;
    float2 texcoord0 : TexCoord;
    float weights2[2] : Weight;
    float4 tangent : Tangent;
    float2 texcoord2 : TexCoord2;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmap : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_SKIN_TBC_8WT
{
    float3 qposition : Position;
    float weight0 : Weight;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float weights[4] : Weight;
    float joints[8] : Joint;
    float2 texcoord0 : TexCoord;
    float weights2[2] : Weight;
    float4 tangent : Tangent;
    float3 vcolor : VertexColor;
    float valpha : VertexAlpha;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmap : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_SKIN_TBNLA_8WT
{
    float3 qposition : Position;
    float weight0 : Weight;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float weights[4] : Weight;
    float joints[8] : Joint;
    float2 texcoord0 : TexCoord;
    float weights2[2] : Weight;
    float4 tangent : Tangent;
    float2 texcoord2 : TexCoord2;
    float2 texcoord1 : TexCoord1;
    float2 texcoord3 : TexCoord3;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmap : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_NONSKIN_TB
{
    float3 position : Position;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float2 texcoord0 : TexCoord;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmapu : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_NONSKIN_TBC
{
    float3 position : Position;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float2 texcoord0 : TexCoord;
    float3 vcolor : VertexColor;
    float valpha : VertexAlpha;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmapu : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_NONSKIN_TBL
{
    float3 position : Position;
    float3 normal : Normal;
    float valpha : VertexAlpha;
    float4 tangent : Tangent;
    float2 texcoord0 : TexCoord;
    float2 texcoord2 : TexCoord2;
    float occlusion : Occlusion;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmapu : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_NONSKIN_TBL_LA
{
    float3 position : Position;
    float3 normal : Normal;
    float valpha : VertexAlpha;
    float4 tangent : Tangent;
    float2 texcoord0 : TexCoord;
    float2 texcoord2 : TexCoord2;
    float occlusion : Occlusion;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmapu : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_NONSKIN_TBN
{
    float3 position : Position;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float2 texcoord0 : TexCoord;
    float2 texcoord1 : TexCoord1;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmapu : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_NONSKIN_TBA
{
    float3 position : Position;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float2 texcoord0 : TexCoord;
    float2 texcoord3 : TexCoord3;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmapu : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_NONSKIN_TBNL
{
    float3 position : Position;
    float3 normal : Normal;
    float valpha : VertexAlpha;
    float4 tangent : Tangent;
    float2 texcoord0 : TexCoord;
    float2 texcoord1 : TexCoord1;
    float2 texcoord2 : TexCoord2;
    float occlusion : Occlusion;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmapu : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_NONSKIN_TBNL_LA
{
    float3 position : Position;
    float3 normal : Normal;
    float valpha : VertexAlpha;
    float4 tangent : Tangent;
    float2 texcoord0 : TexCoord;
    float2 texcoord1 : TexCoord1;
    float2 texcoord2 : TexCoord2;
    float occlusion : Occlusion;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmapu : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_NONSKIN_TBNC
{
    float3 position : Position;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float2 texcoord0 : TexCoord;
    float2 texcoord1 : TexCoord1;
    float3 vcolor : VertexColor;
    float valpha : VertexAlpha;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmapu : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_NONSKIN_TBNA
{
    float3 position : Position;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float2 texcoord0 : TexCoord;
    float2 texcoord1 : TexCoord1;
    float2 texcoord3 : TexCoord3;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmapu : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_NONSKIN_TBLA
{
    float3 position : Position;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float2 texcoord0 : TexCoord;
    float2 texcoord3 : TexCoord3;
    float2 texcoord2 : TexCoord2;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmapu : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_NONSKIN_TBCA
{
    float3 position : Position;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float2 texcoord0 : TexCoord;
    float2 texcoord3 : TexCoord3;
    float3 vcolor : VertexColor;
    float valpha : VertexAlpha;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmapu : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_NONSKIN_TBNCA
{
    float3 position : Position;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float2 texcoord0 : TexCoord;
    float2 texcoord3 : TexCoord3;
    float3 vcolor : VertexColor;
    float valpha : VertexAlpha;
    float2 texcoord1 : TexCoord1;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmap : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_NONSKIN_TBNLA
{
    float3 position : Position;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float2 texcoord0 : TexCoord;
    float2 texcoord3 : TexCoord3;
    float2 texcoord1 : TexCoord1;
    float2 texcoord2 : TexCoord2;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmap : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_NONSKIN_B
{
    float3 position : Position;
    float3 normal : Normal;
    float2 texcoord0 : TexCoord;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmapu : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_NONSKIN_BC
{
    float3 position : Position;
    float3 normal : Normal;
    float2 texcoord0 : TexCoord;
    float3 vcolor : VertexColor;
    float valpha : VertexAlpha;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmapu : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_NONSKIN_BL
{
    float3 position : Position;
    float3 normal : Normal;
    float2 texcoord0 : TexCoord;
    float2 texcoord2 : TexCoord2;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmapu : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_NONSKIN_BL_LA
{
    float3 position : Position;
    float3 normal : Normal;
    float2 texcoord0 : TexCoord;
    float2 texcoord2 : TexCoord2;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmapu : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_NONSKIN_BA
{
    float3 position : Position;
    float3 normal : Normal;
    float2 texcoord0 : TexCoord;
    float2 texcoord3 : TexCoord3;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmapu : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_NONSKIN_BLA
{
    float3 position : Position;
    float3 normal : Normal;
    float2 texcoord0 : TexCoord;
    float2 texcoord3 : TexCoord3;
    float2 texcoord2 : TexCoord2;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmapu : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_NONSKIN_BCA
{
    float3 position : Position;
    float3 normal : Normal;
    float2 texcoord0 : TexCoord;
    float2 texcoord3 : TexCoord3;
    float3 vcolor : VertexColor;
    float valpha : VertexAlpha;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmapu : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_SKIN_OTB_4WT_4M
{
    float3 qposition : Position;
    float weight0 : Weight;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float joint[4] : Joint;
    float2 texcoord0 : TexCoord;
    float weights[2] : Weight;
    float3 morphpos0 : MorphPosition;
    float3 morphpos1 : MorphPosition1;
    float3 morphpos2 : MorphPosition2;
    float3 morphpos3 : MorphPosition3;
    float3 morphn0 : MorphNormal;
    float3 morphn1 : MorphNormal1;
    float3 morphn2 : MorphNormal2;
    float3 morphn3 : MorphNormal3;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmap : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_NONSKIN_TBN_4M
{
    float3 position : Position;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float2 texcoord0 : TexCoord;
    float2 texcoord1 : TexCoord1;
    float3 morphpos0 : MorphPosition;
    float3 morphpos1 : MorphPosition1;
    float3 morphpos2 : MorphPosition2;
    float3 morphpos3 : MorphPosition3;
    float3 morphn0 : MorphNormal;
    float3 morphn1 : MorphNormal1;
    float3 morphn2 : MorphNormal2;
    float3 morphn3 : MorphNormal3;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmapu : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_SKIN_BRIDGE_1WT_F
{
    float3 qposition : Position;
    float joint : Joint;
    float3 normal : Normal;
};
struct IA_SKIN_BRIDGE_2WT_F
{
    float3 qposition : Position;
    float weights0 : Weight;
    float3 normal : Normal;
    float joints[2] : Joint;
};
struct IA_SKIN_BRIDGE_4WT_F
{
    float3 qposition : Position;
    float joints[4] : Joint;
    float weights[4] : Weight;
    float3 normal : Normal;
};
struct IA_SKIN_BRIDGE_8WT_F
{
    float3 qposition : Position;
    float joints[8] : Joint;
    float weights[8] : Weight;
    float3 normal : Normal;
};
struct IA_SKIN_TB_1WT_F
{
    float3 qposition : Position;
    float joints : Joint;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float2 texcoord : TexCoord;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmap : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_SKIN_TB_2WT_F
{
    float3 qposition : Position;
    float weight : Weight;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float2 texcoord : TexCoord;
    float2 joint : Joint;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmap : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_SKIN_TB_4WT_F
{
    float3 qposition : Position;
    float weight0 : Weight;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float4 tangent : Tangent;
    float joint[4] : Joint;
    float2 texcoord : TexCoord;
    float weights[2] : Weight;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmap : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct IA_SKIN_TB_8WT_F
{
    float3 qposition : Position;
    float weight0 : Weight;
    float3 normal : Normal;
    float occlusion : Occlusion;
    float weights[4] : Weight;
    float joints[8] : Joint;
    float2 texcoord : TexCoord;
    float weights2[2] : Weight;
    float4 tangent : Tangent;
    float2 uv_basemap : UV_Primary;
    float2 uv_normalmap : UV_Secondary;
    float2 uv_lightmap : UV_Unique;
    float2 uv_alphamap : UV_Extend;
};
struct MATERIAL_VELOCITY_OUTPUT
{
    float4 position : POSITION;
    float4 velocity0 : Velocity;
    float4 velocity1 : Velocity1;
};
struct IA_SKIN_VELOCITY_EDGE
{
    float3 qposition : Position;
    float joints : Joint;
    float3 normal : Normal;
    float3 tangent : Tangent;
};
struct OUTLINE_DETECTOR
{
    float idstart;
    float idend;
    float zstart;
    float zinvrange;
};
struct MATERIAL_OUTLINE_OUTPUT
{
    float4 position : POSITION;
    float2 texcoord : TexCoord;
    float4 color : Color;
    float viewdepth : ViewDepth;
};
struct ShadowReceiveParam
{
    float3 fShadowLightPos;
    float fShadowLightRangeInverse;
    float fShadowDistanceBias;
    float3 fShadowLightDir;
    float4 fShadowRange;
    float4x4 fShadowProjectNear;
    float4x4 fShadowProjectMiddle;
    float4x4 fShadowProjectFar;
    float2 fShadowDistanceAttn;
    float2 fShadowAngularAttn;
    float2 fShadowCubeFaceOffset;
    float2 fShadowCubeFaceScale;
    float4 fShadowMapSize;
    float3x4 fShadowRangeMat;
    float fShadowFaceIncreaseAttn;
    float fShadowFaceDecreaseAttn;
    float fShadowDistanceScaledDepthBias;
    float fShadowVarianceEpsilon;
    float fShadowPmaxPower;
    float fShadowNearPlane;
    float fShadowAttn;
};
struct ShadowReceiveContext
{
    bool4 bShadowSelector;
};
struct SHADOWRECEIVE_OUTPUT
{
    float4 position : POSITION;
    float3 wposition : WorldPosition;
    float4 t_near : TexcoordNear;
    float4 t_middle : TexcoordMiddle;
    float4 t_far : TexcoordFar;
    float2 uv_primary : UV_Primary;
    float2 uv_secondary : UV_Secondary;
    float2 uv_unique : UV_Unique;
    float2 uv_extend : UV_Extend;
    float4 vcolor : VertexColor;
    float3 wnormal : WorldNormal;
    float viewz : ViewZ;
};
struct SHADOWRECEIVE_DEFERRED_OUTPUT
{
    float4 position : POSITION;
    float4 sposition : ScreenPosition;
    float3 eye_ray : EyeRay;
};
struct IA_DUAL_PARABOLOID
{
    float2 position : Position;
    float3 view : Direction;
};
struct DUAL_PARABOLOID_OUTPUT
{
    float4 svposition : POSITION;
    float3 view : Direction;
};
struct DEFERRED_LIGHTING_GEOMETRY_PARAMETER
{
    float3 normal;
    float specularPower;
    float lightGroup;
    float HalfLambert;
};
struct DIFERRED_LIGHTING_MRT
{
    float4 color0 : COLOR;
    float4 color1 : COLOR1;
};
struct DEFERRED_LIGHTING_GBUFFER_PASS_VS_OUTPUT
{
    float4 position : POSITION;
    float3 normal : Normal;
    float3 tangent : Tangent;
    float3 binormal : BiNormal;
    float3 wposition : WorldPosition;
    float2 uv_basemap : UV_BaseMap;
    float2 uv_normalmap : UV_NormalMap;
    float2 uv_alphamap : UV_AlphaMap;
    float4 vertex_color : VertexColor;
};
struct IA_DEFERRED_LIGHTING_LIGHT_VOLUME
{
    float3 position : Position;
};
struct DEFERRED_LIGHTING_LIGHT_VOLUME_VS_OUTPUT
{
    float4 position : POSITION;
    float4 sposition : ScreenPosition;
    float3 eye_ray : EyeRay;
};
struct DEFERRED_LIGHTING_LIGHT_VOLUME_MRT_PS_OUTPUT
{
    float4 color0 : COLOR;
    float4 color1 : COLOR1;
};
struct RSM_PARAM
{
    float3 normal;
    float3 wpos;
    float3 flux;
};
struct RSM_OUTPUT
{
    float4 color0 : COLOR;
    float4 color1 : COLOR1;
};
struct ADHESION_INPUT
{
    float3 position : Position;
    float3 normal : Normal;
    float joints[8] : Joint;
    float weights[8] : Weight;
};
struct ADHESION_OUTPUT
{
    float4 position : POSITION;
    float3 wposition : WorldPosition;
    float3 normal : Normal;
    float direction : Direction;
    float4 texcoord : Texcoord;
};
struct ADHESION_OUTPUT_PV
{
    float4 position : POSITION;
    float4 texcoord : Texcoord;
    float3 diffuse : Diffuse;
    float3 specular : Specular;
    FOG_OUT fog : Fog;
};
struct HS_PN_CONSTANT
{
    float fTessFactor[3] : SV_TessFactor;
    float fInsideTessFactor : SV_InsideTessFactor;
    float3 f3B210 : POSITION3;
    float3 f3B120 : POSITION4;
    float3 f3B021 : POSITION5;
    float3 f3B012 : POSITION6;
    float3 f3B102 : POSITION7;
    float3 f3B201 : POSITION8;
    float3 f3B111 : CENTER;
    float3 f3N110 : NORMAL3;
    float3 f3N011 : NORMAL4;
    float3 f3N101 : NORMAL5;
};
struct HS_PH_CONSTANT
{
    float fTessFactor[3] : SV_TessFactor;
    float fInsideTessFactor : SV_InsideTessFactor;
};
struct MATERIAL_PH_OUTPUT
{
    float3 wnormal : WorldNormal;
    float3 wposition : WorldPosition;
    float3 wtangent : WorldTangent;
    float3 wbinormal : WorldBiNormal;
    float2 uv_primary : UV_Primary;
    float2 uv_secondary : UV_Secondary;
    float2 uv_unique : UV_Unique;
    float2 uv_extend : UV_Extend;
    float4 vcolor : VertexColor;
    float occlusion : Occlusion;
    float3 gnormal : GeomNormal;
    float gflags : GeomFlags;
};
struct HS_DM_CONSTANT
{
    float fTessFactor[3] : SV_TessFactor;
    float fInsideTessFactor : SV_InsideTessFactor;
};
struct SHADOWCAST_INPUT
{
    float3 position : Position;
    float joints[8] : Joint;
    float weights[8] : Weight;
    float2 texcoord : UV_Primary;
    float3 morphpos0 : MorphPosition;
    float3 morphpos1 : MorphPosition1;
    float3 morphpos2 : MorphPosition2;
    float3 morphpos3 : MorphPosition3;
    float3 morphn0 : MorphNormal;
    float3 morphn1 : MorphNormal1;
    float3 morphn2 : MorphNormal2;
    float3 morphn3 : MorphNormal3;
};
struct SHADOWCAST_OUTPUT
{
    float4 position : POSITION;
    float3 wposition : WorldPosition;
    float2 uv_primary : UV_Primary;
    float2 uv_secondary : UV_Secondary;
    float2 uv_unique : UV_Unique;
    float2 uv_extend : UV_Extend;
    float4 vcolor : VertexColor;
};
struct IA_PRIMITIVE_CLOUD_BILLBOARD
{
    float3 position : Position;
    float cloud_asp : CldAspectRatio;
    float cloud_alpha : CldAlpha;
    float2 texcoord : TexCoord;
    float cloud_size : CldSize;
    float3 cloud_pos : CldPosition;
    float cloud_scale : CldScale;
};
struct IA_PRIMITIVE_CLOUD
{
    float3 position : Position;
    float3 cloud_pos : CldPosition;
    float cloud_alpha : CldAlpha;
    float2 texcoord : TexCoord;
};
struct IA_PRIMITIVE_SPRITE
{
    float3 position : Position;
    float4 color : VertexColor;
    float2 texcoord : TexCoord;
    float zoffset : ZOffset;
    float intensity : Intensity;
    float spr_scale : SprScale;
    float spr_rot : SprRot;
    float spr_w : SprWidth;
    float spr_h : SprHeight;
    float spr_ratio : SprRatio;
    float spr_volume : SprVolume;
    float prim_rot : PrimRot;
    float prim_vol : PrimVol;
    float prim_prscale : PrimPrScale;
};
struct IA_PRIMITIVE_NT
{
    float3 position : Position;
    float4 color : VertexColor;
    float2 texcoord : TexCoord;
    float zoffset : ZOffset;
    float intensity : Intensity;
    float nt_rot : NTRot;
    float2 nt_size : NTSize;
    float nt_volume : NTVolume;
    float prim_rot : PrimRot;
    float prim_vol : PrimVol;
    float prim_prscale : PrimPrScale;
};
struct IA_PRIMITIVE_POLYLINE
{
    float3 position : Position;
    float4 color : VertexColor;
    float2 texcoord : TexCoord;
    float zoffset : ZOffset;
    float intensity : Intensity;
    float pln_w : PlnWidth;
    float pln_reserved : PlnReserved;
    float3 pln_tangent : PlnTangent;
    float pln_volume : PlnVolume;
    float prim_vol : PrimVol;
    float prim_prscale : PrimPrScale;
};
struct IA_PRIMITIVE_POLYGON
{
    float3 position : Position;
    float4 color : VertexColor;
    float2 texcoord : TexCoord;
    float zoffset : ZOffset;
    float intensity : Intensity;
    float3 ply_normal : PlyNormal;
    float ply_binormal : PlyBinormal;
    float3 ply_tangent : PlyTangent;
    float ply_volume : PlyVolume;
    float prim_vol : PrimVol;
    float prim_prscale : PrimPrScale;
};
struct PRIMITIVE_VS_INPUT
{
    float3 position : Position;
    float4 color : VertexColor;
    float2 tex_coord : TexCoord;
    float zoffset : ZOffset;
    float intensity : Intensity;
    float spr_scale : SprScale;
    float spr_rot : SprRot;
    float spr_w : SprWidth;
    float spr_h : SprHeight;
    float spr_ratio : SprRatio;
    float spr_volume : SprVolume;
    float nt_rot : NTRot;
    float2 nt_size : NTSize;
    float nt_volume : NTVolume;
    float pln_w : PlnWidth;
    float3 pln_tangent : PlnTangent;
    float pln_volume : PlnVolume;
    float3 ply_normal : PlyNormal;
    float ply_binormal : PlyBinormal;
    float3 ply_tangent : PlyTangent;
    float ply_volume : PlyVolume;
    float prim_rot : PrimRot;
    float prim_vol : PrimVol;
    float prim_prscale : PrimPrScale;
    float cloud_aspect : CldAspectRatio;
    float cloud_alpha : CldAlpha;
    float cloud_size : CldSize;
    float cloud_scale : CldScale;
    float3 cloud_pos : CldPosition;
};
struct PRIMITIVE_VS_OUTPUT
{
    float4 position : POSITION;
    float4 color : VertexColor;
    float2 tex_coord : UV_BASEMAP;
    float intensity : Intensity;
    float fresnel : Fresnel;
    float depth_vol : DepthVol;
    float3 tangent : Tangent;
    float3 binormal : Binormal;
    float3 normal : Normal;
    float3 w_pos : WrlPosition;
    float3 s_pos : ScrPosition;
    float parallax_scale : ParaScale;
    float2 ouv : OccUV;
    float2 ouvx : OccUVX;
    float2 ouvy : OccUVY;
    float2 od : OccDist;
    float oz : OccZ;
    float3 cac : CldAmb;
    float3 cdc : CldDir;
    FOG_OUT fog : Fog;
};
struct PRIMITIVE_HS_INPUT
{
    float3 position : Position;
    float4 color : Color;
    float2 tex_coord : TexCoord;
    float3 normal : Normal;
    float3 tangent : Tangent;
    float3 binormal : Binormal;
    float depth_vol : DepthVol;
    float intensity : Intensity;
    float fresnel : Fresnel;
};
struct PRIMITIVE_HS_CONST_DATA
{
    float edges[3] : SV_TessFactor;
    float inside : SV_InsideTessFactor;
    float2 uv_min : UVMin;
    float2 uv_max : UVMax;
    float2 uv_center : UVCenter;
    float2 uv_invdiff : UVInvDiff;
};
struct PRIMITIVE_HS_CONTROL_POINT
{
    float3 position : Position;
    float4 color : Color;
    float2 tex_coord : TexCoord;
    float3 normal : Normal;
    float3 tangent : Tangent;
    float3 binormal : Binormal;
    float depth_vol : DepthVol;
    float intensity : Intensity;
    float fresnel : Fresnel;
};
struct PRIMITIVE_DS_OUTPUT
{
    float4 position : POSITION;
    float3 w_pos : WorldPosition;
    float4 color : Color;
    float2 tex_coord : TexCoord;
    float3 normal : Normal;
    float3 tangent : Tangent;
    float3 binormal : Binormal;
    float3 s_pos : ScrPosition;
    float depth_vol : DepthVol;
    float intensity : Intensity;
    float fresnel : Fresnel;
    FOG_OUT fog : Fog;
};
struct PRIMITIVE_DC_OUTPUT
{
    float4 color : COLOR;
};
struct RADIAL_BLUR_OUTPUT
{
    float4 position : POSITION;
    float4 texcoord[8] : TexCoord;
    float occlusion : OCCLUSION;
};
struct TVNOISE_FILTER_OUTPUT
{
    float4 position : POSITION;
    float2 texcoord0 : PositionNoise;
    float2 texcoord1 : ColorNoise;
};
struct VARIANCE_FILTER_OUTPUT
{
    float4 svposition : POSITION;
    float2 texcoord : TexCoord;
};
struct CUBEMAP_VARIANCE_FILTER_OUTPUT
{
    float4 svposition : POSITION;
    float3 dir0 : Direction;
    float3 dir1 : Direction1;
};
struct BLOOM_FILTER_OUTPUT
{
    float4 position : POSITION;
    float4 texcoord0 : TexCoord;
    float4 texcoord1 : TexCoord1;
    float4 texcoord2 : TexCoord2;
    float4 texcoord3 : TexCoord3;
    float4 texcoord4 : TexCoord4;
    float4 texcoord5 : TexCoord5;
    float4 texcoord6 : TexCoord6;
    float4 texcoord7 : TexCoord7;
};
struct IMAGE_PLANE_FILTER_OUT
{
    float4 svposition : POSITION;
    float2 texcoord1 : TexCoord1;
    float2 texcoord2 : TexCoord2;
    float3 texcoord3 : TexCoord3;
};
struct IA_CUBEMAP_FILTER
{
    float2 position : Position;
    float3 view : View;
};
struct CUBEMAP_FILTER_OUTPUT
{
    float4 position : POSITION;
    float3 view : TexCoord;
};
struct IA_GSDOFFILTER
{
    uint col : SV_VertexID;
    uint row : SV_InstanceID;
};
struct VS_DOF_INPUT
{
    uint co : SV_VertexID;
    uint ro : SV_InstanceID;
};
struct GS_DOF_INPUT
{
    float4 position : POSITION;
    float4 position2 : TexCoord;
    float4 position3 : TexCoord1;
    float4 color : Color;
    uint btri : TexCoord2;
};
struct PS_DOF_INPUT
{
    float4 position : POSITION;
    float4 color : Color;
    float2 texuv : TexCoord;
};
struct GS_DOF_OUTPUT
{
    float4 position : POSITION;
    float4 color : Color;
    float2 texuv : TexCoord;
    uint VPIndex : SV_ViewportArrayIndex;
};
struct IA_BOKEH
{
    float4 qposition : POSITION;
};
struct TANGENT_FILTER_OUT
{
    float4 position : POSITION;
    float2 texcoord1 : TexCoord1;
};
struct PRIM_FOG_OUT
{
    float4 color;
    FOG_OUT fog;
};
struct PRIM_EYE_OUT
{
    float3 e_vector;
    float3 direction;
    float distance;
};
struct PRIM_NTB_OUT
{
    float3 normal;
    float3 tangent;
    float3 binormal;
};
struct IA_WATER
{
    float3 position : Position;
    float2 texcoord : TexCoord;
};
struct IA_WATER_VCOLOR
{
    float3 position : Position;
    float2 texcoord : TexCoord;
    float3 vcolor : VertexColor;
    float valpha : VertexAlpha;
};
struct IA_WATER_RIPPLE
{
    float3 position : Position;
    float height : Height;
    float2 texcoord : TexCoord;
};
struct WATER_OUTPUT
{
    float4 svposition : POSITION;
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
struct WATER_RIPPLE_OUTPUT
{
    float4 svposition : POSITION;
    float2 texcoord : Texcoord;
    float height : Height;
};
struct WATER_POSITION_OUTPUT
{
    float4 color0 : COLOR;
};
struct IA_GUI
{
    float3 Position : Position;
    float4 Color : Color;
    float2 TexCoord : Texcoord;
};
struct VS_OUT_GUI
{
    float4 Position : POSITION;
    float2 TexCoord0 : TexCoord;
    float2 TexCoord1 : TexCoord1;
    float4 Color0 : Color;
};
struct IA_TEXTURE_BLEND
{
    float2 position : Position;
    float2 texcoord : Texcoord;
    float3 view : Direction;
};
struct TEXTURE_BLEND_OUTPUT
{
    float4 svposition : POSITION;
    float2 texcoord : Texcoord;
    float3 view : Direction;
};
struct IA_GPU_PARTICLE
{
    float3 position : Position;
    float4 color : VertexColor;
    float scale : Scale;
    float index : Index;
    float intensity : Intensity;
    float rotation : Rotation;
    float2 uv_scale : TexCoordScl;
};
struct IA_GPU_LINE_PARTICLE
{
    float3 position : Position;
    float4 color : VertexColor;
    float3 dir : Direction;
    float scale : Scale;
    float intensity : Intensity;
};
struct IA_GPU_POLYLINE_PARTICLE
{
    float3 position : Position;
    float4 color : VertexColor;
    float intensity : Intensity;
    float width : Width;
    float2 uv : TexCoord;
    float4 tangent : Tangent;
    float scale : Scale;
};
struct GPU_PARTICLE_VS_INPUT
{
    float3 position : Position;
    float4 color : VertexColor;
    float scale : Scale;
    float index : Index;
    float intensity : Intensity;
    float rotation : Rotation;
    float2 uv_scale : TexCoordScl;
    float3 dir : Direction;
    float width : Width;
    float2 uv : TexCoord;
    float4 tangent : Tangent;
};
struct GPU_PARTICLE_PS_INPUT
{
    float4 position : POSITION;
    float4 color : VertexColor;
    float2 texcoord : UV_BASEMAP;
    FOG_OUT fog : Fog;
};
struct IA_LIGHTSHAFT_INPUT
{
    float3 position : Position;
};
struct LIGHTSHAFT_OUTPUT
{
    float4 position : POSITION;
    float3 wposition : WorldPosition;
    float4 vposition : ViewPosition;
    float3 texcoord : Texcoord;
    float3 plane_dist0 : PlaneDistance;
    float3 plane_dist1 : PlaneDistance1;
};
struct IA_GRASS
{
    float3 qposition : POSITION;
    float color_blend : COLOR_BLEND;
    float2 cos_sin : COS_SIN;
    float lightmap : LIGHTMAP;
    float vert_no : VERTEX_NO;
    float2 width_height : WIDTH_HEIGHT;
    float power : GRASS_POWER;
    float ambient_occlusion : AMBOCC;
};
struct IA_GRASS_HICOMP
{
    float3 qposition : POSITION;
    float vertex_no : VERTEX_NO;
    float angle : ANGLE;
    float lightmap : LIGHTMAP;
    float color_blend : COLOR_BLEND;
    float ambient_occlusion : AMBOCC;
};
struct IA_GRASS_HICOMP2
{
    float3 qposition : POSITION;
    float vertex_no_color_blend : VNO_CB;
    float angle : ANGLE;
    float lightmap : LIGHTMAP;
    float scaling : SCALING;
    float ambient_occlusion : AMBOCC;
};
struct IA_GRASS_LOWEST
{
    float vert_no : VERTEX_NO;
};
struct IA_GRASS_POINT
{
    float4 vert : POSITION;
};
struct GRASS_INPUT
{
    float3 position : POSITION;
    float color_blend : COLOR_BLEND;
    float lightmap : LIGHTMAP;
    float2 cos_sin : COS_SIN;
    float vert_no : VERTEX_NO;
    float vno_cb : VNO_CB;
    float2 width_height : WIDTH_HEIGHT;
    float power : GRASS_POWER;
    float ambient_occlusion : AMBOCC;
    float angle : ANGLE;
    float scaling : SCALING;
    float color_tweak : COLOR_TWEAK;
};
struct GRASS_OUTPUT
{
    float4 position : POSITION;
    float4 color : GRASS_COLOR;
    float2 uv_basemap : UV_BASEMAP;
    float3 world_position : WORLD_POSITION;
    float3 world_normal : WORLD_NORMAL;
    float3 world_tangent : WORLD_TANGENT;
    float3 world_binormal : WORLD_BINORMAL;
    float2 origin : GRASS_ORIGIN;
    float4 reflection : REFLECTION;
    float3 diffuse : DIFFUSE;
    float3 specular : SPECULAR;
    float ambient_occlusion : AMBIENT_OCCLUSION;
    float color_tweak : COLOR_TWEAK;
    FOG_OUT fog : FOG;
};
struct GRASS_SHADOWRECEIVE_OUTPUT
{
    float4 position : POSITION;
    float3 wposition : WorldPosition;
    float2 texcoord : Texcoord;
    float4 t_near : TexcoordNear;
    float4 t_middle : TexcoordMiddle;
    float4 t_far : TexcoordFar;
    float viewz : ViewZ;
    float fade : FADE;
};
struct DYNAMICEDIT_INPUT
{
    float4 position : POSITION;
};
struct DYNAMICEDIT_OUTPUT
{
    float4 position : POSITION;
    float2 uv : ALPHA_MASK;
    float power : POWER;
};
struct GRASS_INFOMATION
{
    float3 position;
    float3 normal;
    float3 tangent;
    float weight;
};
struct GRASS_REFLECTION
{
    float3 diffuse;
    float3 specular;
    float2 lightmask;
};
struct DEFERRED_MATERIAL_PS_OUTPUT
{
    float4 color0 : COLOR;
    float4 color1 : COLOR1;
};
struct IA_GRASS_SPU_INPUT
{
    float4 position : POSITION;
    float4 color : GRASS_COLOR;
    float2 uv_basemap : UV_BASEMAP;
    float3 world_position : WORLD_POSITION;
    float3 world_normal : WORLD_NORMAL;
    float3 world_tangent : WORLD_TANGENT;
    float3 diffuse : DIFFUSE;
    float3 specular : SPECULAR;
    float ambient_occlusion : AMBIENT_OCCLUSION;
};
struct IA_GRASS_OUTSOURCING
{
    float3 position : OS_POSITION;
};
struct IA_GRASS_OUTSOURCING_F32
{
    float3 position : OS_POSITION;
};
struct GRASS_SPU_INPUT
{
    float4 position : POSITION;
    float4 color : GRASS_COLOR;
    float3 world_position : WORLD_POSITION;
    float3 world_normal : WORLD_NORMAL;
    float3 world_tangent : WORLD_TANGENT;
    float2 uv_basemap : UV_BASEMAP;
    float3 diffuse : DIFFUSE;
    float3 specular : SPECULAR;
    float ambient_occlusion : AMBIENT_OCCLUSION;
};
struct GRASS_OUTSOURCING_INPUT
{
    float3 os_position : OS_POSITION;
};
struct IA_MIRAGEFILTER
{
    float3 position : Position;
    float2 texcoord0 : Texcoord;
};
struct MIRAGE_FILTER_VS_INPUT
{
    float3 position : Position;
    float2 texcoord0 : TexCoord;
    float2 decompress : Decompress;
};
struct MIRAGE_FILTER_PS_INPUT
{
    float4 svposition : POSITION;
    float3 position : VtxPosition;
    float3 w_pos : WrlPosition;
    float2 texcoord : TexCoord;
};
struct MIRAGE_HEAT_VS_INPUT
{
    float3 position : Position;
};
struct MIRAGE_HEAT_PS_INPUT
{
    float4 svposition : POSITION;
};
struct IA_SIMWATER_FOR_VIEW_VS_INPUT
{
    float4 position : Position;
    float4 color : Color;
    float2 texcoord2 : Texcoord;
};
struct SIMWATER_FOR_VIEW_VS_OUTPUT
{
    float4 position : POSITION;
    float4 color : VertexColor;
    float2 texcoord2 : Texcoord;
};
struct SIMWATER_FOR_VIEW_PS_INPUT
{
    float4 svposition : POSITION;
    float4 color : VertexColor;
    float2 texcoord2 : UV_BASEMAP;
};
struct IA_SOFTBODY_QUAD
{
    float2 vert : POSITION;
};
struct IA_SOFTBODY_VERTEX
{
    float2 texCoord0 : SbTexCoord;
};
struct IA_SOFTBODY_DECOUPLE
{
    float2 texCoord0 : SbTexCoord;
    float2 texCoord1 : SbTexCoord1;
    float2 texCoord2 : SbTexCoord2;
    float3 weight : SbWeight;
    float3 offset : SbOffset;
};
struct IA_SOFTBODY_VERTEX_NOVTF
{
    float3 pos0 : SbPos;
    float4 quat0 : SbQuat;
};
struct IA_SOFTBODY_VERTEX_PS3
{
    float4 quat0 : SbQuat;
    float4 quat1 : SbQuat1;
};
struct IA_SOFTBODY_DECOUPLE_NOVTF
{
    float3 pos0 : SbPos;
    float3 pos1 : SbPos1;
    float3 pos2 : SbPos2;
    float4 quat0 : SbQuat;
    float4 quat1 : SbQuat1;
    float4 quat2 : SbQuat2;
    float3 weight : SbWeight;
    float3 offset : SbOffset;
};
struct SB_IC_OUTPUT
{
    float4 position : POSITION;
    float3 normal : Normal;
    float depth : Depth;
};
struct SB_INPUT
{
    float2 XY : POSITION;
};
struct SB_OUTPUT
{
    float4 position : POSITION;
    float2 texCoord : TEXCOORD;
};
struct SB_OUTPUT2
{
    float4 position : POSITION;
    float4 diff : DIFF;
};
struct SB_PSMRTOUT
{
    float4 Color0 : COLOR;
    float4 Color1 : COLOR1;
};
struct SB_PSMRTOUT2
{
    float4 Color0 : COLOR;
    float4 Color1 : COLOR1;
    float4 Color2 : COLOR2;
    float4 Color3 : COLOR3;
};
struct SB_PSMRTOUT3
{
    float4 Color0 : COLOR;
    float4 Color1 : COLOR1;
    float4 Color2 : COLOR2;
};
struct TATTOO_OUTPUT
{
    float4 position : POSITION;
    float3 wnormal : WorldNormal;
    float4 pcoord : ProjectionCoord;
};
struct IA_TATTOO_BLEND2D
{
    float2 position : Position;
    float2 texcoord : Texcoord;
    float3 view : Direction;
};
struct TATTOO_BLEND2D_OUTPUT
{
    float4 svposition : POSITION;
    float2 texcoord : Texcoord;
    float3 view : Direction;
};
struct IA_BUILDER
{
    float3 position : Position;
    float4 color : VertexColor;
    float2 texcoord : TexCoord;
    float2 reserved : Reserved;
};
struct BUILDER_VS_INPUT
{
    float3 position : Position;
    float4 color : VertexColor;
    float2 texcoord : TexCoord;
    float2 reserved : Reserved;
};
struct BUILDER_PS_INPUT
{
    float4 position : POSITION;
    float4 color : VertexColor;
    float2 texcoord : UV_BASEMAP;
};
struct IA_SKY
{
    float2 position : Position;
};
struct IA_ASTRAL_BODY
{
    float3 position : Position;
    float2 texcoord : TexCoord;
};
struct SKY_MAP_VS_OUT
{
    float4 position : POSITION;
    float3 wposition : WorldPosition;
    float2 sposition : ScreenPosition;
};
struct SKY_OUT
{
    float4 position : POSITION;
    float3 dir : Dir;
    float2 texcoord : Texcoord;
};
struct ASTRAL_BODY_VS_OUT
{
    float4 position : POSITION;
    float2 texcoord : TexCoord;
    float3 dir : Direction;
    float4 sposition : ScreenPosition;
};
struct IA_SKY_STAR
{
    float3 position : Position;
    float3 color : Color;
    float2 offset : Offset;
};
struct SKY_STAR_OUT
{
    float4 position : POSITION;
    float4 color : Color;
    float2 texcoord : TexCoord;
};
struct SKY_STARRY_SKY_OUT
{
    float4 position : POSITION;
    float sposition : ScreenPosition;
};
struct IA_AMBIENT_SHADOW
{
    float4 position : Position;
};
struct AMBIENT_SHADOW_OUT
{
    float4 position : POSITION;
};
struct OCCLUSION_QUERY_VS_OUTPUT
{
    float4 position : POSITION;
};
struct MRTOutput
{
    float4 Target0 : COLOR;
    float4 Target1 : COLOR1;
};
struct MRTOutput3T
{
    float4 Target0 : COLOR;
    float4 Target1 : COLOR1;
    float4 Target2 : COLOR2;
};
struct IA_VERTEX_INDEX_F32
{
    float2 proj_idx : PROJECTION_INDEX;
};
struct IA_VERTEX_INDEX_F16
{
    float2 proj_idx : PROJECTION_INDEX;
};
struct TRIANGLE_INPUT
{
    float2 idx0 : TRIANGLE_INDEX;
    float2 idx1 : TRIANGLE_INDEX1;
    float2 idx2 : TRIANGLE_INDEX2;
};
struct TRIANGLE_OUTPUT
{
    float4 position : POSITION;
    float2 idx0 : TRIANGLE_INDEX;
    float2 idx1 : TRIANGLE_INDEX1;
    float2 idx2 : TRIANGLE_INDEX2;
};
struct IA_TRIANGLE_INDEX_F32
{
    float2 idx0 : TRIANGLE_INDEX;
    float2 idx1 : TRIANGLE_INDEX1;
    float2 idx2 : TRIANGLE_INDEX2;
};
struct IA_TRIANGLE_INDEX_F16
{
    float2 idx0 : TRIANGLE_INDEX;
    float2 idx1 : TRIANGLE_INDEX1;
    float2 idx2 : TRIANGLE_INDEX2;
};
struct MIRROR_OUTPUT
{
    float4 position : POSITION;
    float4 projection : PROJECTION;
    float2 texcoord : TEXCOORD;
    float3 normal : NORMAL;
};
struct MIRROR_FILTER
{
    float4 reflection_color;
    float2 reflection_uv;
    float2 texcoord;
    float3 normal;
};
struct IA_INF_PARTICLE
{
    float4 position : Position;
    float4 color : VertexColor;
    float2 scale : Scale;
    float2 life : Life;
    float4 attr0 : Attribute;
    float2 attr1 : Attribute1;
};
struct INF_PARTICLE_VS_INPUT
{
    float4 position : Position;
    float4 color : VertexColor;
    float2 scale : Scale;
    float2 life : Life;
    float4 attr0 : Attribute;
    float2 attr1 : Attribute1;
};
struct INF_PARTICLE_PS_INPUT
{
    float4 position : POSITION;
    float4 color : VertexColor;
    float2 texcoord : TexCoord;
    FOG_OUT fog : Fog;
};
struct DD_MATERIAL_OUTPUT
{
    float4 position : POSITION;
    float3 wnormal : WorldNormal;
    float3 wposition : WorldPosition;
    float3 wtangent : WorldTangent;
    float3 wbinormal : WorldBiNormal;
    float2 uv_primary : UV_Primary;
    float2 uv_secondary : UV_Secondary;
    float2 uv_unique : UV_Unique;
    float2 uv_extend : UV_Extend;
    float4 vcolor : VertexColor;
    float occlusion : Occlusion;
    float4 attributes : Attributes;
    float3 lposition : LocalPosition;
};
struct IA_BROWSER_FONT
{
    float3 Position : Position;
    float4 Color : Color;
    float2 TexCoord : Texcoord;
};
struct BROWSER_FONT_OUTPUT
{
    float4 position : POSITION;
    float3 texcoord : TexCoord;
    float4 color : Color;
};
float4x4 fViewProj;
float4 CBViewProjection__packed4;
float4 fAmbientOcclusionFactor;
float4 fFadeParams;
float4 CBGrassCommon__packed2;
float4 fMarkNum;
float4 fMarkParams[8];
float4 fMark[8];
float4 fMark2[8];
float4 fGlobalWind[8];
float4 fGlobalWindParam;
float fWindDisable;
LIGHT_PARAM sLightParam0;
LIGHT_PARAM sLightParam1;
LIGHT_PARAM sLightParam2;
LIGHT_PARAM sLightParam3;
LIGHT_PARAM sLightParam4;
LIGHT_PARAM sLightParam5;
LIGHT_PARAM sLightParam6;
LIGHT_PARAM sLightParam7;
float4 fSHCoef[7];
float4 CBGrassMaterial__packed0;
float4 fGrassColor[2];
float4 fQuantScale;
float4 fQuantOffset;
float4x4 fPointViewProj;
sampler2D SSWrapLinear__tSpotLightTexture0;
samplerCUBE SSLinear__tPointLightTexture0;
sampler2D SSWrapLinear__tSpotLightTexture1;
samplerCUBE SSLinear__tPointLightTexture1;
sampler2D SSWrapLinear__tSpotLightTexture2;
samplerCUBE SSLinear__tPointLightTexture2;
sampler2D SSWrapLinear__tSpotLightTexture3;
samplerCUBE SSLinear__tPointLightTexture3;
sampler2D SSWrapLinear__tSpotLightTexture4;
samplerCUBE SSLinear__tPointLightTexture4;
sampler2D SSWrapLinear__tSpotLightTexture5;
samplerCUBE SSLinear__tPointLightTexture5;
sampler2D SSWrapLinear__tSpotLightTexture6;
samplerCUBE SSLinear__tPointLightTexture6;
sampler2D SSWrapLinear__tSpotLightTexture7;
samplerCUBE SSLinear__tPointLightTexture7;

float FGrassFade(float3 world_position)
{
    float camera_distance = length(world_position - CBViewProjection__packed4.xyz);
    float fade = saturate(fFadeParams.x + camera_distance * fFadeParams.y);
    if (CBGrassCommon__packed2.x > camera_distance)
        fade = -1;
    return fade;
}

float2 FDynamicEditMapCoordinate(float3 world_position)
{
    return float2(0, 0);
}

float FDynamicEditMapFade(float fade, float2 uv)
{
    return fade;
}

float3 FMarkPoint(float3 world_position, int no)
{
    float att = distance(world_position, fMark[no].xyz) / fMark[no].w;
    return saturate(float3(pow(att, fMarkParams[no].x), pow(att, fMarkParams[no].y), pow(att, fMarkParams[no].z)));
}

float3 FMarkLoopPoint(float3 world_position)
{
    float3 fade = 1;
    int i;
    for (i = fMarkNum.x; i < fMarkNum.y; i++)
    {
        fade *= FMarkPoint(world_position, i);
    }
    return fade;
}

float3 FMarkLine(float3 world_position, int no)
{
    float3 bottom = fMark[no].xyz;
    float3 axis = fMark2[no].xyz;
    float3 on_pos = world_position - bottom;
    float axis_len_sq = dot(axis, axis);
    float axis_t = saturate(dot(axis, on_pos) / axis_len_sq);
    float3 nerset_pos = axis * axis_t + bottom;
    float R = fMark2[no].w * axis_t + fMark[no].w;
    float att = distance(nerset_pos, world_position) / R;
    return saturate(float3(pow(att, fMarkParams[no].x), att * fMarkParams[no].y, att * fMarkParams[no].z));
}

float3 FMarkLoopLine(float3 world_position)
{
    float3 fade = 1;
    int i;
    for (i = fMarkNum.y; i < fMarkNum.z; i++)
    {
        fade *= FMarkLine(world_position, i);
    }
    return fade;
}

float3 FMark(float3 world_position)
{
    float3 param = (float3)1.0;
    param *= FMarkLoopPoint(world_position);
    param *= FMarkLoopLine(world_position);
    return param;
}

void FGrassInput(inout GRASS_INPUT I)
{
    I.vert_no *= 15.5;
}

float4 FGrassPosition(int vert_no)
{
    return 0;
}

float3 FGrassNormal(int vert_no)
{
    return float3(0, 1, 0);
}

float3 FGrassTangent(int vert_no)
{
    return float3(1, 0, 0);
}

float2 FGrassCosSin(float2 cos_sin, float theta)
{
    return normalize(cos_sin);
}

float3 FDynamicEditMapLying(float3 shape, float2 uv)
{
    return shape;
}

float3 FGrassXZRotate(float3 pt, float2 cos_sin)
{
    return pt;
}

float2 FWindSinCosCurve(float angle)
{
    float2 curve;
    sincos(angle, curve.x, curve.y);
    return curve;
}

float3 FDirectionalWind(float3 pos, float3 dir, float amp, float freq, float phase)
{
    float3 wind = 0;
    if (amp > 0)
    {
        float len = dot(pos, dir);
        float angle = len * freq + phase;
        float2 power = FWindSinCosCurve(angle);
        wind = (dir * 0.65 + power.xyx * 0.45) * amp;
    }
    return wind;
}

float3 FGrassGlobalWind(float3 quant_position, float3 world_position)
{
    float u = quant_position.x * 0.5 + 0.5;
    float v = quant_position.z * 0.5 + 0.5;
    float3 wind1 = lerp(lerp(fGlobalWind[0], fGlobalWind[1], u), lerp(fGlobalWind[2], fGlobalWind[3], u), v);
    float3 wind2 = lerp(lerp(fGlobalWind[4], fGlobalWind[5], u), lerp(fGlobalWind[6], fGlobalWind[7], u), v);
    return lerp(FDirectionalWind(world_position, normalize(wind1), min(fGlobalWindParam.x, length(wind1)), fGlobalWindParam.y, fGlobalWindParam.z), FDirectionalWind(world_position, normalize(wind2), min(fGlobalWindParam.x, length(wind2)), fGlobalWindParam.y, fGlobalWindParam.z), fGlobalWindParam.w);
}

float3 FLocalWindLoopSlot0(float3 world_position)
{
    return 0;
}

float3 FLocalWindLoopSlot1(float3 world_position)
{
    return 0;
}

float3 FLocalWindLoopSlot2(float3 world_position)
{
    return 0;
}

float3 FLocalWind(float3 world_position)
{
    float3 ret = (float3)0;
    ret += FLocalWindLoopSlot0(world_position);
    ret += FLocalWindLoopSlot1(world_position);
    ret += FLocalWindLoopSlot2(world_position);
    return ret * fWindDisable;
}

float3 FGrassConstraint(float3 movement)
{
    return movement;
}

float3 FDynamicEditMapScaling(float3 shape, float3 scale, float2 uv)
{
    return shape * scale;
}

float4 FQuaternionRotationArc(float3 norm_from, float3 norm_to)
{
    float4 quat = float4(0.0, 0.0, 0.0, 1.0);
    float d = dot(norm_from, norm_to);
    {
        float rhs = rsqrt(2.0 + d * 2.0);
        float3 c = cross(norm_to, norm_from);
        quat.xyz = c * rhs;
        quat.w = 0.5 / rhs;
    }
    return quat;
}

GRASS_INFOMATION FGrassInfoWithNormal(int no, float3 wpos, float2 mpos, GRASS_INPUT I)
{
    GRASS_INFOMATION info;
    float4 pw = FGrassPosition(no);
    info.position = pw.xyz;
    info.weight = pw.w;
    info.normal = FGrassNormal(no);
    info.tangent = FGrassTangent(no);
    float2 cos_sin = FGrassCosSin(I.cos_sin, I.angle);
    info.position = FDynamicEditMapLying(info.position, mpos);
    info.position = FGrassXZRotate(info.position, cos_sin);
    info.normal = FGrassXZRotate(info.normal, cos_sin);
    float3 from = normalize(info.position);
    float len = length(info.position);
    float3 movement = 0;
    movement = FGrassGlobalWind(I.position, wpos);
    movement += FLocalWind(wpos);
    info.position.xz += FGrassConstraint(movement).xz * info.weight;
    float3 to = normalize(info.position);
    info.position = len * to;
    info.position = FDynamicEditMapScaling(info.position, I.width_height.xyx, mpos);
    {
        float4 q = FQuaternionRotationArc(from, to);
        float3x3 m = float3x3(1.0 - 2.0 * (q.y * q.y + q.z * q.z), 2.0 * (q.x * q.y - q.w * q.z), 2.0 * (q.x * q.z + q.w * q.y), 2.0 * (q.x * q.y + q.w * q.z), 1.0 - 2.0 * (q.x * q.x + q.z * q.z), 2.0 * (q.y * q.z - q.w * q.x), 2.0 * (q.x * q.z - q.w * q.y), 2.0 * (q.y * q.z + q.w * q.x), 1.0 - 2.0 * (q.x * q.x + q.y * q.y));
        info.normal = mul(info.normal, m);
        info.tangent = mul(info.tangent, m);
    }
    return info;
}

float2 FGrassUV(int vert_no)
{
    return 0;
}

float2 FGrassUVMixer(float2 uv, float3 pos, GRASS_INPUT I)
{
    return uv;
}

float2 FGrassLightMask(float3 world_position, float2 sv_position)
{
    return 0;
}

void FGrassAdjustNormal(inout float3 normal, float3 eye_dir)
{
    if (dot(eye_dir, normal) > 0)
        normal = -normal;
}

LIGHT_OUTPUT FDynamicLight0(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

MATERIAL_CONTEXT FBRDF(MATERIAL_CONTEXT mc, LIGHT_OUTPUT light_param) : BRDF
{
    if (light_param.diffuse_enable)
    {
        mc.diffuse += light_param.diffuse * max(0, dot(mc.normal, light_param.direction));
    }
    if (light_param.specular_enable)
    {
        float3 h = normalize(light_param.direction - mc.eye_dir);
        mc.specular += light_param.specular * pow(max(dot(mc.normal, h), 1e-5), mc.shininess);
    }
    if (light_param.diffuse_enable && light_param.diffuse_back_enable)
    {
        float EL = saturate(dot(mc.eye_dir, light_param.direction));
        EL = EL * EL;
        EL = EL * EL;
        float NL = saturate(dot(-mc.normal, light_param.direction));
        mc.diffuse2 += light_param.diffuse_back * EL;
        mc.diffuse3 += light_param.diffuse_back * NL;
    }
    return mc;
}

LIGHT_OUTPUT FDynamicLight1(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

LIGHT_OUTPUT FDynamicLight2(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

LIGHT_OUTPUT FDynamicLight3(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

LIGHT_OUTPUT FDynamicLight4(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

LIGHT_OUTPUT FDynamicLight5(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

LIGHT_OUTPUT FDynamicLight6(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

LIGHT_OUTPUT FDynamicLight7(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

MATERIAL_CONTEXT FLighting(MATERIAL_CONTEXT mc) : Lighting
{
    {
        LIGHT_PARAM param = sLightParam0;
        LIGHT_OUTPUT O = FDynamicLight0(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            float4 texcoord = mul(float4(mc.wposition, 1), param.fLightProjMat);
            float3 spot_proj_col = tex2D(SSWrapLinear__tSpotLightTexture0, texcoord.xy / texcoord.w).xyz;
            float3 dir = mul(float4(mc.wposition - param.fLightPos, 1), param.fLightProjMat).xyz;
            float3 point_proj_col = texCUBE(SSLinear__tPointLightTexture0, dir).xyz;
            float3 pcol = spot_proj_col * point_proj_col;
            O.diffuse *= pcol;
            O.specular *= pcol;
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam1;
        LIGHT_OUTPUT O = FDynamicLight1(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            float4 texcoord = mul(float4(mc.wposition, 1), param.fLightProjMat);
            float3 spot_proj_col = tex2D(SSWrapLinear__tSpotLightTexture1, texcoord.xy / texcoord.w).xyz;
            float3 dir = mul(float4(mc.wposition - param.fLightPos, 1), param.fLightProjMat).xyz;
            float3 point_proj_col = texCUBE(SSLinear__tPointLightTexture1, dir).xyz;
            float3 pcol = spot_proj_col * point_proj_col;
            O.diffuse *= pcol;
            O.specular *= pcol;
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam2;
        LIGHT_OUTPUT O = FDynamicLight2(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            float4 texcoord = mul(float4(mc.wposition, 1), param.fLightProjMat);
            float3 spot_proj_col = tex2D(SSWrapLinear__tSpotLightTexture2, texcoord.xy / texcoord.w).xyz;
            float3 dir = mul(float4(mc.wposition - param.fLightPos, 1), param.fLightProjMat).xyz;
            float3 point_proj_col = texCUBE(SSLinear__tPointLightTexture2, dir).xyz;
            float3 pcol = spot_proj_col * point_proj_col;
            O.diffuse *= pcol;
            O.specular *= pcol;
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam3;
        LIGHT_OUTPUT O = FDynamicLight3(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            float4 texcoord = mul(float4(mc.wposition, 1), param.fLightProjMat);
            float3 spot_proj_col = tex2D(SSWrapLinear__tSpotLightTexture3, texcoord.xy / texcoord.w).xyz;
            float3 dir = mul(float4(mc.wposition - param.fLightPos, 1), param.fLightProjMat).xyz;
            float3 point_proj_col = texCUBE(SSLinear__tPointLightTexture3, dir).xyz;
            float3 pcol = spot_proj_col * point_proj_col;
            O.diffuse *= pcol;
            O.specular *= pcol;
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam4;
        LIGHT_OUTPUT O = FDynamicLight4(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            float4 texcoord = mul(float4(mc.wposition, 1), param.fLightProjMat);
            float3 spot_proj_col = tex2D(SSWrapLinear__tSpotLightTexture4, texcoord.xy / texcoord.w).xyz;
            float3 dir = mul(float4(mc.wposition - param.fLightPos, 1), param.fLightProjMat).xyz;
            float3 point_proj_col = texCUBE(SSLinear__tPointLightTexture4, dir).xyz;
            float3 pcol = spot_proj_col * point_proj_col;
            O.diffuse *= pcol;
            O.specular *= pcol;
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam5;
        LIGHT_OUTPUT O = FDynamicLight5(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            float4 texcoord = mul(float4(mc.wposition, 1), param.fLightProjMat);
            float3 spot_proj_col = tex2D(SSWrapLinear__tSpotLightTexture5, texcoord.xy / texcoord.w).xyz;
            float3 dir = mul(float4(mc.wposition - param.fLightPos, 1), param.fLightProjMat).xyz;
            float3 point_proj_col = texCUBE(SSLinear__tPointLightTexture5, dir).xyz;
            float3 pcol = spot_proj_col * point_proj_col;
            O.diffuse *= pcol;
            O.specular *= pcol;
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam6;
        LIGHT_OUTPUT O = FDynamicLight6(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            float4 texcoord = mul(float4(mc.wposition, 1), param.fLightProjMat);
            float3 spot_proj_col = tex2D(SSWrapLinear__tSpotLightTexture6, texcoord.xy / texcoord.w).xyz;
            float3 dir = mul(float4(mc.wposition - param.fLightPos, 1), param.fLightProjMat).xyz;
            float3 point_proj_col = texCUBE(SSLinear__tPointLightTexture6, dir).xyz;
            float3 pcol = spot_proj_col * point_proj_col;
            O.diffuse *= pcol;
            O.specular *= pcol;
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam7;
        LIGHT_OUTPUT O = FDynamicLight7(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            float4 texcoord = mul(float4(mc.wposition, 1), param.fLightProjMat);
            float3 spot_proj_col = tex2D(SSWrapLinear__tSpotLightTexture7, texcoord.xy / texcoord.w).xyz;
            float3 dir = mul(float4(mc.wposition - param.fLightPos, 1), param.fLightProjMat).xyz;
            float3 point_proj_col = texCUBE(SSLinear__tPointLightTexture7, dir).xyz;
            float3 pcol = spot_proj_col * point_proj_col;
            O.diffuse *= pcol;
            O.specular *= pcol;
            mc = FBRDF(mc, O);
        }
    }
    return mc;
}

float3 getSHdiffuse(float3 vN)
{
    float4 vNormal = half4(vN, 1);
    float3 x1 = {dot(fSHCoef[0], vNormal), dot(fSHCoef[1], vNormal), dot(fSHCoef[2], vNormal)};
    float4 vB = vNormal.xyzz * vNormal.yzzx;
    float3 x2 = {dot(fSHCoef[3], vB), dot(fSHCoef[4], vB), dot(fSHCoef[5], vB)};
    float fC = vNormal.x * vNormal.x - vNormal.y * vNormal.y;
    float3 x3 = fSHCoef[6].xyz * fC;
    return x1 + x2 + x3;
}

GRASS_REFLECTION FGrassIllumination(float3 world_position, float3 world_normal, float2 mask)
{
    GRASS_REFLECTION ret = (GRASS_REFLECTION)0;
    MATERIAL_CONTEXT mc = (MATERIAL_CONTEXT)0;
    mc.wposition = world_position;
    mc.normal = normalize(world_normal);
    mc.eye_dir = normalize(world_position - CBViewProjection__packed4.xyz);
    mc.shininess = CBGrassMaterial__packed0.w;
    mc.light_mask = mask;
    FGrassAdjustNormal(mc.normal, mc.eye_dir);
    mc = FLighting(mc);
    ret.diffuse += mc.diffuse;
    ret.specular += mc.specular;
    ret.diffuse += getSHdiffuse(world_normal);
    ret.lightmask = mask;
    return ret;
}

GRASS_REFLECTION FGrassPerVertexShading(float3 world_position, float3 world_normal, float2 sv_position, float occlusion)
{
    float2 mask = FGrassLightMask(world_position, sv_position);
    GRASS_REFLECTION reflection = FGrassIllumination(world_position, world_normal, mask);
    reflection.diffuse *= occlusion;
    reflection.specular *= occlusion;
    return reflection;
}

float3 FGrassDiffuse(float color_factor)
{
    return fGrassColor[1] * color_factor + fGrassColor[0];
}

FOG_OUT FFogVTF(float3 wposition, float4 svposition)
{
    FOG_OUT O = (FOG_OUT)0;
    O.addfactor = float3(0, 0, 0);
    O.mulfactor = float3(1, 1, 1);
    O.effect = 0;
    return O;
}

GRASS_OUTPUT VS_Grass(GRASS_INPUT I)
{
    GRASS_OUTPUT O = (GRASS_OUTPUT)0;
    float3 wpos = I.position * fQuantScale + fQuantOffset;
    O.color.w = FGrassFade(wpos);
    float2 mpos = FDynamicEditMapCoordinate(wpos);
    O.color.w = FDynamicEditMapFade(O.color.w, mpos);
    float3 mark = FMark(wpos);
    O.color.w *= mark.x;
    [branch] if (O.color.w > 0)
    {
        I.width_height *= I.scaling;
        FGrassInput(I);
        int vert_no = I.vert_no;
        float4 vpw = mul(float4(wpos, 1), fPointViewProj);
        float2 ppos = vpw.xy / vpw.w;
        GRASS_INFOMATION grass = FGrassInfoWithNormal(vert_no, wpos, mpos, I);
        O.uv_basemap = FGrassUVMixer(FGrassUV(vert_no), wpos, I);
        wpos += grass.position;
        O.ambient_occlusion = I.ambient_occlusion * fAmbientOcclusionFactor.x + fAmbientOcclusionFactor.y;
        GRASS_REFLECTION reflection = FGrassPerVertexShading(wpos + float3(0.0, 0.125, 0.0), grass.normal, ppos, O.ambient_occlusion);
        reflection.diffuse += I.lightmap * fAmbientOcclusionFactor.z + fAmbientOcclusionFactor.w;
        O.position = mul(float4(wpos, 1), fViewProj);
        O.color.xyz = FGrassDiffuse(I.color_blend);
        O.diffuse = reflection.diffuse;
        O.specular = reflection.specular;
        O.reflection.xyz = O.diffuse * O.color.xyz + O.specular;
        O.reflection.w = O.color.w;
        O.world_position = wpos;
        O.world_normal = grass.normal;
        O.world_tangent = grass.tangent;
        O.world_binormal = cross(grass.tangent, grass.normal);
        O.color_tweak = saturate(mark.z);
        O.origin = ppos;
        O.fog = FFogVTF(wpos, O.position);
    }
    return O;
}


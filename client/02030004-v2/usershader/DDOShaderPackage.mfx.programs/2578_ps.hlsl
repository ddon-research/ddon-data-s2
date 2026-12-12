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
float4 CBSoftBodyQuad__packed0;
float4 CBSoftBodyCollision__packed0;
float4 CBSoftBodyCollision__packed1;
float4 CBSoftBodyCollision__packed2;
float4 CBSoftBodyCollision__packed4;
float4x4 fSbViewProj2;
float3 fSbViewVecInv2;
float4 CBSoftBodyRtParam__packed0;
sampler1D SSPoint__tSoftBodyTexSphere;
float4 __tSoftBodyTexSphere__invsize;
sampler1D SSPoint__tSoftBodyTexBox;
float4 __tSoftBodyTexBox__invsize;
sampler1D SSPoint__tSoftBodyTexCapsule;
float4 __tSoftBodyTexCapsule__invsize;
sampler2D SSLinear__tSoftBodyTexTerrain;
float4 __tSoftBodyTexTerrain__invsize;
sampler1D SSPoint__tSoftBodyTexTriangle;
float4 __tSoftBodyTexTriangle__invsize;
sampler2D SSPoint__tSoftBodySrcTex1;
float4 __tSoftBodySrcTex1__invsize;
sampler2D SSPoint__tSoftBodySrcTex4;
float4 __tSoftBodySrcTex4__invsize;
sampler2D SSPoint__tSoftBodySrcTex2;
float4 __tSoftBodySrcTex2__invsize;
sampler2D SSPoint__tSoftBodySrcTex5;
float4 __tSoftBodySrcTex5__invsize;
sampler2D SSPoint__tSoftBodySrcTex3;
float4 __tSoftBodySrcTex3__invsize;
sampler2D SSPoint__tSoftBodySrcTex6;
float4 __tSoftBodySrcTex6__invsize;

float3 SbSphereConstraint(float3 position, float3 center, float radius, float myr)
{
    float3 delta = position - center;
    float distance = length(delta);
    if (distance < radius + myr)
        return (radius - distance + myr) * delta / distance;
    else
        return 0;
}

float3 SbNormalUnpackF32(float a)
{
    float third7Bit = floor(a / 65536.0);
    a = a - third7Bit * 65536.0;
    float second8Bit = floor(a / 256.0);
    a = a - second8Bit * 256.0;
    float first8Bit = floor(a);
    return float3(first8Bit / 255.0 * 2.0 - 1.0, second8Bit / 255.0 * 2.0 - 1.0, third7Bit / 127.0 * 2.0 - 1.0);
}

float3 SbBoxConstraint(float3 position, float3 normals[3], float dist[3], float extent[3])
{
    float d[3];
    bool inside = 1;
    float3 delta = {0.0, 0.0, 0.0};
    for (int i = 0; i < 3; ++i)
    {
        d[i] = dot(position, normals[i]) + dist[i];
        if (abs(d[i]) > extent[i])
        {
            inside = 0;
        }
    }
    if (inside)
    {
        int n;
        if (abs(d[0]) > abs(d[2]))
        {
            if (abs(d[0]) > abs(d[1]))
            {
                n = 0;
            }
            else
            {
                n = 1;
            }
        }
        else
            if (abs(d[1]) > abs(d[2]))
            {
                n = 1;
            }
            else
            {
                n = 2;
            }
        float3 normal;
        float distance;
        if (d[n] > 0)
        {
            normal = normals[n];
            distance = d[n] - extent[n];
        }
        else
        {
            normal = -normals[n];
            distance = -d[n] - extent[n];
        }
        delta = -distance * normal;
    }
    return delta;
}

float3 SbCapsuleConstraint(float3 position, float3 origin, float3 axis, float length, float radius, float myr)
{
    float3 delta = position - origin;
    float l = clamp(dot(delta, axis), 0, length);
    float3 center = origin + l * axis;
    return SbSphereConstraint(position, center, radius, myr);
}

float SbPositionToTexCoordX(float x, float w)
{
    return 0.5 * (1 + x) + CBSoftBodyQuad__packed0.x / w;
}

float SbPositionToTexCoordY(float y, float h)
{
    return 0.5 * (1 - y) + CBSoftBodyQuad__packed0.x / h;
}

float2 SbPositionToTexCoord(float2 XY, float2 WH)
{
    return float2(SbPositionToTexCoordX(XY.x, WH.x), SbPositionToTexCoordY(XY.y, WH.y));
}

float fSbRand2(float3 t)
{
    float a = t.x + t.z * 0.0001 + 0.27272728 - floor(t.x);
    a *= a;
    float b = t.y + a;
    b -= floor(b);
    float c = t.z + b;
    c -= floor(c);
    float d = c;
    a += c * 0.0001 + 0.27272728 - floor(a);
    a *= a;
    b += a;
    b -= floor(b);
    c += b;
    c -= floor(c);
    return (c + d) * 0.5;
}

float3 SbTriangleConstraint(float3 q, float3 p0, float3 p1, float3 p2, float h, float3 rndSeed)
{
    float3 delta = float3(0.0, 0.0, 0.0);
    float3 v01 = p1 - p0;
    float3 v20 = p2 - p0;
    float3 normal = normalize(cross(v01, v20));
    float d = -dot(normal, p0);
    float randomize = fSbRand2(rndSeed) * CBSoftBodyCollision__packed4.w;
    float fNQ = dot(float4(q, 1.0), float4(normal, d)) - (h + randomize);
    if (fNQ <= 0)
    {
        delta = -(normal * fNQ);
        float3 newq = q + delta;
        float areaABC = dot(normal, cross(v01, v20));
        float areaPBC = dot(normal, cross(p1 - newq, p2 - newq));
        float a = areaPBC / areaABC;
        float areaPCA = dot(normal, cross(p2 - newq, p0 - newq));
        float b = areaPCA / areaABC;
        float c = 1.0 - a - b;
        if (a < 0.0 || b < 0.0 || c < 0.0)
        {
            delta = float3(0, 0, 0);
        }
    }
    return delta;
}

float3 SbPrimCollision(float3 xArg, float3 xRndSeed)
{
    float3 xCurr = xArg;
    int i;
    float myr = CBSoftBodyCollision__packed4.z;
    for (i = 0; i < CBSoftBodyCollision__packed0.y && i < 8; ++i)
    {
        float4 sphere = float4(0, 0, 0, 0);
        sphere = tex1Dlod(SSPoint__tSoftBodyTexSphere, float4(CBSoftBodyCollision__packed0.x * (i + 0.5) + 0 * __tSoftBodyTexSphere__invsize.xy, 0, 0, 0));
        float3 center = sphere.xyz;
        float radius = sphere.w;
        xCurr.xyz += SbSphereConstraint(xCurr.xyz, center, radius, myr);
    }
    for (i = 0; i < CBSoftBodyCollision__packed1.y && i < 8; ++i)
    {
        float3 normals[3];
        float dist[3];
        float extent[3];
        float4 plane0 = float4(0, 0, 0, 0);
        float4 plane1 = float4(0, 0, 0, 0);
        float4 plane2 = float4(0, 0, 0, 0);
        plane0 = tex1Dlod(SSPoint__tSoftBodyTexBox, float4(CBSoftBodyCollision__packed1.x * (3 * i + 0.5) + 0 * __tSoftBodyTexBox__invsize.xy, 0, 0, 0));
        plane1 = tex1Dlod(SSPoint__tSoftBodyTexBox, float4(CBSoftBodyCollision__packed1.x * (3 * i + 0.5) + 1 * __tSoftBodyTexBox__invsize.xy, 0, 0, 0));
        plane2 = tex1Dlod(SSPoint__tSoftBodyTexBox, float4(CBSoftBodyCollision__packed1.x * (3 * i + 0.5) + 2 * __tSoftBodyTexBox__invsize.xy, 0, 0, 0));
        normals[0] = SbNormalUnpackF32(plane0.x);
        dist[0] = plane0.y;
        extent[0] = plane0.z;
        normals[1] = SbNormalUnpackF32(plane1.x);
        dist[1] = plane1.y;
        extent[1] = plane1.z;
        normals[2] = SbNormalUnpackF32(plane2.x);
        dist[2] = plane2.y;
        extent[2] = plane2.z;
        xCurr.xyz += SbBoxConstraint(xCurr.xyz, normals, dist, extent);
    }
    for (i = 0; i < CBSoftBodyCollision__packed2.y && i < 8; ++i)
    {
        float4 capsule0 = float4(0, 0, 0, 0);
        float4 capsule1 = float4(0, 0, 0, 0);
        capsule0 = tex1Dlod(SSPoint__tSoftBodyTexCapsule, float4(CBSoftBodyCollision__packed2.x * (2 * i + 0.5) + 0 * __tSoftBodyTexCapsule__invsize.xy, 0, 0, 0));
        capsule1 = tex1Dlod(SSPoint__tSoftBodyTexCapsule, float4(CBSoftBodyCollision__packed2.x * (2 * i + 0.5) + 1 * __tSoftBodyTexCapsule__invsize.xy, 0, 0, 0));
        xCurr.xyz += SbCapsuleConstraint(xCurr.xyz, capsule0.xyz, capsule1.xyz, capsule0.w, capsule1.w, myr);
    }
    if (CBSoftBodyCollision__packed2.w == 1)
    {
        float TEX_DEPTH_NORM_SIZE = 32;
        float4x4 viewProj = fSbViewProj2;
        float3 viewVecInv = fSbViewVecInv2;
        float4 localPos = mul(float4(xCurr.xyz, 1), viewProj);
        float2 texCoord = SbPositionToTexCoord(localPos.xy, float2(TEX_DEPTH_NORM_SIZE, TEX_DEPTH_NORM_SIZE));
        texCoord = clamp(texCoord, 0.0 + 0.25 / TEX_DEPTH_NORM_SIZE, 1.0 - 0.25 / TEX_DEPTH_NORM_SIZE);
        float4 depthNormTex = tex2Dlod(SSLinear__tSoftBodyTexTerrain, float4(texCoord + int2(0, 0) * __tSoftBodyTexTerrain__invsize.xy, 0, 0));
        if (localPos.z >= depthNormTex.y)
        {
            float diff = abs(localPos.z - depthNormTex.y);
            float boxDepth = length(viewVecInv);
            xCurr.y += boxDepth * diff;
        }
    }
    float triDeltaSq = 9999999.0;
    float3 triDelta = {0.0, 0.0, 0.0};
    for (i = 0; i < CBSoftBodyCollision__packed0.w && i < 16; ++i)
    {
        float3 p0 = float3(0, 0, 0);
        float3 p1 = float3(0, 0, 0);
        float3 p2 = float3(0, 0, 0);
        p0 = tex1Dlod(SSPoint__tSoftBodyTexTriangle, float4(CBSoftBodyCollision__packed0.z * (3 * i + 0.5) + 0 * __tSoftBodyTexTriangle__invsize.xy, 0, 0, 0)).xyz;
        p1 = tex1Dlod(SSPoint__tSoftBodyTexTriangle, float4(CBSoftBodyCollision__packed0.z * (3 * i + 0.5) + 1 * __tSoftBodyTexTriangle__invsize.xy, 0, 0, 0)).xyz;
        p2 = tex1Dlod(SSPoint__tSoftBodyTexTriangle, float4(CBSoftBodyCollision__packed0.z * (3 * i + 0.5) + 2 * __tSoftBodyTexTriangle__invsize.xy, 0, 0, 0)).xyz;
        float3 delta = SbTriangleConstraint(xCurr.xyz, p0, p1, p2, myr, xRndSeed);
        float deltaSq = length(delta);
        if (deltaSq > 0.01 && deltaSq < triDeltaSq)
        {
            triDeltaSq = deltaSq;
            triDelta = delta;
        }
    }
    xCurr.xyz += triDelta;
    return xCurr;
}

SB_PSMRTOUT SbSolveConstPS_XBOX(SB_OUTPUT IN) : COLOR
{
    SB_PSMRTOUT Output;
    float4 xCurr = {0.0, 0.0, 0.0, 0.0};
    float4 xSkin = {0.0, 0.0, 0.0, 0.0};
    float4 xColN = {0.0, 0.0, 0.0, 0.0};
    xCurr = float4(tex2Dlod(SSPoint__tSoftBodySrcTex1, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex1__invsize.xy, 0, 0)).xy, tex2Dlod(SSPoint__tSoftBodySrcTex4, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex4__invsize.xy, 0, 0)).xy);
    xSkin = float4(tex2Dlod(SSPoint__tSoftBodySrcTex2, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex2__invsize.xy, 0, 0)).xy, tex2Dlod(SSPoint__tSoftBodySrcTex5, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex5__invsize.xy, 0, 0)).xy);
    xColN = float4(tex2Dlod(SSPoint__tSoftBodySrcTex3, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex3__invsize.xy, 0, 0)).xy, tex2Dlod(SSPoint__tSoftBodySrcTex6, float4(IN.texCoord + int2(0, 0) * __tSoftBodySrcTex6__invsize.xy, 0, 0)).xy);
    float weight = 1.0;
    if (xCurr.w < 0)
        weight = (abs(xCurr.w) - 0.17) * CBSoftBodyRtParam__packed0.z + CBSoftBodyRtParam__packed0.y;
    else
        weight = abs(xCurr.w) * CBSoftBodyRtParam__packed0.z + CBSoftBodyRtParam__packed0.y;
    weight = clamp(weight, 0, 1);
    xCurr.xyz = xCurr.xyz * weight + xSkin.xyz * (1.0 - weight);
    if (weight < 1e-5)
    {
        Output.Color0 = float4(xCurr.xy, 0.0, 1.0);
        Output.Color1 = float4(xCurr.zw, 0.0, 1.0);
        return Output;
    }
    xCurr.xyz = SbPrimCollision(xCurr.xyz, xSkin.xyz);
    if (CBSoftBodyCollision__packed4.x > 0.5)
    {
        float3 normal = normalize(xColN.xyz);
        float distance = dot(xCurr.xyz, normal) - dot(normal, xSkin.xyz) - xColN.w - CBSoftBodyCollision__packed4.y;
        if (distance < 0)
            xCurr.xyz -= normal * distance;
    }
    Output.Color0 = float4(xCurr.xy, 0.0, 1.0);
    Output.Color1 = float4(xCurr.zw, 0.0, 1.0);
    return Output;
}


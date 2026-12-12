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
float4 CBViewProjection__packed4;
float4 CBScreen__packed1;
float4 Globals__packed0;
float4 Globals__packed10;
LIGHT_PARAM sLightParam0;
LIGHT_PARAM sLightParam1;
LIGHT_PARAM sLightParam2;
LIGHT_PARAM sLightParam3;
LIGHT_PARAM sLightParam4;
LIGHT_PARAM sLightParam5;
LIGHT_PARAM sLightParam6;
LIGHT_PARAM sLightParam7;
float4 CBAmbient__packed0;
float4 CBMaterial__packed0;
float3 fPlaneNormal;
float3 fPlanePoint;
float3 fAppClipMask;
float4 fOutlineOuterColor;
float4 fOutlineInnerColor;
float3 fOutlineBalance;
float4 fOutlineBlendMask;
float fGlobalTransparency;
float3 fDDMaterialFactor;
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

MATERIAL_CONTEXT createDDMaterialContext(DD_MATERIAL_OUTPUT I, bool isfrontface = true)
{
    I.wnormal = FFrontFaceNormal(I.wnormal, isfrontface);
    MATERIAL_CONTEXT mc = initMaterialContext(I.position, I.wposition, I.wnormal, I.wtangent, I.wbinormal, I.uv_primary, I.uv_secondary, I.uv_unique, I.uv_extend);
    mc.occlusion = I.occlusion;
    mc.vertex_color = I.vcolor.xyz;
    mc.transparency = I.vcolor.w;
    mc.attributes = I.attributes;
    mc = FDefaultTransparency(mc);
    return mc;
}

MATERIAL_CONTEXT FLightMask(MATERIAL_CONTEXT mc)
{
    return mc;
}

MATERIAL_CONTEXT FAmbientMask(MATERIAL_CONTEXT mc)
{
    return mc;
}

MATERIAL_CONTEXT FOcclusion(MATERIAL_CONTEXT mc) : Occlusion
{
    return mc;
}

MATERIAL_CONTEXT FBump(MATERIAL_CONTEXT mc) : Bump
{
    return mc;
}

MATERIAL_CONTEXT FDDMaterialBump(MATERIAL_CONTEXT mc, float3 lposition) : DDBump
{
    return FBump(mc);
}

MATERIAL_CONTEXT FAlbedo(MATERIAL_CONTEXT mc) : Albedo
{
    mc.albedo *= Globals__packed0.yzw;
    return mc;
}

MATERIAL_CONTEXT FDDMaterialAlbedo(MATERIAL_CONTEXT mc, float3 lposition) : DDAlbedo
{
    return FAlbedo(mc);
}

float FTransparency(MATERIAL_CONTEXT mc) : Transparency
{
    return 1;
}

float FShininess(MATERIAL_CONTEXT mc) : Shininess
{
    return Globals__packed10.w;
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

float3 FAmbient(MATERIAL_CONTEXT mc) : Ambient
{
    return CBAmbient__packed0.xyz * mc.ambient_occlusion;
}

MATERIAL_CONTEXT FDiffuse(MATERIAL_CONTEXT mc) : Diffuse
{
    mc.diffuse = (mc.diffuse + FAmbient(mc)) * CBMaterial__packed0.xyz * mc.occlusion;
    return mc;
}

float3 FReflect(MATERIAL_CONTEXT mc) : Reflect
{
    return 0;
}

float3 FFresnel(MATERIAL_CONTEXT mc) : Fresnel
{
    return 1;
}

MATERIAL_CONTEXT FSpecular(MATERIAL_CONTEXT mc) : Specular
{
    mc.specular = (mc.specular * Globals__packed10.xyz + FReflect(mc)) * mc.occlusion;
    mc.fresnel = FFresnel(mc);
    return mc;
}

MATERIAL_CONTEXT FDDMaterialSpecular(MATERIAL_CONTEXT mc, float3 lposition) : DDSpecular
{
    return FSpecular(mc);
}

float3 FEmission(MATERIAL_CONTEXT mc) : Emission
{
    return 0;
}

MATERIAL_CONTEXT FDistortion(MATERIAL_CONTEXT mc) : Distortion
{
    return mc;
}

MATERIAL_CONTEXT FAppClip(MATERIAL_CONTEXT mc, float3 lposition) : AppClip
{
    float3 vec = fPlanePoint * fAppClipMask[0] + mc.wposition * fAppClipMask[1] + lposition * fAppClipMask[2] - fPlanePoint;
    clip(dot(vec, fPlaneNormal));
    return mc;
}

float FIntegratedOutlineFactor(MATERIAL_CONTEXT mc)
{
    return saturate(pow(max(0.0001, 1 - dot(mc.normal, -mc.eye_dir)), fOutlineBalance.z) * fOutlineBalance.y - fOutlineBalance.x);
}

float4 FIntegratedOutlineColor(MATERIAL_CONTEXT mc) : IntegratedOutline
{
    float factor = FIntegratedOutlineFactor(mc);
    float4 icolor = fOutlineInnerColor;
    float4 ocolor = fOutlineOuterColor;
    float4 tmp = lerp(icolor, ocolor, factor);
    return float4(tmp.xyz * tmp.w, tmp.w);
}

MATERIAL_CONTEXT FAppOutline(MATERIAL_CONTEXT mc) : AppOutline
{
    float4 color = FIntegratedOutlineColor(mc);
    float coef = color.w;
    float rev_coef = 1 - coef;
    float3 diffuse = mc.diffuse * mc.albedo + mc.specular * mc.fresnel;
    mc.diffuse = mc.diffuse * fOutlineBlendMask[0] + (diffuse * rev_coef + color) * fOutlineBlendMask[1] + diffuse * fOutlineBlendMask[2] + diffuse * fOutlineBlendMask[3];
    mc.albedo = mc.albedo * fOutlineBlendMask[0] + 1 * fOutlineBlendMask[1] + 1 * fOutlineBlendMask[2] + (color.xyz + rev_coef) * fOutlineBlendMask[3];
    mc.specular = mc.specular * fOutlineBlendMask[0] + color.xyz * fOutlineBlendMask[2];
    mc.fresnel = mc.fresnel * fOutlineBlendMask[0] + 1 * fOutlineBlendMask[2];
    return mc;
}

void FDepthTest(float4 svposition)
{
}

void FAlphaTest(inout float alpha)
{
}

FOG_OUT FFog(float3 wposition, float4 svposition)
{
    FOG_OUT O = (FOG_OUT)0;
    O.addfactor = float3(0, 0, 0);
    O.mulfactor = float3(1, 1, 1);
    O.effect = 0;
    return O;
}

float4 FBlendFog(float4 color, FOG_OUT I, float3 diffuse = float3(0.0, 0.0, 0.0))
{
    return float4(color.xyz * I.mulfactor + I.addfactor, color.w);
}

void FDissolve(inout float alpha, MATERIAL_CONTEXT mc)
{
}

float4 FColorModifier(MATERIAL_CONTEXT mc, float4 color)
{
    return color;
}

float4 FFinalCombiner(MATERIAL_CONTEXT mc)
{
    FDepthTest(mc.svposition);
    FAlphaTest(mc.transparency);
    float4 color = float4(mc.albedo * mc.diffuse + mc.specular * mc.fresnel, mc.transparency * fGlobalTransparency * mc.global_transparency);
    FOG_OUT fog = FFog(mc.wposition, mc.svposition);
    color = FBlendFog(color, fog, mc.diffuse);
    FDissolve(color.w, mc);
    color = FColorModifier(mc, color);
    return color;
}

float4 FDDMaterialFinalCombiner(MATERIAL_CONTEXT mc) : DDFinalCombiner
{
    return FFinalCombiner(mc);
}

float4 PS_DDMaterialStdEstObj(DD_MATERIAL_OUTPUT I, bool isfrontface : VFACE = true) : COLOR
{
    MATERIAL_CONTEXT mc = createDDMaterialContext(I, isfrontface);
    float SpecificationAvoid = fDDMaterialFactor.x;
    mc = FLightMask(mc);
    mc = FAmbientMask(mc);
    mc = FOcclusion(mc);
    mc = FDDMaterialBump(mc, I.lposition);
    mc = FDDMaterialAlbedo(mc, I.lposition);
    mc.transparency = FTransparency(mc);
    mc.shininess = FShininess(mc);
    mc = FLighting(mc);
    mc = FDiffuse(mc);
    mc = FDDMaterialSpecular(mc, I.lposition);
    mc.diffuse += FEmission(mc);
    mc = FDistortion(mc);
    mc = FAppClip(mc, I.lposition);
    mc = FAppOutline(mc);
    return FDDMaterialFinalCombiner(mc);
}


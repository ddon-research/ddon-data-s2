// structure 119
struct IA_SYSTEM_COPY
{
    float2 position : Position;
    float2 texcoord : Texcoord;
};

// structure 120
struct IA_SYSTEM_CLEAR
{
    float3 position : Position;
    float4 color : Color;
};

// structure 121
struct SYSTEM_OUTPUT
{
    float4 position : SV_Position;
    float2 texcoord : TexCoord;
    float4 color : Color;
    float2 texcoord1 : TexCoord1;
    float2 texcoord2 : TexCoord2;
    float2 texcoord3 : TexCoord3;
};

// structure 122
struct SYSTEM_DEPTHOUT
{
    float4 color : SV_Target;
    float depth : SV_Depth;
};

// structure 123
struct SYSTEM_MRT2
{
    float4 color0 : SV_Target;
    float4 color1 : SV_Target1;
};

// structure 124
struct SYSTEM_MRT3
{
    float4 color0 : SV_Target;
    float4 color1 : SV_Target1;
    float4 color2 : SV_Target2;
};

// structure 125
struct SYSTEM_MRT4
{
    float4 color0 : SV_Target;
    float4 color1 : SV_Target1;
    float4 color2 : SV_Target2;
    float4 color3 : SV_Target3;
};

// structure 126
struct PROCEDURAL_TEXTURE_OUT
{
    float4 position : SV_Position;
    float2 texcoord : TexCoord;
};

// structure 127
struct IA_DEVELOP_PRIM2D
{
    float2 position : Position;
    float4 color : Color;
    float2 texcoord : TexCoord;
};

// structure 128
struct IA_DEVELOP_PRIM3D
{
    float3 position : Position;
    float4 color : Color;
    float2 texcoord : TexCoord;
};

// structure 129
struct DEVELOP_OUTPUT
{
    float4 Pos : SV_Position;
    float4 Color : Color;
    float2 TexCoord : TexCoord;
};

// structure 130
struct IA_COLLISION_VS_INPUT
{
    float3 position : Position;
    float4 color : Color;
};

// structure 131
struct COLLISION_OUT
{
    float4 position : SV_Position;
    float4 color : Color;
};

// structure 132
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

// structure 133
struct IA_FILTER
{
    float2 position : Position;
    float2 texcoord0 : Texcoord;
    float2 texcoord1 : Texcoord1;
    float4 color : Color;
};

// structure 134
struct IA_FILTER0
{
    float2 position : Position;
    float4 color : Color;
};

// structure 135
struct IA_FILTER1
{
    float2 position : Position;
    float2 texcoord0 : Texcoord;
    float4 color : Color;
};

// structure 136
struct IA_FILTER2
{
    float2 position : Position;
    float2 texcoord0 : Texcoord;
};

// structure 137
struct FILTER_OUT
{
    float4 svposition : SV_Position;
    float2 texcoord : TexCoord;
    float2 texcoord1 : TexCoord1;
    float2 sposition : ScreenPosition;
    float4 color : Color;
};

// structure 138
struct FILTER_INPUT
{
    float4 svposition : SV_Position;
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

// structure 139
struct FILTER_OUTPUT_16
{
    float4 position : SV_Position;
    float4 texcoord0 : TexCoord;
    float4 texcoord1 : TexCoord1;
    float4 texcoord2 : TexCoord2;
    float4 texcoord3 : TexCoord3;
    float4 texcoord4 : TexCoord4;
    float4 texcoord5 : TexCoord5;
    float4 texcoord6 : TexCoord6;
    float4 texcoord7 : TexCoord7;
};

// structure 140
struct FOG_OUT
{
    float3 addfactor;
    float3 mulfactor;
    float effect;
};

// structure 141
struct SKINNING_INPUT
{
    float weights[8];
    float joints[8];
};

// structure 142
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

// structure 143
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

// structure 144
struct DEFERRED_LIGHTING_RESULT
{
    float4 diffuseAndSpecular;
    float3 diffuse;
    float3 specular;
};

// structure 145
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

// structure 146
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

// structure 147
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

// structure 148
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

// structure 149
struct SWING_INPUT
{
    float weight : SWING_WEIGHT;
    float3 origin : SWING_ORIGIN;
    float weight2 : SWING_WEIGHT2;
    float3 origin2 : SWING_ORIGIN2;
};

// structure 150
struct INSTANCING_INPUT
{
    float3x4 instance_wmat : INSTANCE_MATRIX;
    float4 instance_color : INSTANCE_COLOR;
};

// structure 151
struct PROJECTION_INPUT
{
    float2 proj_idx : PROJECTION_INDEX;
};

// structure 152
struct MATERIAL_OUTPUT
{
    float4 position : SV_Position;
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

// structure 153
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

// structure 154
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

// structure 155
struct MATERIAL_OUTPUT_EX
{
    float4 position : SV_Position;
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

// structure 156
struct IA_SWING
{
    float3 origin : SWING_ORIGIN;
    float weight : SWING_WEIGHT;
};

// structure 157
struct IA_SWING2
{
    float3 origin : SWING_ORIGIN2;
    float weight : SWING_WEIGHT2;
};

// structure 158
struct IA_SWING_HIGH_PRECISION
{
    float3 origin : SWING_ORIGIN;
    float weight : SWING_WEIGHT;
};

// structure 159
struct IA_SWING2_HIGH_PRECISION
{
    float3 origin : SWING_ORIGIN2;
    float weight : SWING_WEIGHT2;
};

// structure 160
struct SWING_INFO
{
    float3 wind;
    float3 origin;
};

// structure 161
struct IA_INSTANCING
{
    float3x4 INSTANCE_MATRIX : INSTANCE_MATRIX;
};

// structure 162
struct IA_INSTANCING_COLOR
{
    float3x4 INSTANCE_MATRIX : INSTANCE_MATRIX;
    float4 INSTANCE_COLOR : INSTANCE_COLOR;
};

// structure 163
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

// structure 164
struct IA_TETRA_DEFORM
{
    float2 vtx0 : LdVtx;
    float2 vtx1 : LdVtx1;
    float2 vtx2 : LdVtx2;
    float2 vtx3 : LdVtx3;
};

// structure 165
struct IA_TETRA_DEFORM2
{
    float2 vtx0 : LdVtx;
    float2 vtx1 : LdVtx1;
    float2 vtx2 : LdVtx2;
    float2 vtx3 : LdVtx3;
    float2 vtx4 : LdVtx4;
    float2 vtx5 : LdVtx5;
};

// structure 166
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

// structure 167
struct IA_SKIN_BRIDGE_1WT
{
    float3 qposition : Position;
    float joint : Joint;
    float3 normal : Normal;
};

// structure 168
struct IA_SKIN_BRIDGE_2WT
{
    float3 qposition : Position;
    float weights0 : Weight;
    float3 normal : Normal;
    float joints[2] : Joint;
};

// structure 169
struct IA_SKIN_BRIDGE_4WT
{
    float3 qposition : Position;
    float joints[4] : Joint;
    float weights[4] : Weight;
    float3 normal : Normal;
};

// structure 170
struct IA_SKIN_BRIDGE_8WT
{
    float3 qposition : Position;
    float joints[8] : Joint;
    float weights[8] : Weight;
    float3 normal : Normal;
};

// structure 171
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

// structure 172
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

// structure 173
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

// structure 174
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

// structure 175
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

// structure 176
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

// structure 177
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

// structure 178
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

// structure 179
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

// structure 180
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

// structure 181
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

// structure 182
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

// structure 183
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

// structure 184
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

// structure 185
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

// structure 186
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

// structure 187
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

// structure 188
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

// structure 189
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

// structure 190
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

// structure 191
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

// structure 192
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

// structure 193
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

// structure 194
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

// structure 195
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

// structure 196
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

// structure 197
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

// structure 198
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

// structure 199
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

// structure 200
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

// structure 201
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

// structure 202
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

// structure 203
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

// structure 204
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

// structure 205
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

// structure 206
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

// structure 207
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

// structure 208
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

// structure 209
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

// structure 210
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

// structure 211
struct IA_SKIN_BRIDGE_1WT_F
{
    float3 qposition : Position;
    float joint : Joint;
    float3 normal : Normal;
};

// structure 212
struct IA_SKIN_BRIDGE_2WT_F
{
    float3 qposition : Position;
    float weights0 : Weight;
    float3 normal : Normal;
    float joints[2] : Joint;
};

// structure 213
struct IA_SKIN_BRIDGE_4WT_F
{
    float3 qposition : Position;
    float joints[4] : Joint;
    float weights[4] : Weight;
    float3 normal : Normal;
};

// structure 214
struct IA_SKIN_BRIDGE_8WT_F
{
    float3 qposition : Position;
    float joints[8] : Joint;
    float weights[8] : Weight;
    float3 normal : Normal;
};

// structure 215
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

// structure 216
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

// structure 217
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

// structure 218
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

// structure 219
struct MATERIAL_VELOCITY_OUTPUT
{
    float4 position : SV_Position;
    float4 velocity0 : Velocity;
    float4 velocity1 : Velocity1;
};

// structure 220
struct IA_SKIN_VELOCITY_EDGE
{
    float3 qposition : Position;
    float joints : Joint;
    float3 normal : Normal;
    float3 tangent : Tangent;
};

// structure 221
struct OUTLINE_DETECTOR
{
    float idstart;
    float idend;
    float zstart;
    float zinvrange;
};

// structure 222
struct MATERIAL_OUTLINE_OUTPUT
{
    float4 position : SV_Position;
    float2 texcoord : TexCoord;
    float4 color : Color;
    float viewdepth : ViewDepth;
};

// structure 223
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

// structure 224
struct ShadowReceiveContext
{
    bool4 bShadowSelector;
};

// structure 225
struct SHADOWRECEIVE_OUTPUT
{
    float4 position : SV_POSITION;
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

// structure 226
struct SHADOWRECEIVE_DEFERRED_OUTPUT
{
    float4 position : SV_POSITION;
    float4 sposition : ScreenPosition;
    float3 eye_ray : EyeRay;
};

// structure 227
struct IA_DUAL_PARABOLOID
{
    float2 position : Position;
    float3 view : Direction;
};

// structure 228
struct DUAL_PARABOLOID_OUTPUT
{
    float4 svposition : SV_Position;
    float3 view : Direction;
};

// structure 229
struct DEFERRED_LIGHTING_GEOMETRY_PARAMETER
{
    float3 normal;
    float specularPower;
    float lightGroup;
    float HalfLambert;
};

// structure 230
struct DIFERRED_LIGHTING_MRT
{
    float4 color0 : SV_Target;
    float4 color1 : SV_Target1;
};

// structure 231
struct DEFERRED_LIGHTING_GBUFFER_PASS_VS_OUTPUT
{
    float4 position : SV_POSITION;
    float3 normal : Normal;
    float3 tangent : Tangent;
    float3 binormal : BiNormal;
    float3 wposition : WorldPosition;
    float2 uv_basemap : UV_BaseMap;
    float2 uv_normalmap : UV_NormalMap;
    float2 uv_alphamap : UV_AlphaMap;
    float4 vertex_color : VertexColor;
};

// structure 232
struct IA_DEFERRED_LIGHTING_LIGHT_VOLUME
{
    float3 position : Position;
};

// structure 233
struct DEFERRED_LIGHTING_LIGHT_VOLUME_VS_OUTPUT
{
    float4 position : SV_POSITION;
    float4 sposition : ScreenPosition;
    float3 eye_ray : EyeRay;
};

// structure 234
struct DEFERRED_LIGHTING_LIGHT_VOLUME_MRT_PS_OUTPUT
{
    float4 color0 : SV_Target;
    float4 color1 : SV_Target1;
};

// structure 235
struct RSM_PARAM
{
    float3 normal;
    float3 wpos;
    float3 flux;
};

// structure 236
struct RSM_OUTPUT
{
    float4 color0 : SV_Target;
    float4 color1 : SV_Target1;
};

// structure 237
struct ADHESION_INPUT
{
    float3 position : Position;
    float3 normal : Normal;
    float joints[8] : Joint;
    float weights[8] : Weight;
};

// structure 238
struct ADHESION_OUTPUT
{
    float4 position : SV_POSITION;
    float3 wposition : WorldPosition;
    float3 normal : Normal;
    float direction : Direction;
    float4 texcoord : Texcoord;
};

// structure 239
struct ADHESION_OUTPUT_PV
{
    float4 position : SV_POSITION;
    float4 texcoord : Texcoord;
    float3 diffuse : Diffuse;
    float3 specular : Specular;
    FOG_OUT fog : Fog;
};

// structure 240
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

// structure 241
struct HS_PH_CONSTANT
{
    float fTessFactor[3] : SV_TessFactor;
    float fInsideTessFactor : SV_InsideTessFactor;
};

// structure 242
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

// structure 243
struct HS_DM_CONSTANT
{
    float fTessFactor[3] : SV_TessFactor;
    float fInsideTessFactor : SV_InsideTessFactor;
};

// structure 244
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

// structure 245
struct SHADOWCAST_OUTPUT
{
    float4 position : SV_POSITION;
    float3 wposition : WorldPosition;
    float2 uv_primary : UV_Primary;
    float2 uv_secondary : UV_Secondary;
    float2 uv_unique : UV_Unique;
    float2 uv_extend : UV_Extend;
    float4 vcolor : VertexColor;
};

// structure 246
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

// structure 247
struct IA_PRIMITIVE_CLOUD
{
    float3 position : Position;
    float3 cloud_pos : CldPosition;
    float cloud_alpha : CldAlpha;
    float2 texcoord : TexCoord;
};

// structure 248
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

// structure 249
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

// structure 250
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

// structure 251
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

// structure 252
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

// structure 253
struct PRIMITIVE_VS_OUTPUT
{
    float4 position : SV_POSITION;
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

// structure 254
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

// structure 255
struct PRIMITIVE_HS_CONST_DATA
{
    float edges[3] : SV_TessFactor;
    float inside : SV_InsideTessFactor;
    float2 uv_min : UVMin;
    float2 uv_max : UVMax;
    float2 uv_center : UVCenter;
    float2 uv_invdiff : UVInvDiff;
};

// structure 256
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

// structure 257
struct PRIMITIVE_DS_OUTPUT
{
    float4 position : SV_POSITION;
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

// structure 258
struct PRIMITIVE_DC_OUTPUT
{
    float4 color : SV_TARGET;
};

// structure 259
struct RADIAL_BLUR_OUTPUT
{
    float4 position : SV_Position;
    float4 texcoord[8] : TexCoord;
    float occlusion : OCCLUSION;
};

// structure 260
struct TVNOISE_FILTER_OUTPUT
{
    float4 position : SV_POSITION;
    float2 texcoord0 : PositionNoise;
    float2 texcoord1 : ColorNoise;
};

// structure 261
struct VARIANCE_FILTER_OUTPUT
{
    float4 svposition : SV_Position;
    float2 texcoord : TexCoord;
};

// structure 262
struct CUBEMAP_VARIANCE_FILTER_OUTPUT
{
    float4 svposition : SV_Position;
    float3 dir0 : Direction;
    float3 dir1 : Direction1;
};

// structure 263
struct BLOOM_FILTER_OUTPUT
{
    float4 position : SV_Position;
    float4 texcoord0 : TexCoord;
    float4 texcoord1 : TexCoord1;
    float4 texcoord2 : TexCoord2;
    float4 texcoord3 : TexCoord3;
    float4 texcoord4 : TexCoord4;
    float4 texcoord5 : TexCoord5;
    float4 texcoord6 : TexCoord6;
    float4 texcoord7 : TexCoord7;
};

// structure 264
struct IMAGE_PLANE_FILTER_OUT
{
    float4 svposition : SV_Position;
    float2 texcoord1 : TexCoord1;
    float2 texcoord2 : TexCoord2;
    float3 texcoord3 : TexCoord3;
};

// structure 265
struct IA_CUBEMAP_FILTER
{
    float2 position : Position;
    float3 view : View;
};

// structure 266
struct CUBEMAP_FILTER_OUTPUT
{
    float4 position : SV_Position;
    float3 view : TexCoord;
};

// structure 267
struct IA_GSDOFFILTER
{
    uint col : SV_VertexID;
    uint row : SV_InstanceID;
};

// structure 268
struct VS_DOF_INPUT
{
    uint co : SV_VertexID;
    uint ro : SV_InstanceID;
};

// structure 269
struct GS_DOF_INPUT
{
    float4 position : SV_Position;
    float4 position2 : TexCoord;
    float4 position3 : TexCoord1;
    float4 color : Color;
    uint btri : TexCoord2;
};

// structure 270
struct PS_DOF_INPUT
{
    float4 position : SV_Position;
    float4 color : Color;
    float2 texuv : TexCoord;
};

// structure 271
struct GS_DOF_OUTPUT
{
    float4 position : SV_Position;
    float4 color : Color;
    float2 texuv : TexCoord;
    uint VPIndex : SV_ViewportArrayIndex;
};

// structure 272
struct IA_BOKEH
{
    float4 qposition : POSITION;
};

// structure 273
struct TANGENT_FILTER_OUT
{
    float4 position : SV_Position;
    float2 texcoord1 : TexCoord1;
};

// structure 274
struct PRIM_FOG_OUT
{
    float4 color;
    FOG_OUT fog;
};

// structure 275
struct PRIM_EYE_OUT
{
    float3 e_vector;
    float3 direction;
    float distance;
};

// structure 276
struct PRIM_NTB_OUT
{
    float3 normal;
    float3 tangent;
    float3 binormal;
};

// structure 277
struct IA_WATER
{
    float3 position : Position;
    float2 texcoord : TexCoord;
};

// structure 278
struct IA_WATER_VCOLOR
{
    float3 position : Position;
    float2 texcoord : TexCoord;
    float3 vcolor : VertexColor;
    float valpha : VertexAlpha;
};

// structure 279
struct IA_WATER_RIPPLE
{
    float3 position : Position;
    float height : Height;
    float2 texcoord : TexCoord;
};

// structure 280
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

// structure 281
struct WATER_RIPPLE_OUTPUT
{
    float4 svposition : SV_Position;
    float2 texcoord : Texcoord;
    float height : Height;
};

// structure 282
struct WATER_POSITION_OUTPUT
{
    float4 color0 : SV_Target;
};

// structure 283
struct IA_GUI
{
    float3 Position : Position;
    float4 Color : Color;
    float2 TexCoord : Texcoord;
};

// structure 284
struct VS_OUT_GUI
{
    float4 Position : SV_Position;
    float2 TexCoord0 : TexCoord;
    float2 TexCoord1 : TexCoord1;
    float4 Color0 : Color;
};

// structure 285
struct IA_TEXTURE_BLEND
{
    float2 position : Position;
    float2 texcoord : Texcoord;
    float3 view : Direction;
};

// structure 286
struct TEXTURE_BLEND_OUTPUT
{
    float4 svposition : SV_Position;
    float2 texcoord : Texcoord;
    float3 view : Direction;
};

// structure 287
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

// structure 288
struct IA_GPU_LINE_PARTICLE
{
    float3 position : Position;
    float4 color : VertexColor;
    float3 dir : Direction;
    float scale : Scale;
    float intensity : Intensity;
};

// structure 289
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

// structure 290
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

// structure 291
struct GPU_PARTICLE_PS_INPUT
{
    float4 position : SV_POSITION;
    float4 color : VertexColor;
    float2 texcoord : UV_BASEMAP;
    FOG_OUT fog : Fog;
};

// structure 292
struct IA_LIGHTSHAFT_INPUT
{
    float3 position : Position;
};

// structure 293
struct LIGHTSHAFT_OUTPUT
{
    float4 position : SV_POSITION;
    float3 wposition : WorldPosition;
    float4 vposition : ViewPosition;
    float3 texcoord : Texcoord;
    float3 plane_dist0 : PlaneDistance;
    float3 plane_dist1 : PlaneDistance1;
};

// structure 294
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

// structure 295
struct IA_GRASS_HICOMP
{
    float3 qposition : POSITION;
    float vertex_no : VERTEX_NO;
    float angle : ANGLE;
    float lightmap : LIGHTMAP;
    float color_blend : COLOR_BLEND;
    float ambient_occlusion : AMBOCC;
};

// structure 296
struct IA_GRASS_HICOMP2
{
    float3 qposition : POSITION;
    float vertex_no_color_blend : VNO_CB;
    float angle : ANGLE;
    float lightmap : LIGHTMAP;
    float scaling : SCALING;
    float ambient_occlusion : AMBOCC;
};

// structure 297
struct IA_GRASS_LOWEST
{
    float vert_no : VERTEX_NO;
};

// structure 298
struct IA_GRASS_POINT
{
    float4 vert : POSITION;
};

// structure 299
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

// structure 300
struct GRASS_OUTPUT
{
    float4 position : SV_POSITION;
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

// structure 301
struct GRASS_SHADOWRECEIVE_OUTPUT
{
    float4 position : SV_POSITION;
    float3 wposition : WorldPosition;
    float2 texcoord : Texcoord;
    float4 t_near : TexcoordNear;
    float4 t_middle : TexcoordMiddle;
    float4 t_far : TexcoordFar;
    float viewz : ViewZ;
    float fade : FADE;
};

// structure 302
struct DYNAMICEDIT_INPUT
{
    float4 position : POSITION;
};

// structure 303
struct DYNAMICEDIT_OUTPUT
{
    float4 position : SV_POSITION;
    float2 uv : ALPHA_MASK;
    float power : POWER;
};

// structure 304
struct GRASS_INFOMATION
{
    float3 position;
    float3 normal;
    float3 tangent;
    float weight;
};

// structure 305
struct GRASS_REFLECTION
{
    float3 diffuse;
    float3 specular;
    float2 lightmask;
};

// structure 306
struct DEFERRED_MATERIAL_PS_OUTPUT
{
    float4 color0 : SV_Target;
    float4 color1 : SV_Target1;
};

// structure 307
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

// structure 308
struct IA_GRASS_OUTSOURCING
{
    float3 position : OS_POSITION;
};

// structure 309
struct IA_GRASS_OUTSOURCING_F32
{
    float3 position : OS_POSITION;
};

// structure 310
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

// structure 311
struct GRASS_OUTSOURCING_INPUT
{
    float3 os_position : OS_POSITION;
};

// structure 312
struct IA_MIRAGEFILTER
{
    float3 position : Position;
    float2 texcoord0 : Texcoord;
};

// structure 313
struct MIRAGE_FILTER_VS_INPUT
{
    float3 position : Position;
    float2 texcoord0 : TexCoord;
    float2 decompress : Decompress;
};

// structure 314
struct MIRAGE_FILTER_PS_INPUT
{
    float4 svposition : SV_Position;
    float3 position : VtxPosition;
    float3 w_pos : WrlPosition;
    float2 texcoord : TexCoord;
};

// structure 315
struct MIRAGE_HEAT_VS_INPUT
{
    float3 position : Position;
};

// structure 316
struct MIRAGE_HEAT_PS_INPUT
{
    float4 svposition : SV_Position;
};

// structure 317
struct IA_SIMWATER_FOR_VIEW_VS_INPUT
{
    float4 position : Position;
    float4 color : Color;
    float2 texcoord2 : Texcoord;
};

// structure 318
struct SIMWATER_FOR_VIEW_VS_OUTPUT
{
    float4 position : SV_POSITION;
    float4 color : VertexColor;
    float2 texcoord2 : Texcoord;
};

// structure 319
struct SIMWATER_FOR_VIEW_PS_INPUT
{
    float4 svposition : SV_POSITION;
    float4 color : VertexColor;
    float2 texcoord2 : UV_BASEMAP;
};

// structure 320
struct IA_SOFTBODY_QUAD
{
    float2 vert : POSITION;
};

// structure 321
struct IA_SOFTBODY_VERTEX
{
    float2 texCoord0 : SbTexCoord;
};

// structure 322
struct IA_SOFTBODY_DECOUPLE
{
    float2 texCoord0 : SbTexCoord;
    float2 texCoord1 : SbTexCoord1;
    float2 texCoord2 : SbTexCoord2;
    float3 weight : SbWeight;
    float3 offset : SbOffset;
};

// structure 323
struct IA_SOFTBODY_VERTEX_NOVTF
{
    float3 pos0 : SbPos;
    float4 quat0 : SbQuat;
};

// structure 324
struct IA_SOFTBODY_VERTEX_PS3
{
    float4 quat0 : SbQuat;
    float4 quat1 : SbQuat1;
};

// structure 325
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

// structure 326
struct SB_IC_OUTPUT
{
    float4 position : SV_POSITION;
    float3 normal : Normal;
    float depth : Depth;
};

// structure 327
struct SB_INPUT
{
    float2 XY : POSITION;
};

// structure 328
struct SB_OUTPUT
{
    float4 position : SV_POSITION;
    float2 texCoord : TEXCOORD;
};

// structure 329
struct SB_OUTPUT2
{
    float4 position : SV_POSITION;
    float4 diff : DIFF;
};

// structure 330
struct SB_PSMRTOUT
{
    float4 Color0 : COLOR;
    float4 Color1 : COLOR1;
};

// structure 331
struct SB_PSMRTOUT2
{
    float4 Color0 : COLOR;
    float4 Color1 : COLOR1;
    float4 Color2 : COLOR2;
    float4 Color3 : COLOR3;
};

// structure 332
struct SB_PSMRTOUT3
{
    float4 Color0 : COLOR;
    float4 Color1 : COLOR1;
    float4 Color2 : COLOR2;
};

// structure 333
struct TATTOO_OUTPUT
{
    float4 position : SV_POSITION;
    float3 wnormal : WorldNormal;
    float4 pcoord : ProjectionCoord;
};

// structure 334
struct IA_TATTOO_BLEND2D
{
    float2 position : Position;
    float2 texcoord : Texcoord;
    float3 view : Direction;
};

// structure 335
struct TATTOO_BLEND2D_OUTPUT
{
    float4 svposition : SV_Position;
    float2 texcoord : Texcoord;
    float3 view : Direction;
};

// structure 336
struct IA_BUILDER
{
    float3 position : Position;
    float4 color : VertexColor;
    float2 texcoord : TexCoord;
    float2 reserved : Reserved;
};

// structure 337
struct BUILDER_VS_INPUT
{
    float3 position : Position;
    float4 color : VertexColor;
    float2 texcoord : TexCoord;
    float2 reserved : Reserved;
};

// structure 338
struct BUILDER_PS_INPUT
{
    float4 position : SV_POSITION;
    float4 color : VertexColor;
    float2 texcoord : UV_BASEMAP;
};

// structure 339
struct IA_SKY
{
    float2 position : Position;
};

// structure 340
struct IA_ASTRAL_BODY
{
    float3 position : Position;
    float2 texcoord : TexCoord;
};

// structure 341
struct SKY_MAP_VS_OUT
{
    float4 position : SV_Position;
    float3 wposition : WorldPosition;
    float2 sposition : ScreenPosition;
};

// structure 342
struct SKY_OUT
{
    float4 position : SV_Position;
    float3 dir : Dir;
    float2 texcoord : Texcoord;
};

// structure 343
struct ASTRAL_BODY_VS_OUT
{
    float4 position : SV_Position;
    float2 texcoord : TexCoord;
    float3 dir : Direction;
    float4 sposition : ScreenPosition;
};

// structure 344
struct IA_SKY_STAR
{
    float3 position : Position;
    float3 color : Color;
    float2 offset : Offset;
};

// structure 345
struct SKY_STAR_OUT
{
    float4 position : SV_Position;
    float4 color : Color;
    float2 texcoord : TexCoord;
};

// structure 346
struct SKY_STARRY_SKY_OUT
{
    float4 position : SV_Position;
    float sposition : ScreenPosition;
};

// structure 347
struct IA_AMBIENT_SHADOW
{
    float4 position : Position;
};

// structure 348
struct AMBIENT_SHADOW_OUT
{
    float4 position : SV_Position;
};

// structure 349
struct OCCLUSION_QUERY_VS_OUTPUT
{
    float4 position : SV_POSITION;
};

// structure 350
struct MRTOutput
{
    float4 Target0 : SV_TARGET;
    float4 Target1 : SV_TARGET1;
};

// structure 351
struct MRTOutput3T
{
    float4 Target0 : SV_TARGET;
    float4 Target1 : SV_TARGET1;
    float4 Target2 : SV_TARGET2;
};

// structure 352
struct IA_VERTEX_INDEX_F32
{
    float2 proj_idx : PROJECTION_INDEX;
};

// structure 353
struct IA_VERTEX_INDEX_F16
{
    float2 proj_idx : PROJECTION_INDEX;
};

// structure 354
struct TRIANGLE_INPUT
{
    float2 idx0 : TRIANGLE_INDEX;
    float2 idx1 : TRIANGLE_INDEX1;
    float2 idx2 : TRIANGLE_INDEX2;
};

// structure 355
struct TRIANGLE_OUTPUT
{
    float4 position : SV_Position;
    float2 idx0 : TRIANGLE_INDEX;
    float2 idx1 : TRIANGLE_INDEX1;
    float2 idx2 : TRIANGLE_INDEX2;
};

// structure 356
struct IA_TRIANGLE_INDEX_F32
{
    float2 idx0 : TRIANGLE_INDEX;
    float2 idx1 : TRIANGLE_INDEX1;
    float2 idx2 : TRIANGLE_INDEX2;
};

// structure 357
struct IA_TRIANGLE_INDEX_F16
{
    float2 idx0 : TRIANGLE_INDEX;
    float2 idx1 : TRIANGLE_INDEX1;
    float2 idx2 : TRIANGLE_INDEX2;
};

// structure 358
struct MIRROR_OUTPUT
{
    float4 position : SV_POSITION;
    float4 projection : PROJECTION;
    float2 texcoord : TEXCOORD;
    float3 normal : NORMAL;
};

// structure 359
struct MIRROR_FILTER
{
    float4 reflection_color;
    float2 reflection_uv;
    float2 texcoord;
    float3 normal;
};

// structure 360
struct IA_INF_PARTICLE
{
    float4 position : Position;
    float4 color : VertexColor;
    float2 scale : Scale;
    float2 life : Life;
    float4 attr0 : Attribute;
    float2 attr1 : Attribute1;
};

// structure 361
struct INF_PARTICLE_VS_INPUT
{
    float4 position : Position;
    float4 color : VertexColor;
    float2 scale : Scale;
    float2 life : Life;
    float4 attr0 : Attribute;
    float2 attr1 : Attribute1;
};

// structure 362
struct INF_PARTICLE_PS_INPUT
{
    float4 position : SV_POSITION;
    float4 color : VertexColor;
    float2 texcoord : TexCoord;
    FOG_OUT fog : Fog;
};

// structure 363
struct DD_MATERIAL_OUTPUT
{
    float4 position : SV_Position;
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

// structure 364
struct IA_BROWSER_FONT
{
    float3 Position : Position;
    float4 Color : Color;
    float2 TexCoord : Texcoord;
};

// structure 365
struct BROWSER_FONT_OUTPUT
{
    float4 position : SV_Position;
    float3 texcoord : TexCoord;
    float4 color : Color;
};

// object 1020
float max4(float4 param)
{
    float2 _max2 = max(param.xy, param.zw);
    return max(_max2.x, _max2.y);
}

// object 1021
float3 makeDirectionFromUV(float2 texcoord)
{
    float2 uv = texcoord;
    uv *= 2.0;
    uv -= 1.0;
    float4 vec = float4(-uv.x, -uv.y, -1.0, 0.0);
    return mul(fWorld, vec);
}

// object 1022
float easeIn(float p1, float p2, float t)
{
    ;
    float4 e = {0, p1, p2, 1};
    float4 a = {t * t * t, t * t, t, 1.0};
    float4 b = mul(a, float4x4(-1.0, 3.0, -3.0, 1.0, 3.0, -6.0, 3.0, 0.0, -3.0, 3.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0));
    return dot(b, e);
}

// object 1023
float calcViewDepth(float sz)
{
    return fProj._m32 * (1.0 / (sz + fProj._m22));
}

// object 1024
float3 FLinearColor(float3 color)
{
    return color;
}

// object 1025
float3 FLinearColorSRGB(float3 color)
{
    return pow(color, 2.2);
}

// object 1026
float3 FFrontFaceNormal(float3 normal, bool isfrontface)
{
    if (!isfrontface)
        normal *= -1;
    return normal;
}

// object 1027
float3 FFrontFaceNormalTwoSidedLH(float3 normal, bool isfrontface)
{
    if (isfrontface)
        normal *= -1;
    return normal;
}

// object 1028
float4 FViewProj(float3 wposition, float2 uv_unique = float2(0.0, 0.0))
{
    return mul(float4(wposition, 1), fViewProj);
}

// object 1029
float4 FUVProj(float3 wposition, float2 uv_unique = float2(0.0, 0.0))
{
    return float4(uv_unique.x * 2.0 - 1.0, (1.0 - uv_unique.y) * 2.0 - 1.0, 0, 1);
}

// object 1030
float3 FDithering(float3 src, float2 svsvposition)
{
    return src;
}

// object 1031
float3 FDitheringBayer10bit(float3 src, float2 svposition)
{
    float xx = fmod(floor(svposition.x), 2);
    float yy = fmod(floor(svposition.y), 2);
    if (xx == 0)
    {
        if (yy == 0)
        {
            src.xyz += 1.0 / 4096.0;
        }
    }
    else
    {
        if (yy == 0)
        {
            src.xyz -= 1.0 / 4096.0;
        }
        else
        {
            src.xyz += 2.0 / 4096.0;
        }
    }
    return src;
}

// object 1032
float3 FDitheringBayer8bit(float3 src, float2 svposition)
{
    float xx = fmod(floor(svposition.x), 2);
    float yy = fmod(floor(svposition.y), 2);
    if (xx == 0)
    {
        if (yy == 0)
        {
            src.xyz += 1.0 / 1024.0;
        }
    }
    else
    {
        if (yy == 0)
        {
            src.xyz -= 1.0 / 1024.0;
        }
        else
        {
            src.xyz += 2.0 / 1024.0;
        }
    }
    return src;
}

// object 1033
SYSTEM_OUTPUT VS_System(float3 position : Position, float2 texcoord : TexCoord, float4 color : Color)
{
    SYSTEM_OUTPUT O = (SYSTEM_OUTPUT)0;
    O.position = float4(position, 1);
    O.texcoord = texcoord;
    O.color = color;
    return O;
}

// object 1034
SYSTEM_OUTPUT VS_SystemDownSample16(float3 position : Position, float2 texcoord : TexCoord)
{
    SYSTEM_OUTPUT O = (SYSTEM_OUTPUT)0;
    float2 rhs = fScreenInverseSize * 0.25;
    O.position = float4(position, 1);
    O.texcoord = texcoord + float2(rhs.x * 1, rhs.y * 1);
    O.texcoord1 = texcoord + float2(rhs.x * 3, rhs.y * 1);
    O.texcoord2 = texcoord + float2(rhs.x * 1, rhs.y * 3);
    O.texcoord3 = texcoord + float2(rhs.x * 3, rhs.y * 3);
    return O;
}

// object 1035
float3 FToneMap(float3 c)
{
    return c;
}

// object 1036
float FLuminance(float4 c)
{
    return c.w;
}

// object 1037
float FLuminanceEnable(float4 c)
{
    return dot(c.xyz, float3(0.299, 0.587, 0.114));
}

// object 1038
float4 FSystemCopy(float2 texcoord)
{
    float4 c = tBaseMap.Sample(SSSystemCopy, texcoord);
    return c;
}

// object 1039
float4 FSystemCopyGamma(float2 texcoord)
{
    float4 c = tBaseMap.Sample(SSPoint, texcoord);
    c.x = pow(c.x, fGamma);
    c.y = pow(c.y, fGamma);
    c.z = pow(c.z, fGamma);
    return c;
}

// object 1040
float4 FSystemConvertHightMapToNormalMap(float2 texcoord)
{
    float hdx = tBaseMap.Sample(SSPoint, texcoord, int2(-1, 0)).x - tBaseMap.Sample(SSPoint, texcoord, int2(1, 0)).x;
    float hdy = tBaseMap.Sample(SSPoint, texcoord, int2(0, -1)).x - tBaseMap.Sample(SSPoint, texcoord, int2(0, 1)).x;
    float3 n = float3(hdx, hdy, fNormalSlope);
    return float4(n, 1);
}

// object 1041
float4 FSystemConvertHightMapToParallaxMap(float2 texcoord)
{
    float hdx = tBaseMap.Sample(SSPoint, texcoord, int2(-1, 0)).x - tBaseMap.Sample(SSPoint, texcoord, int2(1, 0)).x;
    float hdy = tBaseMap.Sample(SSPoint, texcoord, int2(0, -1)).x - tBaseMap.Sample(SSPoint, texcoord, int2(0, 1)).x;
    float3 n = float3(hdx, hdy, fNormalSlope);
    float4 Color;
    Color.xyz = n;
    Color.w = tBaseMap.Sample(SSPoint, texcoord).x;
    return Color;
}

// object 1042
float4 FSystemConvertReverseHightMapToNormalMap(float2 texcoord)
{
    float hdx = tBaseMap.Sample(SSPoint, texcoord, int2(-1, 0)).x - tBaseMap.Sample(SSPoint, texcoord, int2(1, 0)).x;
    float hdy = tBaseMap.Sample(SSPoint, texcoord, int2(0, -1)).x - tBaseMap.Sample(SSPoint, texcoord, int2(0, 1)).x;
    float3 n = float3(-hdx, -hdy, fNormalSlope);
    n = normalize(n);
    return float4(n, 1);
}

// object 1043
float4 FSystemConvertReverseHightMapToParallaxMap(float2 texcoord)
{
    float hdx = tBaseMap.Sample(SSPoint, texcoord, int2(-1, 0)).x - tBaseMap.Sample(SSPoint, texcoord, int2(1, 0)).x;
    float hdy = tBaseMap.Sample(SSPoint, texcoord, int2(0, -1)).x - tBaseMap.Sample(SSPoint, texcoord, int2(0, 1)).x;
    float3 n = float3(-hdx, -hdy, fNormalSlope);
    float4 Color;
    Color.xyz = normalize(n);
    Color.w = 1.0 - tBaseMap.Sample(SSPoint, texcoord).x;
    return Color;
}

// object 1044
float4 FSystemConvertBaseMapToNormalMap(float2 texcoord)
{
    float4 c = tBaseMap.Sample(SSPoint, texcoord);
    return c * 2 - 1;
}

// object 1045
float4 FSystemMakeMipLevel(float2 texcoord)
{
    float4 col = lerp(tBaseMap.SampleLevel(SSLinearMipPoint, texcoord, fMipLevel), fMipTargetColor, fMipTargetRate);
    return col;
}

// object 1046
float4 FSystemCacheCopyY(float2 texcoord)
{
    float3 c = tBaseMap.Sample(SSLinear, texcoord).xyz;
    float y = saturate(c.x * 0.299 + c.y * 0.587 + c.z * 0.114);
    return float4(0, 0, 0, y);
}

// object 1047
float4 FSystemCacheCopyCb(float2 texcoord)
{
    float3 c = tBaseMap.Sample(SSLinear, texcoord).xyz;
    float cb = saturate(c.z * 0.5 + 0.5 - c.x * 0.16874 - c.y * 0.33126);
    return float4(0, 0, 0, cb);
}

// object 1048
float4 FSystemCacheCopyCr(float2 texcoord)
{
    float3 c = tBaseMap.Sample(SSLinear, texcoord).xyz;
    float cr = saturate(c.x * 0.5 - c.y * 0.41869 - c.z * 0.08131 + 0.5);
    return float4(0, 0, 0, cr);
}

// object 1049
float4 FSystemCacheDecodeCopy(float2 texcoord)
{
    float2 texcoord0 = float2(texcoord.x * 0.5, texcoord.y);
    float2 texcoord1 = float2(0.5 + texcoord.x * 0.5, texcoord.y * 0.5);
    float2 texcoord2 = float2(0.5 + texcoord.x * 0.5, texcoord.y * 0.5 + 0.5);
    texcoord0 = clamp(texcoord0, float2(0.0, 0.0), float2(0.5, 1.0));
    texcoord1 = clamp(texcoord1, float2(0.5, 0.0), float2(1.0, 0.5));
    texcoord2 = clamp(texcoord2, float2(0.5, 0.5), float2(1.0, 1.0));
    float y = tBaseMap.Sample(SSLinear, texcoord0).w;
    float cb = tBaseMap.Sample(SSLinear, texcoord1).w;
    float cr = tBaseMap.Sample(SSLinear, texcoord2).w;
    float r = y + 1.402 * (cr - 0.5);
    float g = y - 0.34414 * (cb - 0.5) - 0.71414 * (cr - 0.5);
    float b = y + 1.772 * (cb - 0.5);
    return float4(r, g, b, 1);
}

// object 1050
float4 PS_SystemCopy(float4 svposition : SV_Position, float2 texcoord : TexCoord) : SV_TARGET
{
    return FSystemCopy(texcoord);
}

// object 1051
SYSTEM_DEPTHOUT PS_SystemDepthCopy(float4 svposition : SV_Position, float2 texcoord : TexCoord)
{
    SYSTEM_DEPTHOUT O = (SYSTEM_DEPTHOUT)0;
    O.depth = tDepthMap.Sample(SSPoint, texcoord).x + fDepthCopyBias;
    return O;
}

// object 1052
SYSTEM_DEPTHOUT PS_SystemDepthDownSample(float4 svposition : SV_Position, float2 texcoord : TexCoord)
{
    SYSTEM_DEPTHOUT O = (SYSTEM_DEPTHOUT)0;
    float d0 = tDepthMap.Sample(SSPoint, texcoord, int2(0, 0)).x;
    float d1 = tDepthMap.Sample(SSPoint, texcoord, int2(1, 0)).x;
    float d2 = tDepthMap.Sample(SSPoint, texcoord, int2(0, 1)).x;
    float d3 = tDepthMap.Sample(SSPoint, texcoord, int2(1, 1)).x;
    O.depth = max(max(d0, d1), max(d2, d3)) + fDepthCopyBias;
    return O;
}

// object 1053
SYSTEM_DEPTHOUT PS_SystemDepthHMax(float4 svposition : SV_Position, float2 texcoord : TexCoord)
{
    SYSTEM_DEPTHOUT O = (SYSTEM_DEPTHOUT)0;
    float d0 = tDepthMap.Sample(SSPoint, texcoord, int2(-1, 0)).x;
    float d1 = tDepthMap.Sample(SSPoint, texcoord, int2(0, 0)).x;
    float d2 = tDepthMap.Sample(SSPoint, texcoord, int2(+1, 0)).x;
    O.depth = max(max(d0, d1), d2) + fDepthCopyBias;
    return O;
}

// object 1054
SYSTEM_DEPTHOUT PS_SystemDepthVMax(float4 svposition : SV_Position, float2 texcoord : TexCoord)
{
    SYSTEM_DEPTHOUT O = (SYSTEM_DEPTHOUT)0;
    float d0 = tDepthMap.Sample(SSPoint, texcoord, int2(0, -1)).x;
    float d1 = tDepthMap.Sample(SSPoint, texcoord, int2(0, 0)).x;
    float d2 = tDepthMap.Sample(SSPoint, texcoord, int2(0, +1)).x;
    O.depth = max(max(d0, d1), d2) + fDepthCopyBias;
    return O;
}

// object 1055
SYSTEM_DEPTHOUT PS_SystemMiniDepthCopy(float4 svposition : SV_Position, float2 texcoord : TexCoord)
{
    SYSTEM_DEPTHOUT O = (SYSTEM_DEPTHOUT)0;
    float d1 = tBaseMap.Sample(SSPoint, texcoord).x;
    float d2 = tDepthMap.Sample(SSPoint, texcoord).x;
    float d3 = tTestMap.Sample(SSPoint, texcoord).x;
    float d4 = tBlendMap.Sample(SSPoint, texcoord).x;
    float dm = max(max(d1, d2), max(d3, d4));
    float vz = -(calcViewDepth(dm) + 20.0);
    dm = (fProj._m22 * vz + fProj._m32) / (fProj._m23 * vz) + 1e-6;
    O.depth = 1.0 - dm;
    return O;
}

// object 1056
float4 PS_SystemAACopy(float4 svposition : SV_Position, float2 texcoord : TexCoord) : SV_TARGET
{
    float bz = calcViewDepth(tBlendMap.Sample(SSPoint, texcoord).x);
    float z0 = abs(calcViewDepth(tDepthMap.Sample(SSPoint, texcoord, int2(0, 0)).x) - bz);
    float z1 = abs(calcViewDepth(tDepthMap.Sample(SSPoint, texcoord, int2(0, 1)).x) - bz);
    float z2 = abs(calcViewDepth(tDepthMap.Sample(SSPoint, texcoord, int2(1, 0)).x) - bz);
    float z3 = abs(calcViewDepth(tDepthMap.Sample(SSPoint, texcoord, int2(0, -1)).x) - bz);
    float z4 = abs(calcViewDepth(tDepthMap.Sample(SSPoint, texcoord, int2(-1, 0)).x) - bz);
    float z5 = abs(calcViewDepth(tDepthMap.Sample(SSPoint, texcoord, int2(1, 1)).x) - bz);
    float z6 = abs(calcViewDepth(tDepthMap.Sample(SSPoint, texcoord, int2(1, -1)).x) - bz);
    float z7 = abs(calcViewDepth(tDepthMap.Sample(SSPoint, texcoord, int2(-1, 1)).x) - bz);
    float z8 = abs(calcViewDepth(tDepthMap.Sample(SSPoint, texcoord, int2(-1, -1)).x) - bz);
    float m1 = min(min(z1, z2), min(z3, z4));
    float m2 = min(min(z5, z6), min(z7, z8));
    float mz = min(z0, min(m1, m2));
    float4 c = tBaseMap.Sample(SSPoint, texcoord, int2(0, 0));
    if (mz == z0)
    {
    }
    else
        if (mz == z1)
        {
            c = (c + tBaseMap.Sample(SSPoint, texcoord, int2(0, 1))) * 0.5;
        }
        else
            if (mz == z2)
            {
                c = (c + tBaseMap.Sample(SSPoint, texcoord, int2(1, 0))) * 0.5;
            }
            else
                if (mz == z3)
                {
                    c = (c + tBaseMap.Sample(SSPoint, texcoord, int2(0, -1))) * 0.5;
                }
                else
                    if (mz == z4)
                    {
                        c = (c + tBaseMap.Sample(SSPoint, texcoord, int2(-1, 0))) * 0.5;
                    }
                    else
                        if (mz == z5)
                        {
                            c = (c + tBaseMap.Sample(SSPoint, texcoord, int2(1, 1))) * 0.5;
                        }
                        else
                            if (mz == z6)
                            {
                                c = (c + tBaseMap.Sample(SSPoint, texcoord, int2(1, -1))) * 0.5;
                            }
                            else
                                if (mz == z7)
                                {
                                    c = (c + tBaseMap.Sample(SSPoint, texcoord, int2(-1, 1))) * 0.5;
                                }
                                else
                                    if (mz == z8)
                                    {
                                        c = (c + tBaseMap.Sample(SSPoint, texcoord, int2(-1, -1))) * 0.5;
                                    }
    return c;
}

// object 1057
float4 PS_SystemToneMap(float4 svposition : SV_Position, float2 texcoord : TexCoord) : SV_TARGET
{
    float4 color = tBaseMap.Sample(SSPoint, texcoord);
    float4 blend = tBlendMap.Sample(SSPoint, texcoord);
    float4 reduction = tReductionBlendMap.Sample(SSLinear, texcoord);
    color.xyz *= blend.w;
    color.xyz += blend.xyz;
    color.xyz *= reduction.w;
    color.xyz += reduction.xyz;
    color.xyz = saturate(FToneMap(color.xyz));
    color.xyz = FDithering(color.xyz, svposition.xy);
    color.w = FLuminance(color);
    return color;
}

// object 1058
SYSTEM_DEPTHOUT PS_SystemToneMapDepth(float4 svposition : SV_Position, float2 texcoord : TexCoord)
{
    float4 color = tBaseMap.Sample(SSPoint, texcoord);
    float4 blend = tBlendMap.Sample(SSPoint, texcoord);
    float4 reduction = tReductionBlendMap.Sample(SSLinear, texcoord);
    color.xyz *= blend.w;
    color.xyz += blend.xyz;
    color.xyz *= reduction.w;
    color.xyz += reduction.xyz;
    SYSTEM_DEPTHOUT O;
    O.color = float4(saturate(FToneMap(color.xyz)), color.w);
    O.color.xyz = FDithering(O.color.xyz, svposition.xy);
    O.color.w = FLuminance(O.color);
    O.depth = tDepthMap.Sample(SSPoint, texcoord).x;
    return O;
}

// object 1059
float4 PS_SystemClear(float4 svposition : SV_Position, float4 color : Color) : SV_TARGET
{
    return color;
}

// object 1060
SYSTEM_MRT2 PS_SystemClearMRT2(float4 svposition : SV_Position, float4 color : Color) : SV_TARGET
{
    SYSTEM_MRT2 O;
    O.color0 = color;
    O.color1 = color;
    return O;
}

// object 1061
SYSTEM_MRT3 PS_SystemClearMRT3(float4 svposition : SV_Position, float4 color : Color) : SV_TARGET
{
    SYSTEM_MRT3 O;
    O.color0 = color;
    O.color1 = color;
    O.color2 = color;
    return O;
}

// object 1062
SYSTEM_MRT4 PS_SystemClearMRT4(float4 svposition : SV_Position, float4 color : Color) : SV_TARGET
{
    SYSTEM_MRT4 O;
    O.color0 = color;
    O.color1 = color;
    O.color2 = color;
    O.color3 = color;
    return O;
}

// object 1063
float4 PS_SystemDepthToAlpha(float4 svposition : SV_Position, float2 texcoord : TexCoord) : SV_TARGET
{
    float4 color;
    float depth = tDepthMap.Sample(SSPoint, texcoord).x;
    color.xyz = 0.0;
    color.w = step(1e-6, depth);
    return color;
}

// object 1064
float4 PS_SystemDepthToAlphaAA(float4 svposition : SV_Position, float2 texcoord : TexCoord) : SV_TARGET
{
    float4 color;
    float2 ofs_uv;
    if (texcoord.x > 0.5)
        ofs_uv.x = -1.0 * fScreenInverseSize.x;
    else
        ofs_uv.x = fScreenInverseSize.x;
    if (texcoord.y > 0.5)
        ofs_uv.y = -1.0 * fScreenInverseSize.y;
    else
        ofs_uv.y = fScreenInverseSize.y;
    float depth = tDepthMap.Sample(SSPoint, texcoord).x;
    float depth_sub0 = tDepthMap.Sample(SSPoint, float2(texcoord.x + ofs_uv.x, texcoord.y + ofs_uv.y)).x;
    float depth_sub1 = tDepthMap.Sample(SSPoint, float2(texcoord.x, texcoord.y + ofs_uv.y)).x;
    float depth_sub2 = tDepthMap.Sample(SSPoint, float2(texcoord.x + ofs_uv.x, texcoord.y)).x;
    color.xyz = 0.0;
    color.w = step(1e-6, depth) * 0.1 + step(1e-6, depth_sub0) * 0.4 + step(1e-6, depth_sub1) * 0.25 + step(1e-6, depth_sub2) * 0.25;
    return color;
}

// object 1065
float4 PS_SystemDownSample4(SYSTEM_OUTPUT I) : SV_TARGET
{
    float4 color = tBaseMap.Sample(SSLinear, I.texcoord);
    float4 blend = tBlendMap.Sample(SSLinear, I.texcoord);
    float4 reduction = tReductionBlendMap.Sample(SSPoint, I.texcoord);
    color.xyz *= blend.w;
    color.xyz += blend.xyz;
    color.xyz *= reduction.w;
    color.xyz += reduction.xyz;
    return color;
}

// object 1066
float4 PS_SystemDownSample4Emphansis(SYSTEM_OUTPUT I) : SV_TARGET
{
    float4 color = tBaseMap.Sample(SSLinear, I.texcoord);
    float4 blend = tBlendMap.Sample(SSLinear, I.texcoord);
    float4 reduction = tReductionBlendMap.Sample(SSPoint, I.texcoord);
    color.xyz *= blend.w;
    color.xyz += blend.xyz;
    color.xyz *= reduction.w;
    color.xyz += reduction.xyz;
    float3 c = max(color.xyz * fHDRRelativeEncode - 1, 0);
    c *= c;
    c *= c;
    color.xyz += c * fHDRRelativeDecode * fHDREmphasis;
    return color;
}

// object 1067
float4 PS_SystemDownSample4HDR(SYSTEM_OUTPUT I) : SV_TARGET
{
    float3 c0;
    float3 c1;
    float3 c2;
    float3 c3;
    {
        c0 = tBaseMap.Sample(SSPoint, I.texcoord, int2(0, 0));
    }
    {
        c1 = tBaseMap.Sample(SSPoint, I.texcoord, int2(0, 1));
    }
    {
        c2 = tBaseMap.Sample(SSPoint, I.texcoord, int2(1, 0));
    }
    {
        c3 = tBaseMap.Sample(SSPoint, I.texcoord, int2(1, 1));
    }
    return float4((c0 + c1 + c2 + c3) * 0.25, 1);
}

// object 1068
float4 PS_SystemDownSample16(SYSTEM_OUTPUT I) : SV_TARGET
{
    float4 c0 = tBaseMap.Sample(SSLinear, I.texcoord);
    float4 c1 = tBaseMap.Sample(SSLinear, I.texcoord1);
    float4 c2 = tBaseMap.Sample(SSLinear, I.texcoord2);
    float4 c3 = tBaseMap.Sample(SSLinear, I.texcoord3);
    float4 blend0 = tBlendMap.Sample(SSLinear, I.texcoord);
    float4 blend1 = tBlendMap.Sample(SSLinear, I.texcoord1);
    float4 blend2 = tBlendMap.Sample(SSLinear, I.texcoord2);
    float4 blend3 = tBlendMap.Sample(SSLinear, I.texcoord3);
    float4 reduction0 = tReductionBlendMap.Sample(SSLinear, I.texcoord);
    float4 reduction1 = tReductionBlendMap.Sample(SSLinear, I.texcoord1);
    float4 reduction2 = tReductionBlendMap.Sample(SSLinear, I.texcoord2);
    float4 reduction3 = tReductionBlendMap.Sample(SSLinear, I.texcoord3);
    c0.xyz *= blend0.w;
    c0.xyz += blend0.xyz;
    c1.xyz *= blend1.w;
    c1.xyz += blend1.xyz;
    c2.xyz *= blend2.w;
    c2.xyz += blend2.xyz;
    c3.xyz *= blend3.w;
    c3.xyz += blend3.xyz;
    c0.xyz *= reduction0.w;
    c0.xyz += reduction0.xyz;
    c1.xyz *= reduction1.w;
    c1.xyz += reduction1.xyz;
    c2.xyz *= reduction2.w;
    c2.xyz += reduction2.xyz;
    c3.xyz *= reduction3.w;
    c3.xyz += reduction3.xyz;
    return (c0 + c1 + c2 + c3) * 0.25;
}

// object 1069
float4 PS_SystemOcclusionConvertZ(SYSTEM_OUTPUT I) : SV_TARGET
{
    float depth = tDepthMap.Sample(SSPoint, I.texcoord).x;
    return float4(depth, 0.0, 0.0, 0.0);
}

// object 1070
float4 PS_SystemPS3AACopy(SYSTEM_OUTPUT I) : SV_TARGET
{
    float2 du = float2(0.0001, 0.0);
    float4 c = tBaseMap.Sample(SSLinear, I.texcoord + du);
    return c;
}

// object 1071
SYSTEM_DEPTHOUT PS_SystemPS3AADepthCopy(float4 svposition : SV_Position, float2 texcoord : TexCoord)
{
    SYSTEM_DEPTHOUT O = (SYSTEM_DEPTHOUT)0;
    float2 d0 = tDepthMap.Sample(SSPoint, texcoord - float2(0.25 / 2560.0, 0.25 / 720.0).x);
    float2 d1 = tDepthMap.Sample(SSPoint, texcoord + float2(0.25 / 2560.0, 0.25 / 720.0).x);
    O.depth = (d0 + d1) / 2.0;
    return O;
}

// object 1072
SYSTEM_DEPTHOUT PS_SystemPS3ZcullReload(float4 svposition : SV_Position)
{
    SYSTEM_DEPTHOUT O = (SYSTEM_DEPTHOUT)1.0;
    return O;
}

// object 1073
float4 PS_SystemClearStencilRouting(float4 svposition : SV_Position) : SV_TARGET
{
    float2 b = fmod(floor(svposition.xy), 2.0);
    if (b.x != fStencilRoutingIndex.x || b.y != fStencilRoutingIndex.y)
    {
        discard;
    }
    return 0.0;
}

// object 1074
float4 PS_SystemFillStencilRouting(float4 svposition : SV_Position) : SV_TARGET
{
    float2 b = fmod(floor(svposition.xy), 2.0);
    float s = 1.0 / 255.0;
    s += b.x != 0.0 ? 1.0 / 255.0 : 0.0;
    s += b.y != 0.0 ? 2.0 / 255.0 : 0.0;
    return float4(s.xxxx);
}

// object 1075
void FAlphaTest(inout float alpha)
{
}

// object 1076
void FAlphaTestAlways(inout float alpha)
{
}

// object 1077
void FAlphaTestNever(inout float alpha)
{
    discard;
}

// object 1078
void FAlphaTestGreater(inout float alpha)
{
    if (alpha <= fAlphaRef)
        discard;
}

// object 1079
void FAlphaTestGreaterEqual(inout float alpha)
{
    if (alpha < fAlphaRef)
        discard;
}

// object 1080
void FAlphaTestLess(inout float alpha)
{
    if (alpha >= fAlphaRef)
        discard;
}

// object 1081
void FAlphaTestLessEqual(inout float alpha)
{
    if (alpha > fAlphaRef)
        discard;
}

// object 1082
void FAlphaTestEqual(inout float alpha)
{
    if (alpha != fAlphaRef)
        discard;
}

// object 1083
void FAlphaTestNotEqual(inout float alpha)
{
    if (alpha == fAlphaRef)
        discard;
}

// object 1084
void FAlphaToCoverageROP(inout float alpha)
{
    alpha = alpha * fAlphaToCoverageScale - fAlphaRef;
}

// object 1085
void FAlphaToCoverage(inout float alpha)
{
    FAlphaToCoverageROP(alpha);
    clip(alpha);
}

// object 1086
float4 encodeSRGB(float4 v)
{
    v.xyz = sqrt(v.xyz);
    return v;
}

// object 1087
float4 FOutputEncode(float4 color, float depth)
{
    return color;
}

// object 1088
float4 FOutputEncodeNone(float4 color, float depth)
{
    return color;
}

// object 1089
float4 FOutputEncodeZero(float4 color, float depth)
{
    return 0;
}

// object 1090
float4 FOutputEncodeDepth24(float4 color, float depth)
{
    const float3 bitShift = float3(1.0, 255.0, 255.0 * 255.0);
    const float3 bitMask = float3(1.0 / 255.0, 1.0 / 255.0, 0.0);
    float3 enc = frac(bitShift * depth);
    enc.xyz -= enc.yzz * bitMask;
    return float4(enc.xyz, fStencilRef);
}

// object 1091
float4 FOutputEncodeRCRGB(float4 color, float depth)
{
    color.xyz *= fHDRCompressEncode;
    return color;
}

// object 1092
float4 FOutputEncodeRRRGB(float4 color, float depth)
{
    color.xyz *= fHDRRelativeEncode;
    return color;
}

// object 1093
float4 FOutputEncodeRGBI(float4 color, float depth)
{
    float y = max(1.0 / max(max(max(color.x, color.y), color.z), 1), 0.01);
    color.xyz *= y;
    return float4(color.x, color.y, color.z, y);
}

// object 1094
float4 FOutputEncodeRRRGBI(float4 color, float depth)
{
    color.xyz *= fHDRRelativeEncode;
    float y = max(1.0 / max(max(max(color.x, color.y), color.z), 1), 0.01);
    color.xyz *= y;
    return float4(color.x, color.y, color.z, y);
}

// object 1095
float4 FOutputEncodeNormal(float4 color, float depth)
{
    color.xyz = normalize(color.xyz) * 0.5 + 128.0 / 255.0;
    return color;
}

// object 1096
float4 FOutputEncodeVariance(float4 color, float depth)
{
    return float4(color.xy, 0, 1);
}

// object 1097
float4 FOutputEncodeSRGBRCRGB(float4 color, float depth)
{
    color.xyz *= fHDRCompressEncode;
    return encodeSRGB(color);
}

// object 1098
float4 FOutputEncodeSRGBRRRGBI(float4 color, float depth)
{
    color.xyz *= fHDRRelativeEncode;
    float y = max(1.0 / max(max(max(color.x, color.y), color.z), 1), 0.01);
    color.xyz *= y;
    return encodeSRGB(float4(color.x, color.y, color.z, y));
}

// object 1099
float4 FOutputEncodeSRGBRRRGB(float4 color, float depth)
{
    color.xyz *= fHDRRelativeEncode;
    return encodeSRGB(color);
}

// object 1100
float4 FOutputEncodeSRGB(float4 color, float depth)
{
    return encodeSRGB(color);
}

// object 1101
float4 FOutputEncodeSRGBRGBI(float4 color, float depth)
{
    float y = max(1.0 / max(max(max(color.x, color.y), color.z), 1), 0.01);
    color.xyz *= y;
    return encodeSRGB(float4(color.x, color.y, color.z, y));
}

// object 1102
float4 decodeSRGB(float4 vi)
{
    float4 v = vi;
    v.xyz *= v.xyz;
    return v;
}

// object 1103
float FProcedural1D1E0(float v)
{
    return tProcedural1D0.Sample(SSProcedural, v).x;
}

// object 1104
float FProcedural1D1E1(float v)
{
    return tProcedural1D1.Sample(SSProcedural, v).x;
}

// object 1105
float FProcedural1D1E2(float v)
{
    return tProcedural1D2.Sample(SSProcedural, v).x;
}

// object 1106
float FProcedural1D1E3(float v)
{
    return tProcedural1D3.Sample(SSProcedural, v).x;
}

// object 1107
float2 FProcedural1D2E0(float v)
{
    return tProcedural1D0.Sample(SSProcedural, v).xy;
}

// object 1108
float2 FProcedural1D2E1(float v)
{
    return tProcedural1D1.Sample(SSProcedural, v).xy;
}

// object 1109
float2 FProcedural1D2E2(float v)
{
    return tProcedural1D2.Sample(SSProcedural, v).xy;
}

// object 1110
float2 FProcedural1D2E3(float v)
{
    return tProcedural1D3.Sample(SSProcedural, v).xy;
}

// object 1111
float3 FProcedural1D3E0(float v)
{
    return tProcedural1D0.Sample(SSProcedural, v).xyz;
}

// object 1112
float3 FProcedural1D3E1(float v)
{
    return tProcedural1D1.Sample(SSProcedural, v).xyz;
}

// object 1113
float3 FProcedural1D3E2(float v)
{
    return tProcedural1D2.Sample(SSProcedural, v).xyz;
}

// object 1114
float3 FProcedural1D3E3(float v)
{
    return tProcedural1D3.Sample(SSProcedural, v).xyz;
}

// object 1115
float4 FProcedural1D4E0(float v)
{
    return tProcedural1D0.Sample(SSProcedural, v);
}

// object 1116
float4 FProcedural1D4E1(float v)
{
    return tProcedural1D1.Sample(SSProcedural, v);
}

// object 1117
float4 FProcedural1D4E2(float v)
{
    return tProcedural1D2.Sample(SSProcedural, v);
}

// object 1118
float4 FProcedural1D4E3(float v)
{
    return tProcedural1D3.Sample(SSProcedural, v);
}

// object 1119
float FProcedural2D1E0(float2 v)
{
    return tProcedural2D0.Sample(SSProcedural, v).x;
}

// object 1120
float FProcedural2D1E1(float2 v)
{
    return tProcedural2D1.Sample(SSProcedural, v).x;
}

// object 1121
float FProcedural2D1E2(float2 v)
{
    return tProcedural2D2.Sample(SSProcedural, v).x;
}

// object 1122
float FProcedural2D1E3(float2 v)
{
    return tProcedural2D3.Sample(SSProcedural, v).x;
}

// object 1123
float2 FProcedural2D2E0(float2 v)
{
    return tProcedural2D0.Sample(SSProcedural, v).xy;
}

// object 1124
float2 FProcedural2D2E1(float2 v)
{
    return tProcedural2D1.Sample(SSProcedural, v).xy;
}

// object 1125
float2 FProcedural2D2E2(float2 v)
{
    return tProcedural2D2.Sample(SSProcedural, v).xy;
}

// object 1126
float2 FProcedural2D2E3(float2 v)
{
    return tProcedural2D3.Sample(SSProcedural, v).xy;
}

// object 1127
float3 FProcedural2D3E0(float2 v)
{
    return tProcedural2D0.Sample(SSProcedural, v).xyz;
}

// object 1128
float3 FProcedural2D3E1(float2 v)
{
    return tProcedural2D1.Sample(SSProcedural, v).xyz;
}

// object 1129
float3 FProcedural2D3E2(float2 v)
{
    return tProcedural2D2.Sample(SSProcedural, v).xyz;
}

// object 1130
float3 FProcedural2D3E3(float2 v)
{
    return tProcedural2D3.Sample(SSProcedural, v).xyz;
}

// object 1131
float4 FProcedural2D4E0(float2 v)
{
    return tProcedural2D0.Sample(SSProcedural, v);
}

// object 1132
float4 FProcedural2D4E1(float2 v)
{
    return tProcedural2D1.Sample(SSProcedural, v);
}

// object 1133
float4 FProcedural2D4E2(float2 v)
{
    return tProcedural2D2.Sample(SSProcedural, v);
}

// object 1134
float4 FProcedural2D4E3(float2 v)
{
    return tProcedural2D3.Sample(SSProcedural, v);
}

// object 1135
PROCEDURAL_TEXTURE_OUT VS_ProceduralTexture(float2 position : Position)
{
    PROCEDURAL_TEXTURE_OUT O = (PROCEDURAL_TEXTURE_OUT)0;
    O.position = float4(position * 2 - 1, 0, 1);
    O.texcoord = position.xy;
    O.texcoord.y = 1.0 - position.y;
    return O;
}

// object 1136
float FProcedural1E(float2 v)
{
    return 0;
}

// object 1137
float2 FProcedural2E(float2 v)
{
    return 0;
}

// object 1138
float3 FProcedural3E(float2 v)
{
    return 0;
}

// object 1139
float4 FProcedural4E(float2 v)
{
    return 0;
}

// object 1140
float4 PS_ProceduralTextureUnorm(PROCEDURAL_TEXTURE_OUT I) : SV_TARGET
{
    float4 O = 0;
    O += float4(FProcedural1E(I.texcoord), 0, 0, 0);
    O += float4(FProcedural2E(I.texcoord), 0, 0);
    O += float4(FProcedural3E(I.texcoord), 0);
    O += float4(FProcedural4E(I.texcoord));
    return O;
}

// object 1141
float4 PS_ProceduralTextureSnorm(PROCEDURAL_TEXTURE_OUT I) : SV_TARGET
{
    float4 O = 0;
    O += float4(FProcedural1E(I.texcoord * 2 - 1), 0, 0, 0);
    O += float4(FProcedural2E(I.texcoord * 2 - 1), 0, 0);
    O += float4(FProcedural3E(I.texcoord * 2 - 1), 0);
    O += float4(FProcedural4E(I.texcoord * 2 - 1));
    return O;
}

// object 1142
float3 FxaaFilter(float4 posPos, float2 rcpFrame)
{
    float FXAA_REDUCE_MIN = 1.0 / 128.0;
    float FXAA_REDUCE_MUL = 1.0 / 8.0;
    float FXAA_SPAN_MAX = 8.0;
    float3 rgbNW = tBaseMap.SampleLevel(SSLinear, posPos.zw, 0.0).xyz;
    float3 rgbNE = tBaseMap.SampleLevel(SSLinear, posPos.zw, 0.0, int2(1, 0)).xyz;
    float3 rgbSW = tBaseMap.SampleLevel(SSLinear, posPos.zw, 0.0, int2(0, 1)).xyz;
    float3 rgbSE = tBaseMap.SampleLevel(SSLinear, posPos.zw, 0.0, int2(1, 1)).xyz;
    float3 rgbM = tBaseMap.SampleLevel(SSLinear, posPos.xy, 0.0).xyz;
    float3 luma = float3(0.299, 0.587, 0.114);
    float lumaNW = dot(rgbNW, luma);
    float lumaNE = dot(rgbNE, luma);
    float lumaSW = dot(rgbSW, luma);
    float lumaSE = dot(rgbSE, luma);
    float lumaM = dot(rgbM, luma);
    float lumaMin = min(lumaM, min(min(lumaNW, lumaNE), min(lumaSW, lumaSE)));
    float lumaMax = max(lumaM, max(max(lumaNW, lumaNE), max(lumaSW, lumaSE)));
    float2 dir;
    dir.x = -(lumaNW + lumaNE - (lumaSW + lumaSE));
    dir.y = lumaNW + lumaSW - (lumaNE + lumaSE);
    float dirReduce = max((lumaNW + lumaNE + lumaSW + lumaSE) * (0.25 * FXAA_REDUCE_MUL), FXAA_REDUCE_MIN);
    float rcpDirMin = 1.0 / (min(abs(dir.x), abs(dir.y)) + dirReduce);
    dir = min(float2(FXAA_SPAN_MAX, FXAA_SPAN_MAX), max(float2(-FXAA_SPAN_MAX, -FXAA_SPAN_MAX), dir * rcpDirMin)) * rcpFrame.xy;
    float3 a0 = tBaseMap.SampleLevel(SSLinear, posPos.xy + dir * (1.0 / 3.0 - 0.5), 0.0).xyz;
    float3 a1 = tBaseMap.SampleLevel(SSLinear, posPos.xy + dir * (2.0 / 3.0 - 0.5), 0.0).xyz;
    float3 rgbA = 1.0 / 2.0 * (a0 + a1);
    float3 b0 = tBaseMap.SampleLevel(SSLinear, posPos.xy + dir * (0.0 / 3.0 - 0.5), 0.0).xyz;
    float3 b1 = tBaseMap.SampleLevel(SSLinear, posPos.xy + dir * (3.0 / 3.0 - 0.5), 0.0).xyz;
    float3 rgbB = rgbA * (1.0 / 2.0) + 1.0 / 4.0 * (b0 + b1);
    float lumaB = dot(rgbB, luma);
    if (lumaB < lumaMin || lumaB > lumaMax)
    {
        return rgbA;
    }
    else
    {
        return rgbB;
    }
}

// object 1143
half4 Fxaa3(float2 pos, float4 posPos, float2 rcpFrame, float4 rcpFrameOpt)
{
    half4 dir;
    dir.y = 0.0;
    half4 lumaNe = tBaseMap.SampleLevel(SSLinear, posPos.zy, 0.0);
    lumaNe.w += half(1.0 / 384.0);
    dir.x = -lumaNe.w;
    dir.z = -lumaNe.w;
    half4 lumaSw = tBaseMap.SampleLevel(SSLinear, posPos.xw, 0.0);
    dir.x += lumaSw.w;
    dir.z += lumaSw.w;
    half4 lumaNw = tBaseMap.SampleLevel(SSLinear, posPos.xy, 0.0);
    dir.x -= lumaNw.w;
    dir.z += lumaNw.w;
    half4 lumaSe = tBaseMap.SampleLevel(SSLinear, posPos.zw, 0.0);
    dir.x += lumaSe.w;
    dir.z -= lumaSe.w;
    half4 rgbyM = tBaseMap.SampleLevel(SSLinear, pos.xy, 0.0);
    half lumaMin = min(min(lumaNw.w, lumaSw.w), min(lumaNe.w, lumaSe.w));
    half lumaMax = max(max(lumaNw.w, lumaSw.w), max(lumaNe.w, lumaSe.w));
    half lumaMinM = min(lumaMin, rgbyM.w);
    half lumaMaxM = max(lumaMax, rgbyM.w);
    if (lumaMaxM - lumaMinM < max(0.05, lumaMax * 0.125))
        return rgbyM;
    half4 dir1_pos;
    dir1_pos.xy = normalize(dir.xyz).xz;
    half dirAbsMinTimesC = min(abs(dir1_pos.x), abs(dir1_pos.y)) * half(8.0);
    half4 dir2_pos;
    dir2_pos.xy = clamp(dir1_pos.xy / dirAbsMinTimesC, half(-2.0), half(2.0));
    dir1_pos.zw = pos.xy;
    dir2_pos.zw = pos.xy;
    half4 temp1N;
    temp1N.xy = dir1_pos.zw - dir1_pos.xy * rcpFrameOpt.zw;
    temp1N = tBaseMap.SampleLevel(SSLinear, temp1N.xy, 0.0);
    half4 rgby1;
    rgby1.xy = dir1_pos.zw + dir1_pos.xy * rcpFrameOpt.zw;
    rgby1 = tBaseMap.SampleLevel(SSLinear, rgby1.xy, 0.0);
    rgby1 = (temp1N + rgby1) * 0.5;
    half4 temp2N;
    temp2N.xy = dir2_pos.zw - dir2_pos.xy * rcpFrameOpt.xy;
    temp2N = tBaseMap.SampleLevel(SSLinear, temp2N.xy, 0.0);
    half4 rgby2;
    rgby2.xy = dir2_pos.zw + dir2_pos.xy * rcpFrameOpt.xy;
    rgby2 = tBaseMap.SampleLevel(SSLinear, rgby2.xy, 0.0);
    rgby2 = (temp2N + rgby2) * 0.5;
    rgby2 = (rgby2 + rgby1) * 0.5;
    bool twoTapLt = rgby2.w < lumaMin;
    bool twoTapGt = rgby2.w > lumaMax;
    if (twoTapLt || twoTapGt)
        rgby2 = rgby1;
    return rgby2;
}

// object 1144
half4 Fxaa3HQ(float2 pos, float4 posPos, float2 rcpFrame, float4 rcpFrameOpt)
{
    float lumaN = tBaseMap.SampleLevel(SSLinear, pos.xy, 0.0, int2(0, -1)).w;
    float lumaW = tBaseMap.SampleLevel(SSLinear, pos.xy, 0.0, int2(-1, 0)).w;
    float4 rgbyM = tBaseMap.SampleLevel(SSLinear, pos.xy, 0.0);
    float lumaE = tBaseMap.SampleLevel(SSLinear, pos.xy, 0.0, int2(1, 0)).w;
    float lumaS = tBaseMap.SampleLevel(SSLinear, pos.xy, 0.0, int2(0, 1)).w;
    float lumaM = rgbyM.w;
    float rangeMin = min(lumaM, min(min(lumaN, lumaW), min(lumaS, lumaE)));
    float rangeMax = max(lumaM, max(max(lumaN, lumaW), max(lumaS, lumaE)));
    float range = rangeMax - rangeMin;
    if (range < max(1.0 / 12.0, rangeMax * (1.0 / 6.0)))
        return rgbyM;
    float lumaNW = tBaseMap.SampleLevel(SSLinear, pos.xy, 0.0, int2(-1, -1)).w;
    float lumaNE = tBaseMap.SampleLevel(SSLinear, pos.xy, 0.0, int2(1, -1)).w;
    float lumaSW = tBaseMap.SampleLevel(SSLinear, pos.xy, 0.0, int2(-1, 1)).w;
    float lumaSE = tBaseMap.SampleLevel(SSLinear, pos.xy, 0.0, int2(1, 1)).w;
    float FXAA_QUALITY_SUBPIX_TRIM_SCALE = 1.0 / (1.0 - 1.0 / 4.0);
    float lumaL = (lumaN + lumaW + lumaE + lumaS) * 0.25;
    float rangeL = abs(lumaL - lumaM);
    float blendL = saturate(rangeL / range - 1.0 / 4.0) * FXAA_QUALITY_SUBPIX_TRIM_SCALE;
    blendL = min(3.0 / 4.0, blendL);
    float edgeVert = abs(lumaNW + -2.0 * lumaN + lumaNE) + 2.0 * abs(lumaW + -2.0 * lumaM + lumaE) + abs(lumaSW + -2.0 * lumaS + lumaSE);
    float edgeHorz = abs(lumaNW + -2.0 * lumaW + lumaSW) + 2.0 * abs(lumaN + -2.0 * lumaM + lumaS) + abs(lumaNE + -2.0 * lumaE + lumaSE);
    bool horzSpan = edgeHorz >= edgeVert;
    float lengthSign = horzSpan ? -rcpFrame.y : -rcpFrame.x;
    if (!horzSpan)
        lumaN = lumaW;
    if (!horzSpan)
        lumaS = lumaE;
    float gradientN = abs(lumaN - lumaM);
    float gradientS = abs(lumaS - lumaM);
    lumaN = (lumaN + lumaM) * 0.5;
    lumaS = (lumaS + lumaM) * 0.5;
    bool pairN = gradientN >= gradientS;
    if (!pairN)
        lumaN = lumaS;
    if (!pairN)
        gradientN = gradientS;
    if (!pairN)
        lengthSign *= -1.0;
    float2 posN;
    posN.x = pos.x + (horzSpan ? 0.0 : lengthSign * 0.5);
    posN.y = pos.y + (horzSpan ? lengthSign * 0.5 : 0.0);
    int FXAA_SEARCH_STEPS = 6;
    float FXAA_SEARCH_THRESHOLD = 1.0 / 4.0;
    gradientN *= FXAA_SEARCH_THRESHOLD;
    float2 posP = posN;
    float2 offNP = horzSpan ? float2(rcpFrame.x, 0.0) : float2(0.0, rcpFrame.y);
    float lumaEndN;
    float lumaEndP;
    bool doneN = 0;
    bool doneP = 0;
    posN += offNP * -1.5;
    posP += offNP * 1.5;
    for (int i = 0; i < FXAA_SEARCH_STEPS; i++)
    {
        lumaEndN = tBaseMap.SampleLevel(SSLinear, posN.xy, 0.0).w;
        lumaEndP = tBaseMap.SampleLevel(SSLinear, posP.xy, 0.0).w;
        bool doneN2 = abs(lumaEndN - lumaN) >= gradientN;
        bool doneP2 = abs(lumaEndP - lumaN) >= gradientN;
        if (doneN2 && !doneN)
            posN += offNP;
        if (doneP2 && !doneP)
            posP -= offNP;
        if (doneN2 && doneP2)
            break;
        doneN = doneN2;
        doneP = doneP2;
        if (!doneN)
            posN -= offNP * 2.0;
        if (!doneP)
            posP += offNP * 2.0;
    }
    float dstN = horzSpan ? pos.x - posN.x : pos.y - posN.y;
    float dstP = horzSpan ? posP.x - pos.x : posP.y - pos.y;
    bool directionN = dstN < dstP;
    lumaEndN = directionN ? lumaEndN : lumaEndP;
    if (lumaM - lumaN < 0.0 == lumaEndN - lumaN < 0.0)
        lengthSign = 0.0;
    float spanLength = dstP + dstN;
    dstN = directionN ? dstN : dstP;
    float subPixelOffset = 0.5 + dstN * (-1.0 / spanLength);
    subPixelOffset += blendL * (1.0 / 8.0);
    subPixelOffset *= lengthSign;
    float3 rgbF = tBaseMap.SampleLevel(SSLinear, float2(pos.x + (horzSpan ? 0.0 : subPixelOffset), pos.y + (horzSpan ? subPixelOffset : 0.0)), 0.0).xyz;
    float lumaF = dot(rgbF, float3(0.299, 0.587, 0.114)) + 1.0 / (65536.0 * 256.0);
    float lumaB = lerp(lumaF, lumaL, blendL);
    float scale = min(4.0, lumaB / lumaF);
    rgbF *= scale;
    return float4(rgbF, lumaM);
}

// object 1145
SYSTEM_OUTPUT VS_FXAA(float3 position : Position, float2 texcoord : TexCoord, float4 color : Color)
{
    SYSTEM_OUTPUT O = (SYSTEM_OUTPUT)0;
    O.position = float4(position, 1);
    O.texcoord = texcoord;
    float FXAA_SUBPIX_SHIFT = 1.0 / 4.0;
    O.texcoord1 = texcoord.xy - fScreenInverseSize.xy * (0.5 + FXAA_SUBPIX_SHIFT);
    return O;
}

// object 1146
float4 PS_FXAA(SYSTEM_OUTPUT I) : SV_TARGET
{
    float3 color = FxaaFilter(float4(I.texcoord.xy, I.texcoord1.xy), fScreenInverseSize.xy);
    return float4(color, 1.0);
}

// object 1147
SYSTEM_OUTPUT VS_FXAA3(float3 position : Position, float2 texcoord : TexCoord, float4 color : Color)
{
    SYSTEM_OUTPUT O = (SYSTEM_OUTPUT)0;
    O.position = float4(position, 1);
    O.texcoord = texcoord;
    O.texcoord1 = texcoord.xy - fScreenInverseSize.xy * 0.5;
    O.texcoord2 = texcoord.xy + fScreenInverseSize.xy * 0.5;
    return O;
}

// object 1148
float4 PS_FXAA3(SYSTEM_OUTPUT I) : SV_TARGET
{
    float2 pos = I.texcoord.xy;
    float4 posPos = float4(I.texcoord1.xy, I.texcoord2.xy);
    float2 rcpFrame = fScreenInverseSize.xy;
    float4 rcpFrameOpt = float4(2.0 * fScreenInverseSize.xy, 0.5 * fScreenInverseSize.xy);
    float4 color = Fxaa3(pos, posPos, rcpFrame, rcpFrameOpt);
    return color;
}

// object 1149
float4 PS_FXAA3HQ(SYSTEM_OUTPUT I) : SV_TARGET
{
    float2 pos = I.texcoord.xy;
    float4 posPos = float4(I.texcoord1.xy, I.texcoord2.xy);
    float2 rcpFrame = fScreenInverseSize.xy;
    float4 rcpFrameOpt = float4(2.0 * fScreenInverseSize.xy, 0.5 * fScreenInverseSize.xy);
    float4 color = Fxaa3HQ(pos, posPos, rcpFrame, rcpFrameOpt);
    return color;
}

// object 1150
DEVELOP_OUTPUT VS_Develop2D(int2 Pos : Position, float4 Col : Color, float2 TexCoord : TexCoord)
{
    DEVELOP_OUTPUT Out = (DEVELOP_OUTPUT)0;
    Out.Pos = mul(float4(Pos, 0, 1), fViewProj);
    Col.xyz = FLinearColor(Col.xyz);
    Out.Color = Col;
    Out.TexCoord = TexCoord;
    return Out;
}

// object 1151
DEVELOP_OUTPUT VS_Develop3D(float3 Pos : Position, float4 Col : Color, float2 TexCoord : TexCoord)
{
    DEVELOP_OUTPUT Out = (DEVELOP_OUTPUT)0;
    Out.Pos = mul(float4(Pos, 1), fViewProj);
    Col.xyz = FLinearColor(Col.xyz);
    Out.Color = Col;
    Out.TexCoord = TexCoord;
    return Out;
}

// object 1152
float4 getDevelopTexEdgeFont(float2 uv)
{
    float4 pixel = tBaseMap.Sample(SSDevelop, uv);
    float4 c0;
    float4 c1;
    float4 c2;
    float4 c3;
    float4 c4;
    float4 c5;
    float4 c6;
    float4 c7;
    c0 = tBaseMap.Sample(SSDevelop, uv, int2(-1, 0));
    c1 = tBaseMap.Sample(SSDevelop, uv, int2(+1, 0));
    c2 = tBaseMap.Sample(SSDevelop, uv, int2(0, -1));
    c3 = tBaseMap.Sample(SSDevelop, uv, int2(0, +1));
    c4 = tBaseMap.Sample(SSDevelop, uv, int2(-1, 1));
    c5 = tBaseMap.Sample(SSDevelop, uv, int2(+1, 1));
    c6 = tBaseMap.Sample(SSDevelop, uv, int2(-1, -1));
    c7 = tBaseMap.Sample(SSDevelop, uv, int2(-1, +1));
    float g = min((c0.x + c1.x + c2.x + c3.x + c4.x + c5.x + c6.x + c7.x) * 0.5, 1);
    return float4(pixel.x, pixel.x, pixel.x, max(g, pixel.x));
}

// object 1153
float4 getDevelopTexCubeFace(float2 uv)
{
    uv *= 2.0;
    uv -= 1.0;
    float3 vec = float3(0, 0, 0);
    [branch] switch (iDispCubeFace)
    {
        case 0:
        vec = float3(-uv.x, -uv.y, -1.0);
        vec = normalize(vec);
        break;
        case 1:
        vec = float3(uv.x, -uv.y, +1.0);
        vec = normalize(vec);
        break;
        case 2:
        vec = float3(uv.x, -1.0, -uv.y);
        vec = normalize(vec);
        break;
        case 3:
        vec = float3(uv.x, +1.0, uv.y);
        vec = normalize(vec);
        break;
        case 4:
        vec = float3(-1.0, -uv.y, uv.x);
        vec = normalize(vec);
        break;
        case 5:
        vec = float3(+1.0, -uv.y, -uv.x);
        vec = normalize(vec);
        break;
        default:
        vec = mul(fWorld, float4(uv.x, -uv.y, -1.0, 0.0));
        break;
    }
    return tCubeMap.Sample(SSDevelop, vec);
}

// object 1154
float4 getDevelopTexCubeRefrect(float2 uv)
{
    uv *= 2.0;
    uv -= 1.0;
    float len = length(uv.x * uv.x + uv.y * uv.y);
    float3 normal;
    normal.x = uv.x;
    normal.y = -uv.y;
    normal.z = sqrt(1.0 - len);
    float a;
    if (len > 1.0)
        a = 0.0;
    else
        a = 1.0;
    float3 dir = mul(fWorld, float4(reflect(float3(0, 0, -1), normalize(normal)), 0));
    return tCubeMap.Sample(SSDevelop, dir) * a;
}

// object 1155
float4 FDevelopTexture(float2 uv)
{
    return tBaseMap.Sample(SSDevelop, uv);
}

// object 1156
float4 FDevelopTexCubeFace(float2 uv)
{
    return getDevelopTexCubeFace(uv);
}

// object 1157
float4 FDevelopTexCubeRefrect(float2 uv)
{
    return getDevelopTexCubeRefrect(uv);
}

// object 1158
float4 FDevelopTexEdgeFont(float2 uv)
{
    return getDevelopTexEdgeFont(uv);
}

// object 1159
float4 getDevelopTexture(float2 uv)
{
    float4 pixel = float4(0, 0, 0, 0);
    [branch] switch (iDispMode)
    {
        case 1:
        pixel = getDevelopTexCubeFace(uv);
        break;
        case 3:
        pixel = getDevelopTexCubeRefrect(uv);
        break;
        case 2:
        pixel = getDevelopTexEdgeFont(uv);
        break;
        default:
        pixel = tBaseMap.Sample(SSDevelop, uv);
        break;
    }
    return pixel;
}

// object 1160
float4 FDevelopDecode(float4 pixel)
{
    return pixel;
}

// object 1161
float4 FDevelopDecode_R(float4 pixel)
{
    return float4(pixel.x, pixel.x, pixel.x, 1.0);
}

// object 1162
float4 FDevelopDecode_G(float4 pixel)
{
    return float4(pixel.y, pixel.y, pixel.y, 1.0);
}

// object 1163
float4 FDevelopDecode_B(float4 pixel)
{
    return float4(pixel.z, pixel.z, pixel.z, 1.0);
}

// object 1164
float4 FDevelopDecode_A(float4 pixel)
{
    return float4(pixel.w, pixel.w, pixel.w, 1.0);
}

// object 1165
float4 FDevelopDecode_RGB(float4 pixel)
{
    return float4(pixel.x, pixel.y, pixel.z, 1.0);
}

// object 1166
float4 FDevelopDecode_RGBI(float4 pixel)
{
    return float4(pixel.x, pixel.y, pixel.z, 1.0);
}

// object 1167
float4 FDevelopDecode_RGBY(float4 pixel)
{
    return float4(pixel.x, pixel.y, pixel.z, 1.0);
}

// object 1168
float4 FDevelopDecode_RGBN(float4 pixel)
{
    float4 color = pixel;
    color.xyz += 1.0;
    color.xyz *= 0.5;
    color.w = 1.0;
    return color;
}

// object 1169
float4 FDevelopDecode_Font(float4 pixel)
{
    return float4(1, 1, 1, pixel.x);
}

// object 1170
float4 PS_Develop(DEVELOP_OUTPUT Input) : SV_TARGET
{
    float4 pixel = getDevelopTexture(Input.TexCoord);
    [branch] switch (iDispChannel)
    {
        case 2:
        pixel = float4(pixel.x, pixel.x, pixel.x, 1.0);
        break;
        case 3:
        pixel = float4(pixel.y, pixel.y, pixel.y, 1.0);
        break;
        case 4:
        pixel = float4(pixel.z, pixel.z, pixel.z, 1.0);
        break;
        case 5:
        pixel = float4(pixel.w, pixel.w, pixel.w, 1.0);
        break;
        case 1:
        pixel.w = 1.0;
        break;
        case 6:
        pixel.w = 1.0;
        break;
        case 7:
        pixel.w = 1.0;
        break;
        case 8:
        pixel.xyz += 1.0;
        pixel.xyz *= 0.5;
        pixel.w = 1.0;
        break;
        case 10:
        pixel = float4(1, 1, 1, pixel.x);
        break;
        default:
        break;
    }
    return pixel * Input.Color;
}

// object 1171
float4 PS_DevelopSimple(DEVELOP_OUTPUT Input) : SV_TARGET
{
    float4 pixel = tBaseMap.Sample(SSDevelop, Input.TexCoord);
    if (iDispChannel == 10)
    {
        pixel = float4(1, 1, 1, pixel.x);
    }
    return pixel * Input.Color;
}

// object 1172
float4 PS_DevelopEdgeFont(DEVELOP_OUTPUT Input) : SV_TARGET
{
    float4 pixel = getDevelopTexEdgeFont(Input.TexCoord);
    return pixel * Input.Color;
}

// object 1173
COLLISION_OUT FCollisionSimpleVS(IA_COLLISION_VS_INPUT I)
{
    COLLISION_OUT O = (COLLISION_OUT)0;
    float3 wpos = mul(fWorld, float4(I.position.xyz, 1.0));
    O.position = mul(float4(wpos, 1.0), fViewProj);
    O.color = I.color;
    return O;
}

// object 1174
float4 FCollisionSimplePS(COLLISION_OUT I) : SV_TARGET
{
    return I.color;
}

// object 1175
float2 FWindTriangleCurve(float angle)
{
    float t = angle * 0.15915494;
    float2 tw = float2(abs(frac(t - 0.25) * 2.0 - 1.0), abs(frac(t) * 2.0 - 1.0));
    float2 curve = tw * tw * (3.0 - 2.0 * tw) * 2.0 - 1.0;
    return curve;
}

// object 1176
float2 FWindSinCosCurve(float angle)
{
    float2 curve;
    sincos(angle, curve.x, curve.y);
    return curve;
}

// object 1177
float3 FWindDirection(float3 world_position, int no)
{
    float len = dot(world_position, (float3)fWinds[no]);
    float angle = len * fWindParams[no].y + fWindParams[no].z;
    float2 power = FWindSinCosCurve(angle);
    return power.xyx * fWindParams[no].x;
}

// object 1178
float3 FWindPoint(float3 world_position, int no)
{
    float3 dir = world_position - fWinds[no].xyz;
    float len = length(dir);
    float angle = len * fWindParams[no].y + fWindParams[no].z;
    float2 power = FWindSinCosCurve(angle);
    float att = saturate(1 - len / fWinds[no].w);
    return lerp(power.xyx, normalize(dir), att * att) * fWindParams[no].x * att;
}

// object 1179
float3 FWindLine(float3 world_position, int no)
{
    float3 bottom = fWinds[no].xyz;
    float3 axis = fWinds2[no].xyz;
    float3 on_pos = world_position - bottom;
    float axis_len_sq = dot(axis, axis);
    float axis_t = saturate(dot(axis, on_pos) / axis_len_sq);
    float3 nerset_pos = axis * axis_t + bottom;
    float R = fWinds2[no].w * axis_t + fWinds[no].w;
    float3 dir = world_position - nerset_pos;
    float len = length(dir);
    float angle = len * fWindParams[no].y + fWindParams[no].z;
    float2 power = FWindSinCosCurve(angle);
    float att = saturate(1 - len / R);
    return lerp(power.xyx, normalize(dir), att * att) * fWindParams[no].x * att;
}

// object 1180
float3 FLocalWindLoopDirection(float3 world_position)
{
    float3 movement = 0;
    int i;
    for (i = fWindNum.x * 0.1; i < fWindNum.x; i++)
    {
        movement += FWindDirection(world_position, i);
    }
    return movement;
}

// object 1181
float3 FLocalWindLoopPoint(float3 world_position)
{
    float3 movement = 0;
    int i;
    for (i = fWindNum.x; i < fWindNum.y; i++)
    {
        movement += FWindPoint(world_position, i);
    }
    return movement;
}

// object 1182
float3 FLocalWindLoopLine(float3 world_position)
{
    float3 movement = 0;
    int i;
    for (i = fWindNum.y; i < fWindNum.z; i++)
    {
        movement += FWindLine(world_position, i);
    }
    return movement;
}

// object 1183
float3 FLocalWindLoopSlot0(float3 world_position)
{
    return 0;
}

// object 1184
float3 FLocalWindLoopSlot1(float3 world_position)
{
    return 0;
}

// object 1185
float3 FLocalWindLoopSlot2(float3 world_position)
{
    return 0;
}

// object 1186
float3 FLocalWindReference(float3 world_position)
{
    return FLocalWindLoopPoint(world_position) + FLocalWindLoopDirection(world_position) + FLocalWindLoopLine(world_position);
}

// object 1187
float3 FLocalWind(float3 world_position)
{
    float3 ret = (float3)0;
    ret += FLocalWindLoopSlot0(world_position);
    ret += FLocalWindLoopSlot1(world_position);
    ret += FLocalWindLoopSlot2(world_position);
    return ret * fWindDisable;
}

// object 1188
float3 FLocalWindDisable(float3 world_position)
{
    return 0;
}

// object 1189
float3 FDynamicLocalWind0(float3 world_position, int no)
{
    return (float3)0;
}

// object 1190
float3 FDynamicLocalWind1(float3 world_position, int no)
{
    return (float3)0;
}

// object 1191
float3 FDynamicLocalWind2(float3 world_position, int no)
{
    return (float3)0;
}

// object 1192
float3 FDynamicLocalWind3(float3 world_position, int no)
{
    return (float3)0;
}

// object 1193
float3 FDynamicLocalWind4(float3 world_position, int no)
{
    return (float3)0;
}

// object 1194
float3 FDynamicLocalWind5(float3 world_position, int no)
{
    return (float3)0;
}

// object 1195
float3 FDynamicLocalWind6(float3 world_position, int no)
{
    return (float3)0;
}

// object 1196
float3 FDynamicLocalWind7(float3 world_position, int no)
{
    return (float3)0;
}

// object 1197
float3 FLocalWindDirection(float3 world_position, int no)
{
    return FWindDirection(world_position, no);
}

// object 1198
float3 FLocalWindPoint(float3 world_position, int no)
{
    return FWindPoint(world_position, no);
}

// object 1199
float3 FLocalWindLine(float3 world_position, int no)
{
    return FWindLine(world_position, no);
}

// object 1200
float3 FLocalWindUnroll(float3 world_position)
{
    float3 movement = (float3)0;
    movement += FDynamicLocalWind0(world_position, 0);
    movement += FDynamicLocalWind1(world_position, 1);
    movement += FDynamicLocalWind2(world_position, 2);
    movement += FDynamicLocalWind3(world_position, 3);
    movement += FDynamicLocalWind4(world_position, 4);
    movement += FDynamicLocalWind5(world_position, 5);
    movement += FDynamicLocalWind6(world_position, 6);
    movement += FDynamicLocalWind7(world_position, 7);
    return movement;
}

// object 1201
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
    mc.eye_dir = normalize(wposition - fCameraPos);
    mc.reflect_dir = reflect(mc.eye_dir, normal);
    mc.albedo = 1;
    mc.shininess = 1;
    mc.transparency = 1;
    mc.ambient_occlusion = 1;
    mc.occlusion = 1;
    mc.fresnel = 1;
    mc.uv_screen = svposition.xy * fScreenInverseSize;
    mc.global_transparency = 1;
    mc.tangent_primary = tangent;
    mc.tangent_secondary = tangent;
    return mc;
}

// object 1202
int FSampleCount()
{
    return 0;
}

// object 1203
int FSampleCount1()
{
    return 1;
}

// object 1204
int FSampleCount2()
{
    return 2;
}

// object 1205
int FSampleCount3()
{
    return 3;
}

// object 1206
int FSampleCount4()
{
    return 4;
}

// object 1207
int FSampleCount5()
{
    return 5;
}

// object 1208
int FSampleCount6()
{
    return 6;
}

// object 1209
int FSampleCount7()
{
    return 7;
}

// object 1210
int FSampleCount8()
{
    return 8;
}

// object 1211
int FSampleCount9()
{
    return 9;
}

// object 1212
int FSampleCount10()
{
    return 10;
}

// object 1213
int FSampleCount11()
{
    return 11;
}

// object 1214
int FSampleCount12()
{
    return 12;
}

// object 1215
int FSampleCount13()
{
    return 13;
}

// object 1216
int FSampleCount14()
{
    return 14;
}

// object 1217
int FSampleCount15()
{
    return 15;
}

// object 1218
int FSampleCount16()
{
    return 16;
}

// object 1219
int FSampleCount17()
{
    return 17;
}

// object 1220
int FSampleCount18()
{
    return 18;
}

// object 1221
int FSampleCount19()
{
    return 19;
}

// object 1222
int FSampleCount20()
{
    return 20;
}

// object 1223
int FSampleCount21()
{
    return 21;
}

// object 1224
int FSampleCount22()
{
    return 22;
}

// object 1225
int FSampleCount23()
{
    return 23;
}

// object 1226
int FSampleCount24()
{
    return 24;
}

// object 1227
int FSampleCount25()
{
    return 25;
}

// object 1228
int FSampleCount26()
{
    return 26;
}

// object 1229
int FSampleCount27()
{
    return 27;
}

// object 1230
int FSampleCount28()
{
    return 28;
}

// object 1231
int FSampleCount29()
{
    return 29;
}

// object 1232
int FSampleCount30()
{
    return 30;
}

// object 1233
int FSampleCount31()
{
    return 31;
}

// object 1234
int FSampleCount32()
{
    return 32;
}

// object 1235
float2 FFilterTexcoord(IA_FILTER I)
{
    return I.texcoord0;
}

// object 1236
float2 FFilterScreenTexcoord(IA_FILTER I)
{
    return clamp((I.position + fScreenOffset) * fScreenScale, fFilterUVMin, fFilterUVMax);
}

// object 1237
float4 FFilterCopy(FILTER_INPUT I)
{
    return tBaseMap.Sample(SSFilter, I.texcoord);
}

// object 1238
float4 FFilterCopyColor(FILTER_INPUT I)
{
    return float4(tBaseMap.Sample(SSFilter, I.texcoord).xyz * I.color.xyz, I.color.w);
}

// object 1239
FILTER_OUT VS_Filter(IA_FILTER I)
{
    FILTER_OUT O = (FILTER_OUT)0;
    O.svposition = float4(I.position, 0, 1);
    O.texcoord = FFilterTexcoord(I);
    O.color = I.color;
    O.sposition = I.position;
    O.texcoord1 = I.texcoord1;
    return O;
}

// object 1240
float4 PS_Filter(FILTER_OUT I) : SV_TARGET
{
    FILTER_INPUT F = (FILTER_INPUT)0;
    F.svposition = I.svposition;
    F.texcoord = I.texcoord;
    F.texcoord1 = I.texcoord1;
    F.color = I.color;
    F.sposition = I.sposition;
    F.texcoord1 = I.texcoord1;
    float Z = tDepthMap.Sample(SSPoint, I.texcoord);
    float4 wpos = mul(float4(I.sposition.xy, Z, 1), fViewProjI);
    F.wposition = wpos.xyz / wpos.w;
    F.screendepth = Z;
    F.viewdepth = calcViewDepth(Z);
    float3 ev = F.wposition - fCameraPos;
    F.viewdist = length(ev);
    F.viewdir = normalize(ev);
    return FFilterCopy(F);
}

// object 1241
SYSTEM_DEPTHOUT PS_FilterDepth(FILTER_OUT I)
{
    FILTER_INPUT F = (FILTER_INPUT)0;
    F.svposition = I.svposition;
    F.texcoord = I.texcoord;
    F.texcoord1 = I.texcoord1;
    F.color = I.color;
    F.sposition = I.sposition;
    F.texcoord1 = I.texcoord1;
    float Z = tDepthMap.Sample(SSPoint, I.texcoord);
    float4 wpos = mul(float4(I.sposition.xy, Z, 1), fViewProjI);
    F.wposition = wpos.xyz / wpos.w;
    F.screendepth = Z;
    F.viewdepth = calcViewDepth(Z);
    float3 ev = F.wposition - fCameraPos;
    F.viewdist = length(ev);
    F.viewdir = normalize(ev);
    SYSTEM_DEPTHOUT O = (SYSTEM_DEPTHOUT)0;
    O.color = FFilterCopy(F);
    O.depth = Z;
    return O;
}

// object 1242
float4 FFilterComposite(FILTER_INPUT I)
{
    float4 c = tBaseMap.Sample(SSLinear, I.texcoord);
    float cb = dot(float4(c.xyz, 1), float4(-0.16874, -0.33126, 0.5, 0.5));
    float cr = dot(float4(c.xyz, 1), float4(0.5, -0.41869, -0.08131, 0.5));
    float y = tFilterTempMap1.Sample(SSPoint, I.texcoord).x;
    c.x = y;
    c.x += 1.402 * (cr - 0.5);
    c.y = y;
    c.y -= 0.34414 * (cb - 0.5);
    c.y -= 0.71414 * (cr - 0.5);
    c.z = y;
    c.z += 1.772 * (cb - 0.5);
    return c;
}

// object 1243
float4 FBlendFog(float4 color, FOG_OUT I, float3 diffuse = float3(0.0, 0.0, 0.0))
{
    return float4(color.xyz * I.mulfactor + I.addfactor, color.w);
}

// object 1244
float4 FBlendFogDiffuse(float4 color, FOG_OUT I, float3 diffuse = float3(0.0, 0.0, 0.0))
{
    return float4(color.xyz * min(I.mulfactor + diffuse * fFogDiffuseBlend, 1) + I.addfactor, color.w);
}

// object 1245
float4 FBlendFogModulate(float4 color, FOG_OUT I, float3 diffuse = float3(0.0, 0.0, 0.0))
{
    return float4(color.xyz * lerp(1.0, I.mulfactor, fBlendFogMulRate) + I.addfactor * fBlendFogAddRate, color.w);
}

// object 1246
void FHeightFog(inout FOG_OUT IO, float3 wposition, float4 svposition)
{
}

// object 1247
void FHeightFogVTF(inout FOG_OUT IO, float3 wposition, float4 svposition)
{
}

// object 1248
void FHeightFogWorldY(inout FOG_OUT IO, float3 wposition, float4 svposition)
{
    float dist = wposition.y;
    float effect = saturate((dist - fFogHStart) * fFogHInvRange) * fFogHDensity;
    float3 addfactor = fFogHColor * effect;
    float3 mulfactor = 1.0 - effect;
    IO.effect = max(IO.effect, effect);
    IO.addfactor = IO.addfactor * mulfactor + addfactor;
    IO.mulfactor *= mulfactor;
}

// object 1249
void FHeightFogDistance(inout FOG_OUT IO, float3 wposition, float4 svposition)
{
    float dd = wposition.y - fFogHStart;
    [branch] if (dd < 0)
    {
        float3 ray = fCameraPos - wposition;
        float3 dir = normalize(ray);
        float ip = dir.y;
        float t = -(1.0 / ip) * dd;
        float dist = length(t * dir);
        float density = saturate((wposition.y + dd * 0.5 - fFogHStart) * fFogHInvRange) * fFogHDensity;
        float effect = saturate(dist * abs(fFogHInvRange)) * density;
        float3 addfactor = fFogHColor * effect;
        float3 mulfactor = 1.0 - effect;
        IO.effect = max(IO.effect, effect);
        IO.addfactor = IO.addfactor * mulfactor + addfactor;
        IO.mulfactor *= mulfactor;
    }
}

// object 1250
void FHeightFogVolume(inout FOG_OUT IO, float3 wposition, float4 svposition)
{
    float dd = wposition.y - fFogHStart;
    [branch] if (dd < 0)
    {
        float3 ray = fCameraPos - wposition;
        float3 dir = normalize(ray);
        float ip = dir.y;
        float t = min(abs(1.0 / ip * dd), length(ray));
        float3 wdir = t * dir;
        float2 wuv = wposition.xz * fFogHUVScale + fFogHUVOffset;
        float wht = (wposition.y - fFogHStart) * fFogHInvRange;
        wdir *= float3(fFogHUVScale, fFogHInvRange, fFogHUVScale);
        float lv = min(log2(length(wdir.xz) * fFogHSlopeBias), 4);
        float density;
        density = tFogVolumeMap.SampleLevel(SSWrapLinear, wuv + wdir.xz * 0.0, lv).y * saturate(wht + wdir.y * 0.0);
        density += tFogVolumeMap.SampleLevel(SSWrapLinear, wuv + wdir.xz * 0.25, lv).y * saturate(wht + wdir.y * 0.25);
        density += tFogVolumeMap.SampleLevel(SSWrapLinear, wuv + wdir.xz * 0.5, lv).y * saturate(wht + wdir.y * 0.5);
        density += tFogVolumeMap.SampleLevel(SSWrapLinear, wuv + wdir.xz * 0.75, lv).y * saturate(wht + wdir.y * 0.75);
        density += tFogVolumeMap.SampleLevel(SSWrapLinear, wuv + wdir.xz * 1.0, lv).y * saturate(wht + wdir.y * 1.0);
        density *= 1.0 / 5.0;
        float effect = saturate(density * fFogHDensity);
        float3 addfactor = fFogHColor * effect;
        float3 mulfactor = 1.0 - effect;
        IO.effect = max(IO.effect, effect);
        IO.addfactor = IO.addfactor * mulfactor + addfactor;
        IO.mulfactor *= mulfactor;
    }
}

// object 1251
void FHeightFogModelSimple(inout FOG_OUT IO, float3 wposition, float4 svposition)
{
    float2 SCR = svposition.xy * fScreenInverseSize;
    float Z = tFogFrontDepth.SampleLevel(SSPoint, SCR, 0, 0);
    if (Z < 1)
    {
        float4 fpos = mul(float4(0, 0, Z, 1), fProjI);
        float fog_z = -(fpos.z / fpos.w);
        float model_z = dot(wposition - fCameraPos, fCameraDir);
        float dis = max(model_z - fog_z, 0);
        float2 uv = wposition.xz * fFogHUVScale + fFogHUVOffset;
        float4 fog_col = tFogVolumeMap.Sample(SSWrapLinear, uv);
        float effect = saturate(fog_col.x * fFogHDensity * dis);
        float3 addfactor = effect * fFogHColor;
        float3 mulfactor = 1 - effect;
        IO.effect = max(IO.effect, effect);
        IO.addfactor = IO.addfactor * mulfactor + addfactor;
        IO.mulfactor *= mulfactor;
    }
}

// object 1252
void FHeightFogModelSimpleVTF(inout FOG_OUT IO, float3 wposition, float4 svposition)
{
    float2 SCR = svposition.xy * fScreenInverseSize;
    float Z = tFogFrontDepthSmall.SampleLevel(SSPoint, SCR, 0, 0).x;
    if (Z < 1)
    {
        float4 fpos = mul(float4(0, 0, Z, 1), fProjI);
        float fog_z = -(fpos.z / fpos.w);
        float model_z = dot(wposition - fCameraPos, fCameraDir);
        float dis = max(model_z - fog_z, 0);
        float2 uv = wposition.xz * fFogHUVScale + fFogHUVOffset;
        float effect = saturate(fFogHDensity * dis);
        float3 addfactor = effect * fFogHColor;
        float3 mulfactor = 1 - effect;
        IO.effect = max(IO.effect, effect);
        IO.addfactor = IO.addfactor * mulfactor + addfactor;
        IO.mulfactor *= mulfactor;
    }
}

// object 1253
void FHeightFogModel(inout FOG_OUT IO, float3 wposition, float4 svposition)
{
    float2 SCR = svposition.xy * fScreenInverseSize;
    float Z = tFogFrontDepth.SampleLevel(SSPoint, SCR, 0, 0);
    if (Z < 1)
    {
        float4 fpos = mul(float4(0, 0, Z, 1), fProjI);
        float fog_z = -(fpos.z / fpos.w);
        float model_z = dot(wposition - fCameraPos, fCameraDir);
        float z = tFogBackDepth.SampleLevel(SSPoint, SCR, 0, 0);
        fpos = mul(float4(SCR * float2(2, -2) + float2(-1, 1), z, 1), fViewProjI);
        fpos /= fpos.w;
        float fog_end_z = dot(fpos.xyz - fCameraPos, fCameraDir);
        float3 model_pos = fog_end_z > model_z ? wposition : fpos.xyz;
        model_z = fog_end_z > model_z ? model_z : fog_end_z;
        float dis = max(model_z - fog_z, 0);
        float2 uv = model_pos.xz * fFogHUVScale + fFogHUVOffset;
        float4 fog_col = tFogVolumeMap.Sample(SSWrapLinear, uv);
        float effect = saturate(fog_col.x * fFogHDensity * dis);
        float3 addfactor = effect * fFogHColor;
        float3 mulfactor = 1 - effect;
        IO.effect = max(IO.effect, effect);
        IO.addfactor = IO.addfactor * mulfactor + addfactor;
        IO.mulfactor *= mulfactor;
    }
}

// object 1254
void FHeightFogModelVTF(inout FOG_OUT IO, float3 wposition, float4 svposition)
{
    float2 SCR = svposition.xy * fScreenInverseSize;
    float Z = tFogFrontDepthSmall.SampleLevel(SSPoint, SCR, 0, 0).x;
    if (Z < 1)
    {
        float4 fpos = mul(float4(0, 0, Z, 1), fProjI);
        float fog_z = -(fpos.z / fpos.w);
        float model_z = dot(wposition - fCameraPos, fCameraDir);
        float z = tFogBackDepthSmall.SampleLevel(SSPoint, SCR, 0, 0).x;
        fpos = mul(float4(SCR * float2(2, -2) + float2(-1, 1), z, 1), fViewProjI);
        fpos /= fpos.w;
        float fog_end_z = dot(fpos.xyz - fCameraPos, fCameraDir);
        float3 model_pos = fog_end_z > model_z ? wposition : fpos.xyz;
        model_z = fog_end_z > model_z ? model_z : fog_end_z;
        float dis = max(model_z - fog_z, 0);
        float2 uv = model_pos.xz * fFogHUVScale + fFogHUVOffset;
        float effect = saturate(fFogHDensity * dis);
        float3 addfactor = effect * fFogHColor;
        float3 mulfactor = 1 - effect;
        IO.effect = max(IO.effect, effect);
        IO.addfactor = IO.addfactor * mulfactor + addfactor;
        IO.mulfactor *= mulfactor;
    }
}

// object 1255
float FDistanceFog(float dist)
{
    return 0;
}

// object 1256
float FDistanceFogLinear(float dist)
{
    return saturate((dist - fFogStart) * fFogInvRange) * fFogDensity;
}

// object 1257
float FDistanceFogExp(float dist)
{
    return (1.0 - exp(-dist * fFogInvRange)) * fFogDensity;
}

// object 1258
float FDistanceFogExp2(float dist)
{
    float v = dist * fFogInvRange;
    return (1.0 - exp(-v * v)) * fFogDensity;
}

// object 1259
float FDistanceFogReverseExp(float dist)
{
    return exp(-1.0 / (dist * fFogInvRange)) * fFogDensity;
}

// object 1260
float FDistanceFogReverseExp2(float dist)
{
    float v = 1.0 / (dist * fFogInvRange);
    return exp(-v * v) * fFogDensity;
}

// object 1261
float FDistanceFogTable(float dist)
{
    return tFogTable.SampleLevel(SSLinear, (dist - fFogStart) * fFogInvRange, 0).w;
}

// object 1262
float FDistanceFogTableVTF(float dist)
{
    return tFogTableVTF.SampleLevel(SSPoint, (dist - fFogStart) * fFogInvRange, 0).w;
}

// object 1263
FOG_OUT FFogUber(float3 wposition, float4 svposition)
{
    float dist = svposition.w;
    FOG_OUT O = (FOG_OUT)0;
    {
        O.addfactor = float3(0, 0, 0);
        O.mulfactor = float3(1, 1, 1);
        O.effect = 0;
    }
    {
        O.effect = saturate((dist - fFogStart) * fFogInvRange) * fFogDensity;
        O.effect *= fFogLinearRate;
    }
    O.addfactor = fFogColor * O.effect;
    O.mulfactor = 1.0 - O.effect;
    {
        dist = wposition.y;
        float effect = saturate((dist - fFogHStart) * fFogHInvRange) * fFogHDensity;
        effect *= fFogWorldYRate;
        float3 addfactor = fFogHColor * effect;
        float3 mulfactor = 1.0 - effect;
        O.effect = max(O.effect, effect);
        O.addfactor = O.addfactor * mulfactor + addfactor;
        O.mulfactor *= mulfactor;
    }
    return O;
}

// object 1264
float4 FBlendFogUber(float4 color, FOG_OUT I, float3 diffuse = float3(0.0, 0.0, 0.0))
{
    float3 mulfactor = I.mulfactor;
    mulfactor = min(I.mulfactor + diffuse * fFogDiffuseBlend, 1);
    return float4(color.xyz * mulfactor + I.addfactor, color.w);
}

// object 1265
FOG_OUT FFog(float3 wposition, float4 svposition)
{
    FOG_OUT O = (FOG_OUT)0;
    O.addfactor = float3(0, 0, 0);
    O.mulfactor = float3(1, 1, 1);
    O.effect = 0;
    return O;
}

// object 1266
FOG_OUT FFogDistance(float3 wposition, float4 svposition)
{
    float dist = length(wposition - fCameraPos);
    FOG_OUT O = (FOG_OUT)0;
    O.effect = FDistanceFog(dist);
    O.addfactor = fFogColor * O.effect;
    O.mulfactor = 1.0 - O.effect;
    FHeightFog(O, wposition, svposition);
    return O;
}

// object 1267
FOG_OUT FFogDistanceEst(float3 wposition, float4 svposition)
{
    float dist = svposition.w;
    FOG_OUT O = (FOG_OUT)0;
    O.effect = FDistanceFog(dist);
    O.addfactor = fFogColor * O.effect;
    O.mulfactor = 1.0 - O.effect;
    FHeightFog(O, wposition, svposition);
    return O;
}

// object 1268
FOG_OUT FFogDistanceColorTable(float3 wposition, float4 svposition)
{
    float dist = length(wposition - fCameraPos);
    FOG_OUT O = (FOG_OUT)0;
    O.effect = FDistanceFog(dist);
    float3 color = tFogTable.SampleLevel(SSLinear, O.effect, 0).xyz * fFogColor;
    O.addfactor = color * O.effect;
    O.mulfactor = 1.0 - O.effect;
    FHeightFog(O, wposition, svposition);
    return O;
}

// object 1269
FOG_OUT FFogDistanceColorTableEst(float3 wposition, float4 svposition)
{
    float dist = svposition.w;
    FOG_OUT O = (FOG_OUT)0;
    O.effect = FDistanceFog(dist);
    float3 color = tFogTable.SampleLevel(SSLinear, O.effect, 0).xyz * fFogColor;
    O.addfactor = color * O.effect;
    O.mulfactor = 1.0 - O.effect;
    FHeightFog(O, wposition, svposition);
    return O;
}

// object 1270
FOG_OUT FFogDistanceTable(float3 wposition, float4 svposition)
{
    float dist = length(wposition - fCameraPos);
    FOG_OUT O = (FOG_OUT)0;
    float4 f = tFogTable.SampleLevel(SSLinear, (dist - fFogStart) * fFogInvRange, 0);
    O.effect = f.w;
    float3 color = f.xyz * fFogColor;
    O.addfactor = color * O.effect;
    O.mulfactor = 1.0 - O.effect;
    FHeightFog(O, wposition, svposition);
    return O;
}

// object 1271
FOG_OUT FFogDistanceTableEst(float3 wposition, float4 svposition)
{
    float dist = svposition.w;
    FOG_OUT O = (FOG_OUT)0;
    float4 f = tFogTable.SampleLevel(SSLinear, (dist - fFogStart) * fFogInvRange, 0);
    O.effect = f.w;
    float3 color = f.xyz * fFogColor;
    O.addfactor = color * O.effect;
    O.mulfactor = 1.0 - O.effect;
    FHeightFog(O, wposition, svposition);
    return O;
}

// object 1272
FOG_OUT FFogDistanceUber(float3 wposition, float4 svposition)
{
    float dist = 0.0;
    dist += length(wposition - fCameraPos) * (1.0 - fFogDistanceEstRate);
    dist += svposition.w * fFogDistanceEstRate;
    FOG_OUT O = (FOG_OUT)0;
    O.effect = FDistanceFog(dist);
    O.addfactor = fFogColor * O.effect;
    O.mulfactor = 1.0 - O.effect;
    FHeightFog(O, wposition, svposition);
    return O;
}

// object 1273
FOG_OUT FFogVTF(float3 wposition, float4 svposition)
{
    FOG_OUT O = (FOG_OUT)0;
    O.addfactor = float3(0, 0, 0);
    O.mulfactor = float3(1, 1, 1);
    O.effect = 0;
    return O;
}

// object 1274
FOG_OUT FFogVTFNone(float3 wposition, float4 svposition)
{
    FOG_OUT O = (FOG_OUT)0;
    O.addfactor = float3(0, 0, 0);
    O.mulfactor = float3(1, 1, 1);
    O.effect = 0;
    return O;
}

// object 1275
FOG_OUT FFogVTFDistance(float3 wposition, float4 svposition)
{
    float dist = length(wposition - fCameraPos);
    FOG_OUT O = (FOG_OUT)0;
    O.effect = FDistanceFog(dist);
    O.addfactor = fFogColor * O.effect;
    O.mulfactor = 1.0 - O.effect;
    FHeightFogVTF(O, wposition, svposition);
    return O;
}

// object 1276
FOG_OUT FFogVTFDistanceEst(float3 wposition, float4 svposition)
{
    float dist = svposition.w;
    FOG_OUT O = (FOG_OUT)0;
    O.effect = FDistanceFog(dist);
    O.addfactor = fFogColor * O.effect;
    O.mulfactor = 1.0 - O.effect;
    FHeightFogVTF(O, wposition, svposition);
    return O;
}

// object 1277
FOG_OUT FFogVTFDistanceColorTable(float3 wposition, float4 svposition)
{
    float dist = length(wposition - fCameraPos);
    FOG_OUT O = (FOG_OUT)0;
    O.effect = FDistanceFog(dist);
    float3 color = tFogTableVTF.SampleLevel(SSPoint, O.effect, 0).xyz * fFogColor;
    O.addfactor = color * O.effect;
    O.mulfactor = 1.0 - O.effect;
    FHeightFogVTF(O, wposition, svposition);
    return O;
}

// object 1278
FOG_OUT FFogVTFDistanceColorTableEst(float3 wposition, float4 svposition)
{
    float dist = svposition.w;
    FOG_OUT O = (FOG_OUT)0;
    O.effect = FDistanceFog(dist);
    float3 color = tFogTableVTF.SampleLevel(SSPoint, O.effect, 0).xyz * fFogColor;
    O.addfactor = color * O.effect;
    O.mulfactor = 1.0 - O.effect;
    FHeightFogVTF(O, wposition, svposition);
    return O;
}

// object 1279
FOG_OUT FFogVTFDistanceUber(float3 wposition, float4 svposition)
{
    float dist = 0.0;
    dist += length(wposition - fCameraPos) * (1.0 - fFogDistanceEstRate);
    dist += svposition.w * fFogDistanceEstRate;
    FOG_OUT O = (FOG_OUT)0;
    O.effect = FDistanceFog(dist);
    O.addfactor = fFogColor * O.effect;
    O.mulfactor = 1.0 - O.effect;
    FHeightFogVTF(O, wposition, svposition);
    return O;
}

// object 1280
FOG_OUT FFogVTFDistanceTable(float3 wposition, float4 svposition)
{
    float dist = length(wposition - fCameraPos);
    FOG_OUT O = (FOG_OUT)0;
    float4 f = tFogTableVTF.SampleLevel(SSPoint, (dist - fFogStart) * fFogInvRange, 0);
    O.effect = f.w;
    float3 color = f.xyz * fFogColor;
    O.addfactor = color * O.effect;
    O.mulfactor = 1.0 - O.effect;
    FHeightFogVTF(O, wposition, svposition);
    return O;
}

// object 1281
FOG_OUT FFogVTFDistanceTableEst(float3 wposition, float4 svposition)
{
    float dist = svposition.w;
    FOG_OUT O = (FOG_OUT)0;
    float4 f = tFogTableVTF.SampleLevel(SSPoint, (dist - fFogStart) * fFogInvRange, 0);
    O.effect = f.w;
    float3 color = f.xyz * fFogColor;
    O.addfactor = color * O.effect;
    O.mulfactor = 1.0 - O.effect;
    FHeightFogVTF(O, wposition, svposition);
    return O;
}

// object 1282
float4 FFilterColorFogBlend(FILTER_INPUT I)
{
    float4 svposition = I.svposition;
    svposition.w = I.viewdepth;
    FOG_OUT f = FFog(I.wposition, svposition);
    return float4(f.addfactor, f.mulfactor.x);
}

// object 1283
float4 FFilterColorFogComposite(FILTER_INPUT I)
{
    float4 svposition = I.svposition;
    svposition.w = I.viewdepth;
    FOG_OUT f = FFog(I.wposition, svposition);
    float4 base = tBaseMap.Sample(SSPoint, I.texcoord);
    base.xyz *= f.mulfactor.x;
    base.xyz += f.addfactor.xyz;
    return base;
}

// object 1284
float4 FFilterFogTable(FILTER_INPUT I)
{
    float nm1_x = 0;
    float n_x = 0;
    float np1_x = 0;
    float np2_x = 0;
    float nm1_y = 0;
    float n_y = 0;
    float np1_y = 0;
    float np2_y = 0;
    float xx = I.texcoord.x;
    int n = 0;
    if (xx < fHermiteParam[1].x)
    {
        n = (int)(1 - 1);
        nm1_x = 0;
        n_x = fHermiteParam[0].x;
        np1_x = fHermiteParam[1].x;
        np2_x = fHermiteParam[2].x;
        nm1_y = 0;
        n_y = fHermiteParam[0].y;
        np1_y = fHermiteParam[1].y;
        np2_y = fHermiteParam[2].y;
    }
    else
        if (xx < fHermiteParam[2].x)
        {
            n = (int)(2 - 1);
            nm1_x = fHermiteParam[0].x;
            n_x = fHermiteParam[1].x;
            np1_x = fHermiteParam[2].x;
            np2_x = fHermiteParam[3].x;
            nm1_y = fHermiteParam[0].y;
            n_y = fHermiteParam[1].y;
            np1_y = fHermiteParam[2].y;
            np2_y = fHermiteParam[3].y;
        }
        else
            if (xx < fHermiteParam[3].x)
            {
                n = (int)(3 - 1);
                nm1_x = fHermiteParam[1].x;
                n_x = fHermiteParam[2].x;
                np1_x = fHermiteParam[3].x;
                np2_x = fHermiteParam[4].x;
                nm1_y = fHermiteParam[1].y;
                n_y = fHermiteParam[2].y;
                np1_y = fHermiteParam[3].y;
                np2_y = fHermiteParam[4].y;
            }
            else
                if (xx < fHermiteParam[4].x)
                {
                    n = (int)(4 - 1);
                    nm1_x = fHermiteParam[2].x;
                    n_x = fHermiteParam[3].x;
                    np1_x = fHermiteParam[4].x;
                    np2_x = fHermiteParam[5].x;
                    nm1_y = fHermiteParam[2].y;
                    n_y = fHermiteParam[3].y;
                    np1_y = fHermiteParam[4].y;
                    np2_y = fHermiteParam[5].y;
                }
                else
                    if (xx < fHermiteParam[5].x)
                    {
                        n = (int)(5 - 1);
                        nm1_x = fHermiteParam[3].x;
                        n_x = fHermiteParam[4].x;
                        np1_x = fHermiteParam[5].x;
                        np2_x = fHermiteParam[6].x;
                        nm1_y = fHermiteParam[3].y;
                        n_y = fHermiteParam[4].y;
                        np1_y = fHermiteParam[5].y;
                        np2_y = fHermiteParam[6].y;
                    }
                    else
                        if (xx < fHermiteParam[6].x)
                        {
                            n = (int)(6 - 1);
                            nm1_x = fHermiteParam[4].x;
                            n_x = fHermiteParam[5].x;
                            np1_x = fHermiteParam[6].x;
                            np2_x = fHermiteParam[7].x;
                            nm1_y = fHermiteParam[4].y;
                            n_y = fHermiteParam[5].y;
                            np1_y = fHermiteParam[6].y;
                            np2_y = fHermiteParam[7].y;
                        }
                        else
                            if (xx < fHermiteParam[7].x)
                            {
                                n = (int)(7 - 1);
                                nm1_x = fHermiteParam[5].x;
                                n_x = fHermiteParam[6].x;
                                np1_x = fHermiteParam[7].x;
                                np2_x = 0;
                                nm1_y = fHermiteParam[5].y;
                                n_y = fHermiteParam[6].y;
                                np1_y = fHermiteParam[7].y;
                                np2_y = 0;
                            }
    float y0 = n_y;
    float y1 = np1_y;
    float dt = np1_x - n_x;
    float d0;
    float d1;
    if (n)
    {
        float ym = nm1_y;
        d0 = (y1 - (ym + (y0 - ym) * (1.0 - dt / (n_x - nm1_x)))) * 0.5;
    }
    else
    {
        d0 = y1 - y0;
    }
    if (np1_x != 1.0)
    {
        float y2 = np2_y;
        d1 = (y1 + (y2 - y1) * (dt / (np2_x - np1_x)) - y0) * 0.5;
    }
    else
    {
        d1 = y1 - y0;
    }
    float t1 = (xx - n_x) / dt;
    float t2 = t1 * t1;
    float t3 = t1 * t2;
    float v = clamp((y0 * 2 + y1 * -2 + d0 + d1) * t3 + (y0 * -3 + y1 * 3 + d0 * -2 - d1) * t2 + d0 * t1 + y0, 0, 1);
    return float4(v, v, v, v * fFogDensity);
}

// object 1285
float3x4 FJointMatrix(float index)
{
    float2 uv = float2(index * fMatrixMapScale + fMatrixMapOffset.x, fMatrixMapOffset.y);
    float3x4 mat;
    mat[0] = tMatrixMap.SampleLevel(SSPoint, uv, 0, int2(0, 0));
    mat[1] = tMatrixMap.SampleLevel(SSPoint, uv, 0, int2(1, 0));
    mat[2] = tMatrixMap.SampleLevel(SSPoint, uv, 0, int2(2, 0));
    return mat;
}

// object 1286
float3x4 FJointMatrixPF(float index)
{
    float2 uv = float2(index * fMatrixMapScale + fMatrixMapOffset.x, fMatrixMapOffset.y);
    float3x4 mat;
    mat[0] = tMatrixPFMap.SampleLevel(SSPoint, uv, 0, int2(0, 0));
    mat[1] = tMatrixPFMap.SampleLevel(SSPoint, uv, 0, int2(1, 0));
    mat[2] = tMatrixPFMap.SampleLevel(SSPoint, uv, 0, int2(2, 0));
    return mat;
}

// object 1287
float3x4 FJointMatrixFromCBuf(float index)
{
    return fJointMatrix[index];
}

// object 1288
float3x4 FJointMatrixPFFromCBuf(float index)
{
    return fJointMatrixPF[index];
}

// object 1289
float3x4 FJointMatrixExFromCBuf(float index)
{
    return fJointMatrixEx[index];
}

// object 1290
float3x4 FSkinning(SKINNING_INPUT I)
{
    return float3x4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0);
}

// object 1291
float3x4 FSkinningNone(SKINNING_INPUT I)
{
    return fWorld;
}

// object 1292
float3x4 FSkinning1Weight(SKINNING_INPUT I)
{
    float3x4 mat = FJointMatrix(I.joints[0]);
    return mat;
}

// object 1293
float3x4 FSkinning2Weight(SKINNING_INPUT I)
{
    float3x4 mat;
    mat = FJointMatrix(I.joints[0]) * I.weights[0];
    mat += FJointMatrix(I.joints[1]) * (1.0 - I.weights[0]);
    return mat;
}

// object 1294
float3x4 FSkinning4Weight(SKINNING_INPUT I)
{
    float3x4 mat;
    mat = FJointMatrix(I.joints[0]) * I.weights[0];
    mat += FJointMatrix(I.joints[1]) * I.weights[1];
    mat += FJointMatrix(I.joints[2]) * I.weights[2];
    mat += FJointMatrix(I.joints[3]) * (1.0 - (I.weights[0] + I.weights[1] + I.weights[2]));
    return mat;
}

// object 1295
float3x4 FSkinning4WeightBranch(SKINNING_INPUT I)
{
    float3x4 mat;
    mat = FJointMatrix(I.joints[0]) * I.weights[0];
    mat += FJointMatrix(I.joints[1]) * I.weights[1];
    mat += FJointMatrix(I.joints[2]) * I.weights[2];
    mat += FJointMatrix(I.joints[3]) * (1.0 - (I.weights[0] + I.weights[1] + I.weights[2]));
    return mat;
}

// object 1296
float3x4 FSkinning8Weight(SKINNING_INPUT I)
{
    float3x4 mat;
    mat = FJointMatrix(I.joints[0]) * I.weights[0];
    mat += FJointMatrix(I.joints[1]) * I.weights[1];
    mat += FJointMatrix(I.joints[2]) * I.weights[2];
    mat += FJointMatrix(I.joints[3]) * I.weights[3];
    mat += FJointMatrix(I.joints[4]) * I.weights[4];
    mat += FJointMatrix(I.joints[5]) * I.weights[5];
    mat += FJointMatrix(I.joints[6]) * I.weights[6];
    mat += FJointMatrix(I.joints[7]) * (1.0 - (I.weights[0] + I.weights[1] + I.weights[2] + I.weights[3] + I.weights[4] + I.weights[5] + I.weights[6]));
    return mat;
}

// object 1297
float3x4 FSkinning8WeightBranch(SKINNING_INPUT I)
{
    float3x4 mat;
    mat = FJointMatrix(I.joints[0]) * I.weights[0];
    mat += FJointMatrix(I.joints[1]) * I.weights[1];
    mat += FJointMatrix(I.joints[2]) * I.weights[2];
    mat += FJointMatrix(I.joints[3]) * I.weights[3];
    mat += FJointMatrix(I.joints[4]) * I.weights[4];
    mat += FJointMatrix(I.joints[5]) * I.weights[5];
    mat += FJointMatrix(I.joints[6]) * I.weights[6];
    mat += FJointMatrix(I.joints[7]) * (1.0 - (I.weights[0] + I.weights[1] + I.weights[2] + I.weights[3] + I.weights[4] + I.weights[5] + I.weights[6]));
    return mat;
}

// object 1298
float3x4 FSkinningPF(SKINNING_INPUT I)
{
    return float3x4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0);
}

// object 1299
float3x4 FSkinningPFNone(SKINNING_INPUT I)
{
    return fWorld;
}

// object 1300
float3x4 FSkinningPF1Weight(SKINNING_INPUT I)
{
    float3x4 mat = FJointMatrixPF(I.joints[0]);
    return mat;
}

// object 1301
float3x4 FSkinningPF2Weight(SKINNING_INPUT I)
{
    float3x4 mat;
    mat = FJointMatrixPF(I.joints[0]) * I.weights[0];
    mat += FJointMatrixPF(I.joints[1]) * (1.0 - I.weights[0]);
    return mat;
}

// object 1302
float3x4 FSkinningPF4Weight(SKINNING_INPUT I)
{
    float3x4 mat;
    mat = FJointMatrixPF(I.joints[0]) * I.weights[0];
    mat += FJointMatrixPF(I.joints[1]) * I.weights[1];
    mat += FJointMatrixPF(I.joints[2]) * I.weights[2];
    mat += FJointMatrixPF(I.joints[3]) * (1.0 - (I.weights[0] + I.weights[1] + I.weights[2]));
    return mat;
}

// object 1303
float3x4 FSkinningPF4WeightBranch(SKINNING_INPUT I)
{
    float3x4 mat;
    mat = FJointMatrixPF(I.joints[0]) * (1.0 - (I.weights[1] + I.weights[2] + I.weights[3]));
    mat += FJointMatrixPF(I.joints[1]) * I.weights[1];
    if (I.weights[2])
    {
        mat += FJointMatrixPF(I.joints[2]) * I.weights[2];
        mat += FJointMatrixPF(I.joints[3]) * I.weights[3];
    }
    return mat;
}

// object 1304
float3x4 FSkinningPF8Weight(SKINNING_INPUT I)
{
    float3x4 mat;
    mat = FJointMatrixPF(I.joints[0]) * I.weights[0];
    mat += FJointMatrixPF(I.joints[1]) * I.weights[1];
    mat += FJointMatrixPF(I.joints[2]) * I.weights[2];
    mat += FJointMatrixPF(I.joints[3]) * I.weights[3];
    mat += FJointMatrixPF(I.joints[4]) * I.weights[4];
    mat += FJointMatrixPF(I.joints[5]) * I.weights[5];
    mat += FJointMatrixPF(I.joints[6]) * I.weights[6];
    mat += FJointMatrixPF(I.joints[7]) * (1.0 - (I.weights[0] + I.weights[1] + I.weights[2] + I.weights[3] + I.weights[4] + I.weights[5] + I.weights[6]));
    return mat;
}

// object 1305
float3x4 FSkinningPF8WeightBranch(SKINNING_INPUT I)
{
    float3x4 mat;
    mat = FJointMatrixPF(I.joints[0]) * (1.0 - (I.weights[1] + I.weights[2] + I.weights[3] + I.weights[4] + I.weights[5] + I.weights[6] + I.weights[7]));
    mat += FJointMatrixPF(I.joints[1]) * I.weights[1];
    if (I.weights[2])
    {
        mat += FJointMatrixPF(I.joints[2]) * I.weights[2];
        mat += FJointMatrixPF(I.joints[3]) * I.weights[3];
        if (I.weights[4])
        {
            mat += FJointMatrixPF(I.joints[4]) * I.weights[4];
            mat += FJointMatrixPF(I.joints[5]) * I.weights[5];
            mat += FJointMatrixPF(I.joints[6]) * I.weights[6];
            mat += FJointMatrixPF(I.joints[7]) * I.weights[7];
        }
    }
    return mat;
}

// object 1306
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

// object 1307
float3 FSHDiffuse(float3 normal)
{
    return getSHdiffuse(normal);
}

// object 1308
float3 FSHDiffuseDisable(float3 normal)
{
    return float3(0, 0, 0);
}

// object 1309
float FDistanceAttenuation(float dist, float2 attenuation)
{
    float atten = 1.0 - min(max((dist - attenuation.x) * attenuation.y, 0.0), 1.0);
    return atten;
}

// object 1310
float FDistanceAttenuationSquareLaw(float dist, float2 attenuation)
{
    float atten = 1.0 - min(max((dist - attenuation.x) * attenuation.y, 0.0), 1.0);
    atten *= atten;
    return atten;
}

// object 1311
float getAngularAttenuation(float3 wLightDir, float3 wSpotDir, float2 spotParams, float falloff)
{
    float CosAlpha = dot(-wSpotDir, wLightDir);
    float AngularAtten = saturate((CosAlpha - spotParams.x) * spotParams.y);
    AngularAtten = pow(AngularAtten, falloff);
    return AngularAtten;
}

// object 1312
float calcLightMask(float2 mask0, float2 mask1)
{
    float2 mask = mask0 * mask1;
    return max(mask.x, mask.y);
}

// object 1313
bool FIsOutOfRange(float3 wpos, float3x4 mat)
{
    float3 lpos = mul(mat, float4(wpos, 1.0));
    float3 c = step(float3(1.0, 1.0, 1.0), abs(lpos.xyz));
    return any(c);
}

// object 1314
float4 FDeferredLightingGetClearColorLightBuffer()
{
    return float4(0.0, 0.0, 0.0, 0.0);
}

// object 1315
float4 FDeferredLightingGetClearColorLightBufferLog()
{
    return float4(1.0, 1.0, 1.0, 1.0);
}

// object 1316
float4 FDeferredLightingEncodeOutput(float4 Output)
{
    return Output;
}

// object 1317
float4 FDeferredLightingDecodeInput(float4 Input)
{
    return Input;
}

// object 1318
float4 FDeferredLightingDecodeInputExponent(float4 Input)
{
    return 32.0 * Input;
}

// object 1319
float4 FDeferredLightingDecodeInputLog(float4 Input)
{
    return min(-log2(Input), 8.0) * fDeferredLightingLogRangeCoeffDec;
}

// object 1320
float2 FDeferredLightingEncodeNormal(float3 n)
{
    n = mul(float4(n, 0), fView).xyz;
    float p = sqrt(n.z * 8 + 8);
    return float2(n.xy / p + 0.5);
}

// object 1321
float3 FDeferredLightingDecodeNormal(float2 enc)
{
    float2 fenc = enc * 4 - 2;
    float f = dot(fenc, fenc);
    float g = sqrt(1 - f / 4);
    float3 n;
    n.xy = fenc * g;
    n.z = 1 - f / 2;
    n = mul(float4(n, 0), fViewI).xyz;
    n = normalize(n);
    return n;
}

// object 1322
float3 FDeferredLightingDecodeNormalSpheremapLUT(float2 enc)
{
    float3 n = tSpheremapLutTexture.Sample(SSClampPoint, enc.xy).xyz;
    n = n * 2.0 - 1.0;
    n = mul(float4(n, 0), fViewI).xyz;
    n = normalize(n);
    return n;
}

// object 1323
float2 FDeferredLightingEncodeLinearDepth(float linearDepth)
{
    float d = log2(linearDepth + 1.0) * fCameraFarClipLog2Inv;
    const float2 bitShift = float2(1.0, 255.0);
    const float2 bitMask = float2(1.0 / 255.0, 0.0);
    float2 enc = frac(bitShift * d);
    enc.xy -= enc.yy * bitMask;
    return enc;
}

// object 1324
float FDeferredLightingDecodeLinearDepth(float2 enc)
{
    float d = dot(float2(enc.x, enc.y), float2(1.0, 1.0 / 255.0));
    d = exp2(d * fCameraFarClipLog2) - 1.0;
    return d;
}

// object 1325
LIGHT_OUTPUT setupLight(LIGHT_PARAM param, float3 dir, float atten)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    O.direction = dir;
    O.diffuse = param.fLightColor * atten;
    O.specular = O.diffuse;
    O.diffuse_enable = 1;
    O.specular_enable = 1;
    O.diffuse_back = param.fLightColor;
    return O;
}

// object 1326
LIGHT_OUTPUT setupLightBalance(LIGHT_PARAM param, float3 dir, float atten)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    float3 color = param.fLightColor * atten;
    O.direction = dir;
    O.specular = color * (2.0 - param.fLightBalance);
    O.diffuse = color * param.fLightBalance;
    O.diffuse_enable = 1;
    O.specular_enable = 1;
    O.diffuse_back = param.fLightColor * param.fLightBalance;
    return O;
}

// object 1327
LIGHT_OUTPUT setupLightSpecular(LIGHT_PARAM param, float3 dir, float atten)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    O.direction = dir;
    O.specular = param.fLightColor * atten;
    O.diffuse = float3(0, 0, 0);
    O.diffuse_enable = 0;
    O.specular_enable = 1;
    O.diffuse_back = float3(0, 0, 0);
    return O;
}

// object 1328
LIGHT_OUTPUT setupLightDiffuse(LIGHT_PARAM param, float3 dir, float atten)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    O.direction = dir;
    O.specular = float3(0, 0, 0);
    O.diffuse = param.fLightColor * atten;
    O.diffuse_enable = 1;
    O.specular_enable = 0;
    O.diffuse_back = param.fLightColor;
    return O;
}

// object 1329
LIGHT_OUTPUT FDynamicLight0(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

// object 1330
LIGHT_OUTPUT FDynamicLight1(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

// object 1331
LIGHT_OUTPUT FDynamicLight2(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

// object 1332
LIGHT_OUTPUT FDynamicLight3(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

// object 1333
LIGHT_OUTPUT FDynamicLight4(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

// object 1334
LIGHT_OUTPUT FDynamicLight5(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

// object 1335
LIGHT_OUTPUT FDynamicLight6(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

// object 1336
LIGHT_OUTPUT FDynamicLight7(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

// object 1337
LIGHT_OUTPUT FDynamicLightDL0(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

// object 1338
LIGHT_OUTPUT FDynamicLightDL1(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

// object 1339
LIGHT_OUTPUT FDynamicLightDL2(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

// object 1340
LIGHT_OUTPUT FDynamicLightDL3(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

// object 1341
LIGHT_OUTPUT FDynamicLightDL4(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

// object 1342
LIGHT_OUTPUT FDynamicLightDL5(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

// object 1343
LIGHT_OUTPUT FDynamicLightDL6(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

// object 1344
LIGHT_OUTPUT FDynamicLightDL7(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
    return O;
}

// object 1345
LIGHT_OUTPUT FInfiniteLight(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    float light_mask = 1.0 - calcLightMask(mask, float2(param.fLightMask0, param.fLightMask1));
    LIGHT_OUTPUT O = setupLight(param, param.fLightDir, light_mask);
    O.diffuse_back_enable = 1;
    return O;
}

// object 1346
LIGHT_OUTPUT FInfiniteLightB(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    float light_mask = 1.0 - calcLightMask(mask, float2(param.fLightMask0, param.fLightMask1));
    LIGHT_OUTPUT O = setupLightBalance(param, param.fLightDir, light_mask);
    O.diffuse_back_enable = 1;
    return O;
}

// object 1347
LIGHT_OUTPUT FInfiniteLightS(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    float light_mask = 1.0 - calcLightMask(mask, float2(param.fLightMask0, param.fLightMask1));
    LIGHT_OUTPUT O = setupLightSpecular(param, param.fLightDir, light_mask);
    O.diffuse_back_enable = 1;
    return O;
}

// object 1348
LIGHT_OUTPUT FInfiniteLightD(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    float light_mask = 1.0 - calcLightMask(mask, float2(param.fLightMask0, param.fLightMask1));
    LIGHT_OUTPUT O = setupLightDiffuse(param, param.fLightDir, light_mask);
    O.diffuse_back_enable = 1;
    return O;
}

// object 1349
LIGHT_OUTPUT FPointLight(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    float3 dir = param.fLightPos - wpos;
    float dist = length(dir);
    float light_mask = 1.0 - calcLightMask(mask, float2(param.fLightMask0, param.fLightMask1));
    return setupLight(param, normalize(dir), FDistanceAttenuation(dist, param.fAttenuation.xy) * light_mask);
}

// object 1350
LIGHT_OUTPUT FPointLightB(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    float3 dir = param.fLightPos - wpos;
    float dist = length(dir);
    float light_mask = 1.0 - calcLightMask(mask, float2(param.fLightMask0, param.fLightMask1));
    return setupLightBalance(param, normalize(dir), FDistanceAttenuation(dist, param.fAttenuation.xy) * light_mask);
}

// object 1351
LIGHT_OUTPUT FPointLightD(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    float3 dir = param.fLightPos - wpos;
    float dist = length(dir);
    float light_mask = 1.0 - calcLightMask(mask, float2(param.fLightMask0, param.fLightMask1));
    return setupLightDiffuse(param, normalize(dir), FDistanceAttenuation(dist, param.fAttenuation.xy) * light_mask);
}

// object 1352
LIGHT_OUTPUT FPointLightS(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    float3 dir = param.fLightPos - wpos;
    float dist = length(dir);
    float light_mask = 1.0 - calcLightMask(mask, float2(param.fLightMask0, param.fLightMask1));
    return setupLightSpecular(param, normalize(dir), FDistanceAttenuation(dist, param.fAttenuation.xy) * light_mask);
}

// object 1353
LIGHT_OUTPUT FPointLightR(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    [flatten] if (FIsOutOfRange(wpos, param.fLightRangeMat))
    {
        LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
        return O;
    }
    else
    {
        float3 dir = param.fLightPos - wpos;
        float dist = length(dir);
        float light_mask = 1.0 - calcLightMask(mask, float2(param.fLightMask0, param.fLightMask1));
        return setupLight(param, normalize(dir), FDistanceAttenuation(dist, param.fAttenuation.xy) * light_mask);
    }
}

// object 1354
LIGHT_OUTPUT FPointLightBR(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    [flatten] if (FIsOutOfRange(wpos, param.fLightRangeMat))
    {
        LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
        return O;
    }
    else
    {
        float3 dir = param.fLightPos - wpos;
        float dist = length(dir);
        float light_mask = 1.0 - calcLightMask(mask, float2(param.fLightMask0, param.fLightMask1));
        return setupLightBalance(param, normalize(dir), FDistanceAttenuation(dist, param.fAttenuation.xy) * light_mask);
    }
}

// object 1355
LIGHT_OUTPUT FPointLightDR(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    [flatten] if (FIsOutOfRange(wpos, param.fLightRangeMat))
    {
        LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
        return O;
    }
    else
    {
        float3 dir = param.fLightPos - wpos;
        float dist = length(dir);
        float light_mask = 1.0 - calcLightMask(mask, float2(param.fLightMask0, param.fLightMask1));
        return setupLightDiffuse(param, normalize(dir), FDistanceAttenuation(dist, param.fAttenuation.xy) * light_mask);
    }
}

// object 1356
LIGHT_OUTPUT FPointLightSR(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    [flatten] if (FIsOutOfRange(wpos, param.fLightRangeMat))
    {
        LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
        return O;
    }
    else
    {
        float3 dir = param.fLightPos - wpos;
        float dist = length(dir);
        float light_mask = 1.0 - calcLightMask(mask, float2(param.fLightMask0, param.fLightMask1));
        return setupLightSpecular(param, normalize(dir), FDistanceAttenuation(dist, param.fAttenuation.xy) * light_mask);
    }
}

// object 1357
LIGHT_OUTPUT FSpotLight(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    float3 dir = param.fLightPos - wpos;
    float dist = length(dir);
    dir = normalize(dir);
    float dist_attn = FDistanceAttenuation(dist, param.fAttenuation.xy);
    float ang_attn = getAngularAttenuation(dir, param.fLightDir, param.fAttenuation.zw, param.fAttenuation2.x);
    float light_mask = 1.0 - calcLightMask(mask, float2(param.fLightMask0, param.fLightMask1));
    return setupLight(param, dir, dist_attn * ang_attn * light_mask);
}

// object 1358
LIGHT_OUTPUT FSpotLightB(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    float3 dir = param.fLightPos - wpos;
    float dist = length(dir);
    dir = normalize(dir);
    float dist_attn = FDistanceAttenuation(dist, param.fAttenuation.xy);
    float ang_attn = getAngularAttenuation(dir, param.fLightDir, param.fAttenuation.zw, param.fAttenuation2.x);
    float light_mask = 1.0 - calcLightMask(mask, float2(param.fLightMask0, param.fLightMask1));
    return setupLightBalance(param, dir, dist_attn * ang_attn * light_mask);
}

// object 1359
LIGHT_OUTPUT FSpotLightD(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    float3 dir = param.fLightPos - wpos;
    float dist = length(dir);
    dir = normalize(dir);
    float dist_attn = FDistanceAttenuation(dist, param.fAttenuation.xy);
    float ang_attn = getAngularAttenuation(dir, param.fLightDir, param.fAttenuation.zw, param.fAttenuation2.x);
    float light_mask = 1.0 - calcLightMask(mask, float2(param.fLightMask0, param.fLightMask1));
    return setupLightDiffuse(param, dir, dist_attn * ang_attn * light_mask);
}

// object 1360
LIGHT_OUTPUT FSpotLightS(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    float3 dir = param.fLightPos - wpos;
    float dist = length(dir);
    dir = normalize(dir);
    float dist_attn = FDistanceAttenuation(dist, param.fAttenuation.xy);
    float ang_attn = getAngularAttenuation(dir, param.fLightDir, param.fAttenuation.zw, param.fAttenuation2.x);
    float light_mask = 1.0 - calcLightMask(mask, float2(param.fLightMask0, param.fLightMask1));
    return setupLightSpecular(param, dir, dist_attn * ang_attn * light_mask);
}

// object 1361
LIGHT_OUTPUT FSpotLightR(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    [flatten] if (FIsOutOfRange(wpos, param.fLightRangeMat))
    {
        LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
        return O;
    }
    else
    {
        float3 dir = param.fLightPos - wpos;
        float dist = length(dir);
        dir = normalize(dir);
        float dist_attn = FDistanceAttenuation(dist, param.fAttenuation.xy);
        float ang_attn = getAngularAttenuation(dir, param.fLightDir, param.fAttenuation.zw, param.fAttenuation2.x);
        float light_mask = 1.0 - calcLightMask(mask, float2(param.fLightMask0, param.fLightMask1));
        return setupLight(param, dir, dist_attn * ang_attn * light_mask);
    }
}

// object 1362
LIGHT_OUTPUT FSpotLightBR(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    [flatten] if (FIsOutOfRange(wpos, param.fLightRangeMat))
    {
        LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
        return O;
    }
    else
    {
        float3 dir = param.fLightPos - wpos;
        float dist = length(dir);
        dir = normalize(dir);
        float dist_attn = FDistanceAttenuation(dist, param.fAttenuation.xy);
        float ang_attn = getAngularAttenuation(dir, param.fLightDir, param.fAttenuation.zw, param.fAttenuation2.x);
        float light_mask = 1.0 - calcLightMask(mask, float2(param.fLightMask0, param.fLightMask1));
        return setupLightBalance(param, dir, dist_attn * ang_attn * light_mask);
    }
}

// object 1363
LIGHT_OUTPUT FSpotLightDR(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    [flatten] if (FIsOutOfRange(wpos, param.fLightRangeMat))
    {
        LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
        return O;
    }
    else
    {
        float3 dir = param.fLightPos - wpos;
        float dist = length(dir);
        dir = normalize(dir);
        float dist_attn = FDistanceAttenuation(dist, param.fAttenuation.xy);
        float ang_attn = getAngularAttenuation(dir, param.fLightDir, param.fAttenuation.zw, param.fAttenuation2.x);
        float light_mask = 1.0 - calcLightMask(mask, float2(param.fLightMask0, param.fLightMask1));
        return setupLightDiffuse(param, dir, dist_attn * ang_attn * light_mask);
    }
}

// object 1364
LIGHT_OUTPUT FSpotLightSR(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    [flatten] if (FIsOutOfRange(wpos, param.fLightRangeMat))
    {
        LIGHT_OUTPUT O = (LIGHT_OUTPUT)0;
        return O;
    }
    else
    {
        float3 dir = param.fLightPos - wpos;
        float dist = length(dir);
        dir = normalize(dir);
        float dist_attn = FDistanceAttenuation(dist, param.fAttenuation.xy);
        float ang_attn = getAngularAttenuation(dir, param.fLightDir, param.fAttenuation.zw, param.fAttenuation2.x);
        float light_mask = 1.0 - calcLightMask(mask, float2(param.fLightMask0, param.fLightMask1));
        return setupLightSpecular(param, dir, dist_attn * ang_attn * light_mask);
    }
}

// object 1365
LIGHT_OUTPUT FCapsuleLight(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    float3 pos0 = param.fLightPos;
    float3 pos1 = param.fLightDir;
    float3 dir = pos1 - pos0;
    float3 diff = wpos - pos0;
    float3 diffP1 = wpos - pos1;
    float e = dot(diff, dir);
    float sq;
    float f = dot(dir, dir);
    float f2 = dot(diff, diff);
    if (e <= 0.0)
    {
        sq = f2;
    }
    else
    {
        if (e >= f)
        {
            sq = dot(diffP1, diffP1);
        }
        else
        {
            sq = dot(diff, diff) - e * e / f;
        }
    }
    float light_mask = 1.0 - calcLightMask(mask, float2(param.fLightMask0, param.fLightMask1));
    return setupLightBalance(param, -normalize(dir), FDistanceAttenuation(sqrt(sq), param.fAttenuation.xy) * light_mask);
}

// object 1366
LIGHT_OUTPUT FCuboidLight(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    float4 pos = mul(float4(wpos, 1), param.fLightProjMat);
    pos.xyz /= pos.w;
    float2 xy_attn = smoothstep(param.fAttenuation.x, param.fAttenuation.y, abs(pos.xy * 2.0 - 1.0));
    float z_attn = smoothstep(0, param.fAttenuation.z, pos.z) * smoothstep(1, param.fAttenuation.w, pos.z);
    return setupLight(param, param.fLightDir, xy_attn.x * xy_attn.y * z_attn);
}

// object 1367
LIGHT_OUTPUT FCuboidLightB(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    float4 pos = mul(float4(wpos, 1), param.fLightProjMat);
    pos.xyz /= pos.w;
    float2 xy_attn = smoothstep(param.fAttenuation.x, param.fAttenuation.y, abs(pos.xy * 2.0 - 1.0));
    float z_attn = smoothstep(0, param.fAttenuation.z, pos.z) * smoothstep(1, param.fAttenuation.w, pos.z);
    return setupLightBalance(param, param.fLightDir, xy_attn.x * xy_attn.y * z_attn);
}

// object 1368
LIGHT_OUTPUT FCuboidLightD(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    float4 pos = mul(float4(wpos, 1), param.fLightProjMat);
    pos.xyz /= pos.w;
    float2 xy_attn = smoothstep(param.fAttenuation.x, param.fAttenuation.y, abs(pos.xy * 2.0 - 1.0));
    float z_attn = smoothstep(0, param.fAttenuation.z, pos.z) * smoothstep(1, param.fAttenuation.w, pos.z);
    return setupLightDiffuse(param, param.fLightDir, xy_attn.x * xy_attn.y * z_attn);
}

// object 1369
LIGHT_OUTPUT FCuboidLightS(LIGHT_PARAM param, float3 wpos, float2 mask)
{
    float4 pos = mul(float4(wpos, 1), param.fLightProjMat);
    pos.xyz /= pos.w;
    float2 xy_attn = smoothstep(param.fAttenuation.x, param.fAttenuation.y, abs(pos.xy * 2.0 - 1.0));
    float z_attn = smoothstep(0, param.fAttenuation.z, pos.z) * smoothstep(1, param.fAttenuation.w, pos.z);
    return setupLightSpecular(param, param.fLightDir, xy_attn.x * xy_attn.y * z_attn);
}

// object 1370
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

// object 1371
MATERIAL_CONTEXT FBRDFHalfLambert(MATERIAL_CONTEXT mc, LIGHT_OUTPUT light_param) : BRDF
{
    if (light_param.diffuse_enable)
    {
        float d = dot(mc.normal, light_param.direction);
        mc.diffuse += light_param.diffuse * lerp(max(0, d), pow(d * 0.5 + 0.5, 2.7), fHalfLambertBlendCoeff);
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

// object 1372
MATERIAL_CONTEXT FLighting(MATERIAL_CONTEXT mc) : Lighting
{
    {
        LIGHT_PARAM param = sLightParam0;
        LIGHT_OUTPUT O = FDynamicLight0(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            float4 texcoord = mul(float4(mc.wposition, 1), param.fLightProjMat);
            float3 spot_proj_col = tSpotLightTexture0.Sample(SSWrapLinear, texcoord.xy / texcoord.w).xyz;
            float3 dir = mul(float4(mc.wposition - param.fLightPos, 1), param.fLightProjMat).xyz;
            float3 point_proj_col = tPointLightTexture0.Sample(SSLinear, dir).xyz;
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
            float3 spot_proj_col = tSpotLightTexture1.Sample(SSWrapLinear, texcoord.xy / texcoord.w).xyz;
            float3 dir = mul(float4(mc.wposition - param.fLightPos, 1), param.fLightProjMat).xyz;
            float3 point_proj_col = tPointLightTexture1.Sample(SSLinear, dir).xyz;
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
            float3 spot_proj_col = tSpotLightTexture2.Sample(SSWrapLinear, texcoord.xy / texcoord.w).xyz;
            float3 dir = mul(float4(mc.wposition - param.fLightPos, 1), param.fLightProjMat).xyz;
            float3 point_proj_col = tPointLightTexture2.Sample(SSLinear, dir).xyz;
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
            float3 spot_proj_col = tSpotLightTexture3.Sample(SSWrapLinear, texcoord.xy / texcoord.w).xyz;
            float3 dir = mul(float4(mc.wposition - param.fLightPos, 1), param.fLightProjMat).xyz;
            float3 point_proj_col = tPointLightTexture3.Sample(SSLinear, dir).xyz;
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
            float3 spot_proj_col = tSpotLightTexture4.Sample(SSWrapLinear, texcoord.xy / texcoord.w).xyz;
            float3 dir = mul(float4(mc.wposition - param.fLightPos, 1), param.fLightProjMat).xyz;
            float3 point_proj_col = tPointLightTexture4.Sample(SSLinear, dir).xyz;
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
            float3 spot_proj_col = tSpotLightTexture5.Sample(SSWrapLinear, texcoord.xy / texcoord.w).xyz;
            float3 dir = mul(float4(mc.wposition - param.fLightPos, 1), param.fLightProjMat).xyz;
            float3 point_proj_col = tPointLightTexture5.Sample(SSLinear, dir).xyz;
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
            float3 spot_proj_col = tSpotLightTexture6.Sample(SSWrapLinear, texcoord.xy / texcoord.w).xyz;
            float3 dir = mul(float4(mc.wposition - param.fLightPos, 1), param.fLightProjMat).xyz;
            float3 point_proj_col = tPointLightTexture6.Sample(SSLinear, dir).xyz;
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
            float3 spot_proj_col = tSpotLightTexture7.Sample(SSWrapLinear, texcoord.xy / texcoord.w).xyz;
            float3 dir = mul(float4(mc.wposition - param.fLightPos, 1), param.fLightProjMat).xyz;
            float3 point_proj_col = tPointLightTexture7.Sample(SSLinear, dir).xyz;
            float3 pcol = spot_proj_col * point_proj_col;
            O.diffuse *= pcol;
            O.specular *= pcol;
            mc = FBRDF(mc, O);
        }
    }
    return mc;
}

// object 1373
MATERIAL_CONTEXT FLightingVS(MATERIAL_CONTEXT mc) : LightingVS
{
    {
        LIGHT_PARAM param = sLightParam0;
        LIGHT_OUTPUT O = FDynamicLight0(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam1;
        LIGHT_OUTPUT O = FDynamicLight1(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam2;
        LIGHT_OUTPUT O = FDynamicLight2(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam3;
        LIGHT_OUTPUT O = FDynamicLight3(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam4;
        LIGHT_OUTPUT O = FDynamicLight4(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam5;
        LIGHT_OUTPUT O = FDynamicLight5(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam6;
        LIGHT_OUTPUT O = FDynamicLight6(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParam7;
        LIGHT_OUTPUT O = FDynamicLight7(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    return mc;
}

// object 1374
DEFERRED_LIGHTING_RESULT FDeferredLightingSamplingLight(MATERIAL_CONTEXT mc)
{
    DEFERRED_LIGHTING_RESULT o;
    o.diffuseAndSpecular = tLightAccumulationTexture0.Sample(SSPoint, mc.uv_screen).xyzw;
    o.diffuse = o.diffuseAndSpecular.xyz;
    o.specular = tLightAccumulationTexture1.Sample(SSPoint, mc.uv_screen).xyz;
    return o;
}

// object 1375
DEFERRED_LIGHTING_RESULT FDeferredLightingSamplingLightDiscontinuityFiltering(MATERIAL_CONTEXT mc)
{
    ;
    ;
    ;
    ;
    ;
    ;
    const int2 offset[4] = {int2(0, 0), int2(2, 0), int2(0, 2), int2(2, 2)};
    float2 filterOffset = fDSFFilterOffset;
    float2 adjustmentOffset = fDSFAdjustmentOffset;
    float2 texSize = 0.5 * fScreenSize.xy;
    float2 texInvSize = fScreenInverseSize.xy / 0.5;
    float2 texPos = 0.5 * mc.svposition.xy;
    float2 sp = texPos - 1.0;
    float2 ft = fmod(sp + adjustmentOffset, 2.0);
    float2 tc = saturate((sp - ft + filterOffset + 0.5) * texInvSize);
    ft = ft * 0.5;
    float weightBilinear[4] = {(1.0 - ft.x) * (1.0 - ft.y), ft.x * (1.0 - ft.y), (1.0 - ft.x) * ft.y, ft.x * ft.y};
    float weightTotal = 1.0 / 65536.0;
    float4 c = weightTotal * FDeferredLightingGetClearColorLightBuffer();
    float4 samp0 = c;
    float4 samp1 = c;
    [unroll] for (int i = 0; i < 4; ++i)
    {
        float4 enc = tDSFBuffer.Sample(SSPoint, tc, offset[i]).xyzw;
        float depth = FDeferredLightingDecodeLinearDepth(enc.xy);
        float depthDiff = abs(depth - mc.svposition.w);
        float depthWeight = 1.0 / ((0.01 + depthDiff) * 8.0);
        float3 normal = FDeferredLightingDecodeNormal(enc.zw);
        float normalWeight = saturate(pow(dot(mc.normal, normal), 32.0));
        float weight = weightBilinear[i] * depthWeight * normalWeight;
        float4 l0 = weight * tLightAccumulationTexture0.Sample(SSPoint, tc, offset[i]).xyzw;
        float4 l1 = weight * tLightAccumulationTexture1.Sample(SSPoint, tc, offset[i]).xyzw;
        samp0 += l0;
        samp1 += l1;
        weightTotal += weight;
    }
    samp0 /= weightTotal;
    samp1 /= weightTotal;
    DEFERRED_LIGHTING_RESULT o;
    o.diffuseAndSpecular = samp0;
    o.diffuse = samp0.xyz;
    o.specular = samp1.xyz;
    return o;
}

// object 1376
DEFERRED_LIGHTING_RESULT FDeferredLightingSamplingLightDiscontinuityFilteringLayer1(MATERIAL_CONTEXT mc)
{
    ;
    ;
    ;
    ;
    ;
    ;
    const int2 offset[4] = {int2(0, 0), int2(1, 0), int2(0, 1), int2(1, 1)};
    float2 texSize = 0.5 * fScreenSize.xy;
    float2 texInvSize = fScreenInverseSize.xy / 0.5;
    float2 texPos = 0.5 * mc.svposition.xy;
    float2 sp = texPos + 0.5;
    float2 ft = frac(sp);
    float2 tc = saturate((sp - ft - 0.5) * texInvSize);
    float weightBilinear[4] = {(1.0 - ft.x) * (1.0 - ft.y), ft.x * (1.0 - ft.y), (1.0 - ft.x) * ft.y, ft.x * ft.y};
    float weightTotal = 1.0 / 65536.0;
    float4 c = weightTotal * FDeferredLightingGetClearColorLightBuffer();
    float4 samp0 = c;
    float4 samp1 = c;
    [unroll] for (int i = 0; i < 4; ++i)
    {
        float4 enc = tDSFBuffer.Sample(SSPoint, tc, offset[i]).xyzw;
        float depth = FDeferredLightingDecodeLinearDepth(enc.xy);
        float depthDiff = abs(depth - mc.svposition.w);
        float depthWeight = 1.0 / ((0.01 + depthDiff) * 8.0);
        float3 normal = FDeferredLightingDecodeNormal(enc.zw);
        float normalWeight = saturate(pow(dot(mc.normal, normal), 32.0));
        float weight = weightBilinear[i] * depthWeight * normalWeight;
        float4 l0 = weight * tLightAccumulationTexture0.Sample(SSPoint, tc, offset[i]).xyzw;
        float4 l1 = weight * tLightAccumulationTexture1.Sample(SSPoint, tc, offset[i]).xyzw;
        samp0 += l0;
        samp1 += l1;
        weightTotal += weight;
    }
    samp0 /= weightTotal;
    samp1 /= weightTotal;
    DEFERRED_LIGHTING_RESULT o;
    o.diffuseAndSpecular = samp0;
    o.diffuse = samp0.xyz;
    o.specular = samp1.xyz;
    return o;
}

// object 1377
DEFERRED_LIGHTING_RESULT FDeferredLightingSamplingLightComformanceFiltering(MATERIAL_CONTEXT mc)
{
    ;
    ;
    ;
    float weightTotal = 1.0 / 65536.0;
    float4 c = weightTotal * FDeferredLightingGetClearColorLightBuffer();
    float4 samp0 = c;
    float4 samp1 = c;
    float4 enc = tDSFBuffer.Sample(SSPoint, mc.uv_screen).xyzw;
    float depth = FDeferredLightingDecodeLinearDepth(enc.xy);
    float depthDiff = abs(depth - mc.svposition.w);
    float depthWeight = 1.0 / ((0.01 + depthDiff) * 8.0);
    float3 normal = FDeferredLightingDecodeNormal(enc.zw);
    float normalWeight = saturate(pow(dot(mc.normal, normal), 32.0));
    float weight = depthWeight * normalWeight;
    float4 l0 = weight * tLightAccumulationTexture0.Sample(SSPoint, mc.uv_screen).xyzw;
    float4 l1 = weight * tLightAccumulationTexture1.Sample(SSPoint, mc.uv_screen).xyzw;
    samp0 += l0;
    samp1 += l1;
    weightTotal += weight;
    samp0 /= weightTotal;
    samp1 /= weightTotal;
    DEFERRED_LIGHTING_RESULT o;
    o.diffuseAndSpecular = samp0;
    o.diffuse = samp0.xyz;
    o.specular = samp1.xyz;
    return o;
}

// object 1378
MATERIAL_CONTEXT FLightingDeferredLighting(MATERIAL_CONTEXT mc)
{
    DEFERRED_LIGHTING_RESULT r = FDeferredLightingSamplingLight(mc);
    float4 diffuseAndSpecular = FDeferredLightingDecodeInput(r.diffuseAndSpecular.xyzw);
    mc.diffuse = diffuseAndSpecular.xyz;
    mc.specular = diffuseAndSpecular.www;
    {
        LIGHT_PARAM param = sLightParamDL0;
        LIGHT_OUTPUT O = FDynamicLightDL0(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParamDL1;
        LIGHT_OUTPUT O = FDynamicLightDL1(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParamDL2;
        LIGHT_OUTPUT O = FDynamicLightDL2(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParamDL3;
        LIGHT_OUTPUT O = FDynamicLightDL3(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParamDL4;
        LIGHT_OUTPUT O = FDynamicLightDL4(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParamDL5;
        LIGHT_OUTPUT O = FDynamicLightDL5(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParamDL6;
        LIGHT_OUTPUT O = FDynamicLightDL6(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParamDL7;
        LIGHT_OUTPUT O = FDynamicLightDL7(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    return mc;
}

// object 1379
MATERIAL_CONTEXT FLightingDeferredLightingApproximateSpecular(MATERIAL_CONTEXT mc)
{
    DEFERRED_LIGHTING_RESULT r = FDeferredLightingSamplingLight(mc);
    float4 diffuseAndSpecular = FDeferredLightingDecodeInput(r.diffuseAndSpecular.xyzw);
    mc.diffuse = diffuseAndSpecular.xyz;
    float diffuseLuminance = dot(mc.diffuse, float3(0.298912, 0.58661, 0.114478));
    diffuseLuminance = max(fDeferredLightingDiffuseLuminanceThreshold, diffuseLuminance);
    float sc = diffuseAndSpecular.w / diffuseLuminance;
    mc.specular = mc.diffuse * sc;
    {
        LIGHT_PARAM param = sLightParamDL0;
        LIGHT_OUTPUT O = FDynamicLightDL0(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParamDL1;
        LIGHT_OUTPUT O = FDynamicLightDL1(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParamDL2;
        LIGHT_OUTPUT O = FDynamicLightDL2(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParamDL3;
        LIGHT_OUTPUT O = FDynamicLightDL3(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParamDL4;
        LIGHT_OUTPUT O = FDynamicLightDL4(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParamDL5;
        LIGHT_OUTPUT O = FDynamicLightDL5(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParamDL6;
        LIGHT_OUTPUT O = FDynamicLightDL6(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParamDL7;
        LIGHT_OUTPUT O = FDynamicLightDL7(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    return mc;
}

// object 1380
MATERIAL_CONTEXT FLightingDeferredLightingSeparateSpecular(MATERIAL_CONTEXT mc)
{
    DEFERRED_LIGHTING_RESULT r = FDeferredLightingSamplingLight(mc);
    mc.diffuse = FDeferredLightingDecodeInput(r.diffuse.xyzz).xyz;
    mc.specular = FDeferredLightingDecodeInput(r.specular.xyzz).xyz;
    {
        LIGHT_PARAM param = sLightParamDL0;
        LIGHT_OUTPUT O = FDynamicLightDL0(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParamDL1;
        LIGHT_OUTPUT O = FDynamicLightDL1(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParamDL2;
        LIGHT_OUTPUT O = FDynamicLightDL2(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParamDL3;
        LIGHT_OUTPUT O = FDynamicLightDL3(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParamDL4;
        LIGHT_OUTPUT O = FDynamicLightDL4(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParamDL5;
        LIGHT_OUTPUT O = FDynamicLightDL5(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParamDL6;
        LIGHT_OUTPUT O = FDynamicLightDL6(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    {
        LIGHT_PARAM param = sLightParamDL7;
        LIGHT_OUTPUT O = FDynamicLightDL7(param, mc.wposition, mc.light_mask);
        if (O.diffuse_enable || O.specular_enable)
        {
            mc = FBRDF(mc, O);
        }
    }
    return mc;
}

// object 1381
float FTransparency(MATERIAL_CONTEXT mc) : Transparency
{
    return 1;
}

// object 1382
float FTransparencyAlpha(MATERIAL_CONTEXT mc) : Transparency
{
    return mc.transparency * fTransparency;
}

// object 1383
float2 FUVTransparencyMap(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_extend;
}

// object 1384
float4 FChannelTransparencyMap(float4 src) : ChannelSelector
{
    return src;
}

// object 1385
float FTransparencyMap(MATERIAL_CONTEXT mc) : Transparency
{
    return mc.transparency * FChannelTransparencyMap(tTransparencyMap.Sample(SSTransparencyMap, FUVTransparencyMap(mc))) * fTransparency;
}

// object 1386
float FTransparencyDodgeMap(MATERIAL_CONTEXT mc) : Transparency
{
    float a = mc.transparency;
    float b = FChannelTransparencyMap(tTransparencyMap.Sample(SSTransparencyMap, FUVTransparencyMap(mc)));
    float c = a / (1 - b);
    return c * fTransparency;
}

// object 1387
float FTransparencyVolume(MATERIAL_CONTEXT mc) : Transparency
{
    float4 svpos = mc.svposition;
    float2 suv = svpos.xy * fScreenInverseSize;
    float depth = tDepthMap.Sample(SSPoint, suv).x;
    float vdist1 = calcViewDepth(depth);
    float vdist2 = svpos.w;
    return min(abs(vdist1 - vdist2) / fTransparencyVolume, 1.0) * mc.transparency * fTransparency;
}

// object 1388
float FTransparencyAlphaClip(MATERIAL_CONTEXT mc) : Transparency
{
    float a = mc.transparency * fTransparency;
    clip(a - fAlphaClipThreshold);
    return a;
}

// object 1389
float FTransparencyMapAlphaClip(MATERIAL_CONTEXT mc) : Transparency
{
    float a = mc.transparency * fTransparency;
    clip(a - fAlphaClipThreshold);
    float b = FChannelTransparencyMap(tTransparencyMap.Sample(SSTransparencyMap, FUVTransparencyMap(mc))) * fTransparency;
    return b;
}

// object 1390
float2 FUVAlbedoMap(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_primary;
}

// object 1391
float2 FUVAlbedoBlendMap(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_secondary;
}

// object 1392
MATERIAL_CONTEXT FAlbedo(MATERIAL_CONTEXT mc) : Albedo
{
    mc.albedo *= fAlbedoColor;
    return mc;
}

// object 1393
MATERIAL_CONTEXT FAlbedoMap(MATERIAL_CONTEXT mc) : Albedo
{
    float4 b = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc));
    mc.albedo = b.xyz * fAlbedoColor;
    mc.transparency *= b.w;
    return mc;
}

// object 1394
MATERIAL_CONTEXT FAlbedoMapBlend(MATERIAL_CONTEXT mc) : Albedo
{
    float4 a0 = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc));
    float4 a1 = tAlbedoBlendMap.Sample(SSAlbedoMap, FUVAlbedoBlendMap(mc));
    a0.xyz *= fAlbedoColor;
    a1.xyz *= fAlbedoBlendColor.xyz;
    float4 b = lerp(a0, a1, fAlbedoBlendColor.w);
    mc.albedo = b.xyz;
    mc.transparency *= b.w;
    return mc;
}

// object 1395
MATERIAL_CONTEXT FAlbedoMapBlendAlpha(MATERIAL_CONTEXT mc) : Albedo
{
    float4 a0 = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc));
    float4 a1 = tAlbedoBlendMap.Sample(SSAlbedoMap, FUVAlbedoBlendMap(mc));
    a0.xyz *= fAlbedoColor;
    a1.xyz *= fAlbedoBlendColor.xyz;
    float4 b = lerp(a0, a1, a1.w * fAlbedoBlendColor.w);
    mc.albedo = b.xyz;
    mc.transparency *= a0.w;
    return mc;
}

// object 1396
MATERIAL_CONTEXT FAlbedoMapBlendTransparencyMap(MATERIAL_CONTEXT mc) : Albedo
{
    float t = FChannelTransparencyMap(tTransparencyMap.Sample(SSTransparencyMap, FUVTransparencyMap(mc)));
    float4 a0 = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc));
    float4 a1 = tAlbedoBlendMap.Sample(SSAlbedoMap, FUVAlbedoBlendMap(mc));
    a0.xyz *= fAlbedoColor;
    a1.xyz *= fAlbedoBlendColor.xyz;
    float4 b = lerp(a0, a1, t * fAlbedoBlendColor.w);
    mc.albedo = b.xyz;
    mc.transparency *= a0.w;
    return mc;
}

// object 1397
MATERIAL_CONTEXT FAlbedoMapModulate(MATERIAL_CONTEXT mc) : Albedo
{
    float4 a0 = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc));
    float4 a1 = tAlbedoBlendMap.Sample(SSAlbedoMap, FUVAlbedoBlendMap(mc));
    a0.xyz *= fAlbedoColor;
    a1.xyz *= fAlbedoBlendColor.xyz;
    mc.albedo = a0.xyz * lerp(1, a1.xyz, fAlbedoBlendColor.w * a1.w);
    mc.transparency *= a0.w;
    return mc;
}

// object 1398
MATERIAL_CONTEXT FAlbedoMapAdd(MATERIAL_CONTEXT mc) : Albedo
{
    float4 a0 = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc));
    float4 a1 = tAlbedoBlendMap.Sample(SSAlbedoMap, FUVAlbedoBlendMap(mc));
    a0.xyz *= fAlbedoColor;
    a1.xyz *= fAlbedoBlendColor.xyz;
    mc.albedo = a0.xyz + a1.xyz * fAlbedoBlendColor.w * a1.w;
    mc.transparency *= a0.w;
    return mc;
}

// object 1399
MATERIAL_CONTEXT FAlbedoMapBlendColorOnly(MATERIAL_CONTEXT mc) : Albedo
{
    float4 a0 = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc));
    float4 a1 = tAlbedoBlendMap.Sample(SSAlbedoMap, FUVAlbedoBlendMap(mc));
    a0.xyz *= fAlbedoColor;
    a1.xyz *= fAlbedoBlendColor.xyz;
    float4 b = lerp(a0, a1, fAlbedoBlendColor.w);
    mc.albedo = b.xyz;
    mc.transparency = a0.w;
    return mc;
}

// object 1400
float2 FUVOcclusionMap(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_unique;
}

// object 1401
float4 FChannelOcclusionMap(float4 src) : ChannelSelector
{
    return src;
}

// object 1402
MATERIAL_CONTEXT FOcclusion(MATERIAL_CONTEXT mc) : Occlusion
{
    return mc;
}

// object 1403
MATERIAL_CONTEXT FOcclusionMap(MATERIAL_CONTEXT mc) : Occlusion
{
    mc.occlusion *= FChannelOcclusionMap(tOcclusionMap.Sample(SSOcclusionMap, FUVOcclusionMap(mc))).x;
    return mc;
}

// object 1404
MATERIAL_CONTEXT FOcclusionAmbient(MATERIAL_CONTEXT mc) : Occlusion
{
    mc.ambient_occlusion = mc.occlusion;
    mc.occlusion = 1;
    return mc;
}

// object 1405
MATERIAL_CONTEXT FOcclusionAmbientMap(MATERIAL_CONTEXT mc) : Occlusion
{
    mc.ambient_occlusion = FChannelOcclusionMap(tOcclusionMap.Sample(SSOcclusionMap, FUVOcclusionMap(mc))).x * mc.occlusion;
    mc.occlusion = 1;
    return mc;
}

// object 1406
float2 FUVNormalMap(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_primary;
}

// object 1407
float2 FUVNormalBlendMap(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_secondary;
}

// object 1408
float2 FUVDetailNormalMap(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_secondary;
}

// object 1409
float2 FUVDetailNormalMap2(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_secondary;
}

// object 1410
MATERIAL_CONTEXT FBump(MATERIAL_CONTEXT mc) : Bump
{
    return mc;
}

// object 1411
MATERIAL_CONTEXT FBumpNormalMap(MATERIAL_CONTEXT mc) : Bump
{
    float3 tv = tNormalMap.Sample(SSNormalMap, FUVNormalMap(mc)).xyz;
    float3 tN = tv;
    mc.normal = normalize(mc.tangent * tN.x + mc.binormal * tN.y + mc.normal * tN.z);
    mc.reflect_dir = reflect(mc.eye_dir, mc.normal);
    return mc;
}

// object 1412
MATERIAL_CONTEXT FBumpNormalMapBlendTransparencyMap(MATERIAL_CONTEXT mc) : Bump
{
    float t = FChannelTransparencyMap(tTransparencyMap.Sample(SSTransparencyMap, FUVTransparencyMap(mc)));
    float3 tv1 = tNormalMap.Sample(SSNormalMap, FUVNormalMap(mc)).xyz;
    float3 tv2 = tNormalBlendMap.Sample(SSNormalMap, FUVNormalBlendMap(mc)).xyz;
    float3 tN = normalize(lerp(tv1, tv2, t));
    mc.normal = normalize(mc.tangent * tN.x + mc.binormal * tN.y + mc.normal * tN.z);
    mc.reflect_dir = reflect(mc.eye_dir, mc.normal);
    return mc;
}

// object 1413
MATERIAL_CONTEXT FBumpDetailNormalMap(MATERIAL_CONTEXT mc) : Bump
{
    float2 tv = tNormalMap.Sample(SSNormalMap, FUVNormalMap(mc)).xy + tDetailNormalMap.Sample(SSDetailNormalMap, FUVDetailNormalMap(mc) * fDetailNormalUVScale).xy * fDetailNormalPower;
    float3 tN = float3(tv, sqrt(saturate(1.0 - tv.x * tv.x - tv.y * tv.y)));
    mc.normal = normalize(mc.tangent * tN.x + mc.binormal * tN.y + mc.normal * tN.z);
    mc.reflect_dir = reflect(mc.eye_dir, mc.normal);
    return mc;
}

// object 1414
float4 FChannelDetailMap(float4 src) : ChannelSelector
{
    return src;
}

// object 1415
MATERIAL_CONTEXT FBumpDetailMaskNormalMap(MATERIAL_CONTEXT mc) : Bump
{
    float2 dm = tDetailNormalMap.Sample(SSDetailNormalMap, FUVDetailNormalMap(mc) * fDetailNormalUVScale).xy;
    dm *= FChannelDetailMap(tDetailMaskMap.Sample(SSNormalMap, FUVDetailNormalMap(mc))).x;
    float2 tv = tNormalMap.Sample(SSNormalMap, FUVNormalMap(mc)).xy + dm * fDetailNormalPower;
    float3 tN = float3(tv, sqrt(saturate(1.0 - tv.x * tv.x - tv.y * tv.y)));
    mc.normal = normalize(mc.tangent * tN.x + mc.binormal * tN.y + mc.normal * tN.z);
    mc.reflect_dir = reflect(mc.eye_dir, mc.normal);
    return mc;
}

// object 1416
MATERIAL_CONTEXT FBumpDetailNormalMap2(MATERIAL_CONTEXT mc) : Bump
{
    float2 tv = tNormalMap.Sample(SSNormalMap, FUVNormalMap(mc)).xy;
    tv += tDetailNormalMap.Sample(SSDetailNormalMap, FUVDetailNormalMap(mc) * fDetailNormalUVScale).xy * fDetailNormalPower;
    tv += tDetailNormalMap2.Sample(SSDetailNormalMap, FUVDetailNormalMap2(mc) * fDetailNormal2UVScale).xy * fDetailNormal2Power;
    float3 tN = float3(tv, sqrt(saturate(1.0 - tv.x * tv.x - tv.y * tv.y)));
    mc.normal = normalize(mc.tangent * tN.x + mc.binormal * tN.y + mc.normal * tN.z);
    mc.reflect_dir = reflect(mc.eye_dir, mc.normal);
    return mc;
}

// object 1417
MATERIAL_CONTEXT FBumpHair(MATERIAL_CONTEXT mc) : Bump
{
    float shift = tHairShiftMap.Sample(SSNormalMap, FUVNormalMap(mc)).w - 0.5;
    mc.tangent_primary = normalize(mc.binormal + mc.normal * (fPrimaryShift + shift));
    mc.tangent_secondary = normalize(mc.binormal + mc.normal * (fSecondaryShift + shift));
    mc.reflect_dir = reflect(mc.eye_dir, mc.normal);
    return mc;
}

// object 1418
MATERIAL_CONTEXT FBumpParallax(MATERIAL_CONTEXT mc) : Bump
{
    float3 tv = tNormalMap.Sample(SSNormalMap, FUVNormalMap(mc)).xyz;
    float3 tN = tv;
    mc.normal = normalize(mc.tangent * tN.x + mc.binormal * tN.y + mc.normal * tN.z);
    mc.occlusion *= lerp(1, 1, tHeightMap.Sample(SSParallaxHeightMap, float2(0, 0)).w);
    mc.reflect_dir = reflect(mc.eye_dir, mc.normal);
    return mc;
}

// object 1419
MATERIAL_CONTEXT FBumpParallaxOcclusion(MATERIAL_CONTEXT mc) : Bump
{
    float2 uv = FUVNormalMap(mc);
    float2 dx = ddx(uv.xy);
    float2 dy = ddy(uv.xy);
    float3 dir = mul(float3x3(mc.tangent, mc.binormal, mc.normal), mc.eye_dir);
    int search_ctr = (int)lerp(fParallaxMaxSample, fParallaxMinSample, saturate(-dir.z));
    float t = -1.0 / (dir.z * search_ctr);
    float3 search_step = dir * t;
    search_step.xy *= fParallaxFactor;
    int ctr = 0;
    float4 cur = float4(uv, 0, -(1.0 - tHeightMap.SampleGrad(SSParallaxHeightMap, uv, dx, dy).w));
    float2 para_uv = uv;
    if (cur.w < 0)
    {
        float4 prev = (float4)0;
        [loop] while (ctr < search_ctr && cur.z > cur.w)
        {
            prev = cur;
            cur.xyz += search_step;
            cur.w = -(1.0 - tHeightMap.SampleGrad(SSParallaxHeightMap, cur.xy, dx, dy).w);
            ++ctr;
        }
        float psub = prev.w - prev.z;
        float csub = cur.w - cur.z;
        float denom = psub - csub;
        if (denom == 0)
        {
            para_uv = prev.xy;
        }
        else
        {
            float t = psub / denom;
            para_uv = lerp(prev.xy, cur.xy, t);
        }
    }
    float2 uvs = para_uv - uv;
    mc.uv_primary += uvs;
    mc.uv_secondary += uvs;
    mc.uv_unique += uvs;
    mc.uv_extend += uvs;
    float2 nuv = FUVNormalMap(mc);
    float3 tv = tNormalMap.SampleGrad(SSParallaxHeightMap, nuv, ddx(nuv), ddy(nuv)).xyz;
    float3 tN = float3(tv.xyz);
    mc.normal = normalize(mc.tangent * tN.x + mc.binormal * tN.y + mc.normal * tN.z);
    mc.reflect_dir = reflect(mc.eye_dir, mc.normal);
    mc.occlusion *= lerp(fParallaxSelfOcclusion, 1, tHeightMap.SampleGrad(SSParallaxHeightMap, nuv, ddx(nuv), ddy(nuv)).w);
    return mc;
}

// object 1420
MATERIAL_CONTEXT FLightMask(MATERIAL_CONTEXT mc)
{
    return mc;
}

// object 1421
MATERIAL_CONTEXT FLightMaskSolid0(MATERIAL_CONTEXT mc)
{
    float mask = tLightMaskMap.Sample(SSPoint, mc.uv_screen).z;
    mc.light_mask = float2(max(mask, fLightMask.x), 0);
    return mc;
}

// object 1422
MATERIAL_CONTEXT FLightMaskSolid1(MATERIAL_CONTEXT mc)
{
    float mask = tLightMaskMap.Sample(SSPoint, mc.uv_screen).w;
    mc.light_mask = float2(0, max(mask, fLightMask.y));
    return mc;
}

// object 1423
MATERIAL_CONTEXT FLightMaskSolid01(MATERIAL_CONTEXT mc)
{
    float2 mask = tLightMaskMap.Sample(SSPoint, mc.uv_screen).zw;
    mc.light_mask = max(mask, fLightMask);
    return mc;
}

// object 1424
MATERIAL_CONTEXT FLightMaskTransparent0(MATERIAL_CONTEXT mc)
{
    float mask = tLightMaskMap.Sample(SSPoint, mc.uv_screen).x;
    mc.light_mask = float2(max(mask, fLightMask.x), 0);
    return mc;
}

// object 1425
MATERIAL_CONTEXT FLightMaskTransparent1(MATERIAL_CONTEXT mc)
{
    float mask = tLightMaskMap.Sample(SSPoint, mc.uv_screen).y;
    mc.light_mask = float2(0, max(mask, fLightMask.y));
    return mc;
}

// object 1426
MATERIAL_CONTEXT FLightMaskTransparent01(MATERIAL_CONTEXT mc)
{
    float2 mask = tLightMaskMap.Sample(SSPoint, mc.uv_screen).xy;
    mc.light_mask = max(mask, fLightMask);
    return mc;
}

// object 1427
MATERIAL_CONTEXT FLightMaskEnable(MATERIAL_CONTEXT mc)
{
    float2 LightMaskBuf = mc.light_mask.xy;
    float4 mask = tLightMaskMap.Sample(SSPoint, mc.uv_screen).zwxy;
    float4 t = fLightMaskSelector.xyxy * max(mask.xyzw, fLightMask.xyxy);
    mc.light_mask.xy = fLightMaskSelector.z * t.zw + (1.0 - fLightMaskSelector.z) * t.xy;
    mc.light_mask.xy = mc.light_mask.xy * fLightMaskRate + (1.0 - fLightMaskRate) * LightMaskBuf;
    return mc;
}

// object 1428
float3 FAmbient(MATERIAL_CONTEXT mc) : Ambient
{
    return fAmbientColor * mc.ambient_occlusion;
}

// object 1429
float3 FAmbientSH(MATERIAL_CONTEXT mc) : Ambient
{
    return getSHdiffuse(mc.normal) * mc.ambient_occlusion;
}

// object 1430
float2 FUVLightMap(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_unique;
}

// object 1431
float2 FUVThinMap(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_secondary;
}

// object 1432
float4 FChannelThinMap(float4 src) : ChannelSelector
{
    return src;
}

// object 1433
MATERIAL_CONTEXT FDiffuse(MATERIAL_CONTEXT mc) : Diffuse
{
    mc.diffuse = (mc.diffuse + FAmbient(mc)) * fDiffuseColor * mc.occlusion;
    return mc;
}

// object 1434
MATERIAL_CONTEXT FDiffuseConstant(MATERIAL_CONTEXT mc) : Diffuse
{
    mc.diffuse = (fDiffuseColor + mc.vertex_color) * mc.occlusion;
    return mc;
}

// object 1435
MATERIAL_CONTEXT FDiffuseConstantSRGB(MATERIAL_CONTEXT mc) : Diffuse
{
    float3 vi = fDiffuseColor;
    vi.x = pow(vi.x, 2.2);
    vi.y = pow(vi.y, 2.2);
    vi.z = pow(vi.z, 2.2);
    mc.diffuse = vi * mc.occlusion;
    return mc;
}

// object 1436
MATERIAL_CONTEXT FDiffuseConstantSRGBVertexColor(MATERIAL_CONTEXT mc) : Diffuse
{
    float3 vi = fDiffuseColor;
    vi.x = pow(vi.x, 2.2);
    vi.y = pow(vi.y, 2.2);
    vi.z = pow(vi.z, 2.2);
    mc.diffuse = vi * mc.vertex_color * mc.occlusion;
    return mc;
}

// object 1437
MATERIAL_CONTEXT FDiffuseSH(MATERIAL_CONTEXT mc) : Diffuse
{
    mc.diffuse = (mc.diffuse + getSHdiffuse(mc.normal) + FAmbient(mc)) * fDiffuseColor * mc.occlusion;
    return mc;
}

// object 1438
MATERIAL_CONTEXT FDiffuseThinSH(MATERIAL_CONTEXT mc) : Diffuse
{
    mc.diffuse = (mc.diffuse + getSHdiffuse(mc.normal) + getSHdiffuse(-mc.normal) * FChannelThinMap(tThinMap.Sample(SSThinMap, FUVThinMap(mc))).xyz * fThinMapColor + FAmbient(mc)) * fDiffuseColor * mc.occlusion;
    return mc;
}

// object 1439
MATERIAL_CONTEXT FDiffuseThin(MATERIAL_CONTEXT mc) : Diffuse
{
    float3 diffuseThin = lerp(mc.diffuse2, mc.diffuse3, fThinScattering);
    diffuseThin *= FChannelThinMap(tThinMap.Sample(SSThinMap, FUVThinMap(mc))).xyz * fThinMapColor;
    mc.diffuse = (mc.diffuse + FAmbient(mc) + diffuseThin) * fDiffuseColor * mc.occlusion;
    return mc;
}

// object 1440
MATERIAL_CONTEXT FDiffuseLightMap(MATERIAL_CONTEXT mc) : Diffuse
{
    float3 d = tLightMap.Sample(SSLightMap, FUVLightMap(mc));
    float3 sd = lerp(d * fLightMapColor, FAmbient(mc), max(mc.light_mask.x, mc.light_mask.y) * fLightMapMask);
    mc.diffuse = (mc.diffuse + sd) * fDiffuseColor * mc.occlusion;
    return mc;
}

// object 1441
MATERIAL_CONTEXT FDiffuseLightMapOcclusion(MATERIAL_CONTEXT mc) : Diffuse
{
    float3 d = tLightMap.Sample(SSLightMap, FUVLightMap(mc));
    float3 sd = lerp(d * fLightMapColor, FAmbient(mc), max(mc.light_mask.x, mc.light_mask.y) * fLightMapMask);
    mc.diffuse = (mc.diffuse + sd) * fDiffuseColor * mc.occlusion;
    mc.occlusion *= (d.x + d.y + d.z) / 3;
    return mc;
}

// object 1442
MATERIAL_CONTEXT FDiffuseVertexColor(MATERIAL_CONTEXT mc) : Diffuse
{
    float3 sd = lerp(mc.vertex_color, FAmbient(mc), max(mc.light_mask.x, mc.light_mask.y) * fLightMapMask);
    mc.diffuse = (mc.diffuse + sd) * fDiffuseColor * mc.occlusion;
    return mc;
}

// object 1443
MATERIAL_CONTEXT FDiffuseVertexColorOcclusion(MATERIAL_CONTEXT mc) : Diffuse
{
    float3 d = mc.vertex_color;
    float3 sd = lerp(d, FAmbient(mc), max(mc.light_mask.x, mc.light_mask.y) * fLightMapMask);
    mc.diffuse = (mc.diffuse + sd) * fDiffuseColor * mc.occlusion;
    mc.occlusion *= (d.x + d.y + d.z) / 3;
    return mc;
}

// object 1444
MATERIAL_CONTEXT FDiffuseVertexColorSH(MATERIAL_CONTEXT mc) : Diffuse
{
    float3 sd = lerp(mc.vertex_color, FAmbient(mc), max(mc.light_mask.x, mc.light_mask.y) * fLightMapMask);
    mc.diffuse = (mc.diffuse + sd + getSHdiffuse(mc.normal)) * fDiffuseColor * mc.occlusion;
    return mc;
}

// object 1445
float2 FUVPrimary(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_primary;
}

// object 1446
float2 FUVSecondary(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_secondary;
}

// object 1447
float2 FUVUnique(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_unique;
}

// object 1448
float2 FUVExtend(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_extend;
}

// object 1449
float2 FUVViewNormal(MATERIAL_CONTEXT mc) : UVSelector
{
    float2 uv = normalize(mul(float4(mc.normal, 0), fView).xyz).xy * 0.5 + 0.5;
    uv.y = 1.0 - uv.y;
    return uv;
}

// object 1450
float2 FUVScreen(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_screen * fScreenUVScale + fScreenUVOffset;
}

// object 1451
float2 FUVIndirectMap(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_secondary;
}

// object 1452
float2 FUVIndirectSource(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_primary;
}

// object 1453
float2 FUVIndirect(MATERIAL_CONTEXT mc) : UVSelector
{
    float2 st = tIndirectMap.Sample(SSWrapLinear, FUVIndirectMap(mc)) * fIndirectScale + fIndirectOffset;
    float2 suv = FUVIndirectSource(mc);
    return suv + st;
}

// object 1454
float2 FUVIndirectMask(MATERIAL_CONTEXT mc) : UVSelector
{
    float2 st = tIndirectMap.Sample(SSWrapLinear, FUVIndirectMap(mc)) * fIndirectScale + fIndirectOffset;
    float2 suv = FUVIndirectSource(mc);
    st *= tIndirectMaskMap.Sample(SSWrapLinear, suv).x;
    return suv + st;
}

// object 1455
float4 FChannelR(float4 src) : ChannelSelector
{
    return src.x;
}

// object 1456
float4 FChannelG(float4 src) : ChannelSelector
{
    return src.y;
}

// object 1457
float4 FChannelB(float4 src) : ChannelSelector
{
    return src.z;
}

// object 1458
float4 FChannelA(float4 src) : ChannelSelector
{
    return src.w;
}

// object 1459
float4 FChannelBlend(float4 src) : ChannelSelector
{
    return min(dot(src, fChannelBlendRatio), 1);
}

// object 1460
float2 FUVFresnelMap(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_secondary;
}

// object 1461
float4 FChannelFresnelMap(float4 src) : ChannelSelector
{
    return src;
}

// object 1462
float3 FFresnel(MATERIAL_CONTEXT mc) : Fresnel
{
    return 1;
}

// object 1463
float3 FFresnelSchlick(MATERIAL_CONTEXT mc) : Fresnel
{
    return fFresnelSchlick + (1 - fFresnelSchlick) * pow(1 - dot(mc.normal, -mc.eye_dir), 5);
}

// object 1464
float3 FFresnelSchlickRGB(MATERIAL_CONTEXT mc) : Fresnel
{
    return fFresnelSchlickRGB + (1 - fFresnelSchlickRGB) * pow(1 - dot(mc.normal, -mc.eye_dir), 5);
}

// object 1465
float3 FFresnelSchlickMap(MATERIAL_CONTEXT mc) : Fresnel
{
    float factor = FChannelFresnelMap(tFresnelMap.Sample(SSFresnelMap, FUVFresnelMap(mc))).x * fFresnelSchlick;
    return factor + (1 - factor) * pow(1 - dot(mc.normal, -mc.eye_dir), 5);
}

// object 1466
float3 FReflect(MATERIAL_CONTEXT mc) : Reflect
{
    return 0;
}

// object 1467
float3 FReflectCubeMap(MATERIAL_CONTEXT mc) : Reflect
{
    float occlusion = 1 - max(mc.light_mask.x, mc.light_mask.y);
    return tEnvMap.Sample(SSEnvMap, mc.reflect_dir) * fReflectiveColor * lerp(1, occlusion, fEnvMapMask);
}

// object 1468
float3 FReflectSphereMap(MATERIAL_CONTEXT mc) : Reflect
{
    float2 uv = normalize(mul(float4(mc.normal, 0), fView).xyz).xy * 0.5 + 0.5;
    uv.y = 1.0 - uv.y;
    float occlusion = 1 - max(mc.light_mask.x, mc.light_mask.y);
    return tSphereMap.Sample(SSSphereMap, uv) * fReflectiveColor * lerp(1, occlusion, fEnvMapMask);
}

// object 1469
float3 FReflectGlobalCubeMap(MATERIAL_CONTEXT mc) : Reflect
{
    float occlusion = 1 - max(mc.light_mask.x, mc.light_mask.y);
    return tGlobalEnvMap.Sample(SSEnvMap, mc.reflect_dir) * fReflectiveColor * lerp(1, occlusion, fEnvMapMask);
}

// object 1470
float2 FUVSpecularMap(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_primary;
}

// object 1471
float2 FUVSpecularBlendMap(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_secondary;
}

// object 1472
float4 FChannelSpecularMap(float4 src) : ChannelSelector
{
    return src;
}

// object 1473
MATERIAL_CONTEXT FSpecular(MATERIAL_CONTEXT mc) : Specular
{
    mc.specular = (mc.specular * fSpecularColor + FReflect(mc)) * mc.occlusion;
    mc.fresnel = FFresnel(mc);
    return mc;
}

// object 1474
MATERIAL_CONTEXT FSpecularMap(MATERIAL_CONTEXT mc) : Specular
{
    mc.specular = (mc.specular * fSpecularColor + FReflect(mc)) * FChannelSpecularMap(tSpecularMap.Sample(SSSpecularMap, FUVSpecularMap(mc))) * mc.occlusion;
    mc.fresnel = FFresnel(mc);
    return mc;
}

// object 1475
MATERIAL_CONTEXT FSpecularMapBlendTransparencyMap(MATERIAL_CONTEXT mc) : Specular
{
    float t = FChannelTransparencyMap(tTransparencyMap.Sample(SSTransparencyMap, FUVTransparencyMap(mc)));
    float4 m0 = tSpecularMap.Sample(SSSpecularMap, FUVSpecularMap(mc));
    float4 m1 = tSpecularBlendMap.Sample(SSSpecularMap, FUVSpecularBlendMap(mc));
    float4 m = lerp(m0, m1, t);
    mc.specular = (mc.specular * fSpecularColor + FReflect(mc)) * FChannelSpecularMap(m) * mc.occlusion;
    mc.fresnel = FFresnel(mc);
    return mc;
}

// object 1476
MATERIAL_CONTEXT FSpecularDisable(MATERIAL_CONTEXT mc) : Specular
{
    mc.specular = 0;
    mc.fresnel = 0;
    return mc;
}

// object 1477
float2 FUVShininessMap(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_secondary;
}

// object 1478
float4 FChannelShininessMap(float4 src) : ChannelSelector
{
    return src;
}

// object 1479
float FShininess(MATERIAL_CONTEXT mc) : Shininess
{
    return fShininess;
}

// object 1480
float FShininessMap(MATERIAL_CONTEXT mc) : Shininess
{
    return FChannelShininessMap(tShininessMap.Sample(SSShininessMap, FUVShininessMap(mc))).x * fShininess;
}

// object 1481
float2 FUVEmissionMap(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_secondary;
}

// object 1482
float4 FChannelEmissionMap(float4 src) : ChannelSelector
{
    return src;
}

// object 1483
float3 FEmission(MATERIAL_CONTEXT mc) : Emission
{
    return 0;
}

// object 1484
float3 FEmissionConstant(MATERIAL_CONTEXT mc) : Emission
{
    return fEmissionColor;
}

// object 1485
float3 FEmissionMap(MATERIAL_CONTEXT mc) : Emission
{
    return FChannelEmissionMap(tEmissionMap.Sample(SSEmissionMap, FUVEmissionMap(mc))) * fEmissionColor;
}

// object 1486
float2 FUVTransformOffset(float2 uv) : UVTransform
{
    float2 duv;
    duv.x = dot(float4(uv, 0, 1), fUVTransform[0]);
    duv.y = dot(float4(uv, 0, 1), fUVTransform[1]);
    return duv;
}

// object 1487
float2 FUVTransformOffset2(float2 uv) : UVTransform
{
    float2 duv;
    duv.x = dot(float4(uv, 0, 1), fUVTransform2[0]);
    duv.y = dot(float4(uv, 0, 1), fUVTransform2[1]);
    return duv;
}

// object 1488
float2 FUVTransformOffset3(float2 uv) : UVTransform
{
    float2 duv;
    duv.x = dot(float4(uv, 0, 1), fUVTransform3[0]);
    duv.y = dot(float4(uv, 0, 1), fUVTransform3[1]);
    return duv;
}

// object 1489
float2 FUVTransformPrimary(float2 uv) : UVTransform
{
    return uv;
}

// object 1490
float2 FUVTransformSecondary(float2 uv) : UVTransform
{
    return uv;
}

// object 1491
float2 FUVTransformUnique(float2 uv) : UVTransform
{
    return uv;
}

// object 1492
float2 FUVTransformExtend(float2 uv) : UVTransform
{
    return uv;
}

// object 1493
MATERIAL_CONTEXT FDistortion(MATERIAL_CONTEXT mc) : Distortion
{
    return mc;
}

// object 1494
MATERIAL_CONTEXT FDistortionRefract(MATERIAL_CONTEXT mc) : Distortion
{
    float3 rvec = refract(float3(0, 0, -1), mul(float4(mc.normal, 0), fView).xyz, fDistortionRefract);
    float2 dir = rvec * (1.0 / mc.svposition.w) * fScreenScale;
    float3 albedo = mc.albedo * mc.diffuse;
    mc.albedo = lerp(albedo, tDistortionMap.Sample(SSDistortionMap, mc.uv_screen + dir.xy * fDistortionFactor).xyz, fDistortionBlend);
    mc.diffuse = float3(1, 1, 1);
    return mc;
}

// object 1495
MATERIAL_CONTEXT FDistortionRefractMask(MATERIAL_CONTEXT mc) : Distortion
{
    float3 rvec = refract(float3(0, 0, -1), mul(float4(mc.normal, 0), fView).xyz, fDistortionRefract);
    float2 dir = rvec * (1.0 / mc.svposition.w) * fScreenScale;
    float3 albedo = mc.albedo * mc.diffuse;
    float2 duv = mc.uv_screen + dir.xy * fDistortionFactor;
    float depth_src = mc.svposition.w;
    float depth_tgt = calcViewDepth(tDepthMap.Sample(SSPoint, duv));
    duv = lerp(duv, mc.uv_screen, clamp((depth_src - depth_tgt) / 20, 0, 1));
    mc.albedo = lerp(albedo, tDistortionMap.Sample(SSDistortionMap, duv).xyz, fDistortionBlend);
    mc.diffuse = float3(1, 1, 1);
    return mc;
}

// object 1496
float2 FUVDisolveMap(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.svposition.xy;
}

// object 1497
float FDissolvePatternDither(MATERIAL_CONTEXT mc)
{
    float2 scr = mc.svposition.xy;
    float xx = fmod(floor(scr.x), 2);
    float yy = fmod(floor(scr.y), 2);
    float rate = 0.0;
    if (xx == 0)
    {
        if (yy == 0)
        {
            rate += 0.5;
        }
        else
        {
            rate += 0.25;
        }
    }
    else
    {
        if (yy != 0)
        {
            rate += 0.75;
        }
    }
    xx = fmod(floor(scr.x * 0.5), 2);
    yy = fmod(floor(scr.y * 0.5), 2);
    if (xx == 0)
    {
        if (yy == 0)
        {
            rate += 0.125;
        }
        else
        {
            rate += 0.0625;
        }
    }
    else
    {
        if (yy != 0)
        {
            rate += 0.185;
        }
    }
    return rate;
}

// object 1498
float FDissolvePatternTexture(MATERIAL_CONTEXT mc)
{
    return tNoise.Sample(SSDisolveMap, FUVDisolveMap(mc) * fDissolveScale.xy).x;
}

// object 1499
void FDissolve(inout float alpha, MATERIAL_CONTEXT mc)
{
}

// object 1500
void FDissolveDither(inout float alpha, MATERIAL_CONTEXT mc)
{
    float threshold = FDissolvePatternDither(mc);
    clip(alpha - threshold);
    alpha = 1.0;
}

// object 1501
void FDissolveTexture(inout float alpha, MATERIAL_CONTEXT mc)
{
    float threshold = FDissolvePatternTexture(mc);
    clip(alpha - threshold + (1.0 - fDissolveEnable));
    alpha = saturate(alpha + fDissolveEnable);
}

// object 1502
void FDepthTest(float4 svposition)
{
}

// object 1503
void FDepthTestLT(float4 svposition)
{
    float2 tpos = svposition.xy * fScreenInverseSize;
    float depth = tDepthTestMap.Sample(SSPoint, tpos);
    clip(svposition.z - depth);
}

// object 1504
void FDepthTestGT(float4 svposition)
{
    float2 tpos = svposition.xy * fScreenInverseSize;
    float depth = tDepthTestMap.Sample(SSPoint, tpos);
    clip(depth - svposition.z);
}

// object 1505
float4 FColorModifier(MATERIAL_CONTEXT mc, float4 color)
{
    return color;
}

// object 1506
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

// object 1507
float4 FFinalCombinerNoFog(MATERIAL_CONTEXT mc)
{
    FDepthTest(mc.svposition);
    FAlphaTest(mc.transparency);
    float4 color = float4(mc.albedo * mc.diffuse + mc.specular * mc.fresnel, mc.transparency * fGlobalTransparency * mc.global_transparency);
    FDissolve(color.w, mc);
    color = FColorModifier(mc, color);
    return color;
}

// object 1508
MATERIAL_CONTEXT FDefaultTransparency(MATERIAL_CONTEXT mc)
{
    return mc;
}

// object 1509
MATERIAL_CONTEXT FUseGlobalTransparency(MATERIAL_CONTEXT mc)
{
    mc.global_transparency = mc.transparency;
    mc.transparency = 1.0;
    return mc;
}

// object 1510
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

// object 1511
MATERIAL_CONTEXT createMaterialContextEx(MATERIAL_OUTPUT_EX I, bool isfrontface = true)
{
    I.wnormal = FFrontFaceNormal(I.wnormal, isfrontface);
    float ln = max(1e-6, sqrt(dot(I.wnormal, I.wnormal)));
    float lt = max(1e-6, sqrt(dot(I.wtangent, I.wtangent)));
    float lb = max(1e-6, sqrt(dot(I.wbinormal, I.wbinormal)));
    MATERIAL_CONTEXT mc = initMaterialContext(I.position, I.wposition, I.wnormal / ln, I.wtangent / lt, I.wbinormal / lb, I.uv_primary, I.uv_secondary, I.uv_unique, I.uv_extend);
    mc.occlusion = I.occlusion;
    mc.vertex_color = I.vcolor.xyz;
    mc.transparency = I.vcolor.w;
    mc = FDefaultTransparency(mc);
    return mc;
}

// object 1512
MATERIAL_CONTEXT createMaterialContextExEst(MATERIAL_OUTPUT_EX I, bool isfrontface = true)
{
    I.wnormal = FFrontFaceNormal(I.wnormal, isfrontface);
    MATERIAL_CONTEXT mc = initMaterialContext(I.position, I.wposition, I.wnormal, I.wtangent, I.wbinormal, I.uv_primary, I.uv_secondary, I.uv_unique, I.uv_extend);
    mc.eye_dir = I.eye_dir;
    mc.reflect_dir = I.reflect_dir;
    mc.occlusion = I.occlusion;
    mc.vertex_color = I.vcolor.xyz;
    mc.transparency = I.vcolor.w;
    mc = FDefaultTransparency(mc);
    return mc;
}

// object 1513
float4 FQuaternionAxis(float3 v, float angle)
{
    float2 sc;
    sincos(angle * 0.5, sc.x, sc.y);
    float4 r;
    r.w = sc.y;
    r.xyz = v * sc.x;
}

// object 1514
float4 FQuaternionMultiplay(float4 q0, float4 q1)
{
    float4 r;
    r.xyz = -q0.yzx * q1.zxy;
    r.w = q0.w * q1.w;
    r.w -= dot(q0.xyz, q1.xyz);
    r.x += dot(q0.xwz, q1.wxy);
    r.y += dot(q0.ywx, q1.wyz);
    r.z += dot(q0.zwy, q1.wzx);
    return r;
}

// object 1515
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

// object 1516
float4 FQuaternionInverse(float4 quat)
{
    float4 iquat;
    float lsq = dot(quat, quat);
    float invLSq = 1.0 / lsq;
    iquat.w = quat.w * invLSq;
    iquat.xyz = -quat.xyz * invLSq;
    return iquat;
}

// object 1517
float3 FPositionRotateQuaternion(float3 position, float4 quaternion)
{
    float4 Q = quaternion;
    float3 v = position;
    return (2.0 * Q.w * Q.w - 1.0) * v + 2.0 * dot(v, Q.xyz) * Q.xyz + 2.0 * Q.w * cross(Q.xyz, v);
}

// object 1518
float3 FRotationNormalFromQuaternion(float3 norm_from, float3 norm_to, float3 normal)
{
    float3 ret = normal;
    float4 quat = FQuaternionRotationArc(norm_from, norm_to);
    float4 iquat = FQuaternionInverse(quat);
    float4 q = FQuaternionMultiplay(quat, float4(normal, 1));
    ret = FQuaternionMultiplay(q, iquat).xyz;
    return ret;
}

// object 1519
float3x3 FQuaternionToMatrix(float4 q)
{
    float3x3 m = float3x3(1.0 - 2.0 * (q.y * q.y + q.z * q.z), 2.0 * (q.x * q.y - q.w * q.z), 2.0 * (q.x * q.z + q.w * q.y), 2.0 * (q.x * q.y + q.w * q.z), 1.0 - 2.0 * (q.x * q.x + q.z * q.z), 2.0 * (q.y * q.z - q.w * q.x), 2.0 * (q.x * q.z - q.w * q.y), 2.0 * (q.y * q.z + q.w * q.x), 1.0 - 2.0 * (q.x * q.x + q.y * q.y));
    return m;
}

// object 1520
float4 FMatrixToQuaternion(float3 v1, float3 v2, float3 v3)
{
    float4 t = float4(1.0 + v1.x - v2.y - v3.z, 1.0 - v1.x + v2.y - v3.z, 1.0 - v1.x - v2.y + v3.z, 1.0 + v1.x + v2.y + v3.z);
    t = max(0.0, t);
    float4 q1 = {0.0, 0.0, 0.0, 0.0};
    q1 = sqrt(t) * float4(0.5, 0.5, 0.5, 0.5);
    float4 r = float4(v3.y - v2.z, v1.z - v3.x, v2.x - v1.y, 1.0);
    q1 = q1 * sign(r);
    return q1;
}

// object 1521
void FSwingAdjustPosition(inout float3 wpos, float prev_distance, float3 org)
{
    wpos = prev_distance * normalize(wpos - org) + org;
}

// object 1522
void FSwingAdjustPositionDisable(inout float3 wpos, float prev_distance, float3 org)
{
}

// object 1523
void FSwingAdjustNormalTangentDisable(inout float3 wn, inout float3 wt, float4 quat)
{
}

// object 1524
void FSwingAdjustNormalTangent(inout float3 wn, inout float3 wt, float4 quat)
{
    float4 iquat = FQuaternionInverse(quat);
    {
        float4 q = FQuaternionMultiplay(quat, float4(wn, 1));
        wn = FQuaternionMultiplay(q, iquat).xyz;
    }
    {
        float4 q = FQuaternionMultiplay(quat, float4(wt, 1));
        wt = FQuaternionMultiplay(q, iquat).xyz;
    }
}

// object 1525
void FSwingDisable(inout float3 wpos, inout float3 wn, inout float3 wt, float3x4 wmat, SWING_INPUT ig, SWING_INFO first)
{
}

// object 1526
void FSwingUpdate(inout float3 pos, float3 movement)
{
    pos.xz += movement.xz;
}

// object 1527
void FSwingUpdateYAxis(inout float3 pos, float3 movement)
{
    pos.y += movement.y;
}

// object 1528
void FSwingUpdateAll(inout float3 pos, float3 movement)
{
    pos.xyz += movement.xyz;
}

// object 1529
void FSwingUpdateBillboard(inout float3 pos, float3 movement)
{
    pos.xyz += movement.x * fSwingConstraint;
}

// object 1530
float3 FSwingOriginDefault(float3 qpos, float3 wpos)
{
    return qpos;
}

// object 1531
float3 FSwingOriginFromWorld(float3 qpos, float3 wpos)
{
    return wpos;
}

// object 1532
float4x4 FSwingDefaultViewI()
{
    return (float4x4)fViewI;
}

// object 1533
float4x4 FSwingViewI()
{
    return (float4x4)fSwingViewInverse;
}

// object 1534
void FSwingJointSupportDisable(inout float3 wpos, bool compress)
{
}

// object 1535
void FSwingJointSupport(inout float3 wpos, bool compress)
{
    if (compress)
        wpos = wpos * fCompressScale + fCompressOffset;
    else
        wpos = wpos * fDecompressScale + fDecompressOffset;
}

// object 1536
void FSwingBillboardDisable(out float3 wpos, out float3 wn, out float3 wt, float3 position, float3 normal, float3 tangent, float3x4 wmat, SWING_INPUT ig, out SWING_INFO first)
{
    wpos = mul(wmat, float4(position, 1));
    wn = mul(wmat, float4(normal, 0));
    wt = mul(wmat, float4(tangent, 0));
    float3 org = ig.origin * fSwingQuantScale + fSwingQuantOffset;
    FSwingJointSupportDisable(org, 1);
    first.origin = mul(wmat, float4(org, 1));
    first.wind = FLocalWind(first.origin) * ig.weight;
}

// object 1537
void FSwingBillboardTransform(out float3 wpos, out float3 wn, out float3 wt, float3 relative_position, float3 normal, float3 tangent, float3x4 wmat)
{
    float4x4 viewI = FSwingDefaultViewI();
    wpos = mul(float4(relative_position, 0), viewI);
    wn = mul(float4(normal, 0), viewI);
    wt = mul(float4(tangent, 0), viewI);
}

// object 1538
void FSwingBillboardTransformFixedY(out float3 wpos, out float3 wn, out float3 wt, float3 relative_position, float3 normal, float3 tangent, float3x4 wmat)
{
    float3 Y = normalize(mul(wmat, float4(0, 1, 0, 0)));
    float3 Z = -fCameraDir;
    float3 X = normalize(cross(Y, Z));
    wpos = relative_position.x * X + relative_position.y * Y + relative_position.z * Z;
    wn = normal.x * X + normal.y * Y + normal.z * Z;
    wt = tangent.x * X + tangent.y * Y + tangent.z * Z;
}

// object 1539
void FSwingBillboard(out float3 wpos, out float3 wn, out float3 wt, float3 position, float3 normal, float3 tangent, float3x4 wmat, SWING_INPUT ig, out SWING_INFO first)
{
    float3 org = ig.origin * fSwingQuantScale + fSwingQuantOffset;
    float3 tmp_org = org;
    FSwingJointSupportDisable(tmp_org, 1);
    first.origin = mul(wmat, float4(tmp_org, 1));
    first.wind = FLocalWind(first.origin) * ig.weight;
    FSwingJointSupportDisable(position, 0);
    FSwingBillboardTransform(wpos, wn, wt, position - org, normal, tangent, wmat);
    wpos += first.origin;
}

// object 1540
void FSwingBillboardRotation(out float3 wpos, out float3 wn, out float3 wt, float3 position, float3 normal, float3 tangent, float3x4 wmat, SWING_INPUT ig, out SWING_INFO first)
{
    float3 org = ig.origin * fSwingQuantScale + fSwingQuantOffset;
    float3 tmp_org = org;
    FSwingJointSupportDisable(tmp_org, 1);
    first.origin = mul(wmat, float4(tmp_org, 1));
    first.wind = FLocalWind(first.origin) * ig.weight;
    FSwingJointSupportDisable(position, 0);
    wpos = position - org;
    float3 nrm = normal;
    float2 sc;
    float angle = first.wind.y * 0.005;
    angle = clamp(angle, -1.0, 1.0);
    sincos(angle, sc.x, sc.y);
    float2 cs = float2(sc.y, -sc.x);
    float2 tmp;
    tmp.x = dot(wpos.xy, cs);
    tmp.y = dot(wpos.xy, sc);
    wpos.xy = tmp.xy;
    wn.x = dot(nrm.xy, cs);
    wn.y = dot(nrm.xy, sc);
    wn.z = normal.z;
    wt.x = dot(tangent.xy, cs);
    wt.y = dot(tangent.xy, sc);
    wt.z = tangent.z;
    FSwingBillboardTransform(wpos, wn, wt, wpos, wn, wt, wmat);
    wpos += first.origin;
}

// object 1541
void FSwing1Weight(inout float3 wpos, inout float3 wn, inout float3 wt, float3x4 wmat, SWING_INPUT ig, SWING_INFO first)
{
    float4 quat = 0;
    {
        float3 qpos = first.origin;
        float3 org = FSwingOriginDefault(qpos, wpos);
        float3 dst = wpos - org;
        float dist = sqrt(dot(dst, dst));
        float3 from = dst / dist;
        float3 wind = first.wind;
        FSwingUpdate(wpos, wind);
        FSwingAdjustPosition(wpos, dist, org);
        float3 to = normalize(wpos - org);
        quat = FQuaternionRotationArc(from, to);
    }
    FSwingAdjustNormalTangent(wn, wt, quat);
}

// object 1542
void FSwing2Weight(inout float3 wpos, inout float3 wn, inout float3 wt, float3x4 wmat, SWING_INPUT ig, SWING_INFO first)
{
    float3 parent = 0;
    float3 o1 = first.origin;
    float3 o2 = ig.origin2 * fSwingParentQuantScale + fSwingParentQuantOffset;
    FSwingJointSupportDisable(o2, 1);
    o2 = mul(wmat, float4(o2, 1));
    float4 quat = 0;
    {
        parent = o2;
        float3 org = o1;
        float3 from = normalize(wpos - org);
        {
            float3 distP = distance(parent, org);
            float dist = distance(wpos, org);
            float3 wind = first.wind;
            FSwingUpdate(wpos, wind);
            FSwingAdjustPosition(wpos, dist, org);
            FSwingUpdate(parent, wind);
            FSwingAdjustPosition(parent, distP, org);
        }
        float3 to = normalize(wpos - org);
        quat = FQuaternionRotationArc(from, to);
    }
    {
        float3 org = parent;
        float3 samp = o2;
        float3 from = normalize(wpos - org);
        {
            float dist = distance(wpos, org);
            float3 wind = FLocalWind(samp) * ig.weight2;
            FSwingUpdate(wpos, wind);
            FSwingAdjustPosition(wpos, dist, org);
        }
        float3 to = normalize(wpos - org);
        float4 q = FQuaternionRotationArc(from, to);
        quat = FQuaternionMultiplay(quat, q);
    }
    FSwingAdjustNormalTangent(wn, wt, quat);
}

// object 1543
float3x4 FInstancingStreamSourceMatrix(INSTANCING_INPUT ISI)
{
    return ISI.instance_wmat;
}

// object 1544
float3x4 FInstancingConstantMatrix(INSTANCING_INPUT ISI)
{
    return InstanceMatrix;
}

// object 1545
void FInstancingMultiply(inout float3x4 wmat, INSTANCING_INPUT ISI)
{
}

// object 1546
void FInstancingMultiplyEnable(inout float3x4 wmat, INSTANCING_INPUT ISI)
{
    float3x4 inst_wmat = FInstancingStreamSourceMatrix(ISI);
    wmat = mul(wmat, float4x4(inst_wmat[0], inst_wmat[1], inst_wmat[2], float4(0, 0, 0, 1)));
}

// object 1547
void FInstancing(inout float3 position, inout float3 normal, inout float3 tangent, INSTANCING_INPUT ISI)
{
}

// object 1548
void FInstancingEnable(inout float3 position, inout float3 normal, inout float3 tangent, INSTANCING_INPUT ISI)
{
    float3x4 wmat = FInstancingStreamSourceMatrix(ISI);
    position = mul(wmat, float4(position, 1));
    normal = mul(wmat, float4(normal, 0));
    tangent = mul(wmat, float4(tangent, 0));
}

// object 1549
float LdNormalPackF32(float3 a)
{
    float first8Bit = floor((a.x + 1.0) * 0.5 * 255.0);
    float second8Bit = floor((a.y + 1.0) * 0.5 * 255.0);
    float third7Bit = floor((a.z + 1.0) * 0.5 * 127.0);
    return first8Bit + second8Bit * 256.0 + third7Bit * 65536.0;
}

// object 1550
float3 LdNormalUnpackF32(float a)
{
    float third7Bit = floor(a / 65536.0);
    a = a - third7Bit * 65536.0;
    float second8Bit = floor(a / 256.0);
    a = a - second8Bit * 256.0;
    float first8Bit = floor(a);
    return float3(first8Bit / 255.0 * 2.0 - 1.0, second8Bit / 255.0 * 2.0 - 1.0, third7Bit / 127.0 * 2.0 - 1.0);
}

// object 1551
float2 LdIdxToTexCoord(float idx, float2 WH)
{
    float idxp = idx + 2000.0;
    float v = floor(idxp / WH.x);
    float u = idxp - WH.x * v;
    return float2((u + 0.25) / WH.x, (v + 0.25) / WH.y);
}

// object 1552
void FLdTextureSampler3wPrev(out float3 vtx0, out float3 vtx1, out float3 vtx2, out float3 vtxp0, out float3 vtxp1, out float3 vtxp2, LATTICE_DEFORM_INPUT LDI)
{
    float2 texCoord = float2(0, 0);
    texCoord = LdIdxToTexCoord(LDI.vtx0.x, float2(fLdTexW, fLdTexH));
    vtx0 = tWcVtfPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xyz;
    vtxp0 = tWcVtfPrevPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xyz;
    texCoord = LdIdxToTexCoord(LDI.vtx1.x, float2(fLdTexW, fLdTexH));
    vtx1 = tWcVtfPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xyz;
    vtxp1 = tWcVtfPrevPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xyz;
    texCoord = LdIdxToTexCoord(LDI.vtx2.x, float2(fLdTexW, fLdTexH));
    vtx2 = tWcVtfPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xyz;
    vtxp2 = tWcVtfPrevPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xyz;
}

// object 1553
void FLdTextureSampler3wPrevXBOX(out float3 vtx0, out float3 vtx1, out float3 vtx2, out float3 vtxp0, out float3 vtxp1, out float3 vtxp2, LATTICE_DEFORM_INPUT LDI)
{
    float2 texCoord = float2(0, 0);
    texCoord = LdIdxToTexCoord(LDI.vtx0.x, float2(fLdTexW, fLdTexH));
    vtx0.xy = tWcVtfPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xy;
    vtx0.z = tWcVtfPos1.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).x;
    vtxp0.xy = tWcVtfPrevPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xy;
    vtxp0.z = tWcVtfPrevPos1.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).x;
    texCoord = LdIdxToTexCoord(LDI.vtx1.x, float2(fLdTexW, fLdTexH));
    vtx1.xy = tWcVtfPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xy;
    vtx1.z = tWcVtfPos1.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).x;
    vtxp1.xy = tWcVtfPrevPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xy;
    vtxp1.z = tWcVtfPrevPos1.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).x;
    texCoord = LdIdxToTexCoord(LDI.vtx2.x, float2(fLdTexW, fLdTexH));
    vtx2.xy = tWcVtfPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xy;
    vtx2.z = tWcVtfPos1.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).x;
    vtxp2.xy = tWcVtfPrevPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xy;
    vtxp2.z = tWcVtfPrevPos1.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).x;
}

// object 1554
void FLdDeformerWithPrev(out float3 wpos0, out float3 wpos1, out float3 wn, LATTICE_DEFORM_INPUT LDI)
{
    float3 vtx0 = {0, 0, 0};
    float3 vtx1 = {0, 0, 0};
    float3 vtx2 = {0, 0, 0};
    float3 vtxp0 = {0, 0, 0};
    float3 vtxp1 = {0, 0, 0};
    float3 vtxp2 = {0, 0, 0};
    FLdTextureSampler3wPrev(vtx0, vtx1, vtx2, vtxp0, vtxp1, vtxp2, LDI);
    float3 n = cross(vtx2 - vtx0, vtx1 - vtx0);
    n = normalize(n);
    float3 c = (vtx0 + vtx1 + vtx2) * (1.0 / 3.0);
    float3 vtx3 = c + n * 5.0;
    float w3v = 1 - (LDI.vtx0.y + LDI.vtx1.y + LDI.vtx2.y);
    float w3n = 1 - (LDI.vtx3.y + LDI.vtx4.y + LDI.vtx5.y);
    wpos0 = vtx0 * LDI.vtx0.y + vtx1 * LDI.vtx1.y + vtx2 * LDI.vtx2.y + vtx3 * w3v;
    float3 npos = vtx0 * LDI.vtx3.y + vtx1 * LDI.vtx4.y + vtx2 * LDI.vtx5.y + vtx3 * w3n;
    wpos0 = mul(fSbNullWorldMatrix, float4(wpos0, 1));
    npos = mul(fSbNullWorldMatrix, float4(npos, 1));
    wn = normalize(npos - wpos0);
    float3 np = cross(vtxp2 - vtxp0, vtxp1 - vtxp0);
    np = normalize(np);
    float3 cp = (vtxp0 + vtxp1 + vtxp2) * (1.0 / 3.0);
    float3 vtxp3 = cp + np * 5.0;
    wpos1 = vtxp0 * LDI.vtx0.y + vtxp1 * LDI.vtx1.y + vtxp2 * LDI.vtx2.y + vtxp3 * w3v;
    wpos1 = mul(fSbNullWorldMatrix, float4(wpos1, 1));
}

// object 1555
void FLdTextureSampler3(out float3 vtx0, out float3 vtx1, out float3 vtx2, LATTICE_DEFORM_INPUT LDI)
{
    float2 texCoord = float2(0, 0);
    texCoord = LdIdxToTexCoord(LDI.vtx0.x, float2(fLdTexW, fLdTexH));
    vtx0 = tWcVtfPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xyz;
    texCoord = LdIdxToTexCoord(LDI.vtx1.x, float2(fLdTexW, fLdTexH));
    vtx1 = tWcVtfPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xyz;
    texCoord = LdIdxToTexCoord(LDI.vtx2.x, float2(fLdTexW, fLdTexH));
    vtx2 = tWcVtfPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xyz;
}

// object 1556
void FLdTextureSampler3XBOX(out float3 vtx0, out float3 vtx1, out float3 vtx2, LATTICE_DEFORM_INPUT LDI)
{
    float2 texCoord = float2(0, 0);
    texCoord = LdIdxToTexCoord(LDI.vtx0.x, float2(fLdTexW, fLdTexH));
    vtx0.xy = tWcVtfPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xy;
    vtx0.z = tWcVtfPos1.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).x;
    texCoord = LdIdxToTexCoord(LDI.vtx1.x, float2(fLdTexW, fLdTexH));
    vtx1.xy = tWcVtfPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xy;
    vtx1.z = tWcVtfPos1.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).x;
    texCoord = LdIdxToTexCoord(LDI.vtx2.x, float2(fLdTexW, fLdTexH));
    vtx2.xy = tWcVtfPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xy;
    vtx2.z = tWcVtfPos1.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).x;
}

// object 1557
void FLdDeformer(out float3 wpos, out float3 wn, out float3 wt, float3 normal, float3 tangent, LATTICE_DEFORM_INPUT LDI)
{
    float3 vtx0 = {0, 0, 0};
    float3 vtx1 = {0, 0, 0};
    float3 vtx2 = {0, 0, 0};
    FLdTextureSampler3(vtx0, vtx1, vtx2, LDI);
    float3 n = cross(vtx2 - vtx0, vtx1 - vtx0);
    n = normalize(n);
    float3 c = (vtx0 + vtx1 + vtx2) * (1.0 / 3.0);
    float3 vtx3 = c + n * 5.0;
    float w3v = 1 - (LDI.vtx0.y + LDI.vtx1.y + LDI.vtx2.y);
    float w3n = 1 - (LDI.vtx3.y + LDI.vtx4.y + LDI.vtx5.y);
    wpos = vtx0 * LDI.vtx0.y + vtx1 * LDI.vtx1.y + vtx2 * LDI.vtx2.y + vtx3 * w3v;
    float3 npos = vtx0 * LDI.vtx3.y + vtx1 * LDI.vtx4.y + vtx2 * LDI.vtx5.y + vtx3 * w3n;
    wpos = mul(fSbNullWorldMatrix, float4(wpos, 1));
    npos = mul(fSbNullWorldMatrix, float4(npos, 1));
    wn = normalize(npos - wpos);
    wt = float3(0, 0, 0);
}

// object 1558
void FLdLatticeDeformer(out float3 wpos, out float3 wn, out float3 wt, float3 normal, float3 tangent, LATTICE_DEFORM_INPUT LDI)
{
    float2 texCoord = float2(0, 0);
    texCoord = LdIdxToTexCoord(LDI.vtx0.x, float2(256, 256));
    float3 vtx0 = tWcVtfPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xyz;
    texCoord = LdIdxToTexCoord(LDI.vtx1.x, float2(256, 256));
    float3 vtx1 = tWcVtfPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xyz;
    texCoord = LdIdxToTexCoord(LDI.vtx2.x, float2(256, 256));
    float3 vtx2 = tWcVtfPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xyz;
    texCoord = LdIdxToTexCoord(LDI.vtx3.x, float2(256, 256));
    float3 vtx3 = tWcVtfPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xyz;
    texCoord = LdIdxToTexCoord(LDI.vtx4.x, float2(256, 256));
    float3 vtx4 = tWcVtfPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xyz;
    texCoord = LdIdxToTexCoord(LDI.vtx5.x, float2(256, 256));
    float3 vtx5 = tWcVtfPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xyz;
    texCoord = LdIdxToTexCoord(LDI.vtx6.x, float2(256, 256));
    float3 vtx6 = tWcVtfPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xyz;
    texCoord = LdIdxToTexCoord(LDI.vtx7.x, float2(256, 256));
    float3 vtx7 = tWcVtfPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xyz;
    wpos = vtx0 * LDI.vtx0.y + vtx1 * LDI.vtx1.y + vtx2 * LDI.vtx2.y + vtx3 * LDI.vtx3.y + vtx4 * LDI.vtx4.y + vtx5 * LDI.vtx5.y + vtx6 * LDI.vtx6.y + vtx7 * LDI.vtx7.y;
    wpos *= fLdScale;
}

// object 1559
void FLdTetraDeformer(out float3 wpos, out float3 wn, out float3 wt, float3 normal, float3 tangent, LATTICE_DEFORM_INPUT LDI)
{
    float2 texCoord = float2(0, 0);
    texCoord = LdIdxToTexCoord(LDI.vtx0.x, float2(fLdTexW, fLdTexH));
    float3 vtx0 = tWcVtfPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xyz;
    texCoord = LdIdxToTexCoord(LDI.vtx1.x, float2(fLdTexW, fLdTexH));
    float3 vtx1 = tWcVtfPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xyz;
    texCoord = LdIdxToTexCoord(LDI.vtx2.x, float2(fLdTexW, fLdTexH));
    float3 vtx2 = tWcVtfPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xyz;
    texCoord = LdIdxToTexCoord(LDI.vtx3.x, float2(fLdTexW, fLdTexH));
    float3 vtx3 = tWcVtfPos.SampleLevel(SSPoint, texCoord, 0, int2(0, 0)).xyz;
    float w3v = 1 - (LDI.vtx0.y + LDI.vtx1.y + LDI.vtx2.y);
    float w3n = 1 - (LDI.vtx3.y + LDI.vtx4.y + LDI.vtx5.y);
    wpos = vtx0 * LDI.vtx0.y + vtx1 * LDI.vtx1.y + vtx2 * LDI.vtx2.y + vtx3 * w3v;
    float3 npos = vtx0 * LDI.vtx3.y + vtx1 * LDI.vtx4.y + vtx2 * LDI.vtx5.y + vtx3 * w3n;
    wn = normalize(npos - wpos);
    float4 quat = FQuaternionRotationArc(normal, wn);
    quat = normalize(quat);
    float4 iquat = float4(-quat.x, -quat.y, -quat.z, quat.w);
    float4 q = FQuaternionMultiplay(quat, float4(tangent, 0));
    wt = FQuaternionMultiplay(q, iquat).xyz;
}

// object 1560
void FLdTestDeformer(out float3 wpos, out float3 wn, out float3 wt, float3 normal, float3 tangent, LATTICE_DEFORM_INPUT LDI)
{
    float3 vtx0 = {0, 0, 0};
    float3 vtx1 = {0, 0, 0};
    float3 vtx2 = {0, 0, 0};
    FLdTextureSampler3(vtx0, vtx1, vtx2, LDI);
    float3 n = cross(vtx2 - vtx0, vtx1 - vtx0);
    n = normalize(n);
    float3 c = (vtx0 + vtx1 + vtx2) * (1.0 / 3.0);
    float3 vtx3 = c + n * 5.0;
    float w3v = 1 - (LDI.vtx0.y + LDI.vtx1.y + LDI.vtx2.y);
    wpos = vtx0 * LDI.vtx0.y + vtx1 * LDI.vtx1.y + vtx2 * LDI.vtx2.y + vtx3 * w3v;
    wn = normal;
    wt = tangent;
}

// object 1561
float3x4 FWorldMatrix(WORLD_COORDINATE_INPUT param)
{
    SKINNING_INPUT in_skin = (SKINNING_INPUT)0;
    in_skin.weights = param.weights;
    in_skin.joints = param.joints;
    return FSkinning(in_skin);
}

// object 1562
void FMorph(inout WORLD_COORDINATE_INPUT WI)
{
}

// object 1563
void FMorphPosition(inout WORLD_COORDINATE_INPUT WI)
{
    float3 deltapos = fMorphWeights.x * WI.MI.morphpos0.xyz + fMorphWeights.y * WI.MI.morphpos1.xyz + fMorphWeights.z * WI.MI.morphpos2.xyz + fMorphWeights.w * WI.MI.morphpos3.xyz;
    WI.position += deltapos;
}

// object 1564
void FWorldCoordinate(out float3 wpos, out float3 wn, out float3 wt, out float3 wb, WORLD_COORDINATE_INPUT param)
{
    {
        FMorph(param);
        float3x4 wmat = FWorldMatrix(param);
        FInstancingMultiply(wmat, param.ISI);
        wpos = mul(wmat, float4(param.position, 1));
        wn = mul(wmat, float4(param.normal, 0));
        wt = mul(wmat, float4(param.tangent.xyz, 0));
        wb = cross(wt, wn) * param.tangent.w;
    }
}

// object 1565
void FWorldCoordinateNoNormal(out float3 wpos, out float3 wn, out float3 wt, out float3 wb, WORLD_COORDINATE_INPUT param)
{
    {
        FMorph(param);
        float3x4 wmat = FWorldMatrix(param);
        FInstancingMultiply(wmat, param.ISI);
        wpos = mul(wmat, float4(param.position, 1));
        wn = mul(wmat, float4(param.normal, 0));
        wt = float4(0.0, 1.0, 0.0, 0.0);
        wb = float4(1.0, 0.0, 0.0, 0.0);
    }
}

// object 1566
void FWorldCoordinateSwing(out float3 wpos, out float3 wn, out float3 wt, out float3 wb, WORLD_COORDINATE_INPUT param)
{
    {
        SWING_INPUT SWI = param.SWI;
        float3x4 wmat = FWorldMatrix(param);
        FInstancingMultiply(wmat, param.ISI);
        SWING_INFO info;
        FSwingBillboardDisable(wpos, wn, wt, param.position, param.normal, param.tangent.xyz, wmat, SWI, info);
        FSwingDisable(wpos, wn, wt, wmat, SWI, info);
        wb = cross(wt, wn) * param.tangent.w;
    }
}

// object 1567
void FWorldCoordinateTransformed(out float3 wpos, out float3 wn, out float3 wt, out float3 wb, WORLD_COORDINATE_INPUT param)
{
    {
        wpos = param.position;
        wn = param.normal;
        wt = param.tangent.xyz;
        FInstancing(wpos, wn, wt, param.ISI);
        wb = cross(wt, wn) * param.tangent.w;
    }
}

// object 1568
void FWorldCoordinateLatticeDeform(out float3 wpos, out float3 wn, out float3 wt, out float3 wb, WORLD_COORDINATE_INPUT param)
{
    {
        float3x4 wmat = FWorldMatrix(param);
        float3 wn_skin = mul(wmat, float4(param.normal, 0));
        float3 wt_skin = mul(wmat, float4(param.tangent.xyz, 0));
        if (param.LDI.vtx3.x < -7000)
        {
            wpos = mul(wmat, float4(param.position, 1));
            wn = wn_skin;
        }
        else
        {
            FLdDeformer(wpos, wn, wt, param.normal, param.tangent.xyz, param.LDI);
            wn_skin = normalize(wn_skin);
            float s = param.LDI.vtx5.x;
            float3 ss = float3(s, s, s);
            wn = lerp(wn_skin, wn, ss);
        }
        wt = wt_skin;
        FInstancing(wpos, wn, wt, param.ISI);
        wb = cross(wt, wn) * param.tangent.w;
    }
}

// object 1569
void FWorldCoordinateLatticeDeformEdge(out float3 wpos, out float3 wn, out float3 wt, out float3 wb, WORLD_COORDINATE_INPUT param)
{
    {
        float3 wn_skin = param.normal;
        float3 wt_skin = param.tangent.xyz;
        if (param.LDI.vtx3.x < -7000)
        {
            wpos = param.position;
            wn = wn_skin;
        }
        else
        {
            FLdDeformer(wpos, wn, wt, param.normal, param.tangent.xyz, param.LDI);
            wn_skin = normalize(wn_skin);
            float s = param.LDI.vtx5.x;
            float3 ss = float3(s, s, s);
            wn = lerp(wn_skin, wn, ss);
        }
        wt = wt_skin;
        FInstancing(wpos, wn, wt, param.ISI);
        wb = cross(wt, wn) * param.tangent.w;
    }
}

// object 1570
void FWorldCoordinateSymmetry(out float3 wpos, out float3 wn, out float3 wt, out float3 wb, WORLD_COORDINATE_INPUT param)
{
    {
        float3x4 wmat = FWorldMatrix(param);
        float3 nwn = normalize(param.normal);
        float3 nwt = normalize(param.tangent.xyz);
        nwn.yz *= -1.0;
        wn = mul(wmat, float4(nwn, 0.0));
        nwt *= -1.0;
        wt = mul(wmat, float4(nwt, 0.0));
        wmat[0].x *= -1.0;
        wmat[1].x *= -1.0;
        wmat[2].x *= -1.0;
        wpos = mul(wmat, float4(param.position, 1.0));
        FInstancing(wpos, wn, wt, param.ISI);
        wb = cross(wt, wn) * param.tangent.w;
    }
}

// object 1571
void FWorldCoordinateFromTexture(out float3 wpos, out float3 wn, out float3 wt, out float3 wb, WORLD_COORDINATE_INPUT param)
{
    {
        float3x4 wmat = FWorldMatrix(param);
        float3 nwt = normalize(param.tangent.xyz);
        wpos = tVertexPositionMap.SampleLevel(SSPoint, param.VPI.proj_idx, 0, int2(0, 0)).xyz;
        wt = tVertexTangentMap.SampleLevel(SSPoint, param.VPI.proj_idx, 0, int2(0, 0)).xyz;
        wn = normalize(tVertexNormalMap.SampleLevel(SSPoint, param.VPI.proj_idx, 0, int2(0, 0)).xyz);
        FInstancing(wpos, wn, wt, param.ISI);
        wb = cross(wt, wn) * param.tangent.w;
    }
}

// object 1572
void FWorldCoordinateFromTextureCalcTangnet(out float3 wpos, out float3 wn, out float3 wt, out float3 wb, WORLD_COORDINATE_INPUT param)
{
    {
        float3x4 wmat = FWorldMatrix(param);
        wt = mul(wmat, float4(param.tangent.xyz, 0));
        wpos = tVertexPositionMap.SampleLevel(SSPoint, param.VPI.proj_idx, 0, int2(0, 0)).xyz;
        wn = normalize(tVertexNormalMap.SampleLevel(SSPoint, param.VPI.proj_idx, 0, int2(0, 0)).xyz);
        FInstancing(wpos, wn, wt, param.ISI);
        wb = cross(wt, wn) * param.tangent.w;
    }
}

// object 1573
float4 FShaderAttributes(WORLD_COORDINATE_INPUT param)
{
    return 0;
}

// object 1574
float4 FShaderAttributesVTF(WORLD_COORDINATE_INPUT param)
{
    float4 attr;
    attr = tShaderAttributes.SampleLevel(SSPoint, float1(param.joints[0] / 256.0), 0) * param.weights[0];
    attr += tShaderAttributes.SampleLevel(SSPoint, float1(param.joints[1] / 256.0), 0) * param.weights[1];
    attr += tShaderAttributes.SampleLevel(SSPoint, float1(param.joints[2] / 256.0), 0) * param.weights[2];
    attr += tShaderAttributes.SampleLevel(SSPoint, float1(param.joints[3] / 256.0), 0) * param.weights[3];
    attr += tShaderAttributes.SampleLevel(SSPoint, float1(param.joints[4] / 256.0), 0) * param.weights[4];
    attr += tShaderAttributes.SampleLevel(SSPoint, float1(param.joints[5] / 256.0), 0) * param.weights[5];
    attr += tShaderAttributes.SampleLevel(SSPoint, float1(param.joints[6] / 256.0), 0) * param.weights[6];
    attr += tShaderAttributes.SampleLevel(SSPoint, float1(param.joints[7] / 256.0), 0) * param.weights[7];
    return attr;
}

// object 1575
MATERIAL_OUTPUT VS_MaterialNull(MATERIAL_INPUT I, SWING_INPUT SWI, MORPH_INPUT MI, SOFTBODY_INPUT SI, int instance_id : SV_InstanceID = 0)
{
    MATERIAL_OUTPUT O = (MATERIAL_OUTPUT)0;
    float3 wpos = {0, 0, 0};
    float3 wn = {0, 0, 0};
    float3 wt = {0, 0, 0};
    float3 wb = {0, 0, 0};
    WORLD_COORDINATE_INPUT W = (WORLD_COORDINATE_INPUT)0;
    W.position = I.position;
    W.normal = I.normal;
    W.tangent = I.tangent;
    W.weights = I.weights;
    W.joints = I.joints;
    W.SWI = SWI;
    W.MI = MI;
    W.SI = SI;
    W.instance_id = instance_id;
    FWorldCoordinate(wpos, wn, wt, wb, W);
    O.position = FViewProj(wpos);
    O.wnormal = wn;
    return O;
}

// object 1576
float4 PS_MaterialNull(MATERIAL_OUTPUT I, bool isfrontface = true) : SV_TARGET
{
    float x = fmod(floor(I.position.x / 16), 2);
    float y = fmod(floor(I.position.y / 16), 2);
    float v = x == 0 && y == 0 || x == 1 && y == 1 ? 0 : 1;
    v = v * 0.5 + 0.5;
    v *= saturate(0.1 + dot(normalize(mul(float4(normalize(I.wnormal), 0), fView).xyz), float3(0, 0, 1)));
    return float4(v, v, v, 1);
}

// object 1577
MATERIAL_OUTPUT VS_MaterialDummy(MATERIAL_INPUT I, SWING_INPUT SWI, MORPH_INPUT MI, SOFTBODY_INPUT SI, LATTICE_DEFORM_INPUT LDI, INSTANCING_INPUT ISI, PROJECTION_INPUT VPI, int instance_id : SV_InstanceID = 0)
{
    MATERIAL_OUTPUT O = (MATERIAL_OUTPUT)0;
    float3 wpos = {0, 0, 0};
    float3 wn = {0, 0, 0};
    float3 wt = {0, 0, 0};
    float3 wb = {0, 0, 0};
    WORLD_COORDINATE_INPUT W = (WORLD_COORDINATE_INPUT)0;
    W.position = I.position;
    W.normal = I.normal;
    W.tangent = I.tangent;
    W.weights = I.weights;
    W.joints = I.joints;
    W.SWI = SWI;
    W.MI = MI;
    W.SI = SI;
    W.LDI = LDI;
    W.ISI = ISI;
    W.VPI = VPI;
    W.instance_id = instance_id;
    FWorldCoordinate(wpos, wn, wt, wb, W);
    O.position = FViewProj(wpos, I.uv_unique);
    O.uv_primary = I.uv_primary;
    return O;
}

// object 1578
float4 PS_MaterialDummy(float4 sv_position : SV_Position = float4(0.0, 0.0, 0.0, 0.0), float2 uv_primary : UV_Primary = float2(0.0, 0.0)) : SV_Target
{
    float4 c = tAlbedoMap.Sample(SSWrapLinear, uv_primary);
    c *= fDummyColor;
    clip(c.w - 0.001);
    return c;
}

// object 1579
SYSTEM_OUTPUT VS_Dummy(float3 position : Position)
{
    SYSTEM_OUTPUT O = (SYSTEM_OUTPUT)0;
    O.position = float4(0, 0, 0, 1);
    O.texcoord = float2(0, 0);
    O.color = 0;
    return O;
}

// object 1580
float4 PS_Dummy(float4 sv_position : SV_Position) : SV_Target
{
    return fDummyColor;
}

// object 1581
MATERIAL_OUTPUT VS_MaterialDummyEdge(MATERIAL_INPUT I)
{
    MATERIAL_OUTPUT O = (MATERIAL_OUTPUT)0;
    SKINNING_INPUT in_skin = (SKINNING_INPUT)0;
    float3 wpos = I.position;
    O.position = mul(float4(wpos, 1), fViewProj);
    O.uv_primary = I.uv_primary;
    return O;
}

// object 1582
float4 PS_DummyPicker0(float4 sv_position : SV_Position) : SV_Target
{
    return fPickColor0;
}

// object 1583
float4 PS_DummyPicker1(float4 sv_position : SV_Position) : SV_Target
{
    return fPickColor1;
}

// object 1584
float4 PS_DummyPicker2(float4 sv_position : SV_Position) : SV_Target
{
    return fPickColor2;
}

// object 1585
float4 PS_DummyPicker3(float4 sv_position : SV_Position) : SV_Target
{
    return fPickColor3;
}

// object 1586
float4 PS_DummyDynamicPicker(float4 sv_position : SV_Position) : SV_Target
{
    return fDynamicPickerColor;
}

// object 1587
float3 hsv2rgb(float3 hsv)
{
    float3 rgb = 0;
    if (hsv.y < 0)
    {
        rgb = hsv.zzz;
    }
    else
    {
        hsv.x *= 6.0;
        float i = floor(hsv.x);
        float f = hsv.x - i;
        float aa = hsv.z * (1.0 - hsv.y);
        float bb = hsv.z * (1.0 - hsv.y * f);
        float cc = hsv.z * (1.0 - hsv.y * (1.0 - f));
        if (i - 1 < 0)
        {
            rgb = float3(hsv.z, cc, aa);
        }
        else
            if (i - 2 < 0)
            {
                rgb = float3(bb, hsv.z, aa);
            }
            else
                if (i - 3 < 0)
                {
                    rgb = float3(aa, hsv.z, cc);
                }
                else
                    if (i - 4 < 0)
                    {
                        rgb = float3(aa, bb, hsv.z);
                    }
                    else
                        if (i - 5 < 0)
                        {
                            rgb = float3(cc, aa, hsv.z);
                        }
                        else
                        {
                            rgb = float3(hsv.z, aa, bb);
                        }
    }
    return rgb;
}

// object 1588
float2 vdUnpackU8U8N(float Input)
{
    return float2(Input, Input);
}

// object 1589
float2 FVDMaskUVTransformOffset(float2 uv) : VertexDispMaskUVTrans
{
    float2 duv;
    duv.x = dot(float4(uv, 0, 1), fVertexDispMaskUV[0]);
    duv.y = dot(float4(uv, 0, 1), fVertexDispMaskUV[1]);
    return duv;
}

// object 1590
float2 FVDMaskUVTransform(float2 uv) : VertexDispMaskUVTrans
{
    return uv;
}

// object 1591
float2 FVDUVTransformOffset(float2 uv) : VertexDispUVTrans
{
    float2 duv;
    duv.x = dot(float4(uv, 0, 1), fVertexDispUV[0]);
    duv.y = dot(float4(uv, 0, 1), fVertexDispUV[1]);
    return duv;
}

// object 1592
float2 FVDUVTransform(float2 uv) : VertexDispUVTrans
{
    return uv;
}

// object 1593
float2 FVDUVPrimary(float2 uv_primary, float2 uv_secondary, float2 uv_unique, float2 uv_extend) : VertexDispUVSelector
{
    return uv_primary;
}

// object 1594
float2 FVDUVSecondary(float2 uv_primary, float2 uv_secondary, float2 uv_unique, float2 uv_extend) : VertexDispUVSelector
{
    return uv_secondary;
}

// object 1595
float2 FVDUVUnique(float2 uv_primary, float2 uv_secondary, float2 uv_unique, float2 uv_extend) : VertexDispUVSelector
{
    return uv_unique;
}

// object 1596
float2 FVDUVExtend(float2 uv_primary, float2 uv_secondary, float2 uv_unique, float2 uv_extend) : VertexDispUVSelector
{
    return uv_extend;
}

// object 1597
float2 FUVVertexDisplacement(float2 uv_primary, float2 uv_secondary, float2 uv_unique, float2 uv_extend) : VertexDispUVSelector
{
    return uv_extend;
}

// object 1598
float FVDGetMask(float2 uv_vd, float occlusion) : VDGetMask
{
    float mask = tVtxDispMask.SampleLevel(SSWrapLinear, FVDMaskUVTransform(uv_vd), 0, int2(0, 0)).x;
    return mask;
}

// object 1599
float FVDGetMaskFromTexture(float2 uv_vd, float occlusion) : VDGetMask
{
    float mask = tVtxDispMask.SampleLevel(SSWrapLinear, FVDMaskUVTransform(uv_vd), 0, int2(0, 0)).x;
    return mask;
}

// object 1600
float FVDGetMaskFromAO(float2 uv_vd, float occlusion) : VDGetMask
{
    return occlusion;
}

// object 1601
float FVDGetMaskDisable(float2 uv_vd, float occlusion) : VDGetMask
{
    return 1.0;
}

// object 1602
void FVertexDisplacement(inout float3 wpos, inout float3 wn, float3 wt, inout float3 wb, float2 uv_primary, float2 uv_secondary, float2 uv_unique, float2 uv_extend, float tangent_w, float occlusion)
{
}

// object 1603
void FVertexDisplacementCurveU(inout float3 wpos, inout float3 wn, float3 wt, inout float3 wb, float2 uv_primary, float2 uv_secondary, float2 uv_unique, float2 uv_extend, float tangent_w, float occlusion)
{
    float3 position = wpos;
    float3 normal = normalize(wn);
    float3 t = normalize(wt);
    float3 b = cross(t, normal) * tangent_w;
    float3 pushNormal = normalize(normal + t * fVtxDispTiltU + b * fVtxDispTiltV);
    float2 uv_vd = FUVVertexDisplacement(uv_primary, uv_secondary, uv_unique, uv_extend);
    float texcoord = fVtxDispInvArea * frac(uv_vd.x + fVtxDispStart);
    float texcoord_m = fVtxDispInvArea * frac(uv_vd.x + fVtxDispStart - 1.0 / 128.0);
    float texcoord_p = fVtxDispInvArea * frac(uv_vd.x + fVtxDispStart + 1.0 / 128.0);
    float push = tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord, 0.125), 0, int2(0, 0)).x;
    float mask = FVDGetMask(uv_vd, occlusion);
    float scale = fVtxDispScale * mask;
    position += pushNormal * push * scale;
    float dhdu = tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord_m, 0.125), 0, int2(0, 0)).x - tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord_p, 0.125), 0, int2(0, 0)).x;
    float dhdv = 0.0;
    dhdu *= fVtxDispRCN * scale * (2.0 / 128.0);
    normal = normalize(normal + t * dhdu + b * dhdv);
    wpos = position;
    wn = normal;
    wb = cross(wt, wn) * tangent_w;
}

// object 1604
void FVertexDisplacementCurveV(inout float3 wpos, inout float3 wn, float3 wt, inout float3 wb, float2 uv_primary, float2 uv_secondary, float2 uv_unique, float2 uv_extend, float tangent_w, float occlusion)
{
    float3 position = wpos;
    float3 normal = normalize(wn);
    float3 t = normalize(wt);
    float3 b = cross(t, normal) * tangent_w;
    float3 pushNormal = normalize(normal + t * fVtxDispTiltU + b * fVtxDispTiltV);
    float2 uv_vd = FUVVertexDisplacement(uv_primary, uv_secondary, uv_unique, uv_extend);
    float texcoord = fVtxDispInvArea * frac(uv_vd.y + fVtxDispStart);
    float texcoord_m = fVtxDispInvArea * frac(uv_vd.y + fVtxDispStart - 1.0 / 128.0);
    float texcoord_p = fVtxDispInvArea * frac(uv_vd.y + fVtxDispStart + 1.0 / 128.0);
    float push = tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord, 0.125), 0, int2(0, 0)).x;
    float mask = FVDGetMask(uv_vd, occlusion);
    float scale = fVtxDispScale * mask;
    position += pushNormal * push * scale;
    float dhdu = 0.0;
    float dhdv = tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord_m, 0.125), 0, int2(0, 0)).x - tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord_p, 0.125), 0, int2(0, 0)).x;
    dhdv *= fVtxDispRCN * scale * (2.0 / 128.0);
    normal = normalize(normal + t * dhdu + b * dhdv);
    wpos = position;
    wn = normal;
    wb = cross(wt, wn) * tangent_w;
}

// object 1605
void FVertexDisplacementCurveUV(inout float3 wpos, inout float3 wn, float3 wt, inout float3 wb, float2 uv_primary, float2 uv_secondary, float2 uv_unique, float2 uv_extend, float tangent_w, float occlusion)
{
    float3 position = wpos;
    float3 normal = normalize(wn);
    float3 t = normalize(wt);
    float3 b = cross(t, normal) * tangent_w;
    float3 pushNormal = normalize(normal + t * fVtxDispTiltU + b * fVtxDispTiltV);
    float2 uv_vd = FUVVertexDisplacement(uv_primary, uv_secondary, uv_unique, uv_extend);
    float texcoord = fVtxDispInvArea * frac(uv_vd.x + fVtxDispStart);
    float texcoord_m = fVtxDispInvArea * frac(uv_vd.x + fVtxDispStart - 1.0 / 128.0);
    float texcoord_p = fVtxDispInvArea * frac(uv_vd.x + fVtxDispStart + 1.0 / 128.0);
    float push = tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord, 0.125), 0, int2(0, 0)).x;
    float mask = FVDGetMask(uv_vd, occlusion);
    float scale = fVtxDispScale * mask;
    float texcoord2 = fVtxDispInvArea2 * frac(uv_vd.y + fVtxDispStart2);
    float texcoord2_m = fVtxDispInvArea2 * frac(uv_vd.y + fVtxDispStart2 - 1.0 / 128.0);
    float texcoord2_p = fVtxDispInvArea2 * frac(uv_vd.y + fVtxDispStart2 + 1.0 / 128.0);
    float push2 = tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord2, 0.125), 0, int2(0, 3)).x;
    float scale2 = fVtxDispScale2 * mask;
    position += pushNormal * (push * scale + push2 * scale2);
    float dhdu = tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord_m, 0.125), 0, int2(0, 0)).x - tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord_p, 0.125), 0, int2(0, 0)).x;
    float dhdv = tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord2_m, 0.125), 0, int2(0, 3)).x - tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord2_p, 0.125), 0, int2(0, 3)).x;
    dhdu *= fVtxDispRCN * scale * (2.0 / 128.0);
    dhdv *= fVtxDispRCN2 * scale2 * (2.0 / 128.0);
    normal = normalize(normal + t * dhdu + b * dhdv);
    wpos = position;
    wn = normal;
    wb = cross(wt, wn) * tangent_w;
}

// object 1606
void FVertexDisplacementDirU(inout float3 wpos, inout float3 wn, float3 wt, inout float3 wb, float2 uv_primary, float2 uv_secondary, float2 uv_unique, float2 uv_extend, float tangent_w, float occlusion)
{
    float3 position = wpos;
    float3 normal = normalize(wn);
    float3 t = normalize(wt);
    float3 b = cross(t, normal) * tangent_w;
    float2 uv_vd = FUVVertexDisplacement(uv_primary, uv_secondary, uv_unique, uv_extend);
    float texcoord = fVtxDispInvArea * frac(uv_vd.x + fVtxDispStart);
    float texcoord_m = fVtxDispInvArea * frac(uv_vd.x + fVtxDispStart - 1.0 / 128.0);
    float texcoord_p = fVtxDispInvArea * frac(uv_vd.x + fVtxDispStart + 1.0 / 128.0);
    float push = tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord, 0.125), 0, int2(0, 0)).x;
    float mask = FVDGetMask(uv_vd, occlusion);
    float scale = fVtxDispScale * mask;
    position += fVtxDispDirection * push * scale;
    float dhdu = tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord_m, 0.125), 0, int2(0, 0)).x - tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord_p, 0.125), 0, int2(0, 0)).x;
    float dhdv = 0.0;
    dhdu *= fVtxDispRCN * scale * (2.0 / 128.0);
    normal = normalize(normal + t * dhdu + b * dhdv);
    wpos = position;
    wn = normal;
    wb = cross(wt, wn) * tangent_w;
}

// object 1607
void FVertexDisplacementDirV(inout float3 wpos, inout float3 wn, float3 wt, inout float3 wb, float2 uv_primary, float2 uv_secondary, float2 uv_unique, float2 uv_extend, float tangent_w, float occlusion)
{
    float3 position = wpos;
    float3 normal = normalize(wn);
    float3 t = normalize(wt);
    float3 b = cross(t, normal) * tangent_w;
    float2 uv_vd = FUVVertexDisplacement(uv_primary, uv_secondary, uv_unique, uv_extend);
    float texcoord = fVtxDispInvArea * frac(uv_vd.y + fVtxDispStart);
    float texcoord_m = fVtxDispInvArea * frac(uv_vd.y + fVtxDispStart - 1.0 / 128.0);
    float texcoord_p = fVtxDispInvArea * frac(uv_vd.y + fVtxDispStart + 1.0 / 128.0);
    float push = tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord, 0.125), 0, int2(0, 0)).x;
    float mask = FVDGetMask(uv_vd, occlusion);
    float scale = fVtxDispScale * mask;
    position += fVtxDispDirection * push * scale;
    float dhdu = 0.0;
    float dhdv = tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord_m, 0.125), 0, int2(0, 0)).x - tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord_p, 0.125), 0, int2(0, 0)).x;
    dhdv *= fVtxDispRCN * scale * (2.0 / 128.0);
    normal = normalize(normal + t * dhdu + b * dhdv);
    wpos = position;
    wn = normal;
    wb = cross(wt, wn) * tangent_w;
}

// object 1608
void FVertexDisplacementDirUV(inout float3 wpos, inout float3 wn, float3 wt, inout float3 wb, float2 uv_primary, float2 uv_secondary, float2 uv_unique, float2 uv_extend, float tangent_w, float occlusion)
{
    float3 position = wpos;
    float3 normal = normalize(wn);
    float3 t = normalize(wt);
    float3 b = cross(t, normal) * tangent_w;
    float2 uv_vd = FUVVertexDisplacement(uv_primary, uv_secondary, uv_unique, uv_extend);
    float texcoord = fVtxDispInvArea * frac(uv_vd.x + fVtxDispStart);
    float texcoord_m = fVtxDispInvArea * frac(uv_vd.x + fVtxDispStart - 1.0 / 128.0);
    float texcoord_p = fVtxDispInvArea * frac(uv_vd.x + fVtxDispStart + 1.0 / 128.0);
    float push = tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord, 0.125), 0, int2(0, 0)).x;
    float mask = FVDGetMask(uv_vd, occlusion);
    float scale = fVtxDispScale * mask;
    float texcoord2 = fVtxDispInvArea2 * frac(uv_vd.y + fVtxDispStart2);
    float texcoord2_m = fVtxDispInvArea2 * frac(uv_vd.y + fVtxDispStart2 - 1.0 / 128.0);
    float texcoord2_p = fVtxDispInvArea2 * frac(uv_vd.y + fVtxDispStart2 + 1.0 / 128.0);
    float push2 = tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord2, 0.125), 0, int2(0, 3)).x;
    float scale2 = fVtxDispScale2 * mask;
    position += fVtxDispDirection * (push * scale + push2 * scale2);
    float dhdu = tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord_m, 0.125), 0, int2(0, 0)).x - tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord_p, 0.125), 0, int2(0, 0)).x;
    float dhdv = tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord2_m, 0.125), 0, int2(0, 3)).x - tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord2_p, 0.125), 0, int2(0, 3)).x;
    dhdu *= fVtxDispRCN * scale * (2.0 / 128.0);
    dhdv *= fVtxDispRCN2 * scale2 * (2.0 / 128.0);
    normal = normalize(normal + t * dhdu + b * dhdv);
    wpos = position;
    wn = normal;
    wb = cross(wt, wn) * tangent_w;
}

// object 1609
void FVertexDisplacementMap(inout float3 wpos, inout float3 wn, float3 wt, inout float3 wb, float2 uv_primary, float2 uv_secondary, float2 uv_unique, float2 uv_extend, float tangent_w, float occlusion)
{
    float3 position = wpos;
    float3 normal = normalize(wn);
    float3 t = normalize(wt);
    float3 b = cross(t, normal) * tangent_w;
    float3 pushNormal = normalize(normal + t * fVtxDispTiltU + b * fVtxDispTiltV);
    float2 uv_vd = FUVVertexDisplacement(uv_primary, uv_secondary, uv_unique, uv_extend);
    float push = tVtxDisplacement.SampleLevel(SSWrapLinear, FVDUVTransform(uv_vd), 0, int2(0, 0)).x;
    float mask = FVDGetMask(uv_vd, occlusion);
    float scale = fVtxDispScale * mask;
    position += pushNormal * push * scale;
    float dhdu = tVtxDisplacement.SampleLevel(SSWrapLinear, FVDUVTransform(uv_vd), 0, int2(-1, 0)).x - tVtxDisplacement.SampleLevel(SSWrapLinear, FVDUVTransform(uv_vd), 0, int2(1, 0)).x;
    float dhdv = tVtxDisplacement.SampleLevel(SSWrapLinear, FVDUVTransform(uv_vd), 0, int2(0, -1)).x - tVtxDisplacement.SampleLevel(SSWrapLinear, FVDUVTransform(uv_vd), 0, int2(0, 1)).x;
    dhdu *= fVtxDispRCN * scale * (2.0 / 128.0);
    dhdv *= fVtxDispRCN2 * scale * (2.0 / 128.0);
    normal = normalize(normal + t * dhdu + b * dhdv);
    wpos = position;
    wn = normal;
    wb = cross(wt, wn) * tangent_w;
}

// object 1610
void FVertexDisplacementMapDir(inout float3 wpos, inout float3 wn, float3 wt, inout float3 wb, float2 uv_primary, float2 uv_secondary, float2 uv_unique, float2 uv_extend, float tangent_w, float occlusion)
{
    float3 position = wpos;
    float3 normal = normalize(wn);
    float3 t = normalize(wt);
    float3 b = cross(t, normal) * tangent_w;
    float2 uv_vd = FUVVertexDisplacement(uv_primary, uv_secondary, uv_unique, uv_extend);
    float push = tVtxDisplacement.SampleLevel(SSWrapLinear, FVDUVTransform(uv_vd), 0, int2(0, 0)).x;
    float mask = FVDGetMask(uv_vd, occlusion);
    float scale = fVtxDispScale * mask;
    position += fVtxDispDirection * push * scale;
    float dhdu = tVtxDisplacement.SampleLevel(SSWrapLinear, FVDUVTransform(uv_vd), 0, int2(-1, 0)).x - tVtxDisplacement.SampleLevel(SSWrapLinear, FVDUVTransform(uv_vd), 0, int2(1, 0)).x;
    float dhdv = tVtxDisplacement.SampleLevel(SSWrapLinear, FVDUVTransform(uv_vd), 0, int2(0, -1)).x - tVtxDisplacement.SampleLevel(SSWrapLinear, FVDUVTransform(uv_vd), 0, int2(0, 1)).x;
    dhdu *= fVtxDispRCN * scale * (2.0 / 128.0);
    dhdv *= fVtxDispRCN2 * scale * (2.0 / 128.0);
    normal = normalize(normal + t * dhdu + b * dhdv);
    wpos = position;
    wn = normal;
    wb = cross(wt, wn) * tangent_w;
}

// object 1611
void fVtxDispGenWave(inout float3 position, inout float3 normal, float2 uv, float2 uv_vd, float3 pushNormal, float scale, float3 t, float3 b, float radius, float startTime)
{
    float dist = -1.0;
    float len = length(uv - uv_vd);
    if (len < radius)
    {
        dist = saturate(len);
    }
    if (dist >= 0.0)
    {
        float texcoord = fVtxDispInvArea * frac(dist + fVtxDispStart - startTime);
        float texcoord_m = fVtxDispInvArea * frac(dist + fVtxDispStart - startTime - 1.0 / 128.0);
        float texcoord_p = fVtxDispInvArea * frac(dist + fVtxDispStart - startTime + 1.0 / 128.0);
        float push = tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord, 0.125), 0, int2(0, 0)).x;
        float falloff = tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord, 0.125), 0, int2(0, 3)).x;
        position += pushNormal * push * scale * falloff;
        float dhdu = tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord_m, 0.125), 0, int2(0, 0)).x - tVtxDisplacement.SampleLevel(SSClampLinear, float2(texcoord_p, 0.125), 0, int2(0, 0)).x;
        float dhdv = -dhdu;
        dhdu *= fVtxDispRCN * scale * (uv - uv_vd).x * (2.0 / 128.0);
        dhdv *= fVtxDispRCN * scale * (uv - uv_vd).y * (2.0 / 128.0);
        normal = normalize(normal + t * dhdu + b * dhdv);
    }
}

// object 1612
void FVertexDisplacementWave(inout float3 wpos, inout float3 wn, float3 wt, inout float3 wb, float2 uv_primary, float2 uv_secondary, float2 uv_unique, float2 uv_extend, float tangent_w, float occlusion)
{
    float3 position = wpos;
    float3 normal = normalize(wn);
    float3 t = normalize(wt);
    float3 b = cross(t, normal) * tangent_w;
    float3 pushNormal = normalize(normal + t * fVtxDispTiltU + b * fVtxDispTiltV);
    float2 uv_vd = FUVVertexDisplacement(uv_primary, uv_secondary, uv_unique, uv_extend);
    float mask = FVDGetMask(uv_vd, occlusion);
    float scale = fVtxDispScale * mask;
    float2 uv0 = frac(fVtxDispRandUV0 * 2.0) * fVtxDispWRndRad;
    float2 uv1 = frac(fVtxDispRandUV1 * 2.0) * fVtxDispWRndRad;
    float2 uv2 = frac(fVtxDispRandUV2 * 2.0) * fVtxDispWRndRad;
    float2 uv3 = frac(fVtxDispRandUV3 * 2.0) * fVtxDispWRndRad;
    float2 uv4 = frac(fVtxDispRandUV4 * 2.0) * fVtxDispWRndRad;
    float2 uv5 = frac(fVtxDispRandUV5 * 2.0) * fVtxDispWRndRad;
    float2 uv6 = frac(fVtxDispRandUV6 * 2.0) * fVtxDispWRndRad;
    float2 uv7 = frac(fVtxDispRandUV7 * 2.0) * fVtxDispWRndRad;
    fVtxDispGenWave(position, normal, frac(fVtxDispWUV0 + uv0), uv_vd, pushNormal, scale, t, b, fVtxDispWRad0, 0.0);
    fVtxDispGenWave(position, normal, frac(fVtxDispWUV1 + uv1), uv_vd, pushNormal, scale, t, b, fVtxDispWRad1, 0.0);
    fVtxDispGenWave(position, normal, frac(fVtxDispWUV2 + uv2), uv_vd, pushNormal, scale, t, b, fVtxDispWRad2, 0.0);
    fVtxDispGenWave(position, normal, frac(fVtxDispWUV3 + uv3), uv_vd, pushNormal, scale, t, b, fVtxDispWRad3, 0.0);
    fVtxDispGenWave(position, normal, frac(fVtxDispWUV4 + uv4), uv_vd, pushNormal, scale, t, b, fVtxDispWRad4, 0.0);
    fVtxDispGenWave(position, normal, frac(fVtxDispWUV5 + uv5), uv_vd, pushNormal, scale, t, b, fVtxDispWRad5, 0.0);
    fVtxDispGenWave(position, normal, frac(fVtxDispWUV6 + uv6), uv_vd, pushNormal, scale, t, b, fVtxDispWRad6, 0.0);
    fVtxDispGenWave(position, normal, frac(fVtxDispWUV7 + uv7), uv_vd, pushNormal, scale, t, b, fVtxDispWRad7, 0.0);
    wpos = position;
    wn = normal;
    wb = cross(wt, wn) * tangent_w;
}

// object 1613
void FVertexDisplacementWaveRandom(inout float3 wpos, inout float3 wn, float3 wt, inout float3 wb, float2 uv_primary, float2 uv_secondary, float2 uv_unique, float2 uv_extend, float tangent_w, float occlusion)
{
    float3 position = wpos;
    float3 normal = normalize(wn);
    float3 t = normalize(wt);
    float3 b = cross(t, normal) * tangent_w;
    float3 pushNormal = normalize(normal + t * fVtxDispTiltU + b * fVtxDispTiltV);
    float2 uv_vd = FUVVertexDisplacement(uv_primary, uv_secondary, uv_unique, uv_extend);
    float mask = FVDGetMask(uv_vd, occlusion);
    float scale = fVtxDispScale * mask;
    float2 uv0 = frac(fVtxDispRandUV0 * 2.0);
    float2 uv1 = frac(fVtxDispRandUV1 * 2.0);
    float2 uv2 = frac(fVtxDispRandUV2 * 2.0);
    float2 uv3 = frac(fVtxDispRandUV3 * 2.0);
    float2 uv4 = frac(fVtxDispRandUV4 * 2.0);
    float2 uv5 = frac(fVtxDispRandUV5 * 2.0);
    float2 uv6 = frac(fVtxDispRandUV6 * 2.0);
    float2 uv7 = frac(fVtxDispRandUV7 * 2.0);
    fVtxDispGenWave(position, normal, uv0, uv_vd, pushNormal, scale, t, b, fVtxDispNWRad0, fVtxDispNWStart0 / fVtxDispWAnimLength);
    fVtxDispGenWave(position, normal, uv1, uv_vd, pushNormal, scale, t, b, fVtxDispNWRad1, fVtxDispNWStart1 / fVtxDispWAnimLength);
    fVtxDispGenWave(position, normal, uv2, uv_vd, pushNormal, scale, t, b, fVtxDispNWRad2, fVtxDispNWStart2 / fVtxDispWAnimLength);
    fVtxDispGenWave(position, normal, uv3, uv_vd, pushNormal, scale, t, b, fVtxDispNWRad3, fVtxDispNWStart3 / fVtxDispWAnimLength);
    fVtxDispGenWave(position, normal, uv4, uv_vd, pushNormal, scale, t, b, fVtxDispNWRad4, fVtxDispNWStart4 / fVtxDispWAnimLength);
    fVtxDispGenWave(position, normal, uv5, uv_vd, pushNormal, scale, t, b, fVtxDispNWRad5, fVtxDispNWStart5 / fVtxDispWAnimLength);
    fVtxDispGenWave(position, normal, uv6, uv_vd, pushNormal, scale, t, b, fVtxDispNWRad6, fVtxDispNWStart6 / fVtxDispWAnimLength);
    fVtxDispGenWave(position, normal, uv7, uv_vd, pushNormal, scale, t, b, fVtxDispNWRad7, fVtxDispNWStart7 / fVtxDispWAnimLength);
    wpos = position;
    wn = normal;
    wb = cross(wt, wn) * tangent_w;
}

// object 1614
void FVertexDisplacementWavePlus(inout float3 wpos, inout float3 wn, float3 wt, inout float3 wb, float2 uv_primary, float2 uv_secondary, float2 uv_unique, float2 uv_extend, float tangent_w, float occlusion)
{
}

// object 1615
void FVertexDisplacementDirExplosion(inout float3 wpos, inout float3 wn, float3 wt, inout float3 wb, float2 uv_primary, float2 uv_secondary, float2 uv_unique, float2 uv_extend, float tangent_w, float occlusion)
{
    float3 position = wpos;
    float2 uv_vd = FUVVertexDisplacement(uv_primary, uv_secondary, uv_unique, uv_extend);
    uint2 i = (uint2)floor(uv_vd * 4.0);
    uint idx = 4 * i.y + i.x;
    idx = clamp(idx, 0, 15);
    float3 dir = fVtxDispExpDirection[idx];
    if (any(dir))
    {
        uint tiltIdx = (uint)floor(frac(uv_vd.y * 4.0) * 8.0);
        tiltIdx = clamp(tiltIdx, 0, 7);
        float2 tilt = fVtxDispExpTiltPattern[tiltIdx] * fVtxDispExRadius;
        float3 t = fVtxDispExpTangent[idx];
        float3 b = cross(t, dir);
        float3 pushDir = dir + t * tilt.x + b * tilt.y;
        pushDir = mul(fVtxDispNullMatrix, float4(pushDir, 0));
        pushDir = normalize(pushDir);
        float scale = 0.0;
        scale += fVtxDispExScale0 * (tiltIdx == 0);
        scale += fVtxDispExScale1 * (tiltIdx == 1);
        scale += fVtxDispExScale2 * (tiltIdx == 2);
        scale += fVtxDispExScale3 * (tiltIdx == 3);
        scale += fVtxDispExScale4 * (tiltIdx == 4);
        scale += fVtxDispExScale5 * (tiltIdx == 5);
        scale += fVtxDispExScale6 * (tiltIdx == 6);
        scale += fVtxDispExScale7 * (tiltIdx == 7);
        position += pushDir * scale;
    }
    float3 r = float3(fVtxDispExRotX, fVtxDispExRotY, fVtxDispExRotZ) * 6.2831855;
    float3 o = (float3(fVtxDispExRotOriginX, fVtxDispExRotOriginY, fVtxDispExRotOriginZ) - fVtxDispExpQpo) * (1.0 / fVtxDispExpQps);
    float3 s;
    float3 c;
    sincos(r, s, c);
    float cx = c.x;
    float sx = s.x;
    float cy = c.y;
    float sy = s.y;
    float cz = c.z;
    float sz = s.z;
    float4x4 m;
    m[0][0] = cy * cz + sx * sy * sz;
    m[0][1] = cx * sz;
    m[0][2] = -cz * sy + sx * sz * cy;
    m[0][3] = 0.0;
    m[1][0] = -cy * sz + cz * sx * sy;
    m[1][1] = cx * cz;
    m[1][2] = sy * sz + sx * cy * cz;
    m[1][3] = 0.0;
    m[2][0] = cx * sy;
    m[2][1] = -sx;
    m[2][2] = cx * cy;
    m[2][3] = 0.0;
    m[3][0] = 0.0;
    m[3][1] = 0.0;
    m[3][2] = 0.0;
    m[3][3] = 1.0;
    float4x4 mrot = m;
    m[0][0] = 1.0;
    m[0][1] = 0.0;
    m[0][2] = 0.0;
    m[0][3] = 0.0;
    m[1][0] = 0.0;
    m[1][1] = 1.0;
    m[1][2] = 0.0;
    m[1][3] = 0.0;
    m[2][0] = 0.0;
    m[2][1] = 0.0;
    m[2][2] = 1.0;
    m[2][3] = 0.0;
    m[3][0] = o.x;
    m[3][1] = o.y;
    m[3][2] = o.z;
    m[3][3] = 1.0;
    float4x4 mtra = m;
    m[0][0] = 1.0;
    m[0][1] = 0.0;
    m[0][2] = 0.0;
    m[0][3] = 0.0;
    m[1][0] = 0.0;
    m[1][1] = 1.0;
    m[1][2] = 0.0;
    m[1][3] = 0.0;
    m[2][0] = 0.0;
    m[2][1] = 0.0;
    m[2][2] = 1.0;
    m[2][3] = 0.0;
    m[3][0] = -o.x;
    m[3][1] = -o.y;
    m[3][2] = -o.z;
    m[3][3] = 1.0;
    float4x4 minv = m;
    m[0][0] = fVtxDispNullMatrix[0][0];
    m[0][1] = fVtxDispNullMatrix[1][0];
    m[0][2] = fVtxDispNullMatrix[2][0];
    m[0][3] = 0.0;
    m[1][0] = fVtxDispNullMatrix[0][1];
    m[1][1] = fVtxDispNullMatrix[1][1];
    m[1][2] = fVtxDispNullMatrix[2][1];
    m[1][3] = 0.0;
    m[2][0] = fVtxDispNullMatrix[0][2];
    m[2][1] = fVtxDispNullMatrix[1][2];
    m[2][2] = fVtxDispNullMatrix[2][2];
    m[2][3] = 0.0;
    m[3][0] = fVtxDispNullMatrix[0][3];
    m[3][1] = fVtxDispNullMatrix[1][3];
    m[3][2] = fVtxDispNullMatrix[2][3];
    m[3][3] = 1.0;
    float4x4 worldmat = m;
    m[0][0] = fVtxDispNullMatrixInv[0][0];
    m[0][1] = fVtxDispNullMatrixInv[1][0];
    m[0][2] = fVtxDispNullMatrixInv[2][0];
    m[0][3] = 0.0;
    m[1][0] = fVtxDispNullMatrixInv[0][1];
    m[1][1] = fVtxDispNullMatrixInv[1][1];
    m[1][2] = fVtxDispNullMatrixInv[2][1];
    m[1][3] = 0.0;
    m[2][0] = fVtxDispNullMatrixInv[0][2];
    m[2][1] = fVtxDispNullMatrixInv[1][2];
    m[2][2] = fVtxDispNullMatrixInv[2][2];
    m[2][3] = 0.0;
    m[3][0] = fVtxDispNullMatrixInv[0][3];
    m[3][1] = fVtxDispNullMatrixInv[1][3];
    m[3][2] = fVtxDispNullMatrixInv[2][3];
    m[3][3] = 1.0;
    float4x4 invworldmat = m;
    m = mul(mul(mul(mul(invworldmat, minv), mrot), mtra), worldmat);
    wpos = mul(float4(position, 1), m).xyz;
    wn = mul(float4(wn, 0), m).xyz;
    wb = cross(wt, wn) * tangent_w;
}

// object 1616
void FVertexDisplacementDirExplosionPlus(inout float3 wpos, inout float3 wn, float3 wt, inout float3 wb, float2 uv_primary, float2 uv_secondary, float2 uv_unique, float2 uv_extend, float tangent_w, float occlusion)
{
}

// object 1617
float3 FDebugViewVertex(MATERIAL_INPUT I, float3 origin, float weight)
{
    return float3(0, 0, 0);
}

// object 1618
float3 FDebugViewVertexBonemap(MATERIAL_INPUT I, float3 origin, float weight)
{
    float3 cb = float3(0, 0, 0);
    if (dot(float3(1, 1, 1), origin) > 0)
    {
        cb = origin;
    }
    else
    {
        cb = hsv2rgb(float3(frac((float)I.joints[0] / 16.0), 0.8, 1.0)) * I.weights[0];
        cb += hsv2rgb(float3(frac((float)I.joints[1] / 16.0), 0.8, 1.0)) * I.weights[1];
        cb += hsv2rgb(float3(frac((float)I.joints[2] / 16.0), 0.8, 1.0)) * I.weights[2];
        cb += hsv2rgb(float3(frac((float)I.joints[3] / 16.0), 0.8, 1.0)) * I.weights[3];
        cb += hsv2rgb(float3(frac((float)I.joints[4] / 16.0), 0.8, 1.0)) * I.weights[4];
        cb += hsv2rgb(float3(frac((float)I.joints[5] / 16.0), 0.8, 1.0)) * I.weights[5];
        cb += hsv2rgb(float3(frac((float)I.joints[6] / 16.0), 0.8, 1.0)) * I.weights[6];
        cb += hsv2rgb(float3(frac((float)I.joints[7] / 16.0), 0.8, 1.0)) * I.weights[7];
    }
    return cb;
}

// object 1619
float3 FDebugViewVertexBoneweight(MATERIAL_INPUT I, float3 origin, float weight)
{
    float3 cb = float3(0, 0, 0);
    if (dot(float3(1, 1, 1), origin) > 0)
    {
        if (weight > 0)
            cb = hsv2rgb(float3((1.0 - weight) * 0.8, 0.8, 1.0));
    }
    else
    {
        float v = 0;
        if (I.joints[7] == fTestType)
            v = I.weights[7];
        if (I.joints[6] == fTestType)
            v = I.weights[6];
        if (I.joints[5] == fTestType)
            v = I.weights[5];
        if (I.joints[4] == fTestType)
            v = I.weights[4];
        if (I.joints[3] == fTestType)
            v = I.weights[3];
        if (I.joints[2] == fTestType)
            v = I.weights[2];
        if (I.joints[1] == fTestType)
            v = I.weights[1];
        if (I.joints[0] == fTestType)
            v = I.weights[0];
        if (v > 0)
            cb = hsv2rgb(float3((1.0 - v) * 0.8, 0.8, 1.0));
    }
    return cb;
}

// object 1620
float3 FDebugViewVertexBonenum(MATERIAL_INPUT I, float3 origin, float weight)
{
    float3 cb = float3(0, 0, 0);
    float n = 0;
    if (I.weights[0] > 0.0)
        n++;
    if (I.weights[1] > 0.0)
        n++;
    if (I.weights[2] > 0.0)
        n++;
    if (I.weights[3] > 0.0)
        n++;
    if (I.weights[4] > 0.0)
        n++;
    if (I.weights[5] > 0.0)
        n++;
    if (I.weights[6] > 0.0)
        n++;
    if (I.weights[7] > 0.0)
        n++;
    if (n > 0.0)
        cb = hsv2rgb(float3((n - 1.0) / 8.0, 0.8, 1.0));
    return cb;
}

// object 1621
float3 FDebugViewVertexPrelight(MATERIAL_INPUT I, float3 origin, float weight)
{
    return FLinearColor(I.vcolor.xyz);
}

// object 1622
MATERIAL_OUTPUT VS_MaterialDebug(MATERIAL_INPUT I, SWING_INPUT SWI, MORPH_INPUT MI, SOFTBODY_INPUT SI, LATTICE_DEFORM_INPUT LDI, INSTANCING_INPUT ISI, PROJECTION_INPUT VPI, int instance_id : SV_InstanceID = 0)
{
    MATERIAL_OUTPUT O = (MATERIAL_OUTPUT)0;
    float3 wpos = {0, 0, 0};
    float3 wn = {0, 0, 0};
    float3 wt = {0, 0, 0};
    float3 wb = {0, 0, 0};
    WORLD_COORDINATE_INPUT W = (WORLD_COORDINATE_INPUT)0;
    W.position = I.position;
    W.normal = I.normal;
    W.tangent = I.tangent;
    W.weights = I.weights;
    W.joints = I.joints;
    W.SWI = SWI;
    W.MI = MI;
    W.SI = SI;
    W.LDI = LDI;
    W.ISI = ISI;
    W.VPI = VPI;
    W.instance_id = instance_id;
    FWorldCoordinate(wpos, wn, wt, wb, W);
    FVertexDisplacement(wpos, wn, wt, wb, I.uv_primary, I.uv_secondary, I.uv_unique, I.uv_extend, I.tangent.w, I.occlusion);
    wb = normalize(wb);
    O.position = mul(float4(wpos, 1), fViewProj);
    O.wnormal = wn;
    O.wtangent = wt;
    O.wbinormal = wb;
    O.wposition = wpos;
    O.uv_primary = I.uv_primary;
    O.uv_secondary = I.uv_secondary;
    O.uv_unique = I.uv_unique;
    O.uv_extend = I.uv_extend;
    float3 cb = float3(0, 0, 0);
    switch (iDebugView)
    {
        case 9:
        {
            if (dot(float3(1, 1, 1), SWI.origin) > 0)
            {
                cb = SWI.origin;
            }
            else
            {
                cb = hsv2rgb(float3(frac((float)I.joints[0] / 16.0), 0.8, 1.0)) * I.weights[0];
                cb += hsv2rgb(float3(frac((float)I.joints[1] / 16.0), 0.8, 1.0)) * I.weights[1];
                cb += hsv2rgb(float3(frac((float)I.joints[2] / 16.0), 0.8, 1.0)) * I.weights[2];
                cb += hsv2rgb(float3(frac((float)I.joints[3] / 16.0), 0.8, 1.0)) * I.weights[3];
                cb += hsv2rgb(float3(frac((float)I.joints[4] / 16.0), 0.8, 1.0)) * I.weights[4];
                cb += hsv2rgb(float3(frac((float)I.joints[5] / 16.0), 0.8, 1.0)) * I.weights[5];
                cb += hsv2rgb(float3(frac((float)I.joints[6] / 16.0), 0.8, 1.0)) * I.weights[6];
                cb += hsv2rgb(float3(frac((float)I.joints[7] / 16.0), 0.8, 1.0)) * I.weights[7];
            }
        }
        break;
        case 10:
        {
            if (dot(float3(1, 1, 1), SWI.origin) > 0)
            {
                if (SWI.weight > 0)
                    cb = hsv2rgb(float3((1.0 - SWI.weight) * 0.8, 0.8, 1.0));
            }
            else
            {
                float v = 0;
                if (I.joints[7] == fTestType)
                    v = I.weights[7];
                if (I.joints[6] == fTestType)
                    v = I.weights[6];
                if (I.joints[5] == fTestType)
                    v = I.weights[5];
                if (I.joints[4] == fTestType)
                    v = I.weights[4];
                if (I.joints[3] == fTestType)
                    v = I.weights[3];
                if (I.joints[2] == fTestType)
                    v = I.weights[2];
                if (I.joints[1] == fTestType)
                    v = I.weights[1];
                if (I.joints[0] == fTestType)
                    v = I.weights[0];
                if (v > 0)
                    cb = hsv2rgb(float3((1.0 - v) * 0.8, 0.8, 1.0));
            }
        }
        break;
        case 11:
        {
            float n = 0;
            if (I.weights[0] > 0.0)
                n++;
            if (I.weights[1] > 0.0)
                n++;
            if (I.weights[2] > 0.0)
                n++;
            if (I.weights[3] > 0.0)
                n++;
            if (I.weights[4] > 0.0)
                n++;
            if (I.weights[5] > 0.0)
                n++;
            if (I.weights[6] > 0.0)
                n++;
            if (I.weights[7] > 0.0)
                n++;
            if (n > 0.0)
                cb = hsv2rgb(float3((n - 1.0) / 8.0, 0.8, 1.0));
        }
        break;
        case 13:
        cb = FLinearColor(I.vcolor.xyz);
        break;
        default:
        break;
    }
    O.vcolor.xyz = cb;
    O.vcolor.w = I.valpha;
    O.occlusion = I.occlusion;
    return O;
}

// object 1623
float4 FDebugViewPixel(MATERIAL_CONTEXT mc, float4 vcolor, float4 occlusion)
{
    return float4(vcolor.xyz, 1);
}

// object 1624
float4 FDebugViewPixelDefault(MATERIAL_CONTEXT mc, float4 vcolor, float4 occlusion)
{
    return float4(mc.albedo.xyz, 1);
}

// object 1625
float4 FDebugViewPixelBasemap(MATERIAL_CONTEXT mc, float4 vcolor, float4 occlusion)
{
    return float4(mc.albedo.xyz, mc.transparency);
}

// object 1626
float4 FDebugViewPixelBasemapAlpha(MATERIAL_CONTEXT mc, float4 vcolor, float4 occlusion)
{
    float3 color = FTransparency(mc);
    return float4(color, 1);
}

// object 1627
float4 FDebugViewPixelTangentNormalmap(MATERIAL_CONTEXT mc, float4 vcolor, float4 occlusion)
{
    float3 color = tNormalMap.Sample(SSNormalMap, FUVNormalMap(mc)) * 0.5 + 0.5;
    return float4(color, 1);
}

// object 1628
float4 FDebugViewPixelWorldNormalmap(MATERIAL_CONTEXT mc, float4 vcolor, float4 occlusion)
{
    mc = FBump(mc);
    float3 color = mc.normal * 0.5 + 0.5;
    return float4(color, 1);
}

// object 1629
float4 FDebugViewPixelNormal(MATERIAL_CONTEXT mc, float4 vcolor, float4 occlusion)
{
    float3 color = mc.normal * 0.5 + 0.5;
    return float4(color, 1);
}

// object 1630
float4 FDebugViewPixelTangent(MATERIAL_CONTEXT mc, float4 vcolor, float4 occlusion)
{
    float3 color = mc.tangent * 0.5 + 0.5;
    return float4(color, 1);
}

// object 1631
float4 FDebugViewPixelBinormal(MATERIAL_CONTEXT mc, float4 vcolor, float4 occlusion)
{
    float3 color = mc.binormal * 0.5 + 0.5;
    return float4(color, 1);
}

// object 1632
float4 FDebugViewPixelMaskmap(MATERIAL_CONTEXT mc, float4 vcolor, float4 occlusion)
{
    float3 color = tSpecularMap.Sample(SSSpecularMap, FUVSpecularMap(mc));
    return float4(color, 1);
}

// object 1633
float4 FDebugViewPixelPrelight(MATERIAL_CONTEXT mc, float4 vcolor, float4 occlusion)
{
    float3 color = tLightMap.Sample(SSLightMap, FUVLightMap(mc)) + vcolor.xyz;
    return float4(color, 1);
}

// object 1634
float4 FDebugViewPixelOcclusion(MATERIAL_CONTEXT mc, float4 vcolor, float4 occlusion)
{
    float3 color = tOcclusionMap.Sample(SSOcclusionMap, FUVOcclusionMap(mc)).x * occlusion;
    return float4(color, 1);
}

// object 1635
float4 PS_MaterialDebug(MATERIAL_OUTPUT I, bool isfrontface : SV_IsFrontFace = true) : SV_Target
{
    float4 color = float4(0, 0, 0, 1);
    MATERIAL_CONTEXT mc = createMaterialContext(I, isfrontface);
    mc = FAlbedo(mc);
    switch (iDebugView)
    {
        case 0:
        color.xyz = mc.albedo;
        break;
        case 1:
        color.xyz = mc.albedo;
        color.w = mc.transparency;
        break;
        case 2:
        color.xyz = FTransparency(mc);
        break;
        case 6:
        color.xyz = tNormalMap.Sample(SSNormalMap, FUVNormalMap(mc)) * 0.5 + 0.5;
        break;
        case 7:
        mc = FBump(mc);
        color.xyz = mc.normal * 0.5 + 0.5;
        break;
        case 3:
        color.xyz = mc.normal * 0.5 + 0.5;
        break;
        case 4:
        color.xyz = mc.tangent * 0.5 + 0.5;
        break;
        case 5:
        color.xyz = mc.binormal * 0.5 + 0.5;
        break;
        case 8:
        color.xyz = tSpecularMap.Sample(SSSpecularMap, FUVSpecularMap(mc));
        break;
        case 13:
        color.xyz = tLightMap.Sample(SSLightMap, FUVLightMap(mc)) + I.vcolor.xyz;
        break;
        case 12:
        color.xyz = tOcclusionMap.Sample(SSOcclusionMap, FUVOcclusionMap(mc)).x * I.occlusion;
        break;
        case 15:
        color.xyz = float3(0.0, 0.2, 0.0);
        break;
        default:
        color.xyz = I.vcolor.xyz;
        break;
    }
    FAlphaTest(color.w);
    return color;
}

// object 1636
float4 FFilterVelocity(FILTER_INPUT I)
{
    float4 spos = float4(I.sposition.xy, I.screendepth, 1);
    float4 vpos = mul(spos, fProjI);
    float rz = -(vpos.z / vpos.w) * fVelocityDepthScale - fVelocityDepthBias;
    float4 sp1 = mul(spos, fVelocityViewProjPF);
    float2 uv1 = (sp1.xy / sp1.w + fScreenOffset) * fScreenScale;
    float2 velocity = clamp(I.texcoord - uv1, -fVelocityLimite, fVelocityLimite) * fVelocityScale + 128.0 / 255.0;
    return float4(velocity, rz, 1);
}

// object 1637
float4 FFilterMotionBlurSource(FILTER_INPUT I)
{
    float3 rgb = tBaseMap.Sample(SSPoint, I.texcoord).xyz;
    float rz = I.viewdepth * fVelocityDepthScale;
    return float4(rgb, rz);
}

// object 1638
float4 FFilterMotionBlur8(FILTER_INPUT I)
{
    float2 texuv = I.texcoord;
    float3 v = tFilterTempMap1.Sample(SSPoint, texuv).xyz;
    float2 velocity = (v.xy - 128.0 / 255.0) * fVelocityScale;
    float4 rz = float4(v.z, v.z, v.z, v.z);
    float4 color;
    float4 c0 = tBaseMap.Sample(SSBorderPoint, texuv);
    float4 c1 = tBaseMap.Sample(SSBorderPoint, texuv + velocity.xy * (1.0 / 7.0));
    float4 c2 = tBaseMap.Sample(SSBorderPoint, texuv + velocity.xy * (2.0 / 7.0));
    float4 c3 = tBaseMap.Sample(SSBorderPoint, texuv + velocity.xy * (3.0 / 7.0));
    float4 c4 = tBaseMap.Sample(SSBorderPoint, texuv + velocity.xy * (4.0 / 7.0));
    float4 c5 = tBaseMap.Sample(SSBorderPoint, texuv + velocity.xy * (5.0 / 7.0));
    float4 c6 = tBaseMap.Sample(SSBorderPoint, texuv + velocity.xy * (6.0 / 7.0));
    float4 c7 = tBaseMap.Sample(SSBorderPoint, texuv + velocity.xy * (7.0 / 7.0));
    float4 mask1 = step(rz, float4(c0.w, c1.w, c2.w, c3.w));
    float4 mask2 = step(rz, float4(c4.w, c5.w, c6.w, c7.w));
    color = c0 * mask1.x;
    color += c1 * mask1.y;
    color += c2 * mask1.z;
    color += c3 * mask1.w;
    color += c4 * mask2.x;
    color += c5 * mask2.y;
    color += c6 * mask2.z;
    color += c7 * mask2.w;
    color.w = mask1.x + mask1.y + mask1.z + mask1.w + (mask2.x + mask2.y + mask2.z + mask2.w);
    color.xyz /= max(color.w, 1);
    color.xyz = lerp(c0, color.xyz, min(color.w, 1));
    color.w = c0.w;
    return color;
}

// object 1639
float4 FFilterMotionBlur8Median(FILTER_INPUT I)
{
    float2 texuv = I.texcoord;
    float3 v = tFilterTempMap1.Sample(SSPoint, texuv).xyz;
    float2 velocity = (v.xy - 128.0 / 255.0) * fVelocityScale;
    float4 rz = float4(v.z, v.z, v.z, v.z);
    float4 color;
    float4 c5 = tBaseMap.Sample(SSBorderPoint, texuv + velocity.xy * (-3.0 / 7.0));
    float4 c6 = tBaseMap.Sample(SSBorderPoint, texuv + velocity.xy * (-2.0 / 7.0));
    float4 c7 = tBaseMap.Sample(SSBorderPoint, texuv + velocity.xy * (-1.0 / 7.0));
    float4 c0 = tBaseMap.Sample(SSBorderPoint, texuv);
    float4 c1 = tBaseMap.Sample(SSBorderPoint, texuv + velocity.xy * (1.0 / 7.0));
    float4 c2 = tBaseMap.Sample(SSBorderPoint, texuv + velocity.xy * (2.0 / 7.0));
    float4 c3 = tBaseMap.Sample(SSBorderPoint, texuv + velocity.xy * (3.0 / 7.0));
    float4 c4 = tBaseMap.Sample(SSBorderPoint, texuv + velocity.xy * (4.0 / 7.0));
    float4 mask1 = step(rz, float4(c0.w, c1.w, c2.w, c3.w));
    float4 mask2 = step(rz, float4(c4.w, c5.w, c6.w, c7.w));
    color = c0 * mask1.x;
    color += c1 * mask1.y;
    color += c2 * mask1.z;
    color += c3 * mask1.w;
    color += c4 * mask2.x;
    color += c5 * mask2.y;
    color += c6 * mask2.z;
    color += c7 * mask2.w;
    color.w = mask1.x + mask1.y + mask1.z + mask1.w + (mask2.x + mask2.y + mask2.z + mask2.w);
    color.xyz /= max(color.w, 1);
    color.xyz = lerp(c0, color.xyz, min(color.w, 1));
    color.w = c0.w;
    return color;
}

// object 1640
float4 FFilterMotionBlur4(FILTER_INPUT I)
{
    float2 texuv = I.texcoord;
    float3 v = tFilterTempMap1.Sample(SSPoint, texuv).xyz;
    float2 velocity = (v.xy - 128.0 / 255.0) * fVelocityScale;
    float4 rz = float4(v.z, v.z, v.z, v.z);
    float4 color;
    float4 c0 = tBaseMap.Sample(SSBorderPoint, texuv);
    float4 c1 = tBaseMap.Sample(SSBorderPoint, texuv + velocity.xy * (1.0 / 3.0));
    float4 c2 = tBaseMap.Sample(SSBorderPoint, texuv + velocity.xy * (2.0 / 3.0));
    float4 c3 = tBaseMap.Sample(SSBorderPoint, texuv + velocity.xy * (3.0 / 3.0));
    float4 mask1 = step(rz, float4(c0.w, c1.w, c2.w, c3.w));
    color = c0 * mask1.x;
    color += c1 * mask1.y;
    color += c2 * mask1.z;
    color += c3 * mask1.w;
    color.w = mask1.x + mask1.y + mask1.z + mask1.w;
    color.xyz /= max(color.w, 1);
    color.xyz = lerp(c0, color.xyz, min(color.w, 1));
    color.w = c0.w;
    return color;
}

// object 1641
float4 FFilterMotionBlur4Median(FILTER_INPUT I)
{
    float2 texuv = I.texcoord;
    float3 v = tFilterTempMap1.Sample(SSPoint, texuv).xyz;
    float2 velocity = (v.xy - 128.0 / 255.0) * fVelocityScale;
    float4 rz = float4(v.z, v.z, v.z, v.z);
    float4 color;
    float4 c3 = tBaseMap.Sample(SSBorderPoint, texuv + velocity.xy * (-1.0 / 3.0));
    float4 c0 = tBaseMap.Sample(SSBorderPoint, texuv);
    float4 c1 = tBaseMap.Sample(SSBorderPoint, texuv + velocity.xy * (1.0 / 3.0));
    float4 c2 = tBaseMap.Sample(SSBorderPoint, texuv + velocity.xy * (2.0 / 3.0));
    float4 mask1 = step(rz, float4(c0.w, c1.w, c2.w, c3.w));
    color = c0 * mask1.x;
    color += c1 * mask1.y;
    color += c2 * mask1.z;
    color += c3 * mask1.w;
    color.w = mask1.x + mask1.y + mask1.z + mask1.w;
    color.xyz /= max(color.w, 1);
    color.xyz = lerp(c0, color.xyz, min(color.w, 1));
    color.w = c0.w;
    return color;
}

// object 1642
float4 FFilterMotionBlurVelocityBlend(FILTER_INPUT I)
{
    float2 texuv = I.texcoord;
    float3 v = tFilterTempMap1.Sample(SSPoint, texuv).xyz;
    float2 velocity = abs(v.xy - 128.0 / 255.0) * fVelocityScale;
    float4 color;
    color.xyz = tBaseMap.Sample(SSLinear, texuv).xyz;
    color.w = min(max(velocity.x, velocity.y) * 1000.0, 1.0);
    return color;
}

// object 1643
float4 FFilterMotionBlurReductionBlend(FILTER_INPUT I)
{
    float4 color = tBaseMap.SampleLevel(SSLinear, I.texcoord, 0, int2(0, 0));
    float4 alpha;
    alpha.x = tBaseMap.SampleLevel(SSPoint, I.texcoord, 0, int2(1, 1)).w;
    alpha.y = tBaseMap.SampleLevel(SSPoint, I.texcoord, 0, int2(-1, 1)).w;
    alpha.z = tBaseMap.SampleLevel(SSPoint, I.texcoord, 0, int2(1, -1)).w;
    alpha.w = tBaseMap.SampleLevel(SSPoint, I.texcoord, 0, int2(-1, -1)).w;
    alpha.xy = max(alpha.xy, alpha.zw);
    color.w = max(alpha.x, alpha.y);
    return color;
}

// object 1644
float2 deconstructVelocity(float2 vel)
{
    return (vel - 128.0 / 255.0) * 2.0 * (1.0 / 4.0);
}

// object 1645
float4 FFilterMotionBlurTileMax(FILTER_INPUT I) : SV_TARGET
{
    float2 p = I.texcoord * fScreenSize;
    float4 vel = 0;
    for (int y = 0; y < 20; ++y)
    {
        int3 pos;
        pos.y = p.y * 20 + y;
        pos.z = 0;
        if (pos.y < fScreenSize.y * 20)
        {
            for (int x = 0; x < 20; ++x)
            {
                pos.x = p.x * 20 + x;
                if (pos.x < fScreenSize.x * 20)
                {
                    float3 v = tFilterTempMap1.Load(pos).xyz;
                    float2 ve = deconstructVelocity(v.xy);
                    float lenq = dot(ve, ve);
                    if (vel.w < lenq)
                    {
                        vel.xyz = v;
                        vel.w = lenq;
                    }
                }
            }
        }
    }
    return float4(vel.xyz, 0);
}

// object 1646
float4 FFilterMotionBlurNeighborMax(FILTER_INPUT I) : SV_TARGET
{
    float2 p = I.texcoord.xy * fScreenSize;
    float4 vel = 0;
    for (int y = -1; y <= 1; ++y)
    {
        int3 pos;
        pos.y = p.y + y;
        pos.z = 0;
        if (pos.y < fScreenSize.y)
        {
            for (int x = -1; x <= 1; ++x)
            {
                pos.x = p.x + x;
                if (pos.x < fScreenSize.x)
                {
                    float3 v = tFilterTempMap1.Load(pos).xyz;
                    float2 ve = deconstructVelocity(v.xy);
                    float lenq = dot(ve, ve);
                    if (vel.w < lenq)
                    {
                        vel.xyz = v;
                        vel.w = lenq;
                    }
                }
            }
        }
    }
    return float4(vel.xyz, 0);
}

// object 1647
float2 depthCompare(float centerDepth, float sampleDepth, float depthScale)
{
    return saturate(0.5 + float2(depthScale, -depthScale) * (sampleDepth - centerDepth));
}

// object 1648
float2 spreadCompare(float offsetLen, float2 spreadLen)
{
    return saturate(spreadLen - offsetLen + 1.0);
}

// object 1649
float sampleWeight(float centerDepth, float sampleDepth, float offsetLen, float centerSpreadLen, float sampleSpreadLen, float depthScale)
{
    float2 depthCmp = depthCompare(centerDepth, sampleDepth, depthScale);
    float2 spreadCmp = spreadCompare(offsetLen, float2(centerSpreadLen, sampleSpreadLen));
    return dot(depthCmp, spreadCmp);
}

// object 1650
float4 FFilterMotionBlurReconstruct(FILTER_INPUT I)
{
    float2 X = I.texcoord;
    float2 Sx = X * fScreenSize;
    float2 vn = deconstructVelocity(tFilterTempMap2.Load(int3(Sx.xy / 20, 0)).xy);
    float4 C = tBaseMap.Load(int3(Sx, 0));
    if (length(vn) < 0.002 + 0.5 * fScreenInverseSize.x)
        return C;
    float2 Vx = deconstructVelocity(tFilterTempMap1.Load(int3(Sx, 0)).xy);
    float Zx = I.viewdepth;
    float vxLen = length(Vx) * fScreenSize.x;
    float4 sum = 0;
    float offsetLen = length(vn) * fScreenSize.x;
    float scale = 0.25;
    float2 posMod = (int2)Sx.xy & 1;
    float jitter = (-scale + 2.0 * scale * posMod.x) * (-1.0 + 2.0 * posMod.y);
    for (int i = 0; i < 15; ++i)
    {
        if (i != 15 / 2)
        {
            float t = lerp(-1.0, 1.0, (i + jitter) / 15.0);
            float2 Y = X + vn * t + 0.5 * fScreenInverseSize;
            float2 Sy = Y * fScreenSize;
            float2 Vy = deconstructVelocity(tFilterTempMap1.Load(int3(Sy, 0)).xy);
            float Zy = calcViewDepth(tDepthMap.Load(int3(Sy, 0)).x);
            float vyLen = length(Vy) * fScreenSize.x;
            float wieght = sampleWeight(Zx, Zy, offsetLen * abs(t), vxLen, vyLen, 1.0 / 0.0254);
            sum += wieght * float4(tBaseMap.SampleLevel(SSPoint, Y, 0).xyz, 1.0);
        }
    }
    sum.xyzw *= 1.0 / 14.0;
    sum.xyz = sum.xyz + (1 - sum.w) * C;
    return sum;
}

// object 1651
void FMaterialVelocityWPosNml(out float3 wpos0, out float3 wpos1, out float3 wn, MATERIAL_INPUT I, LATTICE_DEFORM_INPUT LDI)
{
    SKINNING_INPUT in_skin = (SKINNING_INPUT)0;
    in_skin.weights = I.weights;
    in_skin.joints = I.joints;
    float3x4 wmat0 = FSkinning(in_skin);
    float3x4 wmat1 = FSkinningPF(in_skin);
    wpos0 = mul(wmat0, float4(I.position, 1));
    wpos1 = mul(wmat1, float4(I.position, 1));
    float3 normal = I.normal;
    wn = mul(wmat0, float4(normal, 0));
}

// object 1652
void FMaterialVelocityWPosNmlSoftBody(out float3 wpos0, out float3 wpos1, out float3 wn, MATERIAL_INPUT I, LATTICE_DEFORM_INPUT LDI)
{
    FLdDeformerWithPrev(wpos0, wpos1, wn, LDI);
}

// object 1653
void FMaterialVlocityInflate(inout float4 sp0, inout float4 sp1, float3 vpn)
{
}

// object 1654
void FMaterialVlocityInflateEnable(inout float4 sp0, inout float4 sp1, float3 vpn)
{
    sp0.xy += vpn.xy * fMaterialVelocityTick * sp0.w;
    sp1.xy += vpn.xy * fMaterialVelocityTick * sp1.w;
}

// object 1655
MATERIAL_VELOCITY_OUTPUT VS_MaterialVelocity(MATERIAL_INPUT I, SWING_INPUT SWI, MORPH_INPUT MI, SOFTBODY_INPUT SI, LATTICE_DEFORM_INPUT LDI, INSTANCING_INPUT ISI, PROJECTION_INPUT VPI, int instance_id : SV_InstanceID = 0)
{
    MATERIAL_VELOCITY_OUTPUT O = (MATERIAL_VELOCITY_OUTPUT)0;
    float3 wpos0 = {0, 0, 0};
    float3 wpos1 = {0, 0, 0};
    float3 wn = {0, 0, 0};
    FMaterialVelocityWPosNml(wpos0, wpos1, wn, I, LDI);
    float3 vp0 = mul(float4(wpos0, 1.0), fView).xyz;
    float3 vp1 = mul(float4(wpos1, 1.0), fViewPF).xyz;
    float rz = min(-vp0.z * fVelocityDepthScale - fVelocityDepthBias, 1.0);
    float3 vn = mul(float4(wn, 0), fView).xyz;
    float4 sp0 = mul(float4(vp0, 1), fProj);
    float4 sp1 = mul(float4(vp1, 1), fProjPF);
    float2 sv0 = sp0.xy / sp0.w;
    float2 sv1 = sp1.xy / sp1.w;
    float rate = min(fVelocityLimite / length(sv0.xy - sv1.xy), 1.0);
    vp1 = lerp(vp0, vp1, rate);
    float3 motionVector = (vp0.xyz - vp1.xyz) * fVelocityScale * (fTransparency > 0.999 ? 1.0 : 0.0);
    vp1 = vp0 - motionVector;
    sp1 = mul(float4(vp1, 1), fProjPF);
    O.position = sp0;
    O.position.z -= 100 / sp0.w;
    O.velocity0 = sp0;
    O.velocity1 = sp1;
    O.velocity0.z = rz;
    return O;
}

// object 1656
MATERIAL_VELOCITY_OUTPUT VS_MaterialVelocity2(MATERIAL_INPUT I, SWING_INPUT SWI, MORPH_INPUT MI, SOFTBODY_INPUT SI, LATTICE_DEFORM_INPUT LDI, INSTANCING_INPUT ISI, PROJECTION_INPUT VPI, int instance_id : SV_InstanceID = 0)
{
    MATERIAL_VELOCITY_OUTPUT O = (MATERIAL_VELOCITY_OUTPUT)0;
    float3 wpos0 = {0, 0, 0};
    float3 wpos1 = {0, 0, 0};
    float3 wn = {0, 0, 0};
    FMaterialVelocityWPosNml(wpos0, wpos1, wn, I, LDI);
    float3 vp0 = mul(float4(wpos0, 1.0), fView).xyz;
    float3 vp1 = mul(float4(wpos1, 1.0), fViewPF).xyz;
    float rz = min(-vp0.z * fVelocityDepthScale - fVelocityDepthBias, 1.0);
    float3 vn = mul(float4(wn, 0), fView).xyz;
    float3 vpn = mul(float4(wn, 0), fViewProj).xyz;
    float4 sp0 = mul(float4(vp0, 1), fProj);
    float4 sp1 = mul(float4(vp1, 1), fProjPF);
    FMaterialVlocityInflate(sp0, sp1, vpn);
    float2 sv0 = sp0.xy / sp0.w;
    float2 sv1 = sp1.xy / sp1.w;
    float rate = min(fVelocityLimite / length(sv0.xy - sv1.xy), 1.0);
    vp1 = lerp(vp0, vp1, rate);
    float3 motionVector = (vp0.xyz - vp1.xyz) * fVelocityScale * (fTransparency > 0.999 ? 1.0 : 0.0);
    vp1 = vp0 - motionVector;
    sp1 = mul(float4(vp1, 1), fProjPF);
    bool select = dot(motionVector, vn) > 0;
    O.position = select ? sp0 : sp1;
    O.position.z -= 100 / sp0.w;
    O.velocity0 = sp0;
    O.velocity1 = sp1;
    O.velocity0.z = rz;
    return O;
}

// object 1657
MATERIAL_VELOCITY_OUTPUT VS_MaterialVelocityEdge(MATERIAL_INPUT I, const uniform bool stretch = false)
{
    MATERIAL_VELOCITY_OUTPUT O = (MATERIAL_VELOCITY_OUTPUT)0;
    SKINNING_INPUT in_skin = (SKINNING_INPUT)0;
    in_skin.weights = I.weights;
    in_skin.joints = I.joints;
    float3 wpos0 = I.position;
    float3 wpos1 = I.tangent;
    float3 normal = I.normal;
    float3 wn = I.normal;
    wpos0 += wn * fMaterialVelocityTick;
    wpos1 += wn * fMaterialVelocityTick;
    float3 vp0 = mul(float4(wpos0, 1.0), fView).xyz;
    float3 vp1 = mul(float4(wpos1, 1.0), fViewPF).xyz;
    float rz = min(-vp0.z * fVelocityDepthScale - fVelocityDepthBias, 1.0);
    float3 vn = mul(float4(wn, 0), fView).xyz;
    float4 sp0 = mul(float4(vp0, 1), fProj);
    float4 sp1 = mul(float4(vp1, 1), fProjPF);
    float2 sv0 = sp0.xy / sp0.w;
    float2 sv1 = sp1.xy / sp1.w;
    float rate = min(fVelocityLimite / length(sv0.xy - sv1.xy), 1.0);
    vp1 = lerp(vp0, vp1, rate);
    float3 motionVector = (vp0.xyz - vp1.xyz) * fVelocityScale * (fTransparency > 0.999 ? 1.0 : 0.0);
    vp1 = vp0 - motionVector;
    sp1 = mul(float4(vp1, 1), fProjPF);
    if (stretch)
    {
        bool select = dot(motionVector, vn) > 0;
        O.position = select ? sp0 : sp1;
        O.position.z -= 100 / sp0.w;
        O.velocity0 = sp0;
        O.velocity1 = sp1;
        O.velocity0.z = rz;
    }
    else
    {
        O.position = sp0;
        O.position.z -= 100 / sp0.w;
        O.velocity0 = sp0;
        O.velocity1 = sp1;
        O.velocity0.z = rz;
    }
    return O;
}

// object 1658
float4 PS_MaterialVelocity(MATERIAL_VELOCITY_OUTPUT I) : SV_Target
{
    return float4((I.velocity0.xy / I.velocity0.w - I.velocity1.xy / I.velocity1.w) * fScreenScale * 4.0 + 128.0 / 255.0, I.velocity0.z, 1);
}

// object 1659
MATERIAL_VELOCITY_OUTPUT TMaterialVelocityEdge_NoStretch_VS_MaterialVelocityEdge(MATERIAL_INPUT I)
{
    return VS_MaterialVelocityEdge(I, 0);
}

// object 1660
MATERIAL_VELOCITY_OUTPUT TMaterialVelocityEdge_Stretch_VS_MaterialVelocityEdge(MATERIAL_INPUT I)
{
    return VS_MaterialVelocityEdge(I, 1);
}

// object 1661
float4 FOutlineBlend(float4 c, float2 texcoord)
{
    return c;
}

// object 1662
float4 FOutlineBlendHDREncode(float4 c, float2 texcoord)
{
    c.xyz *= fHDRCompressDecode;
    return c;
}

// object 1663
float4 FOutlineBlendAdd(float4 c, float2 texcoord)
{
    float4 b = tFilterTempMap2.Sample(SSPoint, texcoord);
    b.xyz += c.xyz;
    return b;
}

// object 1664
float4 FOutlineBlendAlpha(float4 c, float2 texcoord)
{
    float4 b = tFilterTempMap2.Sample(SSPoint, texcoord);
    b.xyz = b.xyz * (1.0 - c.w) + c.xyz;
    return b;
}

// object 1665
float4 FOutlineBlendModulate(float4 c, float2 texcoord)
{
    float4 b = tFilterTempMap2.Sample(SSPoint, texcoord);
    b.xyz *= 1.0 - c.w;
    return b;
}

// object 1666
float FOutlineFade(float viewdepth)
{
    return 1;
}

// object 1667
void maskOutlineChannel(inout float4 c)
{
    if (fOutlineChannelMask.x == 0)
        c.x = 0;
    if (fOutlineChannelMask.y == 0)
        c.y = 0;
    if (fOutlineChannelMask.z == 0)
        c.z = 0;
    if (fOutlineChannelMask.w == 0)
        c.w = 0;
}

// object 1668
void maskOutlineGeometry(inout float4 c, float4 base)
{
    if (fOutlineGeometryMask.x)
        c.x = base.x;
    if (fOutlineGeometryMask.y)
        c.y = base.y;
    if (fOutlineGeometryMask.z)
        c.z = base.z;
    if (fOutlineGeometryMask.w)
        c.w = base.w;
}

// object 1669
float FOutlineFadeDepth(float viewdepth)
{
    return max(1.0 - saturate((viewdepth - fOutlineFadeStart) * fOutlineFadeInvRange), fOutlineFadeLimite);
}

// object 1670
float FOutlineDetector(OUTLINE_DETECTOR I, float id, float depth)
{
    return 0;
}

// object 1671
float FOutlineDetector0(OUTLINE_DETECTOR I, float id, float depth)
{
    return 0;
}

// object 1672
float FOutlineDetector1(OUTLINE_DETECTOR I, float id, float depth)
{
    return 0;
}

// object 1673
float FOutlineDetector2(OUTLINE_DETECTOR I, float id, float depth)
{
    return 0;
}

// object 1674
float FOutlineDetector3(OUTLINE_DETECTOR I, float id, float depth)
{
    return 0;
}

// object 1675
float FOutlineDetectorID(OUTLINE_DETECTOR I, float id, float depth)
{
    if (id < I.idstart || id > I.idend)
        id = 0;
    return id;
}

// object 1676
float FOutlineDetectorDepth(OUTLINE_DETECTOR I, float id, float depth)
{
    if (id < I.idstart || id > I.idend)
        id = 0;
    else
        id = 1;
    return (depth - I.zstart) * I.zinvrange * id;
}

// object 1677
float FOutlineDetectorDepthWrap(OUTLINE_DETECTOR I, float id, float depth)
{
    if (id < I.idstart || id > I.idend)
        id = 0;
    else
        id = 1;
    float d = (depth - I.zstart) * I.zinvrange;
    float e = frac(d * 0.5);
    if (e > 0.5)
        e = 1.0 - e;
    return e * 2 * id;
}

// object 1678
float4 FOutlineComposite(float4 outline)
{
    return float4(0, 0, 0, 1);
}

// object 1679
float4 FOutlineCompositeModulate(float4 c)
{
    return float4(0, 0, 0, max4(c) * fOutlineColor0.w);
}

// object 1680
float4 FOutlineCompositeBlend(float4 c)
{
    float v = max4(c);
    float a = v * fOutlineColor0.w;
    return float4(fOutlineColor0.xyz * a, a);
}

// object 1681
float4 FOutlineCompositeAdd(float4 c)
{
    float v = max4(c);
    return float4(fOutlineColor0.xyz * (v * fOutlineColor0.w), 1);
}

// object 1682
float4 FOutlineCompositeMultiModulate(float4 c)
{
    float e0 = 1 - c.x * fOutlineColor0.w;
    float e1 = 1 - c.y * fOutlineColor1.w;
    float e2 = 1 - c.z * fOutlineColor2.w;
    float e3 = 1 - c.w * fOutlineColor3.w;
    float v = e0 * e1 * e2 * e3;
    return float4(0, 0, 0, 1 - v);
}

// object 1683
float4 FOutlineCompositeMultiBlend(float4 c)
{
    float4 c0 = float4(fOutlineColor0.xyz, fOutlineColor0.w * c.x);
    float4 c1 = float4(fOutlineColor1.xyz, fOutlineColor1.w * c.y);
    float4 c2 = float4(fOutlineColor2.xyz, fOutlineColor2.w * c.z);
    float4 c3 = float4(fOutlineColor3.xyz, fOutlineColor3.w * c.w);
    float3 tc = ((c0.xyz * c0.w * (1.0 - c1.w) + c1.xyz * c1.w) * (1.0 - c2.w) + c2.xyz * c2.w) * (1.0 - c3.w) + c3.xyz * c3.w;
    float ta = (1.0 - c0.w) * (1.0 - c1.w) * (1.0 - c2.w) * (1.0 - c3.w);
    return float4(tc, 1.0 - ta);
}

// object 1684
float4 FOutlineCompositeMultiAdd(float4 c)
{
    float3 c0 = fOutlineColor0.xyz * c.x;
    float3 c1 = fOutlineColor1.xyz * c.y;
    float3 c2 = fOutlineColor2.xyz * c.z;
    float3 c3 = fOutlineColor3.xyz * c.w;
    return float4(c0 + c1 + c2 + c3, 1);
}

// object 1685
float4 FOutlineSample(float2 texcoord)
{
    float4 tth = fOutlineThreshold;
    float4 base = tBaseMap.Sample(SSPoint, texcoord);
    float4 c = 1 - step(abs(tBaseMap.Sample(SSLinear, texcoord + float2(fScreenInverseSize.x * 0.5, fScreenInverseSize.y * 0.5)) - base), tth);
    maskOutlineGeometry(c, base);
    return c;
}

// object 1686
float4 FOutlineSample4(float2 texcoord)
{
    float4 tth = fOutlineThreshold;
    float4 base = tBaseMap.Sample(SSPoint, texcoord);
    float4 e0 = step(abs(tBaseMap.Sample(SSLinear, texcoord + float2(fScreenInverseSize.x * 0.5, fScreenInverseSize.y * 0.5)) - base), tth);
    float4 e1 = step(abs(tBaseMap.Sample(SSLinear, texcoord + float2(fScreenInverseSize.x * 0.5, -fScreenInverseSize.y * 0.5)) - base), tth);
    float4 e2 = step(abs(tBaseMap.Sample(SSLinear, texcoord + float2(-fScreenInverseSize.x * 0.5, fScreenInverseSize.y * 0.5)) - base), tth);
    float4 e3 = step(abs(tBaseMap.Sample(SSLinear, texcoord + float2(-fScreenInverseSize.x * 0.5, -fScreenInverseSize.y * 0.5)) - base), tth);
    float4 c = 1 - (e0 + e1 + e2 + e3) * 0.25;
    maskOutlineGeometry(c, base);
    return c;
}

// object 1687
float4 FOutlineSample12(float2 texcoord)
{
    float4 tth = fOutlineThreshold;
    float4 base = tBaseMap.Sample(SSPoint, texcoord);
    float4 e0 = step(abs(tBaseMap.Sample(SSLinear, texcoord + float2(fScreenInverseSize.x * 0.5, fScreenInverseSize.y * 0.5)) - base), tth);
    float4 e1 = step(abs(tBaseMap.Sample(SSLinear, texcoord + float2(fScreenInverseSize.x * 0.5, -fScreenInverseSize.y * 0.5)) - base), tth);
    float4 e2 = step(abs(tBaseMap.Sample(SSLinear, texcoord + float2(-fScreenInverseSize.x * 0.5, fScreenInverseSize.y * 0.5)) - base), tth);
    float4 e3 = step(abs(tBaseMap.Sample(SSLinear, texcoord + float2(-fScreenInverseSize.x * 0.5, -fScreenInverseSize.y * 0.5)) - base), tth);
    float4 e4 = step(abs(tBaseMap.Sample(SSLinear, texcoord + float2(fScreenInverseSize.x * 1.5, fScreenInverseSize.y * 0.5)) - base), tth);
    float4 e5 = step(abs(tBaseMap.Sample(SSLinear, texcoord + float2(fScreenInverseSize.x * 1.5, -fScreenInverseSize.y * 0.5)) - base), tth);
    float4 e6 = step(abs(tBaseMap.Sample(SSLinear, texcoord + float2(-fScreenInverseSize.x * 1.5, fScreenInverseSize.y * 0.5)) - base), tth);
    float4 e7 = step(abs(tBaseMap.Sample(SSLinear, texcoord + float2(-fScreenInverseSize.x * 1.5, -fScreenInverseSize.y * 0.5)) - base), tth);
    float4 e8 = step(abs(tBaseMap.Sample(SSLinear, texcoord + float2(fScreenInverseSize.x * 0.5, fScreenInverseSize.y * 1.5)) - base), tth);
    float4 e9 = step(abs(tBaseMap.Sample(SSLinear, texcoord + float2(fScreenInverseSize.x * 0.5, -fScreenInverseSize.y * 1.5)) - base), tth);
    float4 ea = step(abs(tBaseMap.Sample(SSLinear, texcoord + float2(-fScreenInverseSize.x * 0.5, fScreenInverseSize.y * 1.5)) - base), tth);
    float4 eb = step(abs(tBaseMap.Sample(SSLinear, texcoord + float2(-fScreenInverseSize.x * 0.5, -fScreenInverseSize.y * 1.5)) - base), tth);
    float4 c = 1 - (e0 + e1 + e2 + e3 + e4 + e5 + e6 + e7 + e8 + e9 + ea + eb) * (1.0 / 12.0);
    maskOutlineGeometry(c, base);
    return c;
}

// object 1688
float4 FFilterOutlineThick(FILTER_INPUT I)
{
    float4 c0 = tBaseMap.Sample(SSPoint, I.texcoord, int2(0, 0));
    float4 c1 = tBaseMap.Sample(SSPoint, I.texcoord, int2(1, 0));
    float4 c2 = tBaseMap.Sample(SSPoint, I.texcoord, int2(0, 1));
    float4 c3 = tBaseMap.Sample(SSPoint, I.texcoord, int2(-1, 0));
    float4 c4 = tBaseMap.Sample(SSPoint, I.texcoord, int2(0, -1));
    return max(max(max(c0, c1), max(c2, c3)), c4);
}

// object 1689
float4 FFilterOutlineThick1V(FILTER_INPUT I)
{
    float4 c0 = tBaseMap.Sample(SSPoint, I.texcoord, int2(0, 0));
    float4 c1 = tBaseMap.Sample(SSPoint, I.texcoord, int2(0, 1));
    float4 c2 = tBaseMap.Sample(SSPoint, I.texcoord, int2(0, 2));
    return max(max(c0, c1), c2);
}

// object 1690
float4 FFilterOutlineThick1H(FILTER_INPUT I)
{
    float4 c0 = tBaseMap.Sample(SSPoint, I.texcoord, int2(0, 0));
    float4 c1 = tBaseMap.Sample(SSPoint, I.texcoord, int2(1, 0));
    float4 c2 = tBaseMap.Sample(SSPoint, I.texcoord, int2(2, 0));
    return max(max(c0, c1), c2);
}

// object 1691
float4 FFilterOutlineThick2V(FILTER_INPUT I)
{
    float4 c0 = tBaseMap.Sample(SSPoint, I.texcoord, int2(0, 0));
    float4 c1 = tBaseMap.Sample(SSPoint, I.texcoord, int2(0, 1));
    float4 c2 = tBaseMap.Sample(SSPoint, I.texcoord, int2(0, 2));
    float4 c3 = tBaseMap.Sample(SSPoint, I.texcoord, int2(0, 3));
    return max(max(c0, c1), max(c2, c3));
}

// object 1692
float4 FFilterOutlineThick2H(FILTER_INPUT I)
{
    float4 c0 = tBaseMap.Sample(SSPoint, I.texcoord, int2(0, 0));
    float4 c1 = tBaseMap.Sample(SSPoint, I.texcoord, int2(1, 0));
    float4 c2 = tBaseMap.Sample(SSPoint, I.texcoord, int2(2, 0));
    float4 c3 = tBaseMap.Sample(SSPoint, I.texcoord, int2(3, 0));
    return max(max(c0, c1), max(c2, c3));
}

// object 1693
float4 FFilterOutlineBlur(FILTER_INPUT I)
{
    float2 texcoord = I.texcoord;
    float4 c0 = tBaseMap.Sample(SSLinear, texcoord + float2(fScreenInverseSize.x * 0.5, fScreenInverseSize.y * 0.5));
    float4 c1 = tBaseMap.Sample(SSLinear, texcoord + float2(fScreenInverseSize.x * 0.5, -fScreenInverseSize.y * 0.5));
    float4 c2 = tBaseMap.Sample(SSLinear, texcoord + float2(-fScreenInverseSize.x * 0.5, fScreenInverseSize.y * 0.5));
    float4 c3 = tBaseMap.Sample(SSLinear, texcoord + float2(-fScreenInverseSize.x * 0.5, -fScreenInverseSize.y * 0.5));
    return (c0 + c1 + c2 + c3) * 0.25;
}

// object 1694
float4 FFilterOutlineBlur1H(FILTER_INPUT I)
{
    float2 texcoord0 = I.texcoord + float2(-fScreenInverseSize.x * 0.5, 0);
    float2 texcoord1 = I.texcoord + float2(fScreenInverseSize.x * 0.5, 0);
    float4 c0 = tBaseMap.Sample(SSLinear, texcoord0, int2(0, 0));
    float4 c1 = tBaseMap.Sample(SSLinear, texcoord0, int2(-1, 0));
    float4 c2 = tBaseMap.Sample(SSLinear, texcoord0, int2(-3, 0));
    float4 c3 = tBaseMap.Sample(SSLinear, texcoord1, int2(0, 0));
    float4 c4 = tBaseMap.Sample(SSLinear, texcoord1, int2(1, 0));
    float4 c5 = tBaseMap.Sample(SSLinear, texcoord1, int2(3, 0));
    return (c0 + c1 * 0.6666 + c2 * 0.3333 + c3 + c4 * 0.6666 + c5 * 0.3333) * (1.0 / 4.0);
}

// object 1695
float4 FFilterOutlineBlur1V(FILTER_INPUT I)
{
    float2 texcoord0 = I.texcoord + float2(0, -fScreenInverseSize.y * 0.5);
    float2 texcoord1 = I.texcoord + float2(0, fScreenInverseSize.y * 0.5);
    float4 c0 = tBaseMap.Sample(SSLinear, texcoord0, int2(0, 0));
    float4 c1 = tBaseMap.Sample(SSLinear, texcoord0, int2(0, -1));
    float4 c2 = tBaseMap.Sample(SSLinear, texcoord0, int2(0, -3));
    float4 c3 = tBaseMap.Sample(SSLinear, texcoord1, int2(0, 0));
    float4 c4 = tBaseMap.Sample(SSLinear, texcoord1, int2(0, 1));
    float4 c5 = tBaseMap.Sample(SSLinear, texcoord1, int2(0, 3));
    return (c0 + c1 * 0.6666 + c2 * 0.3333 + c3 + c4 * 0.6666 + c5 * 0.3333) * (1.0 / 4.0);
}

// object 1696
float4 FFilterOutlineBlur2H(FILTER_INPUT I)
{
    float2 texcoord0 = I.texcoord + float2(-fScreenInverseSize.x * 0.5, 0);
    float2 texcoord1 = I.texcoord + float2(fScreenInverseSize.x * 0.5, 0);
    float4 c0 = tBaseMap.Sample(SSLinear, texcoord0, int2(0, 0));
    float4 c1 = tBaseMap.Sample(SSLinear, texcoord0, int2(-1, 0));
    float4 c2 = tBaseMap.Sample(SSLinear, texcoord0, int2(-3, 0));
    float4 c3 = tBaseMap.Sample(SSLinear, texcoord0, int2(-5, 0));
    float4 c4 = tBaseMap.Sample(SSLinear, texcoord0, int2(-7, 0));
    float4 c5 = tBaseMap.Sample(SSLinear, texcoord1, int2(0, 0));
    float4 c6 = tBaseMap.Sample(SSLinear, texcoord1, int2(1, 0));
    float4 c7 = tBaseMap.Sample(SSLinear, texcoord1, int2(3, 0));
    float4 c8 = tBaseMap.Sample(SSLinear, texcoord1, int2(5, 0));
    float4 c9 = tBaseMap.Sample(SSLinear, texcoord1, int2(7, 0));
    return (c0 + c1 * 0.8 + c2 * 0.6 + c3 * 0.4 + c4 * 0.2 + c5 + c6 * 0.8 + c7 * 0.6 + c8 * 0.4 + c9 * 0.2) * (1.0 / 6.0);
}

// object 1697
float4 FFilterOutlineBlur2V(FILTER_INPUT I)
{
    float2 texcoord0 = I.texcoord + float2(0, -fScreenInverseSize.y * 0.5);
    float2 texcoord1 = I.texcoord + float2(0, fScreenInverseSize.y * 0.5);
    float4 c0 = tBaseMap.Sample(SSLinear, texcoord0, int2(0, 0));
    float4 c1 = tBaseMap.Sample(SSLinear, texcoord0, int2(0, -1));
    float4 c2 = tBaseMap.Sample(SSLinear, texcoord0, int2(0, -3));
    float4 c3 = tBaseMap.Sample(SSLinear, texcoord0, int2(0, -5));
    float4 c4 = tBaseMap.Sample(SSLinear, texcoord0, int2(0, -7));
    float4 c5 = tBaseMap.Sample(SSLinear, texcoord1, int2(0, 0));
    float4 c6 = tBaseMap.Sample(SSLinear, texcoord1, int2(0, 1));
    float4 c7 = tBaseMap.Sample(SSLinear, texcoord1, int2(0, 3));
    float4 c8 = tBaseMap.Sample(SSLinear, texcoord1, int2(0, 5));
    float4 c9 = tBaseMap.Sample(SSLinear, texcoord1, int2(0, 7));
    return (c0 + c1 * 0.8 + c2 * 0.6 + c3 * 0.4 + c4 * 0.2 + c5 + c6 * 0.8 + c7 * 0.6 + c8 * 0.4 + c9 * 0.2) * (1.0 / 6.0);
}

// object 1698
float4 FFilterOutlineSample(FILTER_INPUT I)
{
    float4 fade = FOutlineFade(I.viewdepth);
    maskOutlineGeometry(fade, float4(1, 1, 1, 1));
    float4 c = FOutlineSample(I.texcoord) * fade;
    maskOutlineChannel(c);
    return c;
}

// object 1699
float4 FFilterOutlineComposite(FILTER_INPUT I)
{
    float4 c = tBaseMap.Sample(SSFilter, I.texcoord);
    maskOutlineChannel(c);
    float4 outline = FOutlineComposite(c);
    return FOutlineBlend(outline, I.texcoord);
}

// object 1700
float4 FFilterOutlineCompositeBloomF(FILTER_INPUT I)
{
    float4 c = tBaseMap.Sample(SSFilter, I.texcoord);
    c += tFilterTempMap1.Sample(SSPoint, I.texcoord);
    maskOutlineChannel(c);
    float4 outline = FOutlineComposite(c);
    return FOutlineBlend(outline, I.texcoord);
}

// object 1701
float4 FFilterOutlineCompositeEmit(FILTER_INPUT I)
{
    float4 c = tBaseMap.Sample(SSFilter, I.texcoord);
    if (tFilterTempMap1.Sample(SSPoint, I.texcoord).x > 0)
        c = 0;
    maskOutlineChannel(c);
    float4 outline = FOutlineComposite(c);
    return FOutlineBlend(outline, I.texcoord);
}

// object 1702
float4 FFilterOutlineSampleComposite(FILTER_INPUT I)
{
    float4 fade = FOutlineFade(I.viewdepth);
    maskOutlineGeometry(fade, float4(1, 1, 1, 1));
    float4 c = FOutlineSample(I.texcoord) * fade;
    maskOutlineChannel(c);
    float4 outline = FOutlineComposite(c);
    return FOutlineBlend(outline, I.texcoord);
}

// object 1703
float4 FFilterOutlineDetector(FILTER_INPUT I)
{
    float id = tBaseMap.Sample(SSPoint, I.texcoord).x;
    float4 c;
    c.x = FOutlineDetector0(sOutlineDetector[0], id, I.viewdepth);
    c.y = FOutlineDetector1(sOutlineDetector[1], id, I.viewdepth);
    c.z = FOutlineDetector2(sOutlineDetector[2], id, I.viewdepth);
    c.w = FOutlineDetector3(sOutlineDetector[3], id, I.viewdepth);
    return c;
}

// object 1704
float4 FFilterOutlineDirect(FILTER_INPUT I)
{
    float2 texcoord = I.texcoord;
    float base = tBaseMap.Sample(SSPoint, texcoord).x;
    float e0 = step(abs(tBaseMap.Sample(SSLinear, texcoord + float2(fScreenInverseSize.x * 0.5, fScreenInverseSize.y * 0.5)).x - base), 0);
    float e1 = step(abs(tBaseMap.Sample(SSLinear, texcoord + float2(fScreenInverseSize.x * 0.5, -fScreenInverseSize.y * 0.5)).x - base), 0);
    float e2 = step(abs(tBaseMap.Sample(SSLinear, texcoord + float2(-fScreenInverseSize.x * 0.5, fScreenInverseSize.y * 0.5)).x - base), 0);
    float e3 = step(abs(tBaseMap.Sample(SSLinear, texcoord + float2(-fScreenInverseSize.x * 0.5, -fScreenInverseSize.y * 0.5)).x - base), 0);
    float c = 1.0 - (e0 + e1 + e2 + e3) * 0.25;
    return FOutlineComposite(float4(c, c, c, c));
}

// object 1705
MATERIAL_OUTLINE_OUTPUT VS_MaterialOutline(MATERIAL_INPUT I, SWING_INPUT SWI, MORPH_INPUT MI, SOFTBODY_INPUT SI, LATTICE_DEFORM_INPUT LDI, INSTANCING_INPUT ISI, PROJECTION_INPUT VPI, int instance_id : SV_InstanceID = 0)
{
    MATERIAL_OUTLINE_OUTPUT O = (MATERIAL_OUTLINE_OUTPUT)0;
    float3 wpos = {0, 0, 0};
    float3 wn = {0, 0, 0};
    float3 wt = {0, 0, 0};
    float3 wb = {0, 0, 0};
    WORLD_COORDINATE_INPUT W = (WORLD_COORDINATE_INPUT)0;
    W.position = I.position;
    W.normal = I.normal;
    W.tangent = I.tangent;
    W.weights = I.weights;
    W.joints = I.joints;
    W.SWI = SWI;
    W.MI = MI;
    W.SI = SI;
    W.LDI = LDI;
    W.ISI = ISI;
    W.VPI = VPI;
    W.instance_id = instance_id;
    FWorldCoordinate(wpos, wn, wt, wb, W);
    wn = normalize(wn);
    float ww = FViewProj(wpos).w;
    float4 spos = FViewProj(wpos + wn * (fOutlineThick * ww));
    O.position = spos;
    O.texcoord = I.uv_primary;
    O.color = FOutlineFade(spos.w) * fOutlineChannelMask;
    O.viewdepth = spos.w;
    return O;
}

// object 1706
float4 PS_MaterialOutline(MATERIAL_OUTLINE_OUTPUT I) : SV_Target
{
    return I.color;
}

// object 1707
float4 PS_MaterialOutline2(MATERIAL_OUTLINE_OUTPUT I) : SV_Target
{
    float4 c = FOutlineComposite(I.color);
    c.xyz *= fHDRRelativeDecode;
    c.w *= fGlobalTransparency;
    return c;
}

// object 1708
float FShadowReceiveFaceAttn(ShadowReceiveParam param, float it, float dt)
{
    return it;
}

// object 1709
float FShadowReceiveFaceAttnIncrease(ShadowReceiveParam param, float it, float dt)
{
    float shade = 1.0 - saturate(dt * param.fShadowFaceIncreaseAttn);
    return max(it, shade);
}

// object 1710
float FShadowReceiveFaceAttnDecrease(ShadowReceiveParam param, float it, float dt)
{
    float shade = saturate(dt * param.fShadowFaceDecreaseAttn);
    return min(it, shade);
}

// object 1711
float FShadowReceiveFaceAttnCut(ShadowReceiveParam param, float it, float dt)
{
    float shade;
    [flatten] if (dt < 0)
    {
        shade = 0;
    }
    else
    {
        shade = it;
    }
    return shade;
}

// object 1712
float FShadowReceiveAttn(ShadowReceiveParam param, float3 wpos, float viewz)
{
    return 1.0;
}

// object 1713
float FShadowReceiveAttnFade(ShadowReceiveParam param, float3 wpos, float viewz)
{
    return param.fShadowAttn;
}

// object 1714
float FShadowReceiveAttnViewDistance(ShadowReceiveParam param, float3 wpos, float viewz)
{
    float it = viewz < param.fShadowNearPlane ? 0 : smoothstep(1.0, 0.8, viewz);
    return it;
}

// object 1715
float FShadowReceiveAttnDistance(ShadowReceiveParam param, float3 wpos, float viewz)
{
    float len = distance(wpos, param.fShadowLightPos);
    return smoothstep(param.fShadowDistanceAttn.y, param.fShadowDistanceAttn.x, len);
}

// object 1716
float FShadowReceiveAttnDistanceFade(ShadowReceiveParam param, float3 wpos, float viewz)
{
    float len = distance(wpos, param.fShadowLightPos);
    return param.fShadowAttn * smoothstep(param.fShadowDistanceAttn.y, param.fShadowDistanceAttn.x, len);
}

// object 1717
float FShadowReceiveAttnSpot(ShadowReceiveParam param, float3 wpos, float viewz)
{
    float len = distance(wpos, param.fShadowLightPos);
    float3 dir = (wpos - param.fShadowLightPos) / len;
    float dist_attn = smoothstep(param.fShadowDistanceAttn.y, param.fShadowDistanceAttn.x, len);
    float ang_attn = smoothstep(param.fShadowAngularAttn.y, param.fShadowAngularAttn.x, dot(dir, param.fShadowLightDir));
    return dist_attn * ang_attn;
}

// object 1718
float FShadowReceiveAttnSpotFade(ShadowReceiveParam param, float3 wpos, float viewz)
{
    float len = distance(wpos, param.fShadowLightPos);
    float3 dir = (wpos - param.fShadowLightPos) / len;
    float dist_attn = smoothstep(param.fShadowDistanceAttn.y, param.fShadowDistanceAttn.x, len);
    float ang_attn = smoothstep(param.fShadowAngularAttn.y, param.fShadowAngularAttn.x, dot(dir, param.fShadowLightDir));
    return param.fShadowAttn * dist_attn * ang_attn;
}

// object 1719
bool FShadowIsOutOfRange(ShadowReceiveParam param, float3 wpos)
{
    return 0;
}

// object 1720
bool FShadowIsOutOfRangeEnable(ShadowReceiveParam param, float3 wpos)
{
    return FIsOutOfRange(wpos, param.fShadowRangeMat);
}

// object 1721
float sampleDepth(ShadowReceiveContext context, ShadowReceiveParam param, float2 uv, int2 offset = int2(0, 0))
{
    float r = 0.0;
    if (context.bShadowSelector.x)
    {
        r = tShadowMapCombine0.SampleLevel(SSShadowDepth, uv, 0, offset).x;
    }
    else
        if (context.bShadowSelector.y)
        {
            r = tShadowMapCombine1.SampleLevel(SSShadowDepth, uv, 0, offset).x;
        }
        else
            if (context.bShadowSelector.z)
            {
                r = tShadowMapCombine2.SampleLevel(SSShadowDepth, uv, 0, offset).x;
            }
            else
                if (context.bShadowSelector.w)
                {
                    r = tShadowMapCombine3.SampleLevel(SSShadowDepth, uv, 0, offset).x;
                }
                else
                {
                    r = tShadowMapCombine.SampleLevel(SSShadowDepth, uv, 0, offset).x;
                }
    return r;
}

// object 1722
float sampleDepthComp(ShadowReceiveContext context, ShadowReceiveParam param, float2 uv, float z, float2 offset = float2(0.0, 0.0))
{
    float r;
    if (context.bShadowSelector.x)
    {
        r = tShadowMapCombine0.SampleCmpLevelZero(SSShadowDepthComp, uv + param.fShadowMapSize.zw * offset, z).x;
    }
    else
        if (context.bShadowSelector.y)
        {
            r = tShadowMapCombine1.SampleCmpLevelZero(SSShadowDepthComp, uv + param.fShadowMapSize.zw * offset, z).x;
        }
        else
            if (context.bShadowSelector.z)
            {
                r = tShadowMapCombine2.SampleCmpLevelZero(SSShadowDepthComp, uv + param.fShadowMapSize.zw * offset, z).x;
            }
            else
                if (context.bShadowSelector.w)
                {
                    r = tShadowMapCombine3.SampleCmpLevelZero(SSShadowDepthComp, uv + param.fShadowMapSize.zw * offset, z).x;
                }
                else
                {
                    r = tShadowMapCombine.SampleCmpLevelZero(SSShadowDepthComp, uv + param.fShadowMapSize.zw * offset, z).x;
                }
    return r;
}

// object 1723
float2 sampleVariance(ShadowReceiveContext context, ShadowReceiveParam param, float2 uv)
{
    float2 moment = 0.0;
    if (context.bShadowSelector.x)
    {
        moment = tShadowMapCombine0.Sample(SSShadowVariance0, uv).xy;
    }
    else
        if (context.bShadowSelector.y)
        {
            moment = tShadowMapCombine1.Sample(SSShadowVariance1, uv).xy;
        }
        else
            if (context.bShadowSelector.z)
            {
                moment = tShadowMapCombine2.Sample(SSShadowVariance2, uv).xy;
            }
            else
                if (context.bShadowSelector.w)
                {
                    moment = tShadowMapCombine3.Sample(SSShadowVariance3, uv).xy;
                }
                else
                {
                    moment = tShadowMapCombine.Sample(SSShadowVariance, uv).xy;
                }
    return moment;
}

// object 1724
float2 sampleLevelVariance(ShadowReceiveContext context, ShadowReceiveParam param, float2 uv)
{
    float2 moment = 0.0;
    if (context.bShadowSelector.x)
    {
        moment = tShadowMapCombine0.SampleLevel(SSShadowVariance0, uv, 0).xy;
    }
    else
        if (context.bShadowSelector.y)
        {
            moment = tShadowMapCombine1.SampleLevel(SSShadowVariance1, uv, 0).xy;
        }
        else
            if (context.bShadowSelector.z)
            {
                moment = tShadowMapCombine2.SampleLevel(SSShadowVariance2, uv, 0).xy;
            }
            else
                if (context.bShadowSelector.w)
                {
                    moment = tShadowMapCombine3.SampleLevel(SSShadowVariance3, uv, 0).xy;
                }
                else
                {
                    moment = tShadowMapCombine.SampleLevel(SSShadowVariance, uv, 0).xy;
                }
    return moment;
}

// object 1725
float FShadowFilter(ShadowReceiveContext context, ShadowReceiveParam param, float2 uv, float z)
{
    float depth = sampleDepth(context, param, uv);
    return depth < z ? 1 : 0;
}

// object 1726
float calcPCF2x2(ShadowReceiveParam param, float4 dmap_depth, float2 uv, float z)
{
    float4 occlusion = step(dmap_depth, z.xxxx);
    float2 tex_frac = frac(uv * param.fShadowMapSize.xy);
    float2 it2 = lerp(occlusion.xz, occlusion.yw, tex_frac.x);
    float it = lerp(it2.x, it2.y, tex_frac.y);
    return it;
}

// object 1727
float FShadowFilterPCF2x2(ShadowReceiveContext context, ShadowReceiveParam param, float2 uv, float z)
{
    float4 dmap_depth;
    dmap_depth.x = sampleDepth(context, param, uv, int2(0, 0));
    dmap_depth.y = sampleDepth(context, param, uv, int2(1, 0));
    dmap_depth.z = sampleDepth(context, param, uv, int2(0, 1));
    dmap_depth.w = sampleDepth(context, param, uv, int2(1, 1));
    float it = calcPCF2x2(param, dmap_depth, uv, z);
    return it;
}

// object 1728
float FShadowFilterPCF2x2Comp(ShadowReceiveContext context, ShadowReceiveParam param, float2 uv, float z)
{
    return sampleDepthComp(context, param, uv, z, float2(0, 0));
}

// object 1729
float calcPCF3x3(ShadowReceiveParam param, float3 dmap_depth0, float3 dmap_depth1, float3 dmap_depth2, float2 uv, float z)
{
    float3 occlusion0 = step(dmap_depth0, z.xxx);
    float3 occlusion1 = step(dmap_depth1, z.xxx);
    float3 occlusion2 = step(dmap_depth2, z.xxx);
    float2 tex_frac = frac(uv * param.fShadowMapSize.xy);
    float3 occ_s = occlusion0 + occlusion1 + (occlusion2 - occlusion0) * tex_frac.x;
    float it = (occ_s.x + occ_s.y + (occ_s.z - occ_s.x) * tex_frac.y) * 0.25;
    return it;
}

// object 1730
float FShadowFilterPCF3x3(ShadowReceiveContext context, ShadowReceiveParam param, float2 uv, float z)
{
    float3 dmap_depth0;
    float3 dmap_depth1;
    float3 dmap_depth2;
    dmap_depth0.x = sampleDepth(context, param, uv, int2(-1, -1));
    dmap_depth0.y = sampleDepth(context, param, uv, int2(-1, 0));
    dmap_depth0.z = sampleDepth(context, param, uv, int2(-1, 1));
    dmap_depth1.x = sampleDepth(context, param, uv, int2(0, -1));
    dmap_depth1.y = sampleDepth(context, param, uv, int2(0, 0));
    dmap_depth1.z = sampleDepth(context, param, uv, int2(0, 1));
    dmap_depth2.x = sampleDepth(context, param, uv, int2(1, -1));
    dmap_depth2.y = sampleDepth(context, param, uv, int2(1, 0));
    dmap_depth2.z = sampleDepth(context, param, uv, int2(1, 1));
    float it = calcPCF3x3(param, dmap_depth0, dmap_depth1, dmap_depth2, uv, z);
    return it;
}

// object 1731
float FShadowFilterPCF3x3Comp(ShadowReceiveContext context, ShadowReceiveParam param, float2 uv, float z)
{
    float it;
    it = sampleDepthComp(context, param, uv, z, float2(-1, -1));
    it += sampleDepthComp(context, param, uv, z, float2(0, -1));
    it += sampleDepthComp(context, param, uv, z, float2(-1, 0));
    it += sampleDepthComp(context, param, uv, z, float2(0, 0));
    it *= 0.25;
    return it;
}

// object 1732
float calcPCF4x4(ShadowReceiveParam param, float4 dmap_depth0, float4 dmap_depth1, float4 dmap_depth2, float4 dmap_depth3, float2 uv, float z)
{
    float4 occlusion0 = step(dmap_depth0, z.xxxx);
    float4 occlusion1 = step(dmap_depth1, z.xxxx);
    float4 occlusion2 = step(dmap_depth2, z.xxxx);
    float4 occlusion3 = step(dmap_depth3, z.xxxx);
    float2 tex_frac = frac(uv * param.fShadowMapSize.xy);
    float4 it4 = occlusion0 + occlusion1 + occlusion2 + (occlusion3 - occlusion0) * tex_frac.x;
    float it = (it4.x + it4.y + it4.z + (it4.w - it4.x) * tex_frac.y) / 9.0;
    return it;
}

// object 1733
float FShadowFilterPCF4x4(ShadowReceiveContext context, ShadowReceiveParam param, float2 uv, float z)
{
    float4 dmap_depth0;
    float4 dmap_depth1;
    float4 dmap_depth2;
    float4 dmap_depth3;
    dmap_depth0.x = sampleDepth(context, param, uv, int2(-2, -2));
    dmap_depth0.y = sampleDepth(context, param, uv, int2(-2, -1));
    dmap_depth0.z = sampleDepth(context, param, uv, int2(-2, 0));
    dmap_depth0.w = sampleDepth(context, param, uv, int2(-2, 1));
    dmap_depth1.x = sampleDepth(context, param, uv, int2(-1, -2));
    dmap_depth1.y = sampleDepth(context, param, uv, int2(-1, -1));
    dmap_depth1.z = sampleDepth(context, param, uv, int2(-1, 0));
    dmap_depth1.w = sampleDepth(context, param, uv, int2(-1, 1));
    dmap_depth2.x = sampleDepth(context, param, uv, int2(0, -2));
    dmap_depth2.y = sampleDepth(context, param, uv, int2(0, -1));
    dmap_depth2.z = sampleDepth(context, param, uv, int2(0, 0));
    dmap_depth2.w = sampleDepth(context, param, uv, int2(0, 1));
    dmap_depth3.x = sampleDepth(context, param, uv, int2(1, -2));
    dmap_depth3.y = sampleDepth(context, param, uv, int2(1, -1));
    dmap_depth3.z = sampleDepth(context, param, uv, int2(1, 0));
    dmap_depth3.w = sampleDepth(context, param, uv, int2(1, 1));
    float it = calcPCF4x4(param, dmap_depth0, dmap_depth1, dmap_depth2, dmap_depth3, uv, z);
    return it;
}

// object 1734
float FShadowFilterPCF4x4Comp(ShadowReceiveContext context, ShadowReceiveParam param, float2 uv, float z)
{
    float it;
    it = sampleDepthComp(context, param, uv, z, float2(-1, -1));
    it += sampleDepthComp(context, param, uv, z, float2(0, -1));
    it += sampleDepthComp(context, param, uv, z, float2(+1, -1));
    it += sampleDepthComp(context, param, uv, z, float2(-1, 0));
    it += sampleDepthComp(context, param, uv, z, float2(0, 0));
    it += sampleDepthComp(context, param, uv, z, float2(+1, 0));
    it += sampleDepthComp(context, param, uv, z, float2(-1, +1));
    it += sampleDepthComp(context, param, uv, z, float2(0, +1));
    it += sampleDepthComp(context, param, uv, z, float2(+1, +1));
    it *= 1.0 / 9.0;
    return it;
}

// object 1735
float calcPmax(ShadowReceiveParam param, float2 moment, float t)
{
    float p = 0;
    if (t > moment.x)
    {
        float variance = max(param.fShadowVarianceEpsilon, saturate(moment.y - moment.x * moment.x));
        float m_d = t - moment.x;
        float pmax = variance / (variance + m_d * m_d);
        p = 1.0 - pow(pmax, param.fShadowPmaxPower);
    }
    return p;
}

// object 1736
float FShadowFilterVSM(ShadowReceiveContext context, ShadowReceiveParam param, float2 uv, float z)
{
    float2 moment = sampleVariance(context, param, uv);
    return calcPmax(param, moment, z);
}

// object 1737
float FShadowFilterVLSM(ShadowReceiveContext context, ShadowReceiveParam param, float2 uv, float z)
{
    float2 moment = sampleLevelVariance(context, param, uv);
    return calcPmax(param, moment, z);
}

// object 1738
float2 filterCascadeVSSM(ShadowReceiveContext context, ShadowReceiveParam param, float3 t0, float3 t1)
{
    float2 moment0 = sampleLevelVariance(context, param, t0.xy);
    float2 moment1 = sampleLevelVariance(context, param, t1.xy);
    float2 depth = float2(moment0.x, moment1.x);
    float2 depth2 = float2(moment0.y, moment1.y);
    float2 t = float2(t0.z, t1.z);
    float2 variance = clamp(depth2 - depth * depth, param.fShadowVarianceEpsilon.x, 1);
    float2 m_d = t - depth;
    float2 pmax = variance / (variance + m_d * m_d);
    float2 p = step(depth, t) * (1.0 - pow(pmax, param.fShadowPmaxPower.x));
    return p;
}

// object 1739
float3 filterCascadeVLSM(ShadowReceiveContext context, ShadowReceiveParam param, float3 t_near, float3 t_middle, float3 t_far)
{
    float2 moment_near = sampleLevelVariance(context, param, t_near.xy);
    float2 moment_middle = sampleLevelVariance(context, param, t_middle.xy);
    float2 moment_far = sampleLevelVariance(context, param, t_far.xy);
    float3 depth = float3(moment_near.x, moment_middle.x, moment_far.x);
    float3 depth2 = float3(moment_near.y, moment_middle.y, moment_far.y);
    float3 t = float3(t_near.z, t_middle.z, t_far.z);
    float3 variance = clamp(depth2 - depth * depth, param.fShadowVarianceEpsilon.xxx, 1);
    float3 m_d = t - depth;
    float3 pmax3 = variance / (variance + m_d * m_d);
    float3 p3 = step(depth, t) * (1.0 - pow(pmax3, param.fShadowPmaxPower.xxx));
    return p3;
}

// object 1740
float2 getCubeTextureCordinate(ShadowReceiveParam param, float3 dir)
{
    ;
    ;
    float3 faceSelect = tVirtualCubeShadowFaceSelection.Sample(SSPoint, dir).xyz;
    float3 t = faceSelect.xyz ? dir.xyz : dir.xyz * 0.984375;
    float2 indirect = tVirtualCubeShadowIndirection.Sample(SSBorderLinear, t).xy;
    float2 faceOffset = tVirtualCubeShadowFaceOffset.Sample(SSPoint, dir).xy;
    float2 uv = faceOffset + param.fShadowCubeFaceOffset + indirect * param.fShadowCubeFaceScale;
    return uv;
}

// object 1741
float FShadowFilterPoint(ShadowReceiveContext context, ShadowReceiveParam param, float3 dir, float z)
{
    return 0.0;
}

// object 1742
float FShadowFilterPointPCF2x2(ShadowReceiveContext context, ShadowReceiveParam param, float3 dir, float z)
{
    float2 uv = getCubeTextureCordinate(param, dir);
    float it = FShadowFilterPCF2x2(context, param, uv, z);
    return it;
}

// object 1743
float FShadowFilterPointPCF3x3(ShadowReceiveContext context, ShadowReceiveParam param, float3 dir, float z)
{
    float2 uv = getCubeTextureCordinate(param, dir);
    float it = FShadowFilterPCF3x3(context, param, uv, z);
    return it;
}

// object 1744
float FShadowFilterPointPCF4x4(ShadowReceiveContext context, ShadowReceiveParam param, float3 dir, float z)
{
    float2 uv = getCubeTextureCordinate(param, dir);
    float it = FShadowFilterPCF4x4(context, param, uv, z);
    return it;
}

// object 1745
float FShadowFilterPointVSM(ShadowReceiveContext context, ShadowReceiveParam param, float3 dir, float z)
{
    float2 uv = getCubeTextureCordinate(param, dir);
    float2 moment = sampleVariance(context, param, uv);
    return calcPmax(param, moment, z);
}

// object 1746
float FShadowLightFace(ShadowReceiveParam param, float3 wpos, float3 wn)
{
    return dot(-param.fShadowLightDir, wn);
}

// object 1747
float FShadowLightFacePoint(ShadowReceiveParam param, float3 wpos, float3 wn)
{
    return dot(normalize(param.fShadowLightPos - wpos), wn);
}

// object 1748
SHADOWRECEIVE_OUTPUT VS_ShadowReceive(MATERIAL_INPUT I, SWING_INPUT SWI, MORPH_INPUT MI, SOFTBODY_INPUT SI, LATTICE_DEFORM_INPUT LDI, INSTANCING_INPUT ISI, PROJECTION_INPUT VPI, int instance_id : SV_InstanceID = 0)
{
    SHADOWRECEIVE_OUTPUT O = (SHADOWRECEIVE_OUTPUT)0;
    float3 wpos = {0, 0, 0};
    float3 wn = {0, 0, 0};
    float3 wt = {0, 0, 0};
    float3 wb = {0, 0, 0};
    WORLD_COORDINATE_INPUT W = (WORLD_COORDINATE_INPUT)0;
    W.position = I.position;
    W.normal = I.normal;
    W.tangent = I.tangent;
    W.weights = I.weights;
    W.joints = I.joints;
    W.SWI = SWI;
    W.MI = MI;
    W.SI = SI;
    W.LDI = LDI;
    W.ISI = ISI;
    W.VPI = VPI;
    W.instance_id = instance_id;
    FWorldCoordinate(wpos, wn, wt, wb, W);
    FVertexDisplacement(wpos, wn, wt, wb, I.uv_primary, I.uv_secondary, I.uv_unique, I.uv_extend, I.tangent.w, I.occlusion);
    O.position = FViewProj(wpos, I.uv_unique);
    O.wnormal = normalize(wn);
    O.wposition = wpos;
    O.uv_primary = FUVTransformPrimary(I.uv_primary);
    O.uv_secondary = FUVTransformSecondary(I.uv_secondary);
    O.uv_unique = FUVTransformUnique(I.uv_unique);
    O.uv_extend = FUVTransformExtend(I.uv_extend);
    O.vcolor = float4(FLinearColor(I.vcolor), I.valpha);
    ShadowReceiveParam param = sShadowReceiveParam;
    float3 sloped_pos = wpos - O.position.w * param.fShadowLightDir * param.fShadowDistanceScaledDepthBias;
    O.t_near = mul(float4(sloped_pos, 1), param.fShadowProjectNear);
    O.t_middle = mul(float4(sloped_pos, 1), param.fShadowProjectMiddle);
    O.t_far = mul(float4(sloped_pos, 1), param.fShadowProjectFar);
    O.viewz = -mul(float4(wpos, 1), fView).z;
    return O;
}

// object 1749
float FShadowReceive(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float3 t_pos = I.t_near.xyz / I.t_near.w;
    float it = 0;
    if (all(t_pos.xyz > 0) && all(t_pos.xyz < 1))
    {
        it = FShadowFilter(context, param, t_pos.xy, t_pos.z);
    }
    return it;
}

// object 1750
float FShadowReceiveRT(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float4 t_near = mul(float4(I.wposition, 1), param.fShadowProjectNear);
    float3 t_pos = t_near.xyz / t_near.w;
    float it = 0;
    if (all(t_pos.xyz > 0) && all(t_pos.xyz < 1))
    {
        it = FShadowFilter(context, param, t_pos.xy, t_pos.z);
    }
    return it;
}

// object 1751
float FShadowReceiveCascadeSSM(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float it = 0;
    [branch] if (I.viewz < param.fShadowRange.z)
    {
        float3 t0 = I.t_near.xyz;
        float3 t1 = I.t_middle.xyz;
        float3 t2 = I.t_far.xyz;
        bool b0 = all(abs(t0.xy - float2(0.5, 0.5 / 3.0)) < float2(0.4975, 0.4975 / 3.0));
        bool b1 = all(abs(t1.xy - float2(0.5, 1.5 / 3.0)) < float2(0.4975, 0.4975 / 3.0));
        float3 texcoord = b0 ? t0 : (b1 ? t1 : t2);
        it = FShadowFilter(context, param, texcoord.xy, texcoord.z);
    }
    return it;
}

// object 1752
float FShadowReceiveCascadeSSMRT(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float it = 0;
    [branch] if (I.viewz < param.fShadowRange.z)
    {
        float3 sloped_pos = I.wposition;
        float3 t0 = mul(float4(sloped_pos, 1), param.fShadowProjectNear).xyz;
        float3 t1 = mul(float4(sloped_pos, 1), param.fShadowProjectMiddle).xyz;
        float3 t2 = mul(float4(sloped_pos, 1), param.fShadowProjectFar).xyz;
        bool b0 = all(abs(t0.xy - float2(0.5, 0.5 / 3.0)) < float2(0.4975, 0.4975 / 3.0));
        bool b1 = all(abs(t1.xy - float2(0.5, 1.5 / 3.0)) < float2(0.4975, 0.4975 / 3.0));
        float3 texcoord = b0 ? t0 : (b1 ? t1 : t2);
        it = FShadowFilter(context, param, texcoord.xy, texcoord.z);
    }
    return it;
}

// object 1753
float FShadowReceiveCascadeSSMLite(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float it = 0;
    [branch] if (I.viewz < param.fShadowRange.y)
    {
        float3 t0 = I.t_near.xyz;
        float3 t1 = I.t_middle.xyz;
        bool b0 = all(abs(t0.xy - float2(0.5, 0.5 / 2.0)) < float2(0.4975, 0.4975 / 2.0));
        float3 texcoord = b0 ? t0 : t1;
        it = FShadowFilter(context, param, texcoord.xy, texcoord.z);
    }
    return it;
}

// object 1754
float FShadowReceiveCascadeSSMRTLite(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float it = 0;
    [branch] if (I.viewz < param.fShadowRange.y)
    {
        float3 sloped_pos = I.wposition;
        float3 t0 = mul(float4(sloped_pos, 1), param.fShadowProjectNear).xyz;
        float3 t1 = mul(float4(sloped_pos, 1), param.fShadowProjectMiddle).xyz;
        bool b0 = all(abs(t0.xy - float2(0.5, 0.5 / 2.0)) < float2(0.4975, 0.4975 / 2.0));
        float3 texcoord = b0 ? t0 : t1;
        it = FShadowFilter(context, param, texcoord.xy, texcoord.z);
    }
    return it;
}

// object 1755
float FShadowReceiveSmoothCascadeSSM(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float it = 0;
    [branch] if (I.viewz < param.fShadowRange.z)
    {
        float3 t0 = I.t_near.xyz;
        float3 t1 = I.t_middle.xyz;
        float3 t2 = I.t_far.xyz;
        float2 tr0 = abs(float2(1.0, 3.0) * t0.xy - float2(0.5, 0.5));
        float2 tr1 = abs(float2(1.0, 3.0) * t1.xy - float2(0.5, 1.5));
        float2 tr2 = abs(float2(1.0, 3.0) * t2.xy - float2(0.5, 2.5));
        bool b0 = all(tr0 < float2(0.4975, 0.4975));
        bool b1 = all(tr1 < float2(0.4975, 0.4975));
        float2 tr = b0 ? tr0 : (b1 ? tr1 : tr2);
        float3 texcoord0 = b0 ? t0 : (b1 ? t1 : t2);
        float3 texcoord1 = b0 ? t1 : t2;
        float it0 = FShadowFilter(context, param, texcoord0.xy, texcoord0.z);
        float it1 = FShadowFilter(context, param, texcoord1.xy, texcoord1.z);
        float k = saturate(8.0 - max(tr.x, tr.y) * (8.0 / 0.4975));
        it = lerp(it1, it0, k);
    }
    return it;
}

// object 1756
float FShadowReceiveSmoothCascadeSSMRT(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float it = 0;
    [branch] if (I.viewz < param.fShadowRange.z)
    {
        float3 sloped_pos = I.wposition;
        float3 t0 = mul(float4(sloped_pos, 1), param.fShadowProjectNear).xyz;
        float3 t1 = mul(float4(sloped_pos, 1), param.fShadowProjectMiddle).xyz;
        float3 t2 = mul(float4(sloped_pos, 1), param.fShadowProjectFar).xyz;
        float2 tr0 = abs(float2(1.0, 3.0) * t0.xy - float2(0.5, 0.5));
        float2 tr1 = abs(float2(1.0, 3.0) * t1.xy - float2(0.5, 1.5));
        float2 tr2 = abs(float2(1.0, 3.0) * t2.xy - float2(0.5, 2.5));
        bool b0 = all(tr0 < float2(0.4975, 0.4975));
        bool b1 = all(tr1 < float2(0.4975, 0.4975));
        float2 tr = b0 ? tr0 : (b1 ? tr1 : tr2);
        float3 texcoord0 = b0 ? t0 : (b1 ? t1 : t2);
        float3 texcoord1 = b0 ? t1 : t2;
        float it0 = FShadowFilter(context, param, texcoord0.xy, texcoord0.z);
        float it1 = FShadowFilter(context, param, texcoord1.xy, texcoord1.z);
        float k = saturate(8.0 - max(tr.x, tr.y) * (8.0 / 0.4975));
        it = lerp(it1, it0, k);
    }
    return it;
}

// object 1757
float FShadowReceiveSmoothCascadeSSMLite(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float it = 0;
    [branch] if (I.viewz < param.fShadowRange.y)
    {
        float3 t0 = I.t_near.xyz;
        float3 t1 = I.t_middle.xyz;
        float2 tr0 = abs(float2(1.0, 2.0) * t0.xy - float2(0.5, 0.5));
        float2 tr1 = abs(float2(1.0, 2.0) * t1.xy - float2(0.5, 1.5));
        bool b0 = all(tr0 < float2(0.4975, 0.4975));
        float2 tr = b0 ? tr0 : tr1;
        float3 texcoord0 = b0 ? t0 : t1;
        float3 texcoord1 = t1;
        float it0 = FShadowFilter(context, param, texcoord0.xy, texcoord0.z);
        float it1 = FShadowFilter(context, param, texcoord1.xy, texcoord1.z);
        float k = saturate(8.0 - max(tr.x, tr.y) * (8.0 / 0.4975));
        it = lerp(it1, it0, k);
    }
    return it;
}

// object 1758
float FShadowReceiveSmoothCascadeSSMRTLite(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float it = 0;
    [branch] if (I.viewz < param.fShadowRange.y)
    {
        float3 sloped_pos = I.wposition;
        float3 t0 = mul(float4(sloped_pos, 1), param.fShadowProjectNear).xyz;
        float3 t1 = mul(float4(sloped_pos, 1), param.fShadowProjectMiddle).xyz;
        float2 tr0 = abs(float2(1.0, 2.0) * t0.xy - float2(0.5, 0.5));
        float2 tr1 = abs(float2(1.0, 2.0) * t1.xy - float2(0.5, 1.5));
        bool b0 = all(tr0 < float2(0.4975, 0.4975));
        float2 tr = b0 ? tr0 : tr1;
        float3 texcoord0 = b0 ? t0 : t1;
        float3 texcoord1 = t1;
        float it0 = FShadowFilter(context, param, texcoord0.xy, texcoord0.z);
        float it1 = FShadowFilter(context, param, texcoord1.xy, texcoord1.z);
        float k = saturate(8.0 - max(tr.x, tr.y) * (8.0 / 0.4975));
        it = lerp(it1, it0, k);
    }
    return it;
}

// object 1759
float FShadowReceiveLSM(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float it = 0;
    [branch] if (I.viewz < param.fShadowRange.x)
    {
        float3 t_pos = I.t_near.xyz / I.t_near.w;
        it = FShadowFilter(context, param, t_pos.xy, t_pos.z);
    }
    return it;
}

// object 1760
float FShadowReceiveLSMRT(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float it = 0;
    [branch] if (I.viewz < param.fShadowRange.x)
    {
        float3 sloped_pos = I.wposition - I.viewz * param.fShadowLightDir * param.fShadowDistanceScaledDepthBias;
        float4 t_near = mul(float4(sloped_pos, 1), param.fShadowProjectNear);
        float3 t_pos = t_near.xyz / t_near.w;
        it = FShadowFilter(context, param, t_pos.xy, t_pos.z);
    }
    return it;
}

// object 1761
float FShadowReceiveCascadeLSM(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float it = 0;
    [branch] if (I.viewz < param.fShadowRange.z)
    {
        float4 texcoord = I.viewz < param.fShadowRange.x ? I.t_near : (I.viewz < param.fShadowRange.y ? I.t_middle : I.t_far);
        texcoord.xyz /= texcoord.w;
        it = FShadowFilter(context, param, texcoord.xy, texcoord.z);
    }
    return it;
}

// object 1762
float FShadowReceiveCascadeLSMRT(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float it = 0;
    [branch] if (I.viewz < param.fShadowRange.z)
    {
        float3 sloped_pos = I.wposition - I.viewz * param.fShadowLightDir * param.fShadowDistanceScaledDepthBias;
        float4 t0 = mul(float4(sloped_pos, 1), param.fShadowProjectNear);
        float4 t1 = mul(float4(sloped_pos, 1), param.fShadowProjectMiddle);
        float4 t2 = mul(float4(sloped_pos, 1), param.fShadowProjectFar);
        bool2 b = I.viewz.xx < param.fShadowRange.xy;
        float4 texcoord = b.x ? t0 : (b.y ? t1 : t2);
        texcoord.xyz /= texcoord.w;
        it = FShadowFilter(context, param, texcoord.xy, texcoord.z);
    }
    return it;
}

// object 1763
float FShadowReceiveSmoothCascadeLSM(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float it = 0;
    [branch] if (I.viewz < param.fShadowRange.z)
    {
        float3 c = smoothstep(param.fShadowRange.xyz, param.fShadowRange.xyz * 0.9, I.viewz);
        c = c * float3(1.0, 1.0 - c.xy);
        [branch] if (c.x > 0)
        {
            float3 t_near = I.t_near.xyz / I.t_near.w;
            it += FShadowFilter(context, param, t_near.xy, t_near.z) * c.x;
        }
        [branch] if (c.y > 0)
        {
            float3 t_middle = I.t_middle.xyz / I.t_middle.w;
            it += FShadowFilter(context, param, t_middle.xy, t_middle.z) * c.y;
        }
        [branch] if (c.z > 0)
        {
            float3 t_far = I.t_far.xyz / I.t_far.w;
            it += FShadowFilter(context, param, t_far.xy, t_far.z) * c.z;
        }
    }
    return it;
}

// object 1764
float FShadowReceiveSmoothCascadeLSMRT(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float it = 0;
    [branch] if (I.viewz < param.fShadowRange.z)
    {
        float3 c = smoothstep(param.fShadowRange.xyz, param.fShadowRange.xyz * 0.9, I.viewz);
        c = c * float3(1.0, 1.0 - c.xy);
        float3 sloped_pos = I.wposition - I.viewz * param.fShadowLightDir * param.fShadowDistanceScaledDepthBias;
        [branch] if (c.x > 0)
        {
            float4 pos = mul(float4(sloped_pos, 1), param.fShadowProjectNear);
            float3 t_near = pos.xyz / pos.w;
            it += FShadowFilter(context, param, t_near.xy, t_near.z) * c.x;
        }
        [branch] if (c.y > 0)
        {
            float4 pos = mul(float4(sloped_pos, 1), param.fShadowProjectMiddle);
            float3 t_middle = pos.xyz / pos.w;
            it += FShadowFilter(context, param, t_middle.xy, t_middle.z) * c.y;
        }
        [branch] if (c.z > 0)
        {
            float4 pos = mul(float4(sloped_pos, 1), param.fShadowProjectFar);
            float3 t_far = pos.xyz / pos.w;
            it += FShadowFilter(context, param, t_far.xy, t_far.z) * c.z;
        }
    }
    return it;
}

// object 1765
float FShadowReceiveCascadeVSSM(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float it = 0;
    [branch] if (I.viewz < param.fShadowRange.z)
    {
        bool2 b = I.viewz.xx < param.fShadowRange.xy;
        float3 texcoord0 = b.x ? I.t_near.xyz : (b.y ? I.t_middle.xyz : I.t_far.xyz);
        float3 texcoord1 = b.x ? I.t_middle.xyz : I.t_far.xyz;
        float2 c = smoothstep(param.fShadowRange.xy * 0.9, param.fShadowRange.xy, I.viewz.xx);
        float k = b.x ? c.x : c.y;
        float2 p = filterCascadeVSSM(context, param, texcoord0.xyz, texcoord1.xyz);
        it = lerp(p.x, p.y, k);
    }
    return it;
}

// object 1766
float FShadowReceiveCascadeVSSMRT(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float it = 0;
    [branch] if (I.viewz < param.fShadowRange.z)
    {
        float3 sloped_pos = I.wposition;
        bool2 b = I.viewz.xx < param.fShadowRange.xy;
        float3 t0 = mul(float4(sloped_pos, 1), param.fShadowProjectNear).xyz;
        float3 t1 = mul(float4(sloped_pos, 1), param.fShadowProjectMiddle).xyz;
        float3 t2 = mul(float4(sloped_pos, 1), param.fShadowProjectFar).xyz;
        float3 texcoord0 = b.x ? t0 : (b.y ? t1 : t2);
        float3 texcoord1 = b.x ? t1 : t2;
        float2 c = smoothstep(param.fShadowRange.xy * 0.9, param.fShadowRange.xy, I.viewz.xx);
        float k = b.x ? c.x : c.y;
        float2 p = filterCascadeVSSM(context, param, texcoord0.xyz, texcoord1.xyz);
        it = lerp(p.x, p.y, k);
    }
    return it;
}

// object 1767
float FShadowReceiveCascadeVLSM(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float it = 0;
    [branch] if (I.viewz < param.fShadowRange.z)
    {
        float3 t_near = I.t_near.xyz / I.t_near.w;
        float3 t_middle = I.t_middle.xyz / I.t_middle.w;
        float3 t_far = I.t_far.xyz / I.t_far.w;
        float3 p3 = filterCascadeVLSM(context, param, t_near, t_middle, t_far);
        float pmax = lerp(p3.x, p3.y, smoothstep(param.fShadowRange.x * 0.9, param.fShadowRange.x, I.viewz));
        it = lerp(pmax, p3.z, smoothstep(param.fShadowRange.y * 0.9, param.fShadowRange.y, I.viewz));
    }
    return it;
}

// object 1768
float FShadowReceiveCascadeVLSMRT(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float it = 0;
    [branch] if (I.viewz < param.fShadowRange.z)
    {
        float3 sloped_pos = I.wposition - I.viewz * param.fShadowLightDir * param.fShadowDistanceScaledDepthBias;
        float4 near_pos = mul(float4(sloped_pos, 1), param.fShadowProjectNear);
        float4 middle_pos = mul(float4(sloped_pos, 1), param.fShadowProjectMiddle);
        float4 far_pos = mul(float4(sloped_pos, 1), param.fShadowProjectFar);
        float3 t_near = near_pos.xyz / near_pos.w;
        float3 t_middle = middle_pos.xyz / middle_pos.w;
        float3 t_far = far_pos.xyz / far_pos.w;
        float3 p3 = filterCascadeVLSM(context, param, t_near, t_middle, t_far);
        float pmax = lerp(p3.x, p3.y, smoothstep(param.fShadowRange.x * 0.9, param.fShadowRange.x, I.viewz));
        it = lerp(pmax, p3.z, smoothstep(param.fShadowRange.y * 0.9, param.fShadowRange.y, I.viewz));
    }
    return it;
}

// object 1769
float FShadowReceiveSpotVSM(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float3 t_pos = I.t_near.xyz / I.t_near.w;
    float d = distance(param.fShadowLightPos, I.wposition) * param.fShadowLightRangeInverse;
    float it = FShadowFilter(context, param, t_pos.xy, d);
    return it;
}

// object 1770
float FShadowReceiveSpotVSMRT(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float4 pos = mul(float4(I.wposition, 1), param.fShadowProjectNear);
    float3 t_pos = pos.xyz / pos.w;
    float d = distance(param.fShadowLightPos, I.wposition) * param.fShadowLightRangeInverse;
    float it = FShadowFilter(context, param, t_pos.xy, d);
    return it;
}

// object 1771
float FShadowReceivePoint(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float z = distance(I.wposition, param.fShadowLightPos) - param.fShadowDistanceBias;
    float3 dir = I.wposition - param.fShadowLightPos;
    return FShadowFilterPoint(context, param, dir, z * param.fShadowLightRangeInverse);
}

// object 1772
float4 PS_ShadowReceive(SHADOWRECEIVE_OUTPUT I, bool isfrontface : SV_IsFrontFace = true) : SV_TARGET
{
    MATERIAL_OUTPUT MO = (MATERIAL_OUTPUT)0;
    MO.position = I.position;
    MO.wnormal = I.wnormal;
    MO.wposition = 0;
    MO.wtangent = float3(1, 0, 0);
    MO.wbinormal = float3(0, 0, 1);
    MO.uv_primary = I.uv_primary;
    MO.uv_secondary = I.uv_secondary;
    MO.uv_unique = I.uv_unique;
    MO.uv_extend = I.uv_extend;
    MO.vcolor = I.vcolor;
    MO.occlusion = 0;
    MATERIAL_CONTEXT mc = createMaterialContext(MO, isfrontface);
    ShadowReceiveParam param = sShadowReceiveParam;
    ShadowReceiveContext context;
    context.bShadowSelector.xyzw = 0;
    float it;
    if (FShadowIsOutOfRange(param, I.wposition))
    {
        it = 0.0;
    }
    else
    {
        float lface = FShadowLightFace(param, I.wposition, mc.normal);
        if (lface < 0)
        {
            it = FShadowReceiveFaceAttn(param, 0, 0);
        }
        else
        {
            it = FShadowReceiveFaceAttn(param, FShadowReceive(context, param, I), lface);
        }
        it *= FShadowReceiveAttn(param, I.wposition, I.viewz * param.fShadowRange.w);
    }
    return it.xxxx;
}

// object 1773
float4 PS_ShadowReceiveTransparent(SHADOWRECEIVE_OUTPUT I, bool isfrontface : SV_IsFrontFace = true) : SV_TARGET
{
    MATERIAL_OUTPUT MO = (MATERIAL_OUTPUT)0;
    MO.position = I.position;
    MO.wnormal = I.wnormal;
    MO.wposition = 0;
    MO.wtangent = float3(1, 0, 0);
    MO.wbinormal = float3(0, 0, 1);
    MO.uv_primary = I.uv_primary;
    MO.uv_secondary = I.uv_secondary;
    MO.uv_unique = I.uv_unique;
    MO.uv_extend = I.uv_extend;
    MO.vcolor = I.vcolor;
    MO.occlusion = 0;
    MATERIAL_CONTEXT mc = createMaterialContext(MO, isfrontface);
    ShadowReceiveParam param = sShadowReceiveParam;
    ShadowReceiveContext context;
    context.bShadowSelector.xyzw = 0;
    mc = FAlbedo(mc);
    mc.transparency = FTransparency(mc);
    float alpha = FFinalCombinerNoFog(mc).w;
    FAlphaTest(alpha);
    float it;
    if (FShadowIsOutOfRange(param, I.wposition))
    {
        it = 0.0;
    }
    else
    {
        float lface = FShadowLightFace(param, I.wposition, mc.normal);
        if (lface < 0)
        {
            it = FShadowReceiveFaceAttn(param, 0, 0);
        }
        else
        {
            it = FShadowReceiveFaceAttn(param, FShadowReceive(context, param, I), lface);
        }
        it *= FShadowReceiveAttn(param, I.wposition, I.viewz * param.fShadowRange.w);
    }
    return it.xxxx;
}

// object 1774
float getMaterialShadowRT(float3 wpos, float3 wn, float dist)
{
    SHADOWRECEIVE_OUTPUT S = (SHADOWRECEIVE_OUTPUT)0;
    S.wposition = wpos;
    S.wnormal = wn;
    S.viewz = dist;
    ShadowReceiveParam param = sShadowReceiveParam;
    ShadowReceiveContext context;
    context.bShadowSelector.xyzw = 0;
    float it;
    if (FShadowIsOutOfRange(param, wpos))
    {
        it = 0.0;
    }
    else
    {
        float lface = FShadowLightFace(param, wpos, wn);
        if (lface < 0)
        {
            it = FShadowReceiveFaceAttn(param, 0, 0);
        }
        else
        {
            it = FShadowReceiveFaceAttn(param, FShadowReceiveRT(context, param, S), lface);
        }
        it *= FShadowReceiveAttn(param, S.wposition, S.viewz * param.fShadowRange.w);
    }
    return it;
}

// object 1775
MATERIAL_CONTEXT FLightMaskRTSolid0(MATERIAL_CONTEXT mc)
{
    float mask = getMaterialShadowRT(mc.wposition, mc.normal, mc.svposition.w);
    mc.light_mask = float2(max(mask, fLightMask.x), 0);
    return mc;
}

// object 1776
MATERIAL_CONTEXT FLightMaskRTSolid1(MATERIAL_CONTEXT mc)
{
    float mask = getMaterialShadowRT(mc.wposition, mc.normal, mc.svposition.w);
    mc.light_mask = float2(0, max(mask, fLightMask.y));
    return mc;
}

// object 1777
MATERIAL_CONTEXT FLightMaskRTTransparent0(MATERIAL_CONTEXT mc)
{
    float alpha = tAlbedoMap.Sample(SSAlbedoMap, mc.uv_primary).w;
    FAlphaTest(alpha);
    float mask = getMaterialShadowRT(mc.wposition, mc.normal, mc.svposition.w);
    mc.light_mask = float2(max(mask, fLightMask.x), 0);
    return mc;
}

// object 1778
MATERIAL_CONTEXT FLightMaskRTTransparent1(MATERIAL_CONTEXT mc)
{
    float alpha = tAlbedoMap.Sample(SSAlbedoMap, mc.uv_primary).w;
    FAlphaTest(alpha);
    float mask = getMaterialShadowRT(mc.wposition, mc.normal, mc.svposition.w);
    mc.light_mask = float2(0, max(mask, fLightMask.y));
    return mc;
}

// object 1779
SHADOWRECEIVE_DEFERRED_OUTPUT VS_ShadowReceiveDeferredRectangle(float3 position : POSITION)
{
    SHADOWRECEIVE_DEFERRED_OUTPUT O = (SHADOWRECEIVE_DEFERRED_OUTPUT)0;
    O.position = float4(position.xy, 0, 1);
    O.sposition = O.position;
    float4 wpos = mul(O.position, fViewProjI);
    wpos.xyz = wpos.xyz / wpos.w;
    float3 ray = wpos.xyz - fCameraPos;
    float ratio = dot(fCameraDir, ray);
    O.eye_ray = ray / ratio;
    return O;
}

// object 1780
float4 PS_ShadowReceiveDeferredRectangle(float4 position : SV_POSITION, float4 sposition : ScreenPosition, float3 eye_ray : EyeRay) : SV_TARGET
{
    float3 svpos = position.xyz;
    float2 suv = svpos.xy * fScreenInverseSize.xy;
    float depth = tDepthMap.Sample(SSPoint, suv.xy);
    float viewDepth = calcViewDepth(depth);
    float3 wposition = fCameraPos + viewDepth * eye_ray;
    float3 wnormal = 0.0;
    float it = getMaterialShadowRT(wposition, wnormal, viewDepth);
    return it.xxxx;
}

// object 1781
float4 FParaboloidProjection(float3 wposition, float2 uv_unique = float2(0.0, 0.0))
{
    float4 cp = mul(float4(wposition, 1), fView);
    float d = length(cp.xyz);
    float4 vp;
    float uc = max(1e-6, dot(cp.xy, cp.xy));
    vp.xy = cp.xy * d * (d - cp.z) / uc;
    if (cp.z < 0)
    {
        vp.z = 1;
        vp.w = -1e-5;
    }
    else
    {
        vp.z = fParaboloidFactor.x * d + fParaboloidFactor.y;
        vp.w = d;
    }
    return vp;
}

// object 1782
DUAL_PARABOLOID_OUTPUT VS_DualParaboloid(float2 position : Position, float3 view : Direction)
{
    DUAL_PARABOLOID_OUTPUT O;
    O.svposition = float4(position, 0, 1);
    O.view = mul(float4(view, 0), fView);
    return O;
}

// object 1783
float4 PS_DualParaboloid(float4 svposition : SV_Position, float3 view : Direction) : SV_Target
{
    float3 n = normalize(view);
    float4 col;
    if (n.z < 0)
    {
        float l = 0.5 / (1.0 - n.z);
        float2 tex = 0.5 - n.xy * l;
        col = tBackParaboloidMap.SampleLevel(SSLinearMipPoint, tex, fMipLevel);
    }
    else
    {
        float l = 0.5 / (1.0 + n.z);
        float2 tex = 0.5 + n.xy * float2(+l, -l);
        col = tFrontParaboloidMap.SampleLevel(SSLinearMipPoint, tex, fMipLevel);
    }
    return col;
}

// object 1784
float4 FDeferredLightingEncodeParameter(MATERIAL_CONTEXT mc, float4 color)
{
    float4 o;
    o.xy = FDeferredLightingEncodeNormal(mc.normal.xyz);
    o.z = saturate(log(mc.shininess) / 8.0);
    o.w = fLightGroup;
    return o;
}

// object 1785
float4 FDeferredLightingEncodeParameterHalfLambert(MATERIAL_CONTEXT mc, float4 color)
{
    float4 o;
    o.xy = FDeferredLightingEncodeNormal(mc.normal.xyz);
    o.z = saturate(log(mc.shininess) / 8.0);
    o.w = fLightGroup + 128.0 / 255.0;
    return o;
}

// object 1786
float4 FDeferredLightingEncodeParameterOverlap(MATERIAL_CONTEXT mc, float4 color)
{
    float4 o;
    o.xy = FDeferredLightingEncodeNormal(mc.normal.xyz);
    o.z = saturate(log(mc.shininess) / 8.0);
    o.w = color.w;
    return o;
}

// object 1787
DIFERRED_LIGHTING_MRT FDeferredLightingEncodeParameterMRT(MATERIAL_CONTEXT mc, float4 color)
{
    DIFERRED_LIGHTING_MRT o;
    o.color0.xy = FDeferredLightingEncodeNormal(mc.normal.xyz);
    o.color0.z = saturate(log(mc.shininess) / 8.0);
    o.color0.w = fLightGroup;
    o.color1.xy = FDeferredLightingEncodeLinearDepth(mc.svposition.w);
    o.color1.zw = o.color0.xy;
    return o;
}

// object 1788
DIFERRED_LIGHTING_MRT FDeferredLightingEncodeParameterMRTHalfLambert(MATERIAL_CONTEXT mc, float4 color)
{
    DIFERRED_LIGHTING_MRT o;
    o.color0.xy = FDeferredLightingEncodeNormal(mc.normal.xyz);
    o.color0.z = saturate(log(mc.shininess) / 8.0);
    o.color0.w = fLightGroup + 128.0 / 255.0;
    o.color1.xy = FDeferredLightingEncodeLinearDepth(mc.svposition.w);
    o.color1.zw = o.color0.xy;
    return o;
}

// object 1789
DEFERRED_LIGHTING_GEOMETRY_PARAMETER FDeferredLightingDecodeParameter(float4 encoded)
{
    DEFERRED_LIGHTING_GEOMETRY_PARAMETER o;
    o.normal.xyz = FDeferredLightingDecodeNormal(encoded.xy);
    o.specularPower = exp(encoded.z * 8.0);
    o.lightGroup = encoded.w;
    o.HalfLambert = 0.0;
    return o;
}

// object 1790
DEFERRED_LIGHTING_GEOMETRY_PARAMETER FDeferredLightingDecodeParameterHalfLambert(float4 encoded)
{
    DEFERRED_LIGHTING_GEOMETRY_PARAMETER o;
    o.normal.xyz = FDeferredLightingDecodeNormal(encoded.xy);
    o.specularPower = exp(encoded.z * 8.0);
    o.lightGroup = encoded.w;
    o.HalfLambert = encoded.w < 0.5 ? 0.0 : 1.0;
    return o;
}

// object 1791
LIGHT_PARAM FDeferredLightingGetLightParam()
{
    return sLightParam0;
}

// object 1792
LIGHT_PARAM FDeferredLightingGetLightParamFadeOut()
{
    LIGHT_PARAM param = sLightParam0;
    param.fLightColor *= fLightVolumeAttenuation;
    return param;
}

// object 1793
void FBRDFDeferredLighting(inout float3 diffuse, inout float3 specular, float3 normal, float3 tangent, float3 binormal, float3 eye_dir, float specularPow, float hlambert, LIGHT_OUTPUT light_param)
{
    float d = dot(normal, light_param.direction);
    diffuse += light_param.diffuse * lerp(max(0, d), pow(d * 0.5 + 0.5, 2.7), hlambert * fHalfLambertBlendCoeff);
    float3 h = normalize(light_param.direction - eye_dir);
    specular += light_param.specular * pow(max(dot(normal, h), 1e-5), specularPow);
}

// object 1794
void FDynamicLightingDeferredLighting(out float3 diffuse, out float3 specular, float3 wpos, float3 normal, float3 tangent, float3 binormal, float3 eye_dir, float2 mask, float specularpow, float hlambert)
{
    diffuse = 0.0;
    specular = 0.0;
    LIGHT_PARAM param = FDeferredLightingGetLightParam();
    LIGHT_OUTPUT O = FDynamicLight0(param, wpos, mask);
    if (O.diffuse_enable || O.specular_enable)
    {
        float4 texcoord = mul(float4(wpos, 1), param.fLightProjMat);
        float3 spot_proj_col = tSpotLightTexture0.SampleLevel(SSWrapLinear, texcoord.xy / texcoord.w, 0.0).xyz;
        float3 dir = mul(float4(wpos - param.fLightPos, 1), param.fLightProjMat);
        float3 point_proj_col = tPointLightTexture0.SampleLevel(SSLinear, dir, 0.0).xyz;
        float3 pcol = spot_proj_col * point_proj_col;
        O.diffuse *= pcol;
        O.specular *= pcol;
        FBRDFDeferredLighting(diffuse, specular, normal, tangent, binormal, eye_dir, specularpow, hlambert, O);
    }
}

// object 1795
float2 FDeferredLightingLightVolumeLightMask(float4 position, float3 wpos, float3 wn, float viewz)
{
    return float2(0, 0);
}

// object 1796
float2 FDeferredLightingLightVolumeLightMaskSolid0(float4 position, float3 wpos, float3 wn, float viewz)
{
    float mask = tLightMaskMap.Sample(SSPoint, position.xy * fScreenInverseSize).z;
    return float2(mask, 0);
}

// object 1797
float2 FDeferredLightingLightVolumeLightMaskSolid1(float4 position, float3 wpos, float3 wn, float viewz)
{
    float mask = tLightMaskMap.Sample(SSPoint, position.xy * fScreenInverseSize).w;
    return float2(0, mask);
}

// object 1798
float2 FDeferredLightingLightVolumeLightMaskSolid01(float4 position, float3 wpos, float3 wn, float viewz)
{
    float2 mask = tLightMaskMap.Sample(SSPoint, position.xy * fScreenInverseSize).zw;
    return mask;
}

// object 1799
float2 FDeferredLightingLightVolumeLightMaskTransparentFullSize(float4 position, float3 wpos, float3 wn, float viewz)
{
    float2 mask = tLightMaskMap.Sample(SSPoint, position.xy * fScreenInverseSize).xy;
    return mask;
}

// object 1800
float2 FDeferredLightingLightVolumeLightMaskTransparentQuarterSize(float4 position, float3 wpos, float3 wn, float viewz)
{
    float2 offset[4];
    offset[0] = float2(-0.25, -0.25);
    offset[1] = float2(-0.25, 0.25);
    offset[2] = float2(0.25, -0.25);
    offset[3] = float2(0.25, 0.25);
    float2 mask = 0;
    [unroll] for (int i = 0; i < 4; ++i)
    {
        float2 m = tLightMaskMap.Sample(SSPoint, (position.xy + offset[i]) * fScreenInverseSize).xy;
        mask = max(m, mask);
    }
    return mask;
}

// object 1801
float2 FDeferredLightingLightVolumeLightMaskTransparent0(float4 position, float3 wpos, float3 wn, float viewz)
{
    float2 mask = FDeferredLightingLightVolumeLightMaskTransparentFullSize(position, wpos, wn, viewz);
    return float2(mask.x, 0);
}

// object 1802
float2 FDeferredLightingLightVolumeLightMaskTransparent1(float4 position, float3 wpos, float3 wn, float viewz)
{
    float2 mask = FDeferredLightingLightVolumeLightMaskTransparentFullSize(position, wpos, wn, viewz);
    return float2(0, mask.y);
}

// object 1803
float2 FDeferredLightingLightVolumeLightMaskTransparent01(float4 position, float3 wpos, float3 wn, float viewz)
{
    float2 mask = FDeferredLightingLightVolumeLightMaskTransparentFullSize(position, wpos, wn, viewz);
    return mask;
}

// object 1804
float2 FDeferredLightingLightVolumeLightMaskRTSolid0(float4 position, float3 wpos, float3 wn, float viewz)
{
    float it = getMaterialShadowRT(wpos, wn, viewz);
    return float2(it, 0);
}

// object 1805
float2 FDeferredLightingLightVolumeLightMaskRTSolid1(float4 position, float3 wpos, float3 wn, float viewz)
{
    float it = getMaterialShadowRT(wpos, wn, viewz);
    return float2(0, it);
}

// object 1806
float FDeferredLightingCompareEqualLightGroup(float lightGroup0, float lightGroup1, float hLambert)
{
    float2 g;
    g.x = lightGroup1 - 128.0 / 255.0 * hLambert;
    g.x = lightGroup1;
    g.y = lightGroup0;
    g.xy = g.xy * (255.0 / 256.0);
    g.xy += 0.5 / 256.0;
    float cmp = saturate(tComparisonTexture.Sample(SSBorderPoint, g.xy).y + fLightGroupDisable);
    return cmp;
}

// object 1807
float FDeferredLightingCompareEqualLightGroupDisable(float lightGroup0, float lightGroup1, float hLambert)
{
    return 1.0;
}

// object 1808
float FReconstructViewDepthFromDepth(float2 suv)
{
    float depth = tDepthMap.Sample(SSPoint, suv.xy);
    float viewDepth = calcViewDepth(depth);
    return viewDepth;
}

// object 1809
float FReconstructViewDepthFromLinearDepth(float2 suv)
{
    float2 enc = tDSFBuffer.Sample(SSPoint, suv.xy).xy;
    float viewDepth = FDeferredLightingDecodeLinearDepth(enc.xy);
    return viewDepth;
}

// object 1810
float3 FReconstructWorldPosition(out float viewDepth, float4 sposition, float2 suv, float3 eye_ray)
{
    viewDepth = FReconstructViewDepthFromDepth(suv);
    float3 wpos = fCameraPos + viewDepth * eye_ray;
    return wpos;
}

// object 1811
float3 FReconstructWorldPositionDualPalaboloid(out float viewDepth, float4 sposition, float2 suv, float3 eye_ray)
{
    float depth = tDepthMap.Sample(SSPoint, suv.xy);
    float2 s = float2(2.0, -2.0) * (suv.xy - 0.5);
    float t = dot(s.xy, s.xy);
    float3 n;
    n.z = (1 - t) / (1 + t);
    n.xy = s * (1.0 + n.z);
    float d = -fParaboloidFactor.y / (fParaboloidFactor.x - depth);
    viewDepth = d;
    float3 v = mul(float4(n, 0.0), fViewI);
    return fCameraPos + d * v;
}

// object 1812
void FDepthBoundsTest(float2 suv)
{
}

// object 1813
void FDepthBoundsTestEnable(float2 suv)
{
    float viewDepth = FReconstructViewDepthFromDepth(suv);
    clip(float2(viewDepth - fLightVolumeDepthBound.x, fLightVolumeDepthBound.y - viewDepth));
}

// object 1814
MATERIAL_CONTEXT FBumpMapFromGBuffer(MATERIAL_CONTEXT mc) : Bump
{
    float2 suv = mc.svposition.xy * fScreenInverseSize.xy;
    float4 gbuffer = tGBuffer.Sample(SSBorderPoint, suv.xy);
    mc.shininess = gbuffer.z;
    mc.normal = FDeferredLightingDecodeNormalSpheremapLUT(gbuffer.xy);
    mc.reflect_dir = reflect(mc.eye_dir, mc.normal);
    return mc;
}

// object 1815
void FDeferredLightingGetLightingParameter(out DEFERRED_LIGHTING_GEOMETRY_PARAMETER param, out float2 suv, float4 position, float4 sposition)
{
    float3 svpos = position.xyz;
    suv = svpos.xy * fScreenInverseSize.xy;
    float4 encodedParam = tGBuffer.Sample(SSBorderPoint, suv.xy).xyzw;
    param = FDeferredLightingDecodeParameter(encodedParam);
}

// object 1816
void FDeferredLightingGetLightingResult(out float3 diffuse, out float3 specular, float4 position, float4 sposition, DEFERRED_LIGHTING_GEOMETRY_PARAMETER param, float2 suv, float3 eye_ray)
{
    float ratio = dot(fCameraDir, eye_ray);
    eye_ray = eye_ray / ratio;
    float vz;
    float3 wposition = FReconstructWorldPosition(vz, sposition, suv, eye_ray);
    float3 eye_dir = normalize(eye_ray);
    float2 light_mask = FDeferredLightingLightVolumeLightMask(position, wposition, param.normal, vz);
    FDynamicLightingDeferredLighting(diffuse, specular, wposition, param.normal, float3(0, 0, 0), float3(0, 0, 0), eye_dir, light_mask, param.specularPower, param.HalfLambert);
}

// object 1817
DEFERRED_LIGHTING_LIGHT_VOLUME_VS_OUTPUT VS_DeferredLighting_LightVolume(float3 position : POSITION)
{
    DEFERRED_LIGHTING_LIGHT_VOLUME_VS_OUTPUT O = (DEFERRED_LIGHTING_LIGHT_VOLUME_VS_OUTPUT)0;
    float3 wpos = mul(fWorld, float4(position, 1));
    O.position = FViewProj(wpos);
    O.sposition = O.position;
    float3 ray = wpos - fCameraPos;
    O.eye_ray = ray;
    return O;
}

// object 1818
DEFERRED_LIGHTING_LIGHT_VOLUME_VS_OUTPUT VS_DeferredLighting_LightVolumeRectangle(float3 position : POSITION)
{
    DEFERRED_LIGHTING_LIGHT_VOLUME_VS_OUTPUT O = (DEFERRED_LIGHTING_LIGHT_VOLUME_VS_OUTPUT)0;
    O.position = float4(position.xy, 0, 1);
    O.sposition = O.position;
    float4 wpos = mul(O.position, fViewProjI);
    wpos.xyz = wpos.xyz / wpos.w;
    float3 ray = wpos.xyz - fCameraPos;
    O.eye_ray = ray;
    return O;
}

// object 1819
float4 PS_DeferredLighting_LightVolume_NoLighting(float4 position : SV_POSITION) : SV_TARGET
{
    return float4(0.0, 0.0, 0.0, 0.0);
}

// object 1820
DEFERRED_LIGHTING_LIGHT_VOLUME_MRT_PS_OUTPUT PS_DeferredLighting_LightVolume_NoLighting_MRT(float4 position : SV_POSITION)
{
    DEFERRED_LIGHTING_LIGHT_VOLUME_MRT_PS_OUTPUT o;
    o.color0 = 0.0;
    o.color1 = 0.0;
    return o;
}

// object 1821
float4 PS_DeferredLighting_LightVolume_NoLighting_LightGroup(float4 position : SV_POSITION, float4 sposition : ScreenPosition) : SV_TARGET
{
    DEFERRED_LIGHTING_GEOMETRY_PARAMETER p;
    float2 suv;
    FDeferredLightingGetLightingParameter(p, suv, position, sposition);
    float4 color = FDeferredLightingCompareEqualLightGroup(fLightGroup, p.lightGroup, p.HalfLambert);
    FAlphaTest(color.w);
    return color;
}

// object 1822
DEFERRED_LIGHTING_LIGHT_VOLUME_MRT_PS_OUTPUT PS_DeferredLighting_LightVolume_NoLighting_LightGroup_MRT(float4 position : SV_POSITION, float4 sposition : ScreenPosition)
{
    DEFERRED_LIGHTING_GEOMETRY_PARAMETER p;
    float2 suv;
    FDeferredLightingGetLightingParameter(p, suv, position, sposition);
    float4 color = FDeferredLightingCompareEqualLightGroup(fLightGroup, p.lightGroup, p.HalfLambert);
    FAlphaTest(color.w);
    DEFERRED_LIGHTING_LIGHT_VOLUME_MRT_PS_OUTPUT o;
    o.color0 = 0.0;
    o.color1 = 0.0;
    return o;
}

// object 1823
float4 PS_DeferredLighting_LightVolume(float4 position : SV_POSITION, float4 sposition : ScreenPosition, float3 eye_ray : EyeRay) : SV_TARGET
{
    DEFERRED_LIGHTING_GEOMETRY_PARAMETER p;
    float2 suv;
    FDeferredLightingGetLightingParameter(p, suv, position, sposition);
    FDepthBoundsTest(suv);
    float4 color;
    if (FDeferredLightingCompareEqualLightGroup(fLightGroup, p.lightGroup, p.HalfLambert) <= 0.5)
    {
        color = 0.0;
        discard;
        return color;
    }
    else
    {
        float3 diffuse;
        float3 specular;
        FDeferredLightingGetLightingResult(diffuse, specular, position, sposition, p, suv, eye_ray);
        float specularLuminance = dot(specular, float3(0.298912, 0.58661, 0.114478));
        color = float4(diffuse.xyz, specularLuminance.x);
        color = FDeferredLightingEncodeOutput(color);
        return color;
    }
}

// object 1824
DEFERRED_LIGHTING_LIGHT_VOLUME_MRT_PS_OUTPUT PS_DeferredLighting_LightVolume_MRT(float4 position : SV_POSITION, float4 sposition : ScreenPosition, float3 eye_ray : EyeRay)
{
    DEFERRED_LIGHTING_GEOMETRY_PARAMETER p;
    float2 suv;
    FDeferredLightingGetLightingParameter(p, suv, position, sposition);
    FDepthBoundsTest(suv);
    DEFERRED_LIGHTING_LIGHT_VOLUME_MRT_PS_OUTPUT o;
    if (FDeferredLightingCompareEqualLightGroup(fLightGroup, p.lightGroup, p.HalfLambert) <= 0.5)
    {
        o.color0 = 0.0;
        o.color1 = 0.0;
        discard;
        return o;
    }
    else
    {
        float3 diffuse;
        float3 specular;
        FDeferredLightingGetLightingResult(diffuse, specular, position, sposition, p, suv, eye_ray);
        o.color0 = FDeferredLightingEncodeOutput(diffuse.xyzz);
        o.color1 = FDeferredLightingEncodeOutput(specular.xyzz);
        return o;
    }
}

// object 1825
float4 FDeferredLightingEncodeOutputLog(float4 Output)
{
    return exp2(-Output * fDeferredLightingLogRangeCoeffEnc);
}

// object 1826
MATERIAL_CONTEXT FAmbientMask(MATERIAL_CONTEXT mc)
{
    return mc;
}

// object 1827
MATERIAL_CONTEXT FAmbientMaskEnable(MATERIAL_CONTEXT mc)
{
    float4 amb = tAmbientMaskMap.Sample(SSPoint, mc.uv_screen) * fAmbientMask;
    float a = max(max(amb.x, amb.y), max(amb.z, amb.w));
    mc.occlusion *= 1.0 - a;
    return mc;
}

// object 1828
RSM_OUTPUT FEncodeRSMParameter(MATERIAL_CONTEXT mc, float4 color)
{
    RSM_OUTPUT o;
    const float2 bitShift = float2(1.0, 255.0);
    const float2 bitMask = float2(1.0 / 255.0, 0.0);
    float2 depth = frac(bitShift * mc.svposition.z);
    depth.xy -= depth.yy * bitMask;
    o.color0.xyz = saturate(0.5 * mc.normal.xyz + 0.5);
    o.color0.w = depth.x;
    o.color1.xyz = mc.albedo.xyz * saturate(dot(mc.normal.xyz, fShadowLightDir.xyz));
    o.color1.w = depth.y;
    return o;
}

// object 1829
RSM_PARAM FDecodeRSMParameter(float2 uv)
{
    RSM_PARAM o;
    float4 v0 = tReflectiveShadowMap0.SampleLevel(SSClampPoint, uv, 0);
    float4 v1 = tReflectiveShadowMap1.SampleLevel(SSClampPoint, uv, 0);
    o.normal.xyz = normalize(2.0 * v0.xyz - 1.0);
    o.flux.xyz = v1.xyz;
    float viewDepth = dot(float2(v0.w, v1.w), float2(1.0, 1.0 / 255.0));
    float4 wpos = mul(float4(uv, viewDepth, 1.0), fRSMToWorld);
    o.wpos = wpos.xyz / wpos.w;
    return o;
}

// object 1830
float3 FRSMComputeIndirectLighting(float2 uv, float3 wpos, float3 normal)
{
    RSM_PARAM rsmp = FDecodeRSMParameter(uv);
    float3 v = wpos - rsmp.wpos;
    float len = length(v) + fRSMDistanceBias;
    float invLength = 1.0 / len;
    v = v * invLength;
    float c0 = max(0.0, dot(rsmp.normal, v));
    float c1 = max(0.0, dot(normal, -v));
    float distAttn = saturate(invLength * invLength);
    distAttn *= c0 * c1;
    return rsmp.flux * distAttn * fRSMLightingIntensity;
}

// object 1831
float3 FRSMGatherIndirectLighting(float2 tc, float3 wposition, float3 normal)
{
    const float size = 5.0;
    const float step = 2.0;
    float3 diffuse = float3(0.0, 0.0, 0.0);
    float2 uv;
    uv.y = tc.y + fRSMSize.w * -size;
    for (float _row = -size; _row < size + 1.0; _row += step)
    {
        uv.x = tc.x + fRSMSize.z * -size;
        for (float col = -size; col < size + 1.0; col += step)
        {
            diffuse += FRSMComputeIndirectLighting(uv, wposition, normal);
            uv.x += fRSMSize.z * step;
        }
        uv.y += fRSMSize.w * step;
    }
    return diffuse;
}

// object 1832
float3 FRSMGatherIndirectLightingLargeSize(float2 tc, float3 wposition, float3 normal)
{
    const float size = 10.0;
    const float step = 4.0;
    float3 diffuse = float3(0.0, 0.0, 0.0);
    float2 uv;
    uv.y = tc.y + fRSMSize.w * -size;
    for (float _row = -size; _row < size + 1.0; _row += step)
    {
        uv.x = tc.x + fRSMSize.z * -size;
        for (float col = -size; col < size + 1.0; col += step)
        {
            diffuse += FRSMComputeIndirectLighting(uv, wposition, normal);
            uv.x += fRSMSize.z * step;
        }
        uv.y += fRSMSize.w * step;
    }
    return diffuse;
}

// object 1833
float3 FRSMGatherIndirectLightingHighQuality(float2 tc, float3 wposition, float3 normal)
{
    const float size = 5.0;
    const float step = 1.0;
    float3 diffuse = float3(0.0, 0.0, 0.0);
    float2 uv;
    uv.y = tc.y + fRSMSize.w * -size;
    for (float _row = -size; _row < size + 1.0; _row += step)
    {
        uv.x = tc.x + fRSMSize.z * -size;
        for (float col = -size; col < size + 1.0; col += step)
        {
            diffuse += FRSMComputeIndirectLighting(uv, wposition, normal);
            uv.x += fRSMSize.z * step;
        }
        uv.y += fRSMSize.w * step;
    }
    return diffuse;
}

// object 1834
float3 FRSMGatherIndirectLightingVariable(float2 tc, float3 wposition, float3 normal)
{
    const float size = fRSMGatherSize;
    const float step = fRSMGatherStep;
    float3 diffuse = float3(0.0, 0.0, 0.0);
    float2 uv;
    uv.y = tc.y + fRSMSize.w * -size;
    [loop] for (float _row = -size; _row < size + 1.0; _row += step)
    {
        uv.x = tc.x + fRSMSize.z * -size;
        [loop] for (float col = -size; col < size + 1.0; col += step)
        {
            diffuse += FRSMComputeIndirectLighting(uv, wposition, normal);
            uv.x += fRSMSize.z * step;
        }
        uv.y += fRSMSize.w * step;
    }
    return diffuse;
}

// object 1835
void FRSMGetIndirectLighting(out float3 diffuse, float3 normal, float vz, float2 suv, float3 eye_ray)
{
    if (fRSMViewRange <= vz)
    {
        diffuse = float3(0.0, 0.0, 0.0);
    }
    else
    {
        float ratio = dot(fCameraDir, eye_ray);
        eye_ray = eye_ray / ratio;
        float3 wposition = fCameraPos + vz * eye_ray;
        float4 lpos = mul(float4(wposition, 1.0), fWorldToRSM);
        float2 tc = lpos.xy / lpos.w;
        diffuse = FRSMGatherIndirectLighting(tc, wposition, normal);
        float viewAttn = saturate(1.0 - smoothstep(0.5 * fRSMViewRange, fRSMViewRange, vz));
        diffuse *= fRSMLightColor * viewAttn;
    }
}

// object 1836
float4 PS_DeferredLighting_IndirectLighting(float4 position : SV_POSITION, float4 sposition : ScreenPosition, float3 eye_ray : EyeRay) : SV_TARGET
{
    float3 svpos = position.xyz;
    float2 suv = svpos.xy * fScreenInverseSize.xy;
    float4 encoded = tGBuffer.Sample(SSClampPoint, suv.xy).xyzw;
    float3 normal = encoded.xyz;
    float viewDepth = fRSMViewRange * encoded.w;
    float3 diffuse;
    FRSMGetIndirectLighting(diffuse, normal, viewDepth, suv, eye_ray);
    return float4(diffuse, 0.0);
}

// object 1837
float4 PS_DeferredLighting_GBufferReduction(float4 position : SV_POSITION, float4 sposition : ScreenPosition) : SV_TARGET
{
    float2 suv = (position.xy + 0.5125) * fScreenInverseSize.xy;
    float depth = tDepthMap.Sample(SSClampPoint, suv.xy).x;
    float viewDepth = calcViewDepth(depth);
    float2 encoded = tGBuffer.Sample(SSClampPoint, suv.xy).xy;
    float3 normal = FDeferredLightingDecodeNormal(encoded.xy);
    viewDepth = viewDepth >= fRSMViewRange * 2.0 ? fRSMViewRange * 2.0 : viewDepth;
    viewDepth /= fRSMViewRange;
    return float4(normal.xyz, viewDepth);
}

// object 1838
float4 PS_DeferredLighting_BilateralBlurH_Size8(float4 position : SV_POSITION, float4 sposition : ScreenPosition) : SV_TARGET
{
    float3 svpos = position.xyz;
    float2 suv = svpos.xy * fScreenInverseSize.xy;
    float4 encoded = tGBuffer.Sample(SSClampPoint, suv.xy).xyzw;
    float3 normal = encoded.xyz;
    float viewDepth = fRSMViewRange * encoded.w;
    float depthCoeff = fRSMBlurFactorDepth;
    float normalCoeff = fRSMBlurFactorNormal;
    float size = 8.0;
    float size2 = floor(size / 2.0);
    float2 uv = suv.xy + float2(-size2 * fScreenInverseSize.x, 0.0);
    float3 samp = float3(0.0, 0.0, 0.0);
    float weightTotal = 1e-5;
    {
        float4 e0 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l0 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e1 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l1 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e2 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l2 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e3 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l3 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 n = float4(saturate(dot(normal, e0.xyz)), saturate(dot(normal, e1.xyz)), saturate(dot(normal, e2.xyz)), saturate(dot(normal, e3.xyz)));
        float4 d = fRSMViewRange * float4(e0.w, e1.w, e2.w, e3.w);
        float4 depthDiff = abs(d - viewDepth);
        float4 depthWeight = saturate(1.0 / ((1e-5 + depthDiff) * depthCoeff));
        float4 normalWeight = pow(n, normalCoeff);
        float4 weight = depthWeight * normalWeight;
        samp = weight.x * l0 + samp;
        samp = weight.y * l1 + samp;
        samp = weight.z * l2 + samp;
        samp = weight.w * l3 + samp;
        weightTotal += dot(weight.xyzw, float4(1.0, 1.0, 1.0, 1.0));
    }
    {
        float4 e0 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l0 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e1 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l1 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e2 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l2 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e3 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l3 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        float4 n = float4(saturate(dot(normal, e0.xyz)), saturate(dot(normal, e1.xyz)), saturate(dot(normal, e2.xyz)), saturate(dot(normal, e3.xyz)));
        float4 d = fRSMViewRange * float4(e0.w, e1.w, e2.w, e3.w);
        float4 depthDiff = abs(d - viewDepth);
        float4 depthWeight = saturate(1.0 / ((1e-5 + depthDiff) * depthCoeff));
        float4 normalWeight = pow(n, normalCoeff);
        float4 weight = depthWeight * normalWeight;
        samp = weight.x * l0 + samp;
        samp = weight.y * l1 + samp;
        samp = weight.z * l2 + samp;
        samp = weight.w * l3 + samp;
        weightTotal += dot(weight.xyzw, float4(1.0, 1.0, 1.0, 1.0));
    }
    samp /= weightTotal;
    return float4(samp.xyz, 0.0);
}

// object 1839
float4 PS_DeferredLighting_BilateralBlurH_Size12(float4 position : SV_POSITION, float4 sposition : ScreenPosition) : SV_TARGET
{
    float3 svpos = position.xyz;
    float2 suv = svpos.xy * fScreenInverseSize.xy;
    float4 encoded = tGBuffer.Sample(SSClampPoint, suv.xy).xyzw;
    float3 normal = encoded.xyz;
    float viewDepth = fRSMViewRange * encoded.w;
    float depthCoeff = fRSMBlurFactorDepth;
    float normalCoeff = fRSMBlurFactorNormal;
    float size = 12.0;
    float size2 = floor(size / 2.0);
    float2 uv = suv.xy + float2(-size2 * fScreenInverseSize.x, 0.0);
    float3 samp = float3(0.0, 0.0, 0.0);
    float weightTotal = 1e-5;
    {
        float4 e0 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l0 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e1 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l1 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e2 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l2 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e3 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l3 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 n = float4(saturate(dot(normal, e0.xyz)), saturate(dot(normal, e1.xyz)), saturate(dot(normal, e2.xyz)), saturate(dot(normal, e3.xyz)));
        float4 d = fRSMViewRange * float4(e0.w, e1.w, e2.w, e3.w);
        float4 depthDiff = abs(d - viewDepth);
        float4 depthWeight = saturate(1.0 / ((1e-5 + depthDiff) * depthCoeff));
        float4 normalWeight = pow(n, normalCoeff);
        float4 weight = depthWeight * normalWeight;
        samp = weight.x * l0 + samp;
        samp = weight.y * l1 + samp;
        samp = weight.z * l2 + samp;
        samp = weight.w * l3 + samp;
        weightTotal += dot(weight.xyzw, float4(1.0, 1.0, 1.0, 1.0));
    }
    {
        float4 e0 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l0 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e1 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l1 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e2 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l2 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e3 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l3 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 n = float4(saturate(dot(normal, e0.xyz)), saturate(dot(normal, e1.xyz)), saturate(dot(normal, e2.xyz)), saturate(dot(normal, e3.xyz)));
        float4 d = fRSMViewRange * float4(e0.w, e1.w, e2.w, e3.w);
        float4 depthDiff = abs(d - viewDepth);
        float4 depthWeight = saturate(1.0 / ((1e-5 + depthDiff) * depthCoeff));
        float4 normalWeight = pow(n, normalCoeff);
        float4 weight = depthWeight * normalWeight;
        samp = weight.x * l0 + samp;
        samp = weight.y * l1 + samp;
        samp = weight.z * l2 + samp;
        samp = weight.w * l3 + samp;
        weightTotal += dot(weight.xyzw, float4(1.0, 1.0, 1.0, 1.0));
    }
    {
        float4 e0 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l0 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e1 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l1 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e2 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l2 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e3 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l3 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        float4 n = float4(saturate(dot(normal, e0.xyz)), saturate(dot(normal, e1.xyz)), saturate(dot(normal, e2.xyz)), saturate(dot(normal, e3.xyz)));
        float4 d = fRSMViewRange * float4(e0.w, e1.w, e2.w, e3.w);
        float4 depthDiff = abs(d - viewDepth);
        float4 depthWeight = saturate(1.0 / ((1e-5 + depthDiff) * depthCoeff));
        float4 normalWeight = pow(n, normalCoeff);
        float4 weight = depthWeight * normalWeight;
        samp = weight.x * l0 + samp;
        samp = weight.y * l1 + samp;
        samp = weight.z * l2 + samp;
        samp = weight.w * l3 + samp;
        weightTotal += dot(weight.xyzw, float4(1.0, 1.0, 1.0, 1.0));
    }
    samp /= weightTotal;
    return float4(samp.xyz, 0.0);
}

// object 1840
float4 PS_DeferredLighting_BilateralBlurH_Size16(float4 position : SV_POSITION, float4 sposition : ScreenPosition) : SV_TARGET
{
    float3 svpos = position.xyz;
    float2 suv = svpos.xy * fScreenInverseSize.xy;
    float4 encoded = tGBuffer.Sample(SSClampPoint, suv.xy).xyzw;
    float3 normal = encoded.xyz;
    float viewDepth = fRSMViewRange * encoded.w;
    float depthCoeff = fRSMBlurFactorDepth;
    float normalCoeff = fRSMBlurFactorNormal;
    float size = 16.0;
    float size2 = floor(size / 2.0);
    float2 uv = suv.xy + float2(-size2 * fScreenInverseSize.x, 0.0);
    float3 samp = float3(0.0, 0.0, 0.0);
    float weightTotal = 1e-5;
    {
        float4 e0 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l0 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e1 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l1 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e2 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l2 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e3 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l3 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 n = float4(saturate(dot(normal, e0.xyz)), saturate(dot(normal, e1.xyz)), saturate(dot(normal, e2.xyz)), saturate(dot(normal, e3.xyz)));
        float4 d = fRSMViewRange * float4(e0.w, e1.w, e2.w, e3.w);
        float4 depthDiff = abs(d - viewDepth);
        float4 depthWeight = saturate(1.0 / ((1e-5 + depthDiff) * depthCoeff));
        float4 normalWeight = pow(n, normalCoeff);
        float4 weight = depthWeight * normalWeight;
        samp = weight.x * l0 + samp;
        samp = weight.y * l1 + samp;
        samp = weight.z * l2 + samp;
        samp = weight.w * l3 + samp;
        weightTotal += dot(weight.xyzw, float4(1.0, 1.0, 1.0, 1.0));
    }
    {
        float4 e0 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l0 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e1 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l1 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e2 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l2 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e3 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l3 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 n = float4(saturate(dot(normal, e0.xyz)), saturate(dot(normal, e1.xyz)), saturate(dot(normal, e2.xyz)), saturate(dot(normal, e3.xyz)));
        float4 d = fRSMViewRange * float4(e0.w, e1.w, e2.w, e3.w);
        float4 depthDiff = abs(d - viewDepth);
        float4 depthWeight = saturate(1.0 / ((1e-5 + depthDiff) * depthCoeff));
        float4 normalWeight = pow(n, normalCoeff);
        float4 weight = depthWeight * normalWeight;
        samp = weight.x * l0 + samp;
        samp = weight.y * l1 + samp;
        samp = weight.z * l2 + samp;
        samp = weight.w * l3 + samp;
        weightTotal += dot(weight.xyzw, float4(1.0, 1.0, 1.0, 1.0));
    }
    {
        float4 e0 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l0 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e1 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l1 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e2 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l2 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e3 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l3 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 n = float4(saturate(dot(normal, e0.xyz)), saturate(dot(normal, e1.xyz)), saturate(dot(normal, e2.xyz)), saturate(dot(normal, e3.xyz)));
        float4 d = fRSMViewRange * float4(e0.w, e1.w, e2.w, e3.w);
        float4 depthDiff = abs(d - viewDepth);
        float4 depthWeight = saturate(1.0 / ((1e-5 + depthDiff) * depthCoeff));
        float4 normalWeight = pow(n, normalCoeff);
        float4 weight = depthWeight * normalWeight;
        samp = weight.x * l0 + samp;
        samp = weight.y * l1 + samp;
        samp = weight.z * l2 + samp;
        samp = weight.w * l3 + samp;
        weightTotal += dot(weight.xyzw, float4(1.0, 1.0, 1.0, 1.0));
    }
    {
        float4 e0 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l0 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e1 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l1 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e2 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l2 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.x += fScreenInverseSize.x;
        float4 e3 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l3 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        float4 n = float4(saturate(dot(normal, e0.xyz)), saturate(dot(normal, e1.xyz)), saturate(dot(normal, e2.xyz)), saturate(dot(normal, e3.xyz)));
        float4 d = fRSMViewRange * float4(e0.w, e1.w, e2.w, e3.w);
        float4 depthDiff = abs(d - viewDepth);
        float4 depthWeight = saturate(1.0 / ((1e-5 + depthDiff) * depthCoeff));
        float4 normalWeight = pow(n, normalCoeff);
        float4 weight = depthWeight * normalWeight;
        samp = weight.x * l0 + samp;
        samp = weight.y * l1 + samp;
        samp = weight.z * l2 + samp;
        samp = weight.w * l3 + samp;
        weightTotal += dot(weight.xyzw, float4(1.0, 1.0, 1.0, 1.0));
    }
    samp /= weightTotal;
    return float4(samp.xyz, 0.0);
}

// object 1841
float4 PS_DeferredLighting_BilateralBlurV_Size8(float4 position : SV_POSITION, float4 sposition : ScreenPosition) : SV_TARGET
{
    float3 svpos = position.xyz;
    float2 suv = svpos.xy * fScreenInverseSize.xy;
    float4 encoded = tGBuffer.Sample(SSClampPoint, suv.xy).xyzw;
    float3 normal = encoded.xyz;
    float viewDepth = fRSMViewRange * encoded.w;
    float depthCoeff = fRSMBlurFactorDepth;
    float normalCoeff = fRSMBlurFactorNormal;
    float size = 8.0;
    float size2 = floor(size / 2.0);
    float2 uv = suv.xy + float2(0.0, -size2 * fScreenInverseSize.y);
    float3 samp = float3(0.0, 0.0, 0.0);
    float weightTotal = 1e-5;
    {
        float4 e0 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l0 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e1 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l1 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e2 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l2 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e3 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l3 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 n = float4(saturate(dot(normal, e0.xyz)), saturate(dot(normal, e1.xyz)), saturate(dot(normal, e2.xyz)), saturate(dot(normal, e3.xyz)));
        float4 d = fRSMViewRange * float4(e0.w, e1.w, e2.w, e3.w);
        float4 depthDiff = abs(d - viewDepth);
        float4 depthWeight = saturate(1.0 / ((1e-5 + depthDiff) * depthCoeff));
        float4 normalWeight = pow(n, normalCoeff);
        float4 weight = depthWeight * normalWeight;
        samp = weight.x * l0 + samp;
        samp = weight.y * l1 + samp;
        samp = weight.z * l2 + samp;
        samp = weight.w * l3 + samp;
        weightTotal += dot(weight.xyzw, float4(1.0, 1.0, 1.0, 1.0));
    }
    {
        float4 e0 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l0 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e1 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l1 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e2 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l2 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e3 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l3 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        float4 n = float4(saturate(dot(normal, e0.xyz)), saturate(dot(normal, e1.xyz)), saturate(dot(normal, e2.xyz)), saturate(dot(normal, e3.xyz)));
        float4 d = fRSMViewRange * float4(e0.w, e1.w, e2.w, e3.w);
        float4 depthDiff = abs(d - viewDepth);
        float4 depthWeight = saturate(1.0 / ((1e-5 + depthDiff) * depthCoeff));
        float4 normalWeight = pow(n, normalCoeff);
        float4 weight = depthWeight * normalWeight;
        samp = weight.x * l0 + samp;
        samp = weight.y * l1 + samp;
        samp = weight.z * l2 + samp;
        samp = weight.w * l3 + samp;
        weightTotal += dot(weight.xyzw, float4(1.0, 1.0, 1.0, 1.0));
    }
    samp /= weightTotal;
    return float4(samp.xyz, 0.0);
}

// object 1842
float4 PS_DeferredLighting_BilateralBlurV_Size12(float4 position : SV_POSITION, float4 sposition : ScreenPosition) : SV_TARGET
{
    float3 svpos = position.xyz;
    float2 suv = svpos.xy * fScreenInverseSize.xy;
    float4 encoded = tGBuffer.Sample(SSClampPoint, suv.xy).xyzw;
    float3 normal = encoded.xyz;
    float viewDepth = fRSMViewRange * encoded.w;
    float depthCoeff = fRSMBlurFactorDepth;
    float normalCoeff = fRSMBlurFactorNormal;
    float size = 12.0;
    float size2 = floor(size / 2.0);
    float2 uv = suv.xy + float2(0.0, -size2 * fScreenInverseSize.y);
    float3 samp = float3(0.0, 0.0, 0.0);
    float weightTotal = 1e-5;
    {
        float4 e0 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l0 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e1 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l1 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e2 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l2 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e3 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l3 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 n = float4(saturate(dot(normal, e0.xyz)), saturate(dot(normal, e1.xyz)), saturate(dot(normal, e2.xyz)), saturate(dot(normal, e3.xyz)));
        float4 d = fRSMViewRange * float4(e0.w, e1.w, e2.w, e3.w);
        float4 depthDiff = abs(d - viewDepth);
        float4 depthWeight = saturate(1.0 / ((1e-5 + depthDiff) * depthCoeff));
        float4 normalWeight = pow(n, normalCoeff);
        float4 weight = depthWeight * normalWeight;
        samp = weight.x * l0 + samp;
        samp = weight.y * l1 + samp;
        samp = weight.z * l2 + samp;
        samp = weight.w * l3 + samp;
        weightTotal += dot(weight.xyzw, float4(1.0, 1.0, 1.0, 1.0));
    }
    {
        float4 e0 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l0 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e1 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l1 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e2 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l2 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e3 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l3 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 n = float4(saturate(dot(normal, e0.xyz)), saturate(dot(normal, e1.xyz)), saturate(dot(normal, e2.xyz)), saturate(dot(normal, e3.xyz)));
        float4 d = fRSMViewRange * float4(e0.w, e1.w, e2.w, e3.w);
        float4 depthDiff = abs(d - viewDepth);
        float4 depthWeight = saturate(1.0 / ((1e-5 + depthDiff) * depthCoeff));
        float4 normalWeight = pow(n, normalCoeff);
        float4 weight = depthWeight * normalWeight;
        samp = weight.x * l0 + samp;
        samp = weight.y * l1 + samp;
        samp = weight.z * l2 + samp;
        samp = weight.w * l3 + samp;
        weightTotal += dot(weight.xyzw, float4(1.0, 1.0, 1.0, 1.0));
    }
    {
        float4 e0 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l0 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e1 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l1 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e2 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l2 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e3 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l3 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        float4 n = float4(saturate(dot(normal, e0.xyz)), saturate(dot(normal, e1.xyz)), saturate(dot(normal, e2.xyz)), saturate(dot(normal, e3.xyz)));
        float4 d = fRSMViewRange * float4(e0.w, e1.w, e2.w, e3.w);
        float4 depthDiff = abs(d - viewDepth);
        float4 depthWeight = saturate(1.0 / ((1e-5 + depthDiff) * depthCoeff));
        float4 normalWeight = pow(n, normalCoeff);
        float4 weight = depthWeight * normalWeight;
        samp = weight.x * l0 + samp;
        samp = weight.y * l1 + samp;
        samp = weight.z * l2 + samp;
        samp = weight.w * l3 + samp;
        weightTotal += dot(weight.xyzw, float4(1.0, 1.0, 1.0, 1.0));
    }
    samp /= weightTotal;
    return float4(samp.xyz, 0.0);
}

// object 1843
float4 PS_DeferredLighting_BilateralBlurV_Size16(float4 position : SV_POSITION, float4 sposition : ScreenPosition) : SV_TARGET
{
    float3 svpos = position.xyz;
    float2 suv = svpos.xy * fScreenInverseSize.xy;
    float4 encoded = tGBuffer.Sample(SSClampPoint, suv.xy).xyzw;
    float3 normal = encoded.xyz;
    float viewDepth = fRSMViewRange * encoded.w;
    float depthCoeff = fRSMBlurFactorDepth;
    float normalCoeff = fRSMBlurFactorNormal;
    float size = 16.0;
    float size2 = floor(size / 2.0);
    float2 uv = suv.xy + float2(0.0, -size2 * fScreenInverseSize.y);
    float3 samp = float3(0.0, 0.0, 0.0);
    float weightTotal = 1e-5;
    {
        float4 e0 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l0 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e1 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l1 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e2 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l2 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e3 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l3 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 n = float4(saturate(dot(normal, e0.xyz)), saturate(dot(normal, e1.xyz)), saturate(dot(normal, e2.xyz)), saturate(dot(normal, e3.xyz)));
        float4 d = fRSMViewRange * float4(e0.w, e1.w, e2.w, e3.w);
        float4 depthDiff = abs(d - viewDepth);
        float4 depthWeight = saturate(1.0 / ((1e-5 + depthDiff) * depthCoeff));
        float4 normalWeight = pow(n, normalCoeff);
        float4 weight = depthWeight * normalWeight;
        samp = weight.x * l0 + samp;
        samp = weight.y * l1 + samp;
        samp = weight.z * l2 + samp;
        samp = weight.w * l3 + samp;
        weightTotal += dot(weight.xyzw, float4(1.0, 1.0, 1.0, 1.0));
    }
    {
        float4 e0 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l0 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e1 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l1 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e2 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l2 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e3 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l3 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 n = float4(saturate(dot(normal, e0.xyz)), saturate(dot(normal, e1.xyz)), saturate(dot(normal, e2.xyz)), saturate(dot(normal, e3.xyz)));
        float4 d = fRSMViewRange * float4(e0.w, e1.w, e2.w, e3.w);
        float4 depthDiff = abs(d - viewDepth);
        float4 depthWeight = saturate(1.0 / ((1e-5 + depthDiff) * depthCoeff));
        float4 normalWeight = pow(n, normalCoeff);
        float4 weight = depthWeight * normalWeight;
        samp = weight.x * l0 + samp;
        samp = weight.y * l1 + samp;
        samp = weight.z * l2 + samp;
        samp = weight.w * l3 + samp;
        weightTotal += dot(weight.xyzw, float4(1.0, 1.0, 1.0, 1.0));
    }
    {
        float4 e0 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l0 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e1 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l1 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e2 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l2 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e3 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l3 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 n = float4(saturate(dot(normal, e0.xyz)), saturate(dot(normal, e1.xyz)), saturate(dot(normal, e2.xyz)), saturate(dot(normal, e3.xyz)));
        float4 d = fRSMViewRange * float4(e0.w, e1.w, e2.w, e3.w);
        float4 depthDiff = abs(d - viewDepth);
        float4 depthWeight = saturate(1.0 / ((1e-5 + depthDiff) * depthCoeff));
        float4 normalWeight = pow(n, normalCoeff);
        float4 weight = depthWeight * normalWeight;
        samp = weight.x * l0 + samp;
        samp = weight.y * l1 + samp;
        samp = weight.z * l2 + samp;
        samp = weight.w * l3 + samp;
        weightTotal += dot(weight.xyzw, float4(1.0, 1.0, 1.0, 1.0));
    }
    {
        float4 e0 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l0 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e1 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l1 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e2 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l2 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        uv.y += fScreenInverseSize.y;
        float4 e3 = tGBuffer.SampleLevel(SSClampPoint, uv.xy, 0).xyzw;
        float3 l3 = tIndirectLighting.SampleLevel(SSClampPoint, uv, 0).xyz;
        float4 n = float4(saturate(dot(normal, e0.xyz)), saturate(dot(normal, e1.xyz)), saturate(dot(normal, e2.xyz)), saturate(dot(normal, e3.xyz)));
        float4 d = fRSMViewRange * float4(e0.w, e1.w, e2.w, e3.w);
        float4 depthDiff = abs(d - viewDepth);
        float4 depthWeight = saturate(1.0 / ((1e-5 + depthDiff) * depthCoeff));
        float4 normalWeight = pow(n, normalCoeff);
        float4 weight = depthWeight * normalWeight;
        samp = weight.x * l0 + samp;
        samp = weight.y * l1 + samp;
        samp = weight.z * l2 + samp;
        samp = weight.w * l3 + samp;
        weightTotal += dot(weight.xyzw, float4(1.0, 1.0, 1.0, 1.0));
    }
    samp /= weightTotal;
    return float4(samp.xyz, 0.0);
}

// object 1844
float4 PS_DeferredLighting_BilateralUpsampling(float4 position : SV_POSITION, float4 sposition : ScreenPosition) : SV_TARGET
{
    float3 svpos = position.xyz;
    float2 suv = svpos.xy * fScreenInverseSize.xy;
    float2 encoded = tGBuffer.Sample(SSClampPoint, suv.xy).xy;
    float3 normal = FDeferredLightingDecodeNormal(encoded.xy);
    float depth = tDepthMap.Sample(SSClampPoint, suv.xy).x;
    float viewDepth = calcViewDepth(depth);
    viewDepth = viewDepth > 2.0 * fRSMViewRange ? 2.0 * fRSMViewRange : viewDepth;
    float depthCoeff = 1.0;
    float normalCoeff = 8.0;
    float size = fRSMUpsamplingSize;
    float2 t = svpos.xy / (fRSMUpsamplingSize * 2.0);
    float2 ft = frac(t.xy);
    float2 tc = t - ft;
    tc -= 1.0 / 800.0;
    tc.xy *= fRSMUpsamplingSize * 2.0;
    tc.xy *= fScreenInverseSize.xy;
    float3 samp = float3(0.0, 0.0, 0.0);
    float weightTotal = 0.0;
    int2 offset[4];
    offset[0] = int2(0, 0);
    offset[1] = int2(1, 0);
    offset[2] = int2(0, 1);
    offset[3] = int2(1, 1);
    float weightBilinear[4];
    weightBilinear[0] = (1.0 - ft.x) * (1.0 - ft.y);
    weightBilinear[1] = ft.x * (1.0 - ft.y);
    weightBilinear[2] = (1.0 - ft.x) * ft.y;
    weightBilinear[3] = ft.x * ft.y;
    [unroll] for (int i = 0; i < 4; ++i)
    {
        float4 e = tDSFBuffer.Sample(SSClampPoint, tc.xy, offset[i]).xyzw;
        float d = fRSMViewRange * e.w;
        float3 n = e.xyz;
        float depthDiff = abs(viewDepth.x - d);
        float depthWeight = saturate(1.0 / ((1e-5 + depthDiff) * depthCoeff));
        float normalWeight = pow(saturate(dot(normal, n)), normalCoeff);
        float weight = weightBilinear[i] * depthWeight * normalWeight;
        float3 l = weight * tIndirectLighting.Sample(SSClampPoint, tc.xy, offset[i]).xyz;
        samp += l;
        weightTotal += weight;
    }
    samp /= weightTotal;
    return FDeferredLightingEncodeOutput(float4(samp, 0.0));
}

// object 1845
float4 PS_DeferredLighting_BilinearUpsampling(float4 position : SV_POSITION, float4 sposition : ScreenPosition) : SV_TARGET
{
    float3 svpos = position.xyz;
    float2 suv = svpos.xy * fScreenInverseSize.xy;
    float3 samp = tIndirectLighting.Sample(SSClampLinear, suv.xy).xyz;
    return FDeferredLightingEncodeOutput(float4(samp, 0.0));
}

// object 1846
MATERIAL_OUTPUT VS_MaterialStd(MATERIAL_INPUT I, SWING_INPUT SWI, MORPH_INPUT MI, SOFTBODY_INPUT SI, LATTICE_DEFORM_INPUT LDI, INSTANCING_INPUT ISI, PROJECTION_INPUT VPI, int instance_id : SV_InstanceID = 0)
{
    MATERIAL_OUTPUT O = (MATERIAL_OUTPUT)0;
    float3 wpos = {0, 0, 0};
    float3 wn = {0, 0, 0};
    float3 wt = {0, 0, 0};
    float3 wb = {0, 0, 0};
    WORLD_COORDINATE_INPUT W = (WORLD_COORDINATE_INPUT)0;
    W.position = I.position;
    W.normal = I.normal;
    W.tangent = I.tangent;
    W.weights = I.weights;
    W.joints = I.joints;
    W.SWI = SWI;
    W.MI = MI;
    W.SI = SI;
    W.LDI = LDI;
    W.ISI = ISI;
    W.VPI = VPI;
    W.instance_id = instance_id;
    FWorldCoordinate(wpos, wn, wt, wb, W);
    FVertexDisplacement(wpos, wn, wt, wb, I.uv_primary, I.uv_secondary, I.uv_unique, I.uv_extend, I.tangent.w, I.occlusion);
    O.position = FViewProj(wpos, I.uv_unique);
    O.wnormal = normalize(wn);
    O.wtangent = wt;
    O.wbinormal = wb;
    O.wposition = wpos;
    O.uv_primary = FUVTransformPrimary(I.uv_primary);
    O.uv_secondary = FUVTransformSecondary(I.uv_secondary);
    O.uv_unique = FUVTransformUnique(I.uv_unique);
    O.uv_extend = FUVTransformExtend(I.uv_extend);
    O.vcolor = float4(FLinearColor(I.vcolor), I.valpha) * ISI.instance_color;
    O.occlusion = I.occlusion;
    O.attributes = FShaderAttributes(W);
    return O;
}

// object 1847
float4 PS_MaterialStd(MATERIAL_OUTPUT I, bool isfrontface : SV_IsFrontFace = true) : SV_TARGET
{
    MATERIAL_CONTEXT mc = createMaterialContext(I, isfrontface);
    mc = FLightMask(mc);
    mc = FAmbientMask(mc);
    mc = FOcclusion(mc);
    mc = FBump(mc);
    mc = FAlbedo(mc);
    mc.transparency = FTransparency(mc);
    mc.shininess = FShininess(mc);
    mc = FLighting(mc);
    mc = FDiffuse(mc);
    mc = FSpecular(mc);
    mc.diffuse += FEmission(mc);
    mc = FDistortion(mc);
    return FFinalCombiner(mc);
}

// object 1848
float4 PS_DeferredLighting_GBufferPass(MATERIAL_OUTPUT I, bool isfrontface : SV_IsFrontFace = true) : SV_TARGET
{
    MATERIAL_CONTEXT mc = createMaterialContext(I, isfrontface);
    mc = FBump(mc);
    mc = FAlbedo(mc);
    mc.transparency = FTransparency(mc);
    mc.shininess = FShininess(mc);
    float4 o = FFinalCombinerNoFog(mc);
    return FDeferredLightingEncodeParameter(mc, o);
}

// object 1849
DIFERRED_LIGHTING_MRT PS_DeferredLighting_GBufferPassMRT(MATERIAL_OUTPUT I, bool isfrontface : SV_IsFrontFace = true)
{
    MATERIAL_CONTEXT mc = createMaterialContext(I, isfrontface);
    mc = FBump(mc);
    mc = FAlbedo(mc);
    mc.transparency = FTransparency(mc);
    mc.shininess = FShininess(mc);
    float4 o = FFinalCombinerNoFog(mc);
    return FDeferredLightingEncodeParameterMRT(mc, o);
}

// object 1850
RSM_OUTPUT PS_ReflectiveShadowMap(MATERIAL_OUTPUT I, bool isfrontface : SV_IsFrontFace = true)
{
    MATERIAL_CONTEXT mc = createMaterialContext(I, isfrontface);
    mc = FBump(mc);
    mc = FAlbedo(mc);
    mc.transparency = FTransparency(mc);
    float4 o = FFinalCombinerNoFog(mc);
    return FEncodeRSMParameter(mc, o);
}

// object 1851
ADHESION_OUTPUT VS_Adhesion(ADHESION_INPUT I)
{
    ADHESION_OUTPUT O = (ADHESION_OUTPUT)0;
    SKINNING_INPUT in_skin = (SKINNING_INPUT)0;
    in_skin.weights = I.weights;
    in_skin.joints = I.joints;
    float3x4 wmat = FSkinning(in_skin);
    float3 wpos = mul(wmat, float4(I.position, 1));
    float3 normal = I.normal;
    float3 wn = mul(wmat, float4(normal, 0));
    O.position = FViewProj(wpos);
    O.normal = wn;
    O.wposition = wpos;
    O.texcoord = mul(float4(I.position, 1), fAdhesionProjection);
    O.direction = dot(fAdhesionDir, normal);
    return O;
}

// object 1852
void doAdhesionEachLighting(inout float3 diffuse, inout float3 specular, float3 normal, float3 eye_dir, LIGHT_OUTPUT O)
{
    if (O.diffuse_enable)
    {
        diffuse += O.diffuse * max(0, dot(normal, O.direction));
    }
    if (O.specular_enable)
    {
        float3 h = normalize(O.direction - eye_dir);
        specular += O.diffuse * pow(max(dot(normal, h), 1e-5), 100);
    }
}

// object 1853
void doAdhesionDynamicLighting(out float3 diffuse, out float3 specular, float3 wpos, float3 normal, float3 eye_dir)
{
    diffuse = (float3)0;
    specular = (float3)0;
    float4 mask = (float4)0;
}

// object 1854
float4 FAdhesionAlbedo(float2 uv)
{
    float4 col = tBaseMap.Sample(SSLinear, uv);
    return col * fAdhesionColor;
}

// object 1855
float4 FAdhesionAlbedoSubtract(float2 uv)
{
    float4 col = tBaseMap.Sample(SSLinear, uv);
    return float4(col.xyz * fAdhesionColor.xyz, max(col.w - (1.0 - fAdhesionColor.w), 0));
}

// object 1856
float4 PS_Adhesion(float4 position : SV_POSITION, float3 wposition : WorldPosition = float3(0.0, 0.0, 0.0), float3 normal : Normal = float3(0.0, 0.0, 1.0), float direction : Direction = 0.0, float4 texcoord : Texcoord = float4(0.0, 0.0, 0.0, 1.0)) : SV_TARGET
{
    float3 tex = texcoord.xyz / texcoord.w;
    clip(tex);
    clip(1.0 - tex);
    tex.xy = tex.xy * fAdhesionUVScale + fAdhesionUVOffset;
    float4 albedo = tAlbedoMap.Sample(SSAlbedoMap, tex.xy);
    FAlphaTest(albedo.w);
    float3 wn = normalize(normal);
    float3 wt;
    if (dot(fAdhesionBinormal, wn) < 0.1)
    {
        wt = normalize(cross(cross(fAdhesionTangent, wn), wn));
    }
    else
    {
        wt = normalize(cross(fAdhesionBinormal, wn));
    }
    float3 wb = cross(wn, wt);
    return 1;
}

// object 1857
ADHESION_OUTPUT VS_AdhesionPV(ADHESION_INPUT I)
{
    ADHESION_OUTPUT_PV O = (ADHESION_OUTPUT_PV)0;
    SKINNING_INPUT in_skin = (SKINNING_INPUT)0;
    float3x4 wmat = FSkinning(in_skin);
    float3 wpos = mul(wmat, float4(I.position, 1));
    O.position = mul(float4(wpos, 1), fViewProj);
    O.texcoord = mul(float4(I.position, 1), fAdhesionProjection);
    float3 normal = I.normal;
    float3 wn = mul(wmat, float4(normal, 0));
    float3 eye_dir = normalize(wpos - fCameraPos);
    doAdhesionDynamicLighting(O.diffuse, O.specular, wpos, wn, eye_dir);
    O.diffuse += FSHDiffuse(wn);
    float rhw = 1.0 / O.position.w;
    float4 svposition = float4(O.position.xyz * rhw, rhw);
    svposition.xy *= fScreenSize;
    O.fog = FFog(wpos, svposition);
    return O;
}

// object 1858
float4 PS_AdhesionPV(float4 position : SV_POSITION, float4 texcoord : Texcoord = float4(0.0, 0.0, 0.0, 1.0), float3 diffuse : Diffuse = float3(0.0, 0.0, 0.0), float3 specular : Specular = float3(0.0, 0.0, 0.0), FOG_OUT fog : Fog) : SV_TARGET
{
    return 1;
}

// object 1859
void FSSSIrradiance(inout float3 diffuse, inout float3 specular, float3 normal, float3 tangent, float3 binormal, float3 eye_dir, LIGHT_OUTPUT light_param)
{
    diffuse += light_param.diffuse * max(0, dot(normal, light_param.direction));
}

// object 1860
float4 FSSSFillMarginH(float2 texcoord)
{
    float3 color = tBaseMap.Sample(SSPoint, texcoord).xyz;
    if (dot(color, color) == 0)
    {
        for (int i = 6; i > 0; --i)
        {
            float3 c;
            c = tBaseMap.Sample(SSPoint, texcoord, int2(-i, 0)).xyz;
            color = dot(c, c) > 0 ? c : color;
            c = tBaseMap.Sample(SSPoint, texcoord, int2(+i, 0)).xyz;
            color = dot(c, c) > 0 ? c : color;
        }
    }
    return float4(color, 1);
}

// object 1861
float4 FSSSFillMarginV(float2 texcoord)
{
    float3 color = tBaseMap.Sample(SSPoint, texcoord).xyz;
    if (dot(color, color) == 0)
    {
        for (int i = 6; i > 0; --i)
        {
            float3 c;
            c = tBaseMap.Sample(SSPoint, texcoord, int2(0, -i)).xyz;
            color = dot(c, c) > 0 ? c : color;
            c = tBaseMap.Sample(SSPoint, texcoord, int2(0, +i)).xyz;
            color = dot(c, c) > 0 ? c : color;
        }
    }
    return float4(color, 1);
}

// object 1862
float4 FSSSGaussianFilterH(float2 texcoord)
{
    float weights[7] = {0.006, 0.061, 0.242, 0.383, 0.242, 0.061, 0.006};
    float stretch = tFilterTempMap1.Sample(SSPoint, texcoord).x;
    float w = stretch * fSSSBlurWidth * fScreenInverseSize.x;
    float4 color = (float4)0;
    float2 uv = texcoord - float2(3 * w, 0);
    for (int i = 0; i < 7; ++i)
    {
        float4 c = tBaseMap.Sample(SSLinear, uv);
        color += c * weights[i];
        uv.x += w;
    }
    return color;
}

// object 1863
float4 FSSSGaussianFilterV(float2 texcoord)
{
    float weights[7] = {0.006, 0.061, 0.242, 0.383, 0.242, 0.061, 0.006};
    float stretch = tFilterTempMap1.Sample(SSPoint, texcoord).y;
    float w = stretch * fSSSBlurWidth * fScreenInverseSize.y;
    float4 color = (float4)0;
    float2 uv = texcoord - float2(0, 3 * w);
    for (int i = 0; i < 7; ++i)
    {
        float4 c = tBaseMap.Sample(SSLinear, uv);
        color += c * weights[i];
        uv.y += w;
    }
    return color;
}

// object 1864
float4 PS_MaterialSSS(MATERIAL_OUTPUT I, bool isfrontface : SV_IsFrontFace = true) : SV_TARGET
{
    MATERIAL_CONTEXT mc = createMaterialContext(I, isfrontface);
    mc = FLightMask(mc);
    mc = FOcclusion(mc);
    mc = FBump(mc);
    mc = FAlbedo(mc);
    mc.transparency = FTransparency(mc);
    mc.shininess = FShininess(mc);
    mc = FLighting(mc);
    mc.diffuse = tSSSDiffuseMap0.Sample(SSLinear, mc.uv_unique).xyz * fSSSDiffuseBlend0;
    mc.diffuse += tSSSDiffuseMap1.Sample(SSLinear, mc.uv_unique).xyz * fSSSDiffuseBlend1;
    mc.diffuse += tSSSDiffuseMap2.Sample(SSLinear, mc.uv_unique).xyz * fSSSDiffuseBlend2;
    mc.diffuse += tSSSDiffuseMap3.Sample(SSLinear, mc.uv_unique).xyz * fSSSDiffuseBlend3;
    mc.diffuse += tSSSDiffuseMap4.Sample(SSLinear, mc.uv_unique).xyz * fSSSDiffuseBlend4;
    mc.diffuse += tSSSDiffuseMap5.Sample(SSLinear, mc.uv_unique).xyz * fSSSDiffuseBlend5;
    mc = FSpecular(mc);
    mc.albedo = pow(mc.albedo, 1.0 - fSSSAlbedoMix);
    fSSSLayerNum;
    fSSSMapSize;
    return FFinalCombiner(mc);
}

// object 1865
float4 PS_MaterialSSSIrradiance(MATERIAL_OUTPUT I, bool isfrontface : SV_IsFrontFace = true) : SV_TARGET
{
    MATERIAL_CONTEXT mc = createMaterialContext(I, isfrontface);
    float2 uv_screen = mc.uv_screen;
    mc.uv_screen = mc.uv_unique;
    mc = FLightMask(mc);
    mc.uv_screen = uv_screen;
    mc = FOcclusion(mc);
    mc = FBump(mc);
    mc = FAlbedo(mc);
    mc = FLighting(mc);
    mc = FDiffuse(mc);
    return float4(mc.diffuse * pow(mc.albedo, fSSSAlbedoMix), 1);
}

// object 1866
float4 PS_MaterialSSSDistortion(MATERIAL_OUTPUT I, bool isfrontface : SV_IsFrontFace = true) : SV_TARGET
{
    MATERIAL_CONTEXT mc = createMaterialContext(I, isfrontface);
    float3 du = ddx(mc.wposition);
    float3 dv = ddy(mc.wposition);
    float stretch_u = fSSSDistortionScale / length(du);
    float stretch_v = fSSSDistortionScale / length(dv);
    return float4(stretch_u, stretch_v, 0, 1);
}

// object 1867
MATERIAL_OUTPUT_EX VS_MaterialStdEst(MATERIAL_INPUT I, SWING_INPUT SWI, MORPH_INPUT MI, SOFTBODY_INPUT SI, LATTICE_DEFORM_INPUT LDI, INSTANCING_INPUT ISI, PROJECTION_INPUT VPI, int instance_id : SV_InstanceID = 0)
{
    MATERIAL_OUTPUT_EX O = (MATERIAL_OUTPUT_EX)0;
    float3 wpos = {0, 0, 0};
    float3 wn = {0, 0, 0};
    float3 wt = {0, 0, 0};
    float3 wb = {0, 0, 0};
    WORLD_COORDINATE_INPUT W = (WORLD_COORDINATE_INPUT)0;
    W.position = I.position;
    W.normal = I.normal;
    W.tangent = I.tangent;
    W.weights = I.weights;
    W.joints = I.joints;
    W.SWI = SWI;
    W.MI = MI;
    W.SI = SI;
    W.LDI = LDI;
    W.ISI = ISI;
    W.VPI = VPI;
    W.instance_id = instance_id;
    FWorldCoordinate(wpos, wn, wt, wb, W);
    FVertexDisplacement(wpos, wn, wt, wb, I.uv_primary, I.uv_secondary, I.uv_unique, I.uv_extend, I.tangent.w, I.occlusion);
    O.position = FViewProj(wpos, I.uv_unique);
    O.wnormal = normalize(wn);
    O.wtangent = normalize(wt);
    O.wbinormal = normalize(wb);
    O.wposition = wpos;
    O.uv_primary = FUVTransformPrimary(I.uv_primary);
    O.uv_secondary = FUVTransformSecondary(I.uv_secondary);
    O.uv_unique = FUVTransformUnique(I.uv_unique);
    O.uv_extend = FUVTransformExtend(I.uv_extend);
    O.vcolor = float4(FLinearColor(I.vcolor), I.valpha) * ISI.instance_color;
    O.occlusion = I.occlusion;
    O.eye_dir = normalize(wpos - fCameraPos);
    O.reflect_dir = reflect(O.eye_dir, O.wnormal);
    return O;
}

// object 1868
float4 PS_MaterialStdEst(MATERIAL_OUTPUT_EX I, bool isfrontface : SV_IsFrontFace = true) : SV_TARGET
{
    MATERIAL_CONTEXT mc = createMaterialContextExEst(I, isfrontface);
    mc = FLightMask(mc);
    mc = FAmbientMask(mc);
    mc = FOcclusion(mc);
    mc = FBump(mc);
    mc = FAlbedo(mc);
    mc.transparency = FTransparency(mc);
    mc.shininess = FShininess(mc);
    mc = FLighting(mc);
    mc = FDiffuse(mc);
    mc = FSpecular(mc);
    mc.diffuse += FEmission(mc);
    mc = FDistortion(mc);
    return FFinalCombiner(mc);
}

// object 1869
float4 PS_DeferredLighting_GBufferPassEst(MATERIAL_OUTPUT_EX I, bool isfrontface : SV_IsFrontFace = true) : SV_TARGET
{
    MATERIAL_CONTEXT mc = createMaterialContextExEst(I, isfrontface);
    mc = FBump(mc);
    mc = FAlbedo(mc);
    mc.transparency = FTransparency(mc);
    mc.shininess = FShininess(mc);
    float4 o = FFinalCombinerNoFog(mc);
    return FDeferredLightingEncodeParameter(mc, o);
}

// object 1870
DIFERRED_LIGHTING_MRT PS_DeferredLighting_GBufferPassMRTEst(MATERIAL_OUTPUT_EX I, bool isfrontface : SV_IsFrontFace = true)
{
    MATERIAL_CONTEXT mc = createMaterialContextExEst(I, isfrontface);
    mc = FBump(mc);
    mc = FAlbedo(mc);
    mc.transparency = FTransparency(mc);
    mc.shininess = FShininess(mc);
    float4 o = FFinalCombinerNoFog(mc);
    return FDeferredLightingEncodeParameterMRT(mc, o);
}

// object 1871
RSM_OUTPUT PS_ReflectiveShadowMapEst(MATERIAL_OUTPUT_EX I, bool isfrontface : SV_IsFrontFace = true)
{
    MATERIAL_CONTEXT mc = createMaterialContextExEst(I, isfrontface);
    mc = FBump(mc);
    mc = FAlbedo(mc);
    mc.transparency = FTransparency(mc);
    float4 o = FFinalCombinerNoFog(mc);
    return FEncodeRSMParameter(mc, o);
}

// object 1872
MATERIAL_OUTPUT VS_ModelFog(MATERIAL_INPUT I, SWING_INPUT SWI, MORPH_INPUT MI, SOFTBODY_INPUT SI, LATTICE_DEFORM_INPUT LDI, INSTANCING_INPUT ISI, PROJECTION_INPUT VPI, int instance_id : SV_InstanceID = 0)
{
    MATERIAL_OUTPUT O = (MATERIAL_OUTPUT)0;
    float3 wpos = {0, 0, 0};
    float3 wn = {0, 0, 0};
    float3 wt = {0, 0, 0};
    float3 wb = {0, 0, 0};
    WORLD_COORDINATE_INPUT W = (WORLD_COORDINATE_INPUT)0;
    W.position = I.position;
    W.normal = I.normal;
    W.tangent = I.tangent;
    W.weights = I.weights;
    W.joints = I.joints;
    W.SWI = SWI;
    W.MI = MI;
    W.SI = SI;
    W.LDI = LDI;
    W.ISI = ISI;
    W.VPI = VPI;
    W.instance_id = instance_id;
    FWorldCoordinate(wpos, wn, wt, wb, W);
    O.position = FViewProj(wpos, I.uv_unique);
    O.wnormal = normalize(wn);
    O.wtangent = wt;
    O.wbinormal = wb;
    O.wposition = wpos;
    return O;
}

// object 1873
float4 PS_ModelFog(MATERIAL_OUTPUT I, bool isfrontface : SV_IsFrontFace = true) : SV_TARGET
{
    return 1;
}

// object 1874
MATERIAL_OUTPUT VS_MaterialConstant(MATERIAL_INPUT I, SWING_INPUT SWI, MORPH_INPUT MI, SOFTBODY_INPUT SI, LATTICE_DEFORM_INPUT LDI, INSTANCING_INPUT ISI, PROJECTION_INPUT VPI, int instance_id : SV_InstanceID = 0)
{
    MATERIAL_OUTPUT O = (MATERIAL_OUTPUT)0;
    float3 wpos = {0, 0, 0};
    float3 wn = {0, 0, 0};
    float3 wt = {0, 0, 0};
    float3 wb = {0, 0, 0};
    WORLD_COORDINATE_INPUT W = (WORLD_COORDINATE_INPUT)0;
    W.position = I.position;
    W.normal = I.normal;
    W.tangent = I.tangent;
    W.weights = I.weights;
    W.joints = I.joints;
    W.SWI = SWI;
    W.MI = MI;
    W.SI = SI;
    W.LDI = LDI;
    W.ISI = ISI;
    W.VPI = VPI;
    W.instance_id = instance_id;
    FWorldCoordinate(wpos, wn, wt, wb, W);
    O.position = FViewProj(wpos, I.uv_unique);
    O.wnormal = normalize(wn);
    O.wtangent = wt;
    O.wbinormal = wb;
    O.wposition = wpos;
    O.uv_primary = FUVTransformPrimary(I.uv_primary);
    O.uv_secondary = FUVTransformSecondary(I.uv_secondary);
    O.uv_unique = FUVTransformUnique(I.uv_unique);
    O.uv_extend = FUVTransformExtend(I.uv_extend);
    O.vcolor = float4(I.vcolor, I.valpha);
    O.occlusion = I.occlusion;
    O.attributes = FShaderAttributes(W);
    return O;
}

// object 1875
float4 PS_MaterialConstant(MATERIAL_OUTPUT I, bool isfrontface : SV_IsFrontFace = true) : SV_TARGET
{
    MATERIAL_CONTEXT mc = createMaterialContext(I, isfrontface);
    float4 c = tAlbedoMap.Sample(SSAlbedoMap, mc.uv_primary);
    float3 v = mc.vertex_color * fConstantColor.xyz;
    v.x = v.x <= 0.03928 ? v.x / 12.92 : pow((v.x + 0.055) / 1.055, 2.4);
    v.y = v.y <= 0.03928 ? v.y / 12.92 : pow((v.y + 0.055) / 1.055, 2.4);
    v.z = v.z <= 0.03928 ? v.z / 12.92 : pow((v.z + 0.055) / 1.055, 2.4);
    c.xyz *= v;
    c.w *= mc.transparency * fConstantColor.w;
    return c;
}

// object 1876
float getAdaptiveFactor(float3 wpos0, float3 wnml0, float3 wpos1, float3 wnml1)
{
    float a = length(wpos0 - wpos1) / length(wpos0 - fCameraPos) * fTessellationFactor * (1 - abs(dot(normalize(fCameraPos - wpos0), wnml0)));
    float b = length(wpos0 - wpos1) / length(wpos1 - fCameraPos) * fTessellationFactor * (1 - abs(dot(normalize(fCameraPos - wpos1), wnml1)));
    return max(a, b);
}

// object 1877
HS_PN_CONSTANT HS_PNTrianglesConstant(sampler I)
{
    HS_PN_CONSTANT O = (HS_PN_CONSTANT)0;
    O.fTessFactor[0] = getAdaptiveFactor(I[2].wposition, I[2].wnormal, I[0].wposition, I[0].wnormal);
    O.fTessFactor[1] = getAdaptiveFactor(I[0].wposition, I[0].wnormal, I[1].wposition, I[1].wnormal);
    O.fTessFactor[2] = getAdaptiveFactor(I[1].wposition, I[1].wnormal, I[2].wposition, I[2].wnormal);
    O.fInsideTessFactor = (O.fTessFactor[0] + O.fTessFactor[1] + O.fTessFactor[2]) / 3;
    float3 f3B003 = I[0].wposition;
    float3 f3B030 = I[1].wposition;
    float3 f3B300 = I[2].wposition;
    float3 f3N002 = I[0].wnormal;
    float3 f3N020 = I[1].wnormal;
    float3 f3N200 = I[2].wnormal;
    O.f3B210 = (2.0 * f3B003 + f3B030 - dot(f3B030 - f3B003, f3N002) * f3N002) / 3.0;
    O.f3B120 = (2.0 * f3B030 + f3B003 - dot(f3B003 - f3B030, f3N020) * f3N020) / 3.0;
    O.f3B021 = (2.0 * f3B030 + f3B300 - dot(f3B300 - f3B030, f3N020) * f3N020) / 3.0;
    O.f3B012 = (2.0 * f3B300 + f3B030 - dot(f3B030 - f3B300, f3N200) * f3N200) / 3.0;
    O.f3B102 = (2.0 * f3B300 + f3B003 - dot(f3B003 - f3B300, f3N200) * f3N200) / 3.0;
    O.f3B201 = (2.0 * f3B003 + f3B300 - dot(f3B300 - f3B003, f3N002) * f3N002) / 3.0;
    float3 f3E = (O.f3B210 + O.f3B120 + O.f3B021 + O.f3B012 + O.f3B102 + O.f3B201) / 6.0;
    float3 f3V = (f3B003 + f3B030 + f3B300) / 3.0;
    O.f3B111 = f3E + (f3E - f3V) / 2.0;
    float fV12 = 2.0 * dot(f3B030 - f3B003, f3N002 + f3N020) / dot(f3B030 - f3B003, f3B030 - f3B003);
    O.f3N110 = normalize(f3N002 + f3N020 - fV12 * (f3B030 - f3B003));
    float fV23 = 2.0 * dot(f3B300 - f3B030, f3N020 + f3N200) / dot(f3B300 - f3B030, f3B300 - f3B030);
    O.f3N011 = normalize(f3N020 + f3N200 - fV23 * (f3B300 - f3B030));
    float fV31 = 2.0 * dot(f3B003 - f3B300, f3N200 + f3N002) / dot(f3B003 - f3B300, f3B003 - f3B300);
    O.f3N101 = normalize(f3N200 + f3N002 - fV31 * (f3B003 - f3B300));
    return O;
}

// object 1878
MATERIAL_HS_OUTPUT HS_MaterialPN(sampler I, uint uCPID : SV_OutputControlPointID)
{
    MATERIAL_HS_OUTPUT O = (MATERIAL_HS_OUTPUT)0;
    O.wnormal = I[uCPID].wnormal;
    O.wtangent = I[uCPID].wtangent;
    O.wbinormal = I[uCPID].wbinormal;
    O.wposition = I[uCPID].wposition;
    O.uv_primary = I[uCPID].uv_primary;
    O.uv_secondary = I[uCPID].uv_secondary;
    O.uv_unique = I[uCPID].uv_unique;
    O.uv_extend = I[uCPID].uv_extend;
    O.vcolor = I[uCPID].vcolor;
    O.occlusion = I[uCPID].occlusion;
    return O;
}

// object 1879
MATERIAL_OUTPUT DS_MaterialPN(HS_PN_CONSTANT HSConstantData, const sampler I, float3 f3BarycentricCoords : SV_DomainLocation)
{
    MATERIAL_OUTPUT O = (MATERIAL_OUTPUT)0;
    float fU = f3BarycentricCoords.x;
    float fV = f3BarycentricCoords.y;
    float fW = f3BarycentricCoords.z;
    float3 f3Position;
    float3 f3Normal;
    float fUU = fU * fU;
    float fVV = fV * fV;
    float fWW = fW * fW;
    float fUU3 = fUU * 3.0;
    float fVV3 = fVV * 3.0;
    float fWW3 = fWW * 3.0;
    f3Position = I[0].wposition * fWW * fW + I[1].wposition * fUU * fU + I[2].wposition * fVV * fV + HSConstantData.f3B210 * fWW3 * fU + HSConstantData.f3B120 * fW * fUU3 + HSConstantData.f3B201 * fWW3 * fV + HSConstantData.f3B021 * fUU3 * fV + HSConstantData.f3B102 * fW * fVV3 + HSConstantData.f3B012 * fU * fVV3 + HSConstantData.f3B111 * 6.0 * fW * fU * fV;
    f3Normal = I[0].wnormal * fWW + I[1].wnormal * fUU + I[2].wnormal * fVV + HSConstantData.f3N110 * fW * fU + HSConstantData.f3N011 * fU * fV + HSConstantData.f3N101 * fW * fV;
    O.uv_primary = I[0].uv_primary * fW + I[1].uv_primary * fU + I[2].uv_primary * fV;
    O.uv_secondary = I[0].uv_secondary * fW + I[1].uv_secondary * fU + I[2].uv_secondary * fV;
    O.uv_unique = I[0].uv_unique * fW + I[1].uv_unique * fU + I[2].uv_unique * fV;
    O.uv_extend = I[0].uv_extend * fW + I[1].uv_extend * fU + I[2].uv_extend * fV;
    f3Normal = normalize(f3Normal);
    O.wtangent = I[0].wtangent * fW + I[1].wtangent * fU + I[2].wtangent * fV;
    O.wbinormal = I[0].wbinormal * fW + I[1].wbinormal * fU + I[2].wbinormal * fV;
    O.wposition = f3Position.xyz;
    O.vcolor = I[0].vcolor * fW + I[1].vcolor * fU + I[2].vcolor * fV;
    O.occlusion = I[0].occlusion * fW + I[1].occlusion * fU + I[2].occlusion * fV;
    O.position = FViewProj(f3Position.xyz, O.uv_unique);
    O.wnormal = f3Normal;
    return O;
}

// object 1880
HS_PH_CONSTANT HS_PHTrianglesConstant(sampler I)
{
    HS_PH_CONSTANT O = (HS_PH_CONSTANT)0;
    float3 f3B003 = I[0].wposition;
    float3 f3B030 = I[1].wposition;
    float3 f3B300 = I[2].wposition;
    float3 f3N002 = I[0].wnormal;
    float3 f3N020 = I[1].wnormal;
    float3 f3N200 = I[2].wnormal;
    float3 fGN00;
    float3 fGN01;
    fGN00 = I[0].wnormal;
    fGN01 = I[1].wnormal;
    float3 fGN10;
    float3 fGN11;
    fGN10 = I[1].wnormal;
    fGN11 = I[2].wnormal;
    float3 fGN20;
    float3 fGN21;
    fGN20 = I[2].wnormal;
    fGN21 = I[0].wnormal;
    float gwt0 = clamp((1 - dot(fGN00, fGN01)) * fTessellationAdjust / length(f3B030 - f3B003), 0, 1);
    float gwt1 = clamp((1 - dot(fGN10, fGN11)) * fTessellationAdjust / length(f3B300 - f3B030), 0, 1);
    float gwt2 = clamp((1 - dot(fGN20, fGN21)) * fTessellationAdjust / length(f3B003 - f3B300), 0, 1);
    O.fTessFactor[0] = getAdaptiveFactor(I[2].wposition, fGN20, I[0].wposition, fGN21);
    O.fTessFactor[1] = getAdaptiveFactor(I[0].wposition, fGN00, I[1].wposition, fGN01);
    O.fTessFactor[2] = getAdaptiveFactor(I[1].wposition, fGN10, I[2].wposition, fGN11);
    O.fInsideTessFactor = (O.fTessFactor[0] + O.fTessFactor[1] + O.fTessFactor[2]) / 3;
    return O;
}

// object 1881
MATERIAL_PH_OUTPUT HS_MaterialPH(sampler I, uint uCPID : SV_OutputControlPointID)
{
    MATERIAL_PH_OUTPUT O = (MATERIAL_PH_OUTPUT)0;
    O.wnormal = I[uCPID].wnormal;
    O.wtangent = I[uCPID].wtangent;
    O.wbinormal = I[uCPID].wbinormal;
    O.wposition = I[uCPID].wposition;
    O.uv_primary = I[uCPID].uv_primary;
    O.uv_secondary = I[uCPID].uv_secondary;
    O.uv_unique = I[uCPID].uv_unique;
    O.uv_extend = I[uCPID].uv_extend;
    O.vcolor = I[uCPID].vcolor;
    O.occlusion = I[uCPID].occlusion;
    return O;
}

// object 1882
MATERIAL_OUTPUT DS_MaterialPH(HS_PH_CONSTANT HSConstantData, const sampler I, float3 f3BarycentricCoords : SV_DomainLocation)
{
    MATERIAL_OUTPUT O = (MATERIAL_OUTPUT)0;
    float fU = f3BarycentricCoords.x;
    float fV = f3BarycentricCoords.y;
    float fW = f3BarycentricCoords.z;
    float3 f3Position;
    float3 f3Normal;
    O.uv_primary = I[0].uv_primary * fW + I[1].uv_primary * fU + I[2].uv_primary * fV;
    O.uv_secondary = I[0].uv_secondary * fW + I[1].uv_secondary * fU + I[2].uv_secondary * fV;
    O.uv_unique = I[0].uv_unique * fW + I[1].uv_unique * fU + I[2].uv_unique * fV;
    O.uv_extend = I[0].uv_extend * fW + I[1].uv_extend * fU + I[2].uv_extend * fV;
    uint gflags0 = I[0].gflags;
    uint gflags1 = I[1].gflags;
    uint gflags2 = I[2].gflags;
    float3 wpos = I[0].wposition * fW + I[1].wposition * fU + I[2].wposition * fV;
    float3 wnml = I[0].wnormal * fW + I[1].wnormal * fU + I[2].wnormal * fV;
    float3 ccpos;
    if (gflags0 & gflags1 | gflags1 & gflags2 | gflags2 & gflags0)
    {
        if (fU == 1 || fV == 1 || fW == 1)
        {
            ccpos = wpos;
        }
        else
        {
            float3 vv0 = normalize(I[1].wposition - I[0].wposition);
            float3 vv1 = normalize(I[2].wposition - I[1].wposition);
            float3 vv2 = normalize(I[0].wposition - I[2].wposition);
            float d0 = dot(wpos - I[0].wposition, vv0);
            float d1 = dot(wpos - I[1].wposition, vv1);
            float d2 = dot(wpos - I[2].wposition, vv2);
            float3 vpos0 = vv0 * d0 + I[0].wposition;
            float3 vpos1 = vv1 * d1 + I[1].wposition;
            float3 vpos2 = vv2 * d2 + I[2].wposition;
            float3 v0 = vpos1 - vpos0;
            float3 v1 = vpos2 - vpos0;
            float3 v2 = wpos - vpos0;
            float d00 = dot(v0, v0);
            float d01 = dot(v0, v1);
            float d11 = dot(v1, v1);
            float d20 = dot(v2, v0);
            float d21 = dot(v2, v1);
            float denom = d00 * d11 - d01 * d01;
            if (denom)
                denom = 1.0 / denom;
            float VV = saturate((d11 * d20 - d01 * d21) * denom);
            float WW = saturate((d00 * d21 - d01 * d20) * denom);
            float UU = 1.0 - VV - WW;
            float e0 = d0 * 1 / length(I[1].wposition - I[0].wposition);
            float e1 = d1 * 1 / length(I[2].wposition - I[1].wposition);
            float e2 = d2 * 1 / length(I[0].wposition - I[2].wposition);
            float3 c0 = wpos - dot(wpos - I[0].wposition, I[0].wnormal) * I[0].wnormal;
            float3 c1 = wpos - dot(wpos - I[1].wposition, I[1].wnormal) * I[1].wnormal;
            float3 c2 = wpos - dot(wpos - I[2].wposition, I[2].wnormal) * I[2].wnormal;
            float3 t0 = wpos - dot(wpos - I[0].wposition, I[0].gnormal) * I[0].gnormal;
            float3 t1 = wpos - dot(wpos - I[1].wposition, I[1].gnormal) * I[1].gnormal;
            float3 t2 = wpos - dot(wpos - I[2].wposition, I[2].gnormal) * I[2].gnormal;
            float3 cpos0 = c0 * (1.0 - e0) + c1 * e0;
            float3 cpos1 = c1 * (1.0 - e1) + c2 * e1;
            float3 cpos2 = c2 * (1.0 - e2) + c0 * e2;
            if (gflags0 & gflags1 & 7)
            {
                cpos0 = t0 * (1.0 - e0) + t1 * e0;
            }
            if (gflags1 & gflags2 & 7)
            {
                cpos1 = t1 * (1.0 - e1) + t2 * e1;
            }
            if (gflags0 & gflags2 & 7)
            {
                cpos2 = t2 * (1.0 - e2) + t0 * e2;
            }
            ccpos = cpos0 * UU + cpos1 * VV + cpos2 * WW;
        }
    }
    else
    {
        float3 c0 = wpos - dot(wpos - I[0].wposition, I[0].wnormal) * I[0].wnormal;
        float3 c1 = wpos - dot(wpos - I[1].wposition, I[1].wnormal) * I[1].wnormal;
        float3 c2 = wpos - dot(wpos - I[2].wposition, I[2].wnormal) * I[2].wnormal;
        ccpos = c0 * fW + c1 * fU + c2 * fV;
    }
    f3Position = lerp(wpos, ccpos, fPhongTessFactor);
    f3Normal = wnml;
    f3Normal = normalize(f3Normal);
    O.wtangent = I[0].wtangent * fW + I[1].wtangent * fU + I[2].wtangent * fV;
    O.wbinormal = I[0].wbinormal * fW + I[1].wbinormal * fU + I[2].wbinormal * fV;
    O.wposition = f3Position.xyz;
    O.vcolor = I[0].vcolor * fW + I[1].vcolor * fU + I[2].vcolor * fV;
    O.occlusion = I[0].occlusion * fW + I[1].occlusion * fU + I[2].occlusion * fV;
    O.position = FViewProj(f3Position.xyz, O.uv_unique);
    O.wnormal = f3Normal;
    return O;
}

// object 1883
HS_DM_CONSTANT HS_DMTrianglesConstant(sampler I)
{
    HS_DM_CONSTANT O = (HS_DM_CONSTANT)0;
    O.fTessFactor[0] = getAdaptiveFactor(I[2].wposition, I[2].wnormal, I[0].wposition, I[0].wnormal);
    O.fTessFactor[1] = getAdaptiveFactor(I[0].wposition, I[0].wnormal, I[1].wposition, I[1].wnormal);
    O.fTessFactor[2] = getAdaptiveFactor(I[1].wposition, I[1].wnormal, I[2].wposition, I[2].wnormal);
    O.fInsideTessFactor = (O.fTessFactor[0] + O.fTessFactor[1] + O.fTessFactor[2]) / 3;
    return O;
}

// object 1884
MATERIAL_HS_OUTPUT HS_MaterialDM(sampler I, uint uCPID : SV_OutputControlPointID)
{
    MATERIAL_HS_OUTPUT O = (MATERIAL_HS_OUTPUT)0;
    O.wnormal = I[uCPID].wnormal;
    O.wtangent = I[uCPID].wtangent;
    O.wbinormal = I[uCPID].wbinormal;
    O.wposition = I[uCPID].wposition;
    O.uv_primary = I[uCPID].uv_primary;
    O.uv_secondary = I[uCPID].uv_secondary;
    O.uv_unique = I[uCPID].uv_unique;
    O.uv_extend = I[uCPID].uv_extend;
    O.vcolor = I[uCPID].vcolor;
    O.occlusion = I[uCPID].occlusion;
    return O;
}

// object 1885
MATERIAL_OUTPUT DS_MaterialDM(HS_DM_CONSTANT HSConstantData, const sampler I, float3 f3BarycentricCoords : SV_DomainLocation)
{
    MATERIAL_OUTPUT O = (MATERIAL_OUTPUT)0;
    float fU = f3BarycentricCoords.x;
    float fV = f3BarycentricCoords.y;
    float fW = f3BarycentricCoords.z;
    float3 f3Position = I[0].wposition * fW + I[1].wposition * fU + I[2].wposition * fV;
    float3 f3Normal = I[0].wnormal * fW + I[1].wnormal * fU + I[2].wnormal * fV;
    O.uv_primary = I[0].uv_primary * fW + I[1].uv_primary * fU + I[2].uv_primary * fV;
    O.uv_secondary = I[0].uv_secondary * fW + I[1].uv_secondary * fU + I[2].uv_secondary * fV;
    O.uv_unique = I[0].uv_unique * fW + I[1].uv_unique * fU + I[2].uv_unique * fV;
    O.uv_extend = I[0].uv_extend * fW + I[1].uv_extend * fU + I[2].uv_extend * fV;
    f3Normal = normalize(f3Normal);
    float height = tDisplacementMap.SampleLevel(SSDisplacementMap, O.uv_secondary, 0).w - 0.5;
    f3Position.xyz += f3Normal * height * fDisplacementFactor;
    O.wtangent = I[0].wtangent * fW + I[1].wtangent * fU + I[2].wtangent * fV;
    O.wbinormal = I[0].wbinormal * fW + I[1].wbinormal * fU + I[2].wbinormal * fV;
    O.wposition = f3Position.xyz;
    O.vcolor = I[0].vcolor * fW + I[1].vcolor * fU + I[2].vcolor * fV;
    O.occlusion = I[0].occlusion * fW + I[1].occlusion * fU + I[2].occlusion * fV;
    O.position = FViewProj(f3Position.xyz, O.uv_unique);
    O.wnormal = f3Normal;
    return O;
}

// object 1886
MATERIAL_OUTPUT VS_MaterialStdCafeTes(MATERIAL_INPUT I, SWING_INPUT SWI, MORPH_INPUT MI, SOFTBODY_INPUT SI, LATTICE_DEFORM_INPUT LDI, INSTANCING_INPUT ISI, PROJECTION_INPUT VPI, int instance_id : SV_InstanceID = 0)
{
    MATERIAL_OUTPUT O = (MATERIAL_OUTPUT)0;
    float3 wpos = float3(0, 0, 0);
    float3 wn = float3(0, 0, 0);
    float3 wt = float3(0, 0, 0);
    float3 wb = float3(0, 0, 0);
    WORLD_COORDINATE_INPUT W = (WORLD_COORDINATE_INPUT)0;
    W.position = I.position;
    W.normal = I.normal;
    W.tangent = I.tangent;
    W.weights = I.weights;
    W.joints = I.joints;
    W.SWI = SWI;
    W.MI = MI;
    W.SI = SI;
    W.LDI = LDI;
    W.ISI = ISI;
    W.VPI = VPI;
    W.instance_id = instance_id;
    FWorldCoordinate(wpos, wn, wt, wb, W);
    FVertexDisplacement(wpos, wn, wt, wb, I.uv_primary, I.uv_secondary, I.uv_unique, I.uv_extend, I.tangent.w, I.occlusion);
    O.position = FViewProj(wpos, I.uv_unique);
    O.wnormal = normalize(wn);
    O.wtangent = wt;
    O.wbinormal = wb;
    O.wposition = wpos;
    O.uv_primary = FUVTransformPrimary(I.uv_primary);
    O.uv_secondary = FUVTransformSecondary(I.uv_secondary);
    O.uv_unique = FUVTransformUnique(I.uv_unique);
    O.uv_extend = FUVTransformExtend(I.uv_extend);
    O.vcolor = float4(FLinearColor(I.vcolor), I.valpha) * ISI.instance_color;
    O.occlusion = I.occlusion;
    O.attributes = FShaderAttributes(W);
    return O;
}

// object 1887
float3 FShadowBias()
{
    return float3(0, 0, 0);
}

// object 1888
float3 FShadowDepthBias()
{
    return fShadowLightDir * fShadowDepthBias;
}

// object 1889
float3 FShadowBiasDisable()
{
    return float3(0, 0, 0);
}

// object 1890
SHADOWCAST_OUTPUT VS_ShadowCast(MATERIAL_INPUT I, SWING_INPUT SWI, MORPH_INPUT MI, SOFTBODY_INPUT SI, LATTICE_DEFORM_INPUT LDI, INSTANCING_INPUT ISI, PROJECTION_INPUT VPI, int instance_id : SV_InstanceID = 0)
{
    SHADOWCAST_OUTPUT O = (SHADOWCAST_OUTPUT)0;
    float3 wpos = {0, 0, 0};
    float3 wn = {0, 0, 0};
    float3 wt = {0, 0, 0};
    float3 wb = {0, 0, 0};
    WORLD_COORDINATE_INPUT W = (WORLD_COORDINATE_INPUT)0;
    W.position = I.position;
    W.normal = I.normal;
    W.tangent = I.tangent;
    W.weights = I.weights;
    W.joints = I.joints;
    W.SWI = SWI;
    W.MI = MI;
    W.SI = SI;
    W.LDI = LDI;
    W.ISI = ISI;
    W.VPI = VPI;
    W.instance_id = instance_id;
    FWorldCoordinate(wpos, wn, wt, wb, W);
    FVertexDisplacement(wpos, wn, wt, wb, I.uv_primary, I.uv_secondary, I.uv_unique, I.uv_extend, I.tangent.w, I.occlusion);
    wpos += FShadowBias();
    float4 pos = mul(float4(wpos, 1), fViewProj);
    O.position = pos;
    O.wposition = wpos;
    O.uv_primary = FUVTransformPrimary(I.uv_primary);
    O.uv_secondary = FUVTransformSecondary(I.uv_secondary);
    O.uv_unique = FUVTransformUnique(I.uv_unique);
    O.uv_extend = FUVTransformExtend(I.uv_extend);
    O.vcolor = float4(FLinearColor(I.vcolor), I.valpha);
    return O;
}

// object 1891
float4 FShadowCast(float4 position, float3 wposition)
{
    return (float4)0;
}

// object 1892
float4 FShadowCastDepth(float4 position, float3 wposition)
{
    float d = position.z;
    float dz = (abs(ddx(d)) + abs(ddy(d))) * fShadowSlopeScaledDepthBias;
    d += dz;
    return float4(d, d * d, 0, 1);
}

// object 1893
float4 FShadowCastDistance(float4 position, float3 wposition)
{
    float d = distance(fShadowLightPos, wposition) * fShadowLightRangeInverse;
    return float4(d, d * d, 0, 1);
}

// object 1894
float4 FShadowCastUber(float4 position, float3 wposition)
{
    float Depth = position.z + (abs(ddx(position.z)) + abs(ddy(position.z))) * fShadowSlopeScaledDepthBias;
    float Distance = distance(fShadowLightPos, wposition) * fShadowLightRangeInverse;
    float d = Depth * fShadowCastDepth + Distance * fShadowCastDistance;
    return float4(d, d * d, 0, 1);
}

// object 1895
float4 PS_ShadowCast(SHADOWCAST_OUTPUT I) : SV_TARGET
{
    return FShadowCast(I.position, I.wposition);
}

// object 1896
float4 PS_ShadowCastTransparent(SHADOWCAST_OUTPUT I) : SV_TARGET
{
    MATERIAL_OUTPUT MO = (MATERIAL_OUTPUT)0;
    MO.position = I.position;
    MO.wnormal = float3(0, 1, 0);
    MO.wposition = 0;
    MO.wtangent = float3(1, 0, 0);
    MO.wbinormal = float3(0, 0, 1);
    MO.uv_primary = I.uv_primary;
    MO.uv_secondary = I.uv_secondary;
    MO.uv_unique = I.uv_unique;
    MO.uv_extend = I.uv_extend;
    MO.vcolor = I.vcolor;
    MO.occlusion = 0;
    MATERIAL_CONTEXT mc = createMaterialContext(MO, 1);
    mc = FAlbedo(mc);
    mc.transparency = FTransparency(mc);
    float alpha = FFinalCombinerNoFog(mc).w;
    clip(alpha - fShadowAlphaThreshold);
    return FShadowCast(I.position, I.wposition);
}

// object 1897
SYSTEM_DEPTHOUT PS_ShadowCastZOffset(SHADOWCAST_OUTPUT I)
{
    SYSTEM_DEPTHOUT sd = (SYSTEM_DEPTHOUT)0;
    MATERIAL_OUTPUT MO = (MATERIAL_OUTPUT)0;
    MO.position = I.position;
    MO.wnormal = float3(0, 1, 0);
    MO.wposition = 0;
    MO.wtangent = float3(1, 0, 0);
    MO.wbinormal = float3(0, 0, 1);
    MO.uv_primary = I.uv_primary;
    MO.uv_secondary = I.uv_secondary;
    MO.uv_unique = I.uv_unique;
    MO.uv_extend = I.uv_extend;
    MO.vcolor = I.vcolor;
    MO.occlusion = 0;
    MATERIAL_CONTEXT mc = createMaterialContext(MO, 1);
    I.position.z += tDepthBiasMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc)).x * fShadowDepthBiasTextureScale;
    (sd.depth = sd.color) = PS_ShadowCast(I);
    return sd;
}

// object 1898
SYSTEM_DEPTHOUT PS_ShadowCastTransparentZOffset(SHADOWCAST_OUTPUT I)
{
    SYSTEM_DEPTHOUT sd = (SYSTEM_DEPTHOUT)0;
    MATERIAL_OUTPUT MO = (MATERIAL_OUTPUT)0;
    MO.position = I.position;
    MO.wnormal = float3(0, 1, 0);
    MO.wposition = 0;
    MO.wtangent = float3(1, 0, 0);
    MO.wbinormal = float3(0, 0, 1);
    MO.uv_primary = I.uv_primary;
    MO.uv_secondary = I.uv_secondary;
    MO.uv_unique = I.uv_unique;
    MO.uv_extend = I.uv_extend;
    MO.vcolor = I.vcolor;
    MO.occlusion = 0;
    MATERIAL_CONTEXT mc = createMaterialContext(MO, 1);
    I.position.z += tDepthBiasMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc)).x * fShadowDepthBiasTextureScale;
    (sd.depth = sd.color) = PS_ShadowCastTransparent(I);
    return sd;
}

// object 1899
bool FShadowIsOutOfRange0(ShadowReceiveParam param, float3 wpos)
{
    return 0;
}

// object 1900
bool FShadowIsOutOfRange1(ShadowReceiveParam param, float3 wpos)
{
    return 0;
}

// object 1901
bool FShadowIsOutOfRange2(ShadowReceiveParam param, float3 wpos)
{
    return 0;
}

// object 1902
bool FShadowIsOutOfRange3(ShadowReceiveParam param, float3 wpos)
{
    return 0;
}

// object 1903
float FShadowLightFace0(ShadowReceiveParam param, float3 wpos, float3 wn)
{
    return 0.0;
}

// object 1904
float FShadowLightFace1(ShadowReceiveParam param, float3 wpos, float3 wn)
{
    return 0.0;
}

// object 1905
float FShadowLightFace2(ShadowReceiveParam param, float3 wpos, float3 wn)
{
    return 0.0;
}

// object 1906
float FShadowLightFace3(ShadowReceiveParam param, float3 wpos, float3 wn)
{
    return 0.0;
}

// object 1907
float FShadowReceiveFaceAttn0(ShadowReceiveParam param, float it, float dt)
{
    return it;
}

// object 1908
float FShadowReceiveFaceAttn1(ShadowReceiveParam param, float it, float dt)
{
    return it;
}

// object 1909
float FShadowReceiveFaceAttn2(ShadowReceiveParam param, float it, float dt)
{
    return it;
}

// object 1910
float FShadowReceiveFaceAttn3(ShadowReceiveParam param, float it, float dt)
{
    return it;
}

// object 1911
float FShadowReceiveAttn0(ShadowReceiveParam param, float3 wpos, float viewz)
{
    return 0.0;
}

// object 1912
float FShadowReceiveAttn1(ShadowReceiveParam param, float3 wpos, float viewz)
{
    return 0.0;
}

// object 1913
float FShadowReceiveAttn2(ShadowReceiveParam param, float3 wpos, float viewz)
{
    return 0.0;
}

// object 1914
float FShadowReceiveAttn3(ShadowReceiveParam param, float3 wpos, float viewz)
{
    return 0.0;
}

// object 1915
float FShadowReceiveRT0(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    return 0.0;
}

// object 1916
float FShadowReceiveRT1(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    return 0.0;
}

// object 1917
float FShadowReceiveRT2(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    return 0.0;
}

// object 1918
float FShadowReceiveRT3(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    return 0.0;
}

// object 1919
float FShadowFilter0(ShadowReceiveContext context, ShadowReceiveParam param, float2 uv, float z)
{
    return 0.0;
}

// object 1920
float FShadowFilter1(ShadowReceiveContext context, ShadowReceiveParam param, float2 uv, float z)
{
    return 0.0;
}

// object 1921
float FShadowFilter2(ShadowReceiveContext context, ShadowReceiveParam param, float2 uv, float z)
{
    return 0.0;
}

// object 1922
float FShadowFilter3(ShadowReceiveContext context, ShadowReceiveParam param, float2 uv, float z)
{
    return 0.0;
}

// object 1923
float FShadowFilterPoint0(ShadowReceiveContext context, ShadowReceiveParam param, float3 dir, float z)
{
    return 0.0;
}

// object 1924
float FShadowFilterPoint1(ShadowReceiveContext context, ShadowReceiveParam param, float3 dir, float z)
{
    return 0.0;
}

// object 1925
float FShadowFilterPoint2(ShadowReceiveContext context, ShadowReceiveParam param, float3 dir, float z)
{
    return 0.0;
}

// object 1926
float FShadowFilterPoint3(ShadowReceiveContext context, ShadowReceiveParam param, float3 dir, float z)
{
    return 0.0;
}

// object 1927
float FShadowFilterMulti(ShadowReceiveContext context, ShadowReceiveParam param, float2 uv, float z)
{
    float it = 0.0;
    if (context.bShadowSelector.x)
    {
        it = FShadowFilter0(context, param, uv, z);
    }
    else
        if (context.bShadowSelector.y)
        {
            it = FShadowFilter1(context, param, uv, z);
        }
        else
            if (context.bShadowSelector.z)
            {
                it = FShadowFilter2(context, param, uv, z);
            }
            else
                if (context.bShadowSelector.w)
                {
                    it = FShadowFilter3(context, param, uv, z);
                }
    return it;
}

// object 1928
float FShadowFilterPointMulti(ShadowReceiveContext context, ShadowReceiveParam param, float3 dir, float z)
{
    float it = 0.0;
    if (context.bShadowSelector.x)
    {
        it = FShadowFilterPoint0(context, param, dir, z);
    }
    else
        if (context.bShadowSelector.y)
        {
            it = FShadowFilterPoint1(context, param, dir, z);
        }
        else
            if (context.bShadowSelector.z)
            {
                it = FShadowFilterPoint2(context, param, dir, z);
            }
            else
                if (context.bShadowSelector.w)
                {
                    it = FShadowFilterPoint3(context, param, dir, z);
                }
    return it;
}

// object 1929
float FShadowMultipleReceiveRT(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float4 t_near = mul(float4(I.wposition, 1), param.fShadowProjectNear);
    float3 t_pos = t_near.xyz / t_near.w;
    float it = 0;
    if (all(t_pos.xyz > 0) && all(t_pos.xyz < 1))
    {
        it = FShadowFilterMulti(context, param, t_pos.xy, t_pos.z);
    }
    return it;
}

// object 1930
float FShadowMultiReceiveCascadeSSMRT(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float it = 0;
    [branch] if (I.viewz < param.fShadowRange.z)
    {
        float3 sloped_pos = I.wposition;
        float3 t0 = mul(float4(sloped_pos, 1), param.fShadowProjectNear).xyz;
        float3 t1 = mul(float4(sloped_pos, 1), param.fShadowProjectMiddle).xyz;
        float3 t2 = mul(float4(sloped_pos, 1), param.fShadowProjectFar).xyz;
        bool b0 = all(abs(t0.xy - float2(0.5, 0.5 / 3.0)) < float2(0.4975, 0.4975 / 3.0));
        bool b1 = all(abs(t1.xy - float2(0.5, 1.5 / 3.0)) < float2(0.4975, 0.4975 / 3.0));
        float3 texcoord = b0 ? t0 : (b1 ? t1 : t2);
        it = FShadowFilterMulti(context, param, texcoord.xy, texcoord.z);
    }
    return it;
}

// object 1931
float FShadowMultiReceiveSmoothCascadeSSMRT(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float it = 0;
    [branch] if (I.viewz < param.fShadowRange.z)
    {
        float3 sloped_pos = I.wposition;
        float3 t0 = mul(float4(sloped_pos, 1), param.fShadowProjectNear).xyz;
        float3 t1 = mul(float4(sloped_pos, 1), param.fShadowProjectMiddle).xyz;
        float3 t2 = mul(float4(sloped_pos, 1), param.fShadowProjectFar).xyz;
        float2 tr0 = abs(float2(1.0, 3.0) * t0.xy - float2(0.5, 0.5));
        float2 tr1 = abs(float2(1.0, 3.0) * t1.xy - float2(0.5, 1.5));
        float2 tr2 = abs(float2(1.0, 3.0) * t2.xy - float2(0.5, 2.5));
        bool b0 = all(tr0 < float2(0.4975, 0.4975));
        bool b1 = all(tr1 < float2(0.4975, 0.4975));
        float2 tr = b0 ? tr0 : (b1 ? tr1 : tr2);
        float3 texcoord0 = b0 ? t0 : (b1 ? t1 : t2);
        float3 texcoord1 = b0 ? t1 : t2;
        float it0 = FShadowFilterMulti(context, param, texcoord0.xy, texcoord0.z);
        float it1 = FShadowFilterMulti(context, param, texcoord1.xy, texcoord1.z);
        float k = saturate(8.0 - max(tr.x, tr.y) * (8.0 / 0.4975));
        it = lerp(it1, it0, k);
    }
    return it;
}

// object 1932
float FShadowMultiReceiveLSMRT(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float it = 0;
    [branch] if (I.viewz < param.fShadowRange.x)
    {
        float3 sloped_pos = I.wposition - I.viewz * param.fShadowLightDir * param.fShadowDistanceScaledDepthBias;
        float4 t_near = mul(float4(sloped_pos, 1), param.fShadowProjectNear);
        float3 t_pos = t_near.xyz / t_near.w;
        it = FShadowFilterMulti(context, param, t_pos.xy, t_pos.z);
    }
    return it;
}

// object 1933
float FShadowMultiReceiveCascadeLSMRT(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float it = 0;
    [branch] if (I.viewz < param.fShadowRange.z)
    {
        float3 sloped_pos = I.wposition - I.viewz * param.fShadowLightDir * param.fShadowDistanceScaledDepthBias;
        float4 t0 = mul(float4(sloped_pos, 1), param.fShadowProjectNear);
        float4 t1 = mul(float4(sloped_pos, 1), param.fShadowProjectMiddle);
        float4 t2 = mul(float4(sloped_pos, 1), param.fShadowProjectFar);
        bool2 b = I.viewz.xx < param.fShadowRange.xy;
        float4 texcoord = b.x ? t0 : (b.y ? t1 : t2);
        texcoord.xyz /= texcoord.w;
        it = FShadowFilterMulti(context, param, texcoord.xy, texcoord.z);
    }
    return it;
}

// object 1934
float FShadowMultiReceiveSmoothCascadeLSMRT(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float it = 0;
    [branch] if (I.viewz < param.fShadowRange.z)
    {
        float3 c = smoothstep(param.fShadowRange.xyz, param.fShadowRange.xyz * 0.9, I.viewz);
        c = c * float3(1.0, 1.0 - c.xy);
        float3 sloped_pos = I.wposition - I.viewz * param.fShadowLightDir * param.fShadowDistanceScaledDepthBias;
        [branch] if (c.x > 0)
        {
            float4 pos = mul(float4(sloped_pos, 1), param.fShadowProjectNear);
            float3 t_near = pos.xyz / pos.w;
            it += FShadowFilterMulti(context, param, t_near.xy, t_near.z) * c.x;
        }
        [branch] if (c.y > 0)
        {
            float4 pos = mul(float4(sloped_pos, 1), param.fShadowProjectMiddle);
            float3 t_middle = pos.xyz / pos.w;
            it += FShadowFilterMulti(context, param, t_middle.xy, t_middle.z) * c.y;
        }
        [branch] if (c.z > 0)
        {
            float4 pos = mul(float4(sloped_pos, 1), param.fShadowProjectFar);
            float3 t_far = pos.xyz / pos.w;
            it += FShadowFilterMulti(context, param, t_far.xy, t_far.z) * c.z;
        }
    }
    return it;
}

// object 1935
float FShadowMultiReceiveSpotVSMRT(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float4 pos = mul(float4(I.wposition, 1), param.fShadowProjectNear);
    float3 t_pos = pos.xyz / pos.w;
    float d = distance(param.fShadowLightPos, I.wposition) * param.fShadowLightRangeInverse;
    float it = FShadowFilterMulti(context, param, t_pos.xy, d);
    return it;
}

// object 1936
float FShadowMultiReceivePoint(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    float z = distance(I.wposition, param.fShadowLightPos) - param.fShadowDistanceBias;
    float3 dir = I.wposition - param.fShadowLightPos;
    return FShadowFilterPointMulti(context, param, dir, z * param.fShadowLightRangeInverse);
}

// object 1937
MATERIAL_CONTEXT FLightMaskShadowMultiRT0(MATERIAL_CONTEXT mc)
{
    float2 t = 0.0;
    {
        SHADOWRECEIVE_OUTPUT S = (SHADOWRECEIVE_OUTPUT)0.0;
        S.wposition = mc.wposition;
        S.wnormal = mc.normal;
        S.viewz = mc.svposition.w;
        ShadowReceiveParam param = sShadowReceiveParam0;
        ShadowReceiveContext context;
        context.bShadowSelector.xyzw = 0;
        context.bShadowSelector[0] = 1;
        float it;
        if (FShadowIsOutOfRange0(param, S.wposition))
        {
            it = 0.0;
        }
        else
        {
            float lface = FShadowLightFace0(param, S.wposition, S.wnormal);
            if (lface < 0)
            {
                it = FShadowReceiveFaceAttn0(param, 0, 0);
            }
            else
            {
                it = FShadowReceiveRT0(context, param, S);
                it = FShadowReceiveFaceAttn0(param, it, lface);
            }
            it *= FShadowReceiveAttn0(param, S.wposition, S.viewz * param.fShadowRange.w);
        }
        t.x = it;
    }
    {
        SHADOWRECEIVE_OUTPUT S = (SHADOWRECEIVE_OUTPUT)0.0;
        S.wposition = mc.wposition;
        S.wnormal = mc.normal;
        S.viewz = mc.svposition.w;
        ShadowReceiveParam param = sShadowReceiveParam1;
        ShadowReceiveContext context;
        context.bShadowSelector.xyzw = 0;
        context.bShadowSelector[1] = 1;
        float it;
        if (FShadowIsOutOfRange1(param, S.wposition))
        {
            it = 0.0;
        }
        else
        {
            float lface = FShadowLightFace1(param, S.wposition, S.wnormal);
            if (lface < 0)
            {
                it = FShadowReceiveFaceAttn1(param, 0, 0);
            }
            else
            {
                it = FShadowReceiveRT1(context, param, S);
                it = FShadowReceiveFaceAttn1(param, it, lface);
            }
            it *= FShadowReceiveAttn1(param, S.wposition, S.viewz * param.fShadowRange.w);
        }
        t.y = it;
    }
    float mask = max(t.x, t.y);
    mc.light_mask = float2(max(mask, fLightMask.x), 0.0);
    return mc;
}

// object 1938
MATERIAL_CONTEXT FLightMaskShadowMultiRT1(MATERIAL_CONTEXT mc)
{
    float2 t = 0.0;
    {
        SHADOWRECEIVE_OUTPUT S = (SHADOWRECEIVE_OUTPUT)0.0;
        S.wposition = mc.wposition;
        S.wnormal = mc.normal;
        S.viewz = mc.svposition.w;
        ShadowReceiveParam param = sShadowReceiveParam2;
        ShadowReceiveContext context;
        context.bShadowSelector.xyzw = 0;
        context.bShadowSelector[2] = 1;
        float it;
        if (FShadowIsOutOfRange2(param, S.wposition))
        {
            it = 0.0;
        }
        else
        {
            float lface = FShadowLightFace2(param, S.wposition, S.wnormal);
            if (lface < 0)
            {
                it = FShadowReceiveFaceAttn2(param, 0, 0);
            }
            else
            {
                it = FShadowReceiveRT2(context, param, S);
                it = FShadowReceiveFaceAttn2(param, it, lface);
            }
            it *= FShadowReceiveAttn2(param, S.wposition, S.viewz * param.fShadowRange.w);
        }
        t.x = it;
    }
    {
        SHADOWRECEIVE_OUTPUT S = (SHADOWRECEIVE_OUTPUT)0.0;
        S.wposition = mc.wposition;
        S.wnormal = mc.normal;
        S.viewz = mc.svposition.w;
        ShadowReceiveParam param = sShadowReceiveParam3;
        ShadowReceiveContext context;
        context.bShadowSelector.xyzw = 0;
        context.bShadowSelector[3] = 1;
        float it;
        if (FShadowIsOutOfRange3(param, S.wposition))
        {
            it = 0.0;
        }
        else
        {
            float lface = FShadowLightFace3(param, S.wposition, S.wnormal);
            if (lface < 0)
            {
                it = FShadowReceiveFaceAttn3(param, 0, 0);
            }
            else
            {
                it = FShadowReceiveRT3(context, param, S);
                it = FShadowReceiveFaceAttn3(param, it, lface);
            }
            it *= FShadowReceiveAttn3(param, S.wposition, S.viewz * param.fShadowRange.w);
        }
        t.y = it;
    }
    float mask = max(t.x, t.y);
    mc.light_mask = float2(0.0, max(mask, fLightMask.y));
    return mc;
}

// object 1939
MATERIAL_CONTEXT FLightMaskShadowMultiRT01(MATERIAL_CONTEXT mc)
{
    float4 t = 0.0;
    {
        SHADOWRECEIVE_OUTPUT S = (SHADOWRECEIVE_OUTPUT)0.0;
        S.wposition = mc.wposition;
        S.wnormal = mc.normal;
        S.viewz = mc.svposition.w;
        ShadowReceiveParam param = sShadowReceiveParam0;
        ShadowReceiveContext context;
        context.bShadowSelector.xyzw = 0;
        context.bShadowSelector[0] = 1;
        float it;
        if (FShadowIsOutOfRange0(param, S.wposition))
        {
            it = 0.0;
        }
        else
        {
            float lface = FShadowLightFace0(param, S.wposition, S.wnormal);
            if (lface < 0)
            {
                it = FShadowReceiveFaceAttn0(param, 0, 0);
            }
            else
            {
                it = FShadowReceiveRT0(context, param, S);
                it = FShadowReceiveFaceAttn0(param, it, lface);
            }
            it *= FShadowReceiveAttn0(param, S.wposition, S.viewz * param.fShadowRange.w);
        }
        t.x = it;
    }
    {
        SHADOWRECEIVE_OUTPUT S = (SHADOWRECEIVE_OUTPUT)0.0;
        S.wposition = mc.wposition;
        S.wnormal = mc.normal;
        S.viewz = mc.svposition.w;
        ShadowReceiveParam param = sShadowReceiveParam1;
        ShadowReceiveContext context;
        context.bShadowSelector.xyzw = 0;
        context.bShadowSelector[1] = 1;
        float it;
        if (FShadowIsOutOfRange1(param, S.wposition))
        {
            it = 0.0;
        }
        else
        {
            float lface = FShadowLightFace1(param, S.wposition, S.wnormal);
            if (lface < 0)
            {
                it = FShadowReceiveFaceAttn1(param, 0, 0);
            }
            else
            {
                it = FShadowReceiveRT1(context, param, S);
                it = FShadowReceiveFaceAttn1(param, it, lface);
            }
            it *= FShadowReceiveAttn1(param, S.wposition, S.viewz * param.fShadowRange.w);
        }
        t.y = it;
    }
    {
        SHADOWRECEIVE_OUTPUT S = (SHADOWRECEIVE_OUTPUT)0.0;
        S.wposition = mc.wposition;
        S.wnormal = mc.normal;
        S.viewz = mc.svposition.w;
        ShadowReceiveParam param = sShadowReceiveParam2;
        ShadowReceiveContext context;
        context.bShadowSelector.xyzw = 0;
        context.bShadowSelector[2] = 1;
        float it;
        if (FShadowIsOutOfRange2(param, S.wposition))
        {
            it = 0.0;
        }
        else
        {
            float lface = FShadowLightFace2(param, S.wposition, S.wnormal);
            if (lface < 0)
            {
                it = FShadowReceiveFaceAttn2(param, 0, 0);
            }
            else
            {
                it = FShadowReceiveRT2(context, param, S);
                it = FShadowReceiveFaceAttn2(param, it, lface);
            }
            it *= FShadowReceiveAttn2(param, S.wposition, S.viewz * param.fShadowRange.w);
        }
        t.z = it;
    }
    {
        SHADOWRECEIVE_OUTPUT S = (SHADOWRECEIVE_OUTPUT)0.0;
        S.wposition = mc.wposition;
        S.wnormal = mc.normal;
        S.viewz = mc.svposition.w;
        ShadowReceiveParam param = sShadowReceiveParam3;
        ShadowReceiveContext context;
        context.bShadowSelector.xyzw = 0;
        context.bShadowSelector[3] = 1;
        float it;
        if (FShadowIsOutOfRange3(param, S.wposition))
        {
            it = 0.0;
        }
        else
        {
            float lface = FShadowLightFace3(param, S.wposition, S.wnormal);
            if (lface < 0)
            {
                it = FShadowReceiveFaceAttn3(param, 0, 0);
            }
            else
            {
                it = FShadowReceiveRT3(context, param, S);
                it = FShadowReceiveFaceAttn3(param, it, lface);
            }
            it *= FShadowReceiveAttn3(param, S.wposition, S.viewz * param.fShadowRange.w);
        }
        t.w = it;
    }
    float2 mask = float2(max(t.x, t.y), max(t.z, t.w));
    mc.light_mask = max(mask, fLightMask);
    return mc;
}

// object 1940
float4 FGaussianFilterH(FILTER_INPUT I)
{
    float4 color = (float4)0;
    for (int i = 0; i < FSampleCount(); ++i)
    {
        float2 uv = clamp(I.texcoord + float2(fFilterSampleOffsets[i], 0), fFilterUVMin, fFilterUVMax);
        float4 c = tBaseMap.Sample(SSFilter, uv);
        color += c * fFilterSampleWeights[i];
    }
    return color;
}

// object 1941
float4 FGaussianFilterV(FILTER_INPUT I)
{
    float4 color = (float4)0;
    for (int i = 0; i < FSampleCount(); ++i)
    {
        float2 uv = clamp(I.texcoord + float2(0, fFilterSampleOffsets[i]), fFilterUVMin, fFilterUVMax);
        float4 c = tBaseMap.Sample(SSFilter, uv);
        color += c * fFilterSampleWeights[i];
    }
    return color;
}

// object 1942
float FIntensityWeight(float4 center, float4 current)
{
    float l = abs(center.x - current.x);
    return tDispersionMap.Sample(SSLinear, l).x;
}

// object 1943
float FIntensityWeightGrayScale(float4 center, float4 current)
{
    float l = abs(center.x - current.x);
    return tDispersionMap.Sample(SSLinear, l).x;
}

// object 1944
float FIntensityWeightRGB(float4 center, float4 current)
{
    float3 d = center.xyz - current.xyz;
    float l = length(d);
    return tDispersionMap.Sample(SSLinear, l).x;
}

// object 1945
float FIntensityWeightRGBA(float4 center, float4 current)
{
    float4 d = center - current;
    float l = length(d);
    return tDispersionMap.Sample(SSLinear, l).x;
}

// object 1946
float4 FDispersionMap(float2 texcoord)
{
    float w = exp(-0.5 * texcoord.x * texcoord.x * 3 / fIntensityDispersion);
    return w;
}

// object 1947
float4 FBilateralFilterH(FILTER_INPUT I)
{
    float4 center = tBaseMap.Sample(SSFilter, I.texcoord);
    float4 color = 0;
    float s = 0;
    for (int i = 0; i < FSampleCount(); ++i)
    {
        float2 uv;
        float4 c;
        float w;
        uv = clamp(I.texcoord + float2(fFilterSampleOffsets[i], 0), fFilterUVMin, fFilterUVMax);
        c = tBaseMap.Sample(SSFilter, uv);
        w = FIntensityWeight(center, c) * fFilterSampleWeights[i];
        s += w;
        color += c * w;
    }
    return color / s;
}

// object 1948
float4 FBilateralFilterV(FILTER_INPUT I)
{
    float4 center = tBaseMap.Sample(SSFilter, I.texcoord);
    float4 color = 0;
    float s = 0;
    for (int i = 0; i < FSampleCount(); ++i)
    {
        float2 uv;
        float4 c;
        float w;
        uv = clamp(I.texcoord + float2(0, fFilterSampleOffsets[i]), fFilterUVMin, fFilterUVMax);
        c = tBaseMap.Sample(SSFilter, uv);
        w = FIntensityWeight(center, c) * fFilterSampleWeights[i];
        s += w;
        color += c * w;
    }
    return color / s;
}

// object 1949
float convZValue(float z)
{
    const float d_pi_2048 = 3.1415927 / 2048.0;
    return z * d_pi_2048;
}

// object 1950
float2 FClampSceneUV(float2 uv)
{
    return uv;
}

// object 1951
float2 FClampSceneUVClip(float2 uv)
{
    float2 min_uv = fPrimSceneUVClamp.xy;
    float2 max_uv = fPrimSceneUVClamp.zw;
    float2 clamp_uv = clamp(uv, min_uv, max_uv);
    return clamp_uv;
}

// object 1952
float2 FClampSceneUVSmooth(float2 uv)
{
    float2 one_uv = float2(1.0, 1.0);
    float2 min_th_uv = fPrimSceneUVClamp.xy - float2(fPrimSceneClampRange, fPrimSceneClampRange);
    float2 max_th_uv = fPrimSceneUVClamp.zw + float2(fPrimSceneClampRange, fPrimSceneClampRange);
    float2 min_uv = fPrimSceneUVClamp.xy + float2(fPrimSceneClampRange, fPrimSceneClampRange);
    float2 max_uv = fPrimSceneUVClamp.zw - float2(fPrimSceneClampRange, fPrimSceneClampRange);
    float2 clamp_uv = clamp(uv, min_uv, max_uv);
    float2 clamp_min = (one_uv - smoothstep(min_th_uv, min_uv, uv)) * fPrimSceneClampRange;
    float2 clamp_max = smoothstep(max_uv, max_th_uv, uv) * fPrimSceneClampRange;
    return clamp_uv - clamp_min + clamp_max;
}

// object 1953
float4 FPrimitiveSample(float2 uv, float2 dx, float2 dy)
{
    return float4(0.0, 0.0, 0.0, 0.0);
}

// object 1954
float4 FPrimitiveSampleNoTexture(float2 uv, float2 dx, float2 dy)
{
    return float4(1.0, 1.0, 1.0, 1.0);
}

// object 1955
float4 FPrimitiveSampleBaseMap(float2 uv, float2 dx, float2 dy)
{
    return tBaseMap.Sample(SSWrapPoint, uv);
}

// object 1956
float4 FPrimitiveSampleBaseMapParalax(float2 uv, float2 dx, float2 dy)
{
    return tBaseMap.SampleGrad(SSWrapPoint, uv, dx, dy);
}

// object 1957
float4 FPrimitiveSampleBaseMapLin(float2 uv, float2 dx, float2 dy)
{
    return tBaseMap.Sample(SSWrapLinear, uv);
}

// object 1958
float4 FPrimitiveSampleBaseMapParalaxLin(float2 uv, float2 dx, float2 dy)
{
    return tBaseMap.SampleGrad(SSWrapLinear, uv, dx, dy);
}

// object 1959
float FPrimitiveSampleAlphaMap(float alpha, float2 uv, float2 dx, float2 dy)
{
    return alpha;
}

// object 1960
float FPrimitiveSampleAlphaMapPoint(float alpha, float2 uv, float2 dx, float2 dy)
{
    return tPrimAlphaMap.Sample(SSWrapPoint, uv).x;
}

// object 1961
float FPrimitiveSampleAlphaMapParallaxPoint(float alpha, float2 uv, float2 dx, float2 dy)
{
    return tPrimAlphaMap.SampleGrad(SSWrapPoint, uv, dx, dy).x;
}

// object 1962
float FPrimitiveSampleAlphaMapLin(float alpha, float2 uv, float2 dx, float2 dy)
{
    return tPrimAlphaMap.Sample(SSWrapLinear, uv).x;
}

// object 1963
float FPrimitiveSampleAlphaMapParallaxLin(float alpha, float2 uv, float2 dx, float2 dy)
{
    return tPrimAlphaMap.SampleGrad(SSWrapLinear, uv, dx, dy).x;
}

// object 1964
float4 FPrimitiveOcclusionSphere()
{
    return fPrimOcclusionSphere;
}

// object 1965
float4 FPrimitiveOcclusionLensFlare()
{
    return fPrimLensFlareOccSphere;
}

// object 1966
float FPrimitiveOcclusionFactor(inout float2 ouv, inout float2 ouvx, inout float2 ouvy, inout float2 od, inout float oz)
{
    return 1.0;
}

// object 1967
float FPrimitiveOcclusionFactorDefault(inout float2 ouv, inout float2 ouvx, inout float2 ouvy, inout float2 od, inout float oz)
{
    float4 sphere = FPrimitiveOcclusionSphere();
    float4 osph0 = float4(sphere.xyz + fViewI[0].xyz * sphere.w, 1.0);
    float4 osph1 = float4(sphere.xyz + fViewI[1].xyz * sphere.w, 1.0);
    float4 osph2 = float4(sphere.xyz + fViewI[2].xyz * sphere.w, 1.0);
    float4 opos = mul(osph2, fViewProj);
    float4 oposx = mul(osph0, fViewProj);
    float4 oposy = mul(osph1, fViewProj);
    float odepth = 1.0;
    float2 touv;
    float2 touvx;
    float2 touvy;
    float2 tod;
    float2 lt;
    float2 rb;
    opos.xyz /= opos.w;
    touv = (opos.xy + fScreenOffset) * fScreenScale;
    oposx.xyz /= oposx.w;
    touvx = (oposx.xy + fScreenOffset) * fScreenScale;
    oposy.xyz /= oposy.w;
    touvy = (oposy.xy + fScreenOffset) * fScreenScale;
    tod = float2(touv.x - touvx.x, touv.y - touvy.y) * 0.5;
    lt = (float2(-0.99, 0.99) + fScreenOffset) * fScreenScale;
    rb = (float2(0.99, -0.99) + fScreenOffset) * fScreenScale;
    odepth = tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 0.0, lt.x, rb.x), clamp(touv.y + tod.y * 0.0, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 1.0, lt.x, rb.x), clamp(touv.y + tod.y * 0.0, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * -1.0, lt.x, rb.x), clamp(touv.y + tod.y * 0.0, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 0.0, lt.x, rb.x), clamp(touv.y + tod.y * -1.0, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 0.0, lt.x, rb.x), clamp(touv.y + tod.y * 1.0, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 0.7, lt.x, rb.x), clamp(touv.y + tod.y * 0.7, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * -0.7, lt.x, rb.x), clamp(touv.y + tod.y * 0.7, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 0.7, lt.x, rb.x), clamp(touv.y + tod.y * -0.7, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * -0.7, lt.x, rb.x), clamp(touv.y + tod.y * -0.7, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 2.0, lt.x, rb.x), clamp(touv.y + tod.y * 0.0, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * -2.0, lt.x, rb.x), clamp(touv.y + tod.y * 0.0, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 0.0, lt.x, rb.x), clamp(touv.y + tod.y * -2.0, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 0.0, lt.x, rb.x), clamp(touv.y + tod.y * 2.0, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 1.4, lt.x, rb.x), clamp(touv.y + tod.y * 1.4, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * -1.4, lt.x, rb.x), clamp(touv.y + tod.y * 1.4, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 1.4, lt.x, rb.x), clamp(touv.y + tod.y * -1.4, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * -1.4, lt.x, rb.x), clamp(touv.y + tod.y * -1.4, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 1.72, lt.x, rb.x), clamp(touv.y + tod.y * 1.0, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * -1.72, lt.x, rb.x), clamp(touv.y + tod.y * 1.0, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 1.0, lt.x, rb.x), clamp(touv.y + tod.y * 1.72, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * -1.0, lt.x, rb.x), clamp(touv.y + tod.y * 1.72, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 1.72, lt.x, rb.x), clamp(touv.y + tod.y * -1.0, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * -1.72, lt.x, rb.x), clamp(touv.y + tod.y * -1.0, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 1.0, lt.x, rb.x), clamp(touv.y + tod.y * -1.72, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * -1.0, lt.x, rb.x), clamp(touv.y + tod.y * -1.72, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth *= 1.0 / 25.0;
    return odepth;
}

// object 1968
float FPrimitiveOcclusionFactorOccMap(inout float2 ouv, inout float2 ouvx, inout float2 ouvy, inout float2 od, inout float oz)
{
    float4 sphere = FPrimitiveOcclusionSphere();
    float4 osph0 = float4(sphere.xyz + fViewI[0].xyz * sphere.w, 1.0);
    float4 osph1 = float4(sphere.xyz + fViewI[1].xyz * sphere.w, 1.0);
    float4 osph2 = float4(sphere.xyz + fViewI[2].xyz * sphere.w, 1.0);
    float4 opos = mul(osph2, fViewProj);
    float4 oposx = mul(osph0, fViewProj);
    float4 oposy = mul(osph1, fViewProj);
    float odepth = 1.0;
    float2 touv;
    float2 touvx;
    float2 touvy;
    float2 tod;
    float2 lt;
    float2 rb;
    opos.xyz /= opos.w;
    touv = (opos.xy + fScreenOffset) * fScreenScale;
    oposx.xyz /= oposx.w;
    touvx = (oposx.xy + fScreenOffset) * fScreenScale;
    oposy.xyz /= oposy.w;
    touvy = (oposy.xy + fScreenOffset) * fScreenScale;
    tod = float2(touv.x - touvx.x, touv.y - touvy.y) * 0.5;
    lt = (float2(-0.99, 0.99) + fScreenOffset) * fScreenScale;
    rb = (float2(0.99, -0.99) + fScreenOffset) * fScreenScale;
    odepth = tOcclusionDepth.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 0.0, lt.x, rb.x), clamp(touv.y + tod.y * 0.0, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tOcclusionDepth.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 1.0, lt.x, rb.x), clamp(touv.y + tod.y * 0.0, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tOcclusionDepth.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * -1.0, lt.x, rb.x), clamp(touv.y + tod.y * 0.0, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tOcclusionDepth.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 0.0, lt.x, rb.x), clamp(touv.y + tod.y * -1.0, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tOcclusionDepth.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 0.0, lt.x, rb.x), clamp(touv.y + tod.y * 1.0, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tOcclusionDepth.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 0.7, lt.x, rb.x), clamp(touv.y + tod.y * 0.7, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tOcclusionDepth.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * -0.7, lt.x, rb.x), clamp(touv.y + tod.y * 0.7, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tOcclusionDepth.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 0.7, lt.x, rb.x), clamp(touv.y + tod.y * -0.7, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tOcclusionDepth.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * -0.7, lt.x, rb.x), clamp(touv.y + tod.y * -0.7, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tOcclusionDepth.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 2.0, lt.x, rb.x), clamp(touv.y + tod.y * 0.0, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tOcclusionDepth.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * -2.0, lt.x, rb.x), clamp(touv.y + tod.y * 0.0, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tOcclusionDepth.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 0.0, lt.x, rb.x), clamp(touv.y + tod.y * -2.0, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tOcclusionDepth.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 0.0, lt.x, rb.x), clamp(touv.y + tod.y * 2.0, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tOcclusionDepth.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 1.4, lt.x, rb.x), clamp(touv.y + tod.y * 1.4, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tOcclusionDepth.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * -1.4, lt.x, rb.x), clamp(touv.y + tod.y * 1.4, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tOcclusionDepth.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 1.4, lt.x, rb.x), clamp(touv.y + tod.y * -1.4, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tOcclusionDepth.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * -1.4, lt.x, rb.x), clamp(touv.y + tod.y * -1.4, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tOcclusionDepth.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 1.72, lt.x, rb.x), clamp(touv.y + tod.y * 1.0, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tOcclusionDepth.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * -1.72, lt.x, rb.x), clamp(touv.y + tod.y * 1.0, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tOcclusionDepth.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 1.0, lt.x, rb.x), clamp(touv.y + tod.y * 1.72, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tOcclusionDepth.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * -1.0, lt.x, rb.x), clamp(touv.y + tod.y * 1.72, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tOcclusionDepth.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 1.72, lt.x, rb.x), clamp(touv.y + tod.y * -1.0, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tOcclusionDepth.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * -1.72, lt.x, rb.x), clamp(touv.y + tod.y * -1.0, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tOcclusionDepth.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * 1.0, lt.x, rb.x), clamp(touv.y + tod.y * -1.72, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth += tOcclusionDepth.SampleLevel(SSPrimOcclusionMap, float2(clamp(touv.x + tod.x * -1.0, lt.x, rb.x), clamp(touv.y + tod.y * -1.72, lt.y, rb.y)), 0.0).x > opos.z ? 1.0 : 0.0;
    odepth *= 1.0 / 25.0;
    return odepth;
}

// object 1969
float FPrimitiveOcclusionFactorPS(inout float2 ouv, inout float2 ouvx, inout float2 ouvy, inout float2 od, inout float oz)
{
    float4 sphere = FPrimitiveOcclusionSphere();
    float4 osph0 = float4(sphere.xyz + fViewI[0].xyz * sphere.w, 1.0);
    float4 osph1 = float4(sphere.xyz + fViewI[1].xyz * sphere.w, 1.0);
    float4 osph2 = float4(sphere.xyz + fViewI[2].xyz * sphere.w, 1.0);
    float4 opos = mul(osph2, fViewProj);
    float4 oposx = mul(osph0, fViewProj);
    float4 oposy = mul(osph1, fViewProj);
    opos.xyz /= opos.w;
    ouv = (opos.xy + fScreenOffset) * fScreenScale;
    oposx.xyz /= oposx.w;
    ouvx = (oposx.xy + fScreenOffset) * fScreenScale;
    oposy.xyz /= oposy.w;
    ouvy = (oposy.xy + fScreenOffset) * fScreenScale;
    od = float2(ouv.x - ouvx.x, ouv.y - ouvy.y) * 0.5;
    oz = opos.z;
    return 1.0;
}

// object 1970
float FPrimitivePSOcclusion(float alpha, float2 ouv, float2 ouvx, float2 ouvy, float2 od, float oz)
{
    return alpha;
}

// object 1971
float FPrimitivePSOcclusionDefault(float alpha, float2 ouv, float2 ouvx, float2 ouvy, float2 od, float oz)
{
    float odepth = 1.0;
    float2 lt;
    float2 rb;
    lt = (float2(-0.99, 0.99) + fScreenOffset) * fScreenScale;
    rb = (float2(0.99, -0.99) + fScreenOffset) * fScreenScale;
    odepth = tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(ouv.x + od.x * 0.0, lt.x, rb.x), clamp(ouv.y + od.y * 0.0, lt.y, rb.y)), 0.0).x > oz ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(ouv.x + od.x * 1.0, lt.x, rb.x), clamp(ouv.y + od.y * 0.0, lt.y, rb.y)), 0.0).x > oz ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(ouv.x + od.x * -1.0, lt.x, rb.x), clamp(ouv.y + od.y * 0.0, lt.y, rb.y)), 0.0).x > oz ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(ouv.x + od.x * 0.0, lt.x, rb.x), clamp(ouv.y + od.y * -1.0, lt.y, rb.y)), 0.0).x > oz ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(ouv.x + od.x * 0.0, lt.x, rb.x), clamp(ouv.y + od.y * 1.0, lt.y, rb.y)), 0.0).x > oz ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(ouv.x + od.x * 0.5, lt.x, rb.x), clamp(ouv.y + od.y * 0.5, lt.y, rb.y)), 0.0).x > oz ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(ouv.x + od.x * -0.5, lt.x, rb.x), clamp(ouv.y + od.y * 0.5, lt.y, rb.y)), 0.0).x > oz ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(ouv.x + od.x * 0.5, lt.x, rb.x), clamp(ouv.y + od.y * -0.5, lt.y, rb.y)), 0.0).x > oz ? 1.0 : 0.0;
    odepth += tPrimDepthMap.SampleLevel(SSPrimOcclusionMap, float2(clamp(ouv.x + od.x * -0.5, lt.x, rb.x), clamp(ouv.y + od.y * -0.5, lt.y, rb.y)), 0.0).x > oz ? 1.0 : 0.0;
    odepth *= 1.0 / 9.0;
    return alpha * odepth;
}

// object 1972
float4 FPrimitiveColTexInfluence(float4 color, float4 tex)
{
    return float4(tex.xyz, 1.0);
}

// object 1973
float4 FPrimitiveColTexInfluenceDefault(float4 color, float4 tex)
{
    return color * tex;
}

// object 1974
float4 FPrimitiveColTexInfluenceTexRGBColA(float4 color, float4 tex)
{
    return float4(tex.xyz, color.w);
}

// object 1975
float3 FPrimitiveCalcColorInt(PRIMITIVE_VS_INPUT I, float3 color)
{
    return color;
}

// object 1976
float3 FPrimitiveCalcColorIntDefault(PRIMITIVE_VS_INPUT I, float3 color)
{
    return color * (I.intensity / 256.0);
}

// object 1977
float FPrimitiveCalcIntensity(PRIMITIVE_VS_INPUT I)
{
    return 0.0;
}

// object 1978
float FPrimitiveCalcIntensityDefault(PRIMITIVE_VS_INPUT I)
{
    float intensity = I.intensity / 256.0;
    return intensity * 0.01 * fPrimIntensityScale;
}

// object 1979
float FPrimitiveCalcFresnel(float3 pos, float3 normal, float3 eye_pos)
{
    return 1.0;
}

// object 1980
float FPrimitiveCalcFresnelDefault(float3 pos, float3 normal, float3 eye_pos)
{
    float3 eye = normalize(eye_pos - pos);
    float fresnel = pow(1.0 - abs(dot(normal, eye)), fPrimFresnelFactor.z);
    fresnel = saturate(fresnel * fPrimFresnelFactor.x + fPrimFresnelFactor.y);
    return fresnel;
}

// object 1981
float4 FPrimitiveSceneSampler(float4 color, float4 tex, float intensity, float2 ddxy, float3 zz)
{
    return tex;
}

// object 1982
float4 FPrimitiveSceneSamplerBlur(float4 color, float4 tex, float intensity, float2 ddxy, float3 zz)
{
    float4 ret = tex;
    float2 ouv = ret.xy - float2(0.5, 0.5);
    ouv *= intensity;
    ret.xyz = tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + ouv * (0.0 / 7.0))).xyz;
    ret.xyz += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + ouv * (1.0 / 7.0))).xyz;
    ret.xyz += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + ouv * (2.0 / 7.0))).xyz;
    ret.xyz += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + ouv * (3.0 / 7.0))).xyz;
    ret.xyz += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + ouv * (4.0 / 7.0))).xyz;
    ret.xyz += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + ouv * (5.0 / 7.0))).xyz;
    ret.xyz += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + ouv * (6.0 / 7.0))).xyz;
    ret.xyz += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + ouv * (7.0 / 7.0))).xyz;
    ret.xyz /= 8.0;
    return ret;
}

// object 1983
float4 FPrimitiveSceneSamplerBlurNoTex(float4 color, float4 tex, float intensity, float2 ddxy, float3 zz)
{
    float4 ret = color;
    float2 ouv = ret.xy - float2(0.5, 0.5);
    ouv *= intensity;
    ret.xyz = tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + ouv * (0.0 / 7.0))).xyz;
    ret.xyz += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + ouv * (1.0 / 7.0))).xyz;
    ret.xyz += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + ouv * (2.0 / 7.0))).xyz;
    ret.xyz += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + ouv * (3.0 / 7.0))).xyz;
    ret.xyz += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + ouv * (4.0 / 7.0))).xyz;
    ret.xyz += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + ouv * (5.0 / 7.0))).xyz;
    ret.xyz += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + ouv * (6.0 / 7.0))).xyz;
    ret.xyz += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + ouv * (7.0 / 7.0))).xyz;
    ret.xyz /= 8.0;
    return ret;
}

// object 1984
float4 FPrimitiveSceneSamplerRefract(float4 color, float4 tex, float intensity, float2 ddxy, float3 zz)
{
    float4 ret = tex;
    float2 ouv = ret.xy - float2(0.5, 0.5);
    ouv *= intensity;
    ret.xyz = tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + ouv)).xyz;
    return ret;
}

// object 1985
float4 FPrimitiveSceneSamplerRefractNoTex(float4 color, float4 tex, float intensity, float2 ddxy, float3 zz)
{
    float4 ret = color;
    float2 ouv = ret.xy - float2(0.5, 0.5);
    ouv *= intensity;
    ret.xyz = tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + ouv)).xyz;
    return ret;
}

// object 1986
float4 FPrimitiveSceneSamplerRefractZ(float4 color, float4 tex, float intensity, float2 ddxy, float3 zz)
{
    float4 ret = tex;
    float2 ouv = ret.xy - float2(0.5, 0.5);
    float4 temp_pos = mul(float4(zz, 1.0), fViewProj);
    ouv *= intensity;
    float ddepth = tPrimDepthMap.SampleLevel(SSPoint, FClampSceneUV(ddxy + ouv), 0.0).x;
    float sdepth = temp_pos.z / temp_pos.w;
    float en = step(fPrimRefractZBias, ddepth - sdepth);
    ret.xyz = tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + ouv * en)).xyz;
    return ret;
}

// object 1987
float4 FPrimitiveSceneSamplerRefractZBlur(float4 color, float4 tex, float intensity, float2 ddxy, float3 zz)
{
    float4 ret = tex;
    float2 ouv = ret.xy - float2(0.5, 0.5);
    float4 temp_pos = mul(float4(zz, 1.0), fViewProj);
    float px = 1.0 * fScreenInverseSize.x;
    float py = 1.0 * fScreenInverseSize.y;
    ouv *= intensity;
    float ddepth = tPrimDepthMap.SampleLevel(SSPoint, FClampSceneUV(ddxy + ouv), 0.0).x;
    float sdepth = temp_pos.z / temp_pos.w;
    float en = step(fPrimRefractZBias, ddepth - sdepth);
    ret.xyz = tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + ouv)).xyz * en;
    float3 blur = tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + float2(0.0, 0.0) * fPrimRefractZBlur)).xyz;
    blur += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + float2(px, 0.0) * fPrimRefractZBlur)).xyz;
    blur += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + float2(0.0, py) * fPrimRefractZBlur)).xyz;
    blur += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + float2(px, py) * fPrimRefractZBlur)).xyz;
    blur += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + float2(-px, 0.0) * fPrimRefractZBlur)).xyz;
    blur += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + float2(0.0, -py) * fPrimRefractZBlur)).xyz;
    blur += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + float2(-px, -py) * fPrimRefractZBlur)).xyz;
    blur += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + float2(px, -py) * fPrimRefractZBlur)).xyz;
    blur += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + float2(-px, py) * fPrimRefractZBlur)).xyz;
    blur /= 9.0;
    ret.xyz += blur * (1.0 - en);
    return ret;
}

// object 1988
float4 FPrimitiveSceneSamplerRefractZNoTex(float4 color, float4 tex, float intensity, float2 ddxy, float3 zz)
{
    float4 ret = color;
    float2 ouv = ret.xy - float2(0.5, 0.5);
    float4 temp_pos = mul(float4(zz, 1.0), fViewProj);
    ouv *= intensity;
    float ddepth = tPrimDepthMap.SampleLevel(SSPoint, FClampSceneUV(ddxy + ouv), 0.0).x;
    float sdepth = temp_pos.z / temp_pos.w;
    float en = step(fPrimRefractZBias, ddepth - sdepth);
    ret.xyz = tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + ouv * en)).xyz;
    return ret;
}

// object 1989
float4 FPrimitiveSceneSamplerRefractZBlurNoTex(float4 color, float4 tex, float intensity, float2 ddxy, float3 zz)
{
    float4 ret = color;
    float2 ouv = ret.xy - float2(0.5, 0.5);
    float4 temp_pos = mul(float4(zz, 1.0), fViewProj);
    float px = 1.0 * fScreenInverseSize.x;
    float py = 1.0 * fScreenInverseSize.y;
    ouv *= intensity;
    float ddepth = tPrimDepthMap.SampleLevel(SSPoint, FClampSceneUV(ddxy + ouv), 0.0).x;
    float sdepth = temp_pos.z / temp_pos.w;
    float en = step(fPrimRefractZBias, ddepth - sdepth);
    ret.xyz = tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + ouv)).xyz * en;
    float3 blur = tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + float2(0.0, 0.0) * fPrimRefractZBlur)).xyz;
    blur += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + float2(px, 0.0) * fPrimRefractZBlur)).xyz;
    blur += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + float2(0.0, py) * fPrimRefractZBlur)).xyz;
    blur += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + float2(px, py) * fPrimRefractZBlur)).xyz;
    blur += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + float2(-px, 0.0) * fPrimRefractZBlur)).xyz;
    blur += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + float2(0.0, -py) * fPrimRefractZBlur)).xyz;
    blur += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + float2(-px, -py) * fPrimRefractZBlur)).xyz;
    blur += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + float2(px, -py) * fPrimRefractZBlur)).xyz;
    blur += tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + float2(-px, py) * fPrimRefractZBlur)).xyz;
    blur /= 9.0;
    ret.xyz += blur * (1.0 - en);
    return ret;
}

// object 1990
float4 FPrimitiveSceneSamplerDistortion(float4 color, float4 tex, float intensity, float2 ddxy, float3 zz)
{
    float4 ret = color;
    float2 displace = tex.zw - float2(0.5, 0.5);
    displace *= color.xy * color.w;
    displace *= intensity;
    ret.xyz = tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + displace)).xyz;
    return ret;
}

// object 1991
float4 FPrimitiveSceneSamplerDistortionNoTex(float4 color, float4 tex, float intensity, float2 ddxy, float3 zz)
{
    float4 ret = color;
    float2 displace = color.xy - float2(0.5, 0.5);
    displace *= color.w;
    displace *= intensity;
    ret.xyz = tPrimSceneMap.Sample(SSLinear, FClampSceneUV(ddxy + displace)).xyz;
    return ret;
}

// object 1992
float3 FPrimitiveToneMap(float3 color)
{
    return color;
}

// object 1993
float3 FPrimitiveToneMapNone(float3 color)
{
    return color * fHDRRelativeDecode;
}

// object 1994
float4 FPrimitiveMaskMap(float2 uv, float2 dx, float2 dy)
{
    return float4(1.0, 1.0, 1.0, 1.0);
}

// object 1995
float4 FPrimitiveMaskMapDefault(float2 uv, float2 dx, float2 dy)
{
    return tPrimMaskMap.Sample(SSSpecularMap, uv);
}

// object 1996
float4 FPrimitiveMaskMapParallax(float2 uv, float2 dx, float2 dy)
{
    return tPrimMaskMap.SampleGrad(SSSpecularMap, uv, dx, dy);
}

// object 1997
float3 FPrimitiveCalcNormalMap(float3 normal, float3 tangent, float3 binormal, float2 uv, float2 dx, float2 dy)
{
    return float3(0.0, 0.0, 0.0);
}

// object 1998
float3 FPrimitiveCalcNormalMapDefault(float3 normal, float3 tangent, float3 binormal, float2 uv, float2 dx, float2 dy)
{
    float3x3 tan_spc = float3x3(tangent, binormal, normal);
    float3 temp_wn = tPrimNormalMap.Sample(SSNormalMap, uv).xyz;
    temp_wn = mul(temp_wn, tan_spc);
    temp_wn = normalize(temp_wn);
    return temp_wn;
}

// object 1999
float3 FPrimitiveCalcNormalMapParallax(float3 normal, float3 tangent, float3 binormal, float2 uv, float2 dx, float2 dy)
{
    float3x3 tan_spc = float3x3(tangent, binormal, normal);
    float3 temp_wn = tPrimNormalMap.SampleGrad(SSNormalMap, uv, dx, dy).xyz;
    temp_wn = mul(temp_wn, tan_spc);
    temp_wn = normalize(temp_wn);
    return temp_wn;
}

// object 2000
float3 FPrimitiveCalcNormalMapMask(float3 normal, float3 tangent, float3 binormal, float2 uv, float2 dx, float2 dy)
{
    return normal;
}

// object 2001
void FPrimitiveClip(float alpha)
{
}

// object 2002
void FPrimitiveClipDefault(float alpha)
{
    clip(alpha - fPrimAlphaClipper);
}

// object 2003
float FPrimitiveVSAlphaClip(float ww, float aa)
{
    return ww;
}

// object 2004
float FPrimitiveVSAlphaClipDefault(float ww, float aa)
{
    return aa < 1e-6 ? 0.0 : ww;
}

// object 2005
float4 FPrimitiveAlphaToColor(float4 col)
{
    return col;
}

// object 2006
float4 FPrimitiveAlphaToColorDefault(float4 col)
{
    return float4(col.xyz * col.w, col.w);
}

// object 2007
float2 FPrimitiveUVOffset(MATERIAL_CONTEXT mc)
{
    return float2(-0.5, -0.5) * fPrimModelRange;
}

// object 2008
float2 FPrimitiveUVOffsetDefault(MATERIAL_CONTEXT mc)
{
    float2 ouv = (tNormalMap.Sample(SSNormalMap, FUVNormalMap(mc)) - float2(0.5, 0.5)) * fPrimModelRange;
    return ouv;
}

// object 2009
float4 FPrimitiveModelSceneSampler(float4 color, MATERIAL_CONTEXT mc)
{
    return color;
}

// object 2010
float4 FPrimitiveModelSceneSamplerBlur(float4 color, MATERIAL_CONTEXT mc)
{
    float4 ret;
    float2 ouv = FPrimitiveUVOffset(mc);
    float2 ddxy = mc.svposition.xy * fScreenInverseSize;
    ret.xyz = tPrimSceneMap.Sample(SSLinear, ddxy + ouv * (0.0 / 7.0)).xyz;
    ret.xyz += tPrimSceneMap.Sample(SSLinear, ddxy + ouv * (1.0 / 7.0)).xyz;
    ret.xyz += tPrimSceneMap.Sample(SSLinear, ddxy + ouv * (2.0 / 7.0)).xyz;
    ret.xyz += tPrimSceneMap.Sample(SSLinear, ddxy + ouv * (3.0 / 7.0)).xyz;
    ret.xyz += tPrimSceneMap.Sample(SSLinear, ddxy + ouv * (4.0 / 7.0)).xyz;
    ret.xyz += tPrimSceneMap.Sample(SSLinear, ddxy + ouv * (5.0 / 7.0)).xyz;
    ret.xyz += tPrimSceneMap.Sample(SSLinear, ddxy + ouv * (6.0 / 7.0)).xyz;
    ret.xyz += tPrimSceneMap.Sample(SSLinear, ddxy + ouv * (7.0 / 7.0)).xyz;
    ret.xyz /= 8.0;
    ret.xyz *= color.xyz;
    ret.w = color.w;
    return ret;
}

// object 2011
float4 FPrimitiveModelSceneSamplerRefract(float4 color, MATERIAL_CONTEXT mc)
{
    float4 ret;
    float2 ouv = FPrimitiveUVOffset(mc);
    float2 ddxy = mc.svposition.xy * fScreenInverseSize;
    ret.xyz = tPrimSceneMap.Sample(SSLinear, ddxy + ouv).xyz * color.xyz;
    ret.w = color.w;
    return ret;
}

// object 2012
float4 FPrimitiveModelSceneSamplerRefractAlpha(float4 color, MATERIAL_CONTEXT mc)
{
    float4 ret;
    float ouv = color.w * fPrimModelRange;
    float2 ddxy = mc.svposition.xy * fScreenInverseSize + float2(ouv, ouv);
    ret.xyz = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc)).xyz;
    ret.xyz *= tPrimSceneMap.Sample(SSLinear, ddxy).xyz * color.xyz;
    ret.w = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc)).w * fGlobalTransparency;
    return ret;
}

// object 2013
float4 FPrimitiveModelSceneSamplerRefractDisplaceUV(float4 color, MATERIAL_CONTEXT mc)
{
    float4 ret;
    float ouv = color.w * fPrimModelRange;
    float2 ddxy = mc.svposition.xy * fScreenInverseSize + float2(ouv, ouv);
    ret.w = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc)).w * fGlobalTransparency;
    mc.uv_primary += float2(ouv, ouv);
    mc.uv_secondary += float2(ouv, ouv);
    mc.uv_unique += float2(ouv, ouv);
    mc.uv_extend += float2(ouv, ouv);
    ret.xyz = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc)).xyz * color.xyz;
    return ret;
}

// object 2014
float FPrimitiveModelSmoothAlpha(float alpha, MATERIAL_CONTEXT mc)
{
    return alpha;
}

// object 2015
float FPrimitiveModelSmoothAlphaDefault(float alpha, MATERIAL_CONTEXT mc)
{
    float3 dir = fCameraDir * -1.0;
    float3 norm = normalize(mc.normal);
    float dot_v = dot(dir, norm);
    dot_v = smoothstep(fPrimModelAlpha.x, fPrimModelAlpha.y, dot_v);
    return alpha * dot_v;
}

// object 2016
float FPrimitiveModelSmoothAlphaInverse(float alpha, MATERIAL_CONTEXT mc)
{
    float3 dir = fCameraDir * -1.0;
    float3 norm = normalize(mc.normal);
    float dot_v = 1.0 - dot(dir, norm);
    dot_v = smoothstep(fPrimModelAlpha.x, fPrimModelAlpha.y, dot_v);
    return alpha * dot_v;
}

// object 2017
float FPrimitiveModelSmoothAlphaVertexNormal(float alpha, MATERIAL_CONTEXT mc)
{
    float3 dir = fCameraDir * -1.0;
    float3 norm = normalize(mc.vertex_normal);
    float dot_v = dot(dir, norm);
    dot_v = smoothstep(fPrimModelAlpha.x, fPrimModelAlpha.y, dot_v);
    return alpha * dot_v;
}

// object 2018
float FPrimitiveModelSmoothAlphaVertexNormalInverse(float alpha, MATERIAL_CONTEXT mc)
{
    float3 dir = fCameraDir * -1.0;
    float3 norm = normalize(mc.vertex_normal);
    float dot_v = 1.0 - dot(dir, norm);
    dot_v = smoothstep(fPrimModelAlpha.x, fPrimModelAlpha.y, dot_v);
    return alpha * dot_v;
}

// object 2019
float FPrimitiveTransparency(MATERIAL_CONTEXT mc)
{
    return 1.0;
}

// object 2020
float FPrimitiveTransparencyVolume(MATERIAL_CONTEXT mc)
{
    float4 svpos = mc.svposition;
    float2 suv = svpos.xy * fScreenInverseSize;
    float depth = tDepthMap.Sample(SSPoint, suv).x;
    float vdist1 = calcViewDepth(depth);
    float vdist2 = svpos.w;
    return min(abs(vdist1 - vdist2) / fTransparencyVolume, 1.0);
}

// object 2021
float4 FPrimitiveLevelCorrection(float4 color)
{
    return color;
}

// object 2022
float4 FPrimitiveLevelCorrectionLinear(float4 color)
{
    float lv = fPrimLvCorrColorConst.x * color.x + fPrimLvCorrColorConst.y * color.y + fPrimLvCorrColorConst.z * color.z;
    float cc = (lv - fPrimLvCorrValue.x) / (fPrimLvCorrValue.y - fPrimLvCorrValue.x);
    cc = saturate(cc);
    return float4(color.xyz, color.w * cc);
}

// object 2023
float4 FPrimitiveLevelCorrectionNeg(float4 color)
{
    float lv = fPrimLvCorrColorConst.x * color.x + fPrimLvCorrColorConst.y * color.y + fPrimLvCorrColorConst.z * color.z;
    float cc = (lv - fPrimLvCorrValue.x) / (fPrimLvCorrValue.y - fPrimLvCorrValue.x);
    cc = saturate(cc);
    cc = exp((1.0 - cc) * 4.0 * fPrimLvCorrValue.z);
    return float4(color.xyz, color.w * cc);
}

// object 2024
float4 FPrimitiveLevelCorrectionPos(float4 color)
{
    float lv = fPrimLvCorrColorConst.x * color.x + fPrimLvCorrColorConst.y * color.y + fPrimLvCorrColorConst.z * color.z;
    float cc = (lv - fPrimLvCorrValue.x) / (fPrimLvCorrValue.y - fPrimLvCorrValue.x);
    cc = saturate(cc);
    cc = 1.0 - exp(cc * -4.0 * fPrimLvCorrValue.z);
    return float4(color.xyz, color.w * cc);
}

// object 2025
float4 FPrimitiveLevelCorrectionAlphaLinear(float4 color)
{
    float lv = color.w;
    float cc = (lv - fPrimLvCorrValue.x) / (fPrimLvCorrValue.y - fPrimLvCorrValue.x);
    cc = saturate(cc);
    return float4(color.xyz, cc);
}

// object 2026
float4 FPrimitiveLevelCorrectionAlphaNeg(float4 color)
{
    float lv = color.w;
    float cc = (lv - fPrimLvCorrValue.x) / (fPrimLvCorrValue.y - fPrimLvCorrValue.x);
    cc = saturate(cc);
    cc = exp((1.0 - cc) * 4.0 * fPrimLvCorrValue.z);
    return float4(color.xyz, cc);
}

// object 2027
float4 FPrimitiveLevelCorrectionAlphaPos(float4 color)
{
    float lv = color.w;
    float cc = (lv - fPrimLvCorrValue.x) / (fPrimLvCorrValue.y - fPrimLvCorrValue.x);
    cc = saturate(cc);
    cc = 1.0 - exp(cc * -4.0 * fPrimLvCorrValue.z);
    return float4(color.xyz, cc);
}

// object 2028
float4 FBlendFogPrimAlpha(float4 color, FOG_OUT I, float3 diffuse = float3(0.0, 0.0, 0.0))
{
    return float4(color.xyz, lerp(color.w, 0.0, I.effect));
}

// object 2029
float4 FBlendFogPrimBlend(float4 color, FOG_OUT I, float3 diffuse = float3(0.0, 0.0, 0.0))
{
    return color * (1.0 - I.effect);
}

// object 2030
float4 FPrimiteveColorModifier(MATERIAL_CONTEXT mc, float4 color)
{
    color = FPrimitiveModelSceneSampler(color, mc);
    color.w = FPrimitiveModelSmoothAlpha(color.w, mc);
    color.w *= FPrimitiveTransparency(mc);
    color = FPrimitiveLevelCorrection(color);
    return color;
}

// object 2031
float4 FOcclusionFactorFilter(FILTER_INPUT I)
{
    float2 ouv;
    float2 ouvx;
    float2 ouvy;
    float2 od;
    float oz;
    return FPrimitiveOcclusionFactorDefault(ouv, ouvx, ouvy, od, oz);
}

// object 2032
float FFOcclusionFactor()
{
    return 1.0;
}

// object 2033
float FFOcclusionFactorFromTexture()
{
    return tOcclusionMap.SampleLevel(SSPoint, 0, 0, int2(0, 0)).x;
}

// object 2034
float3 FRadialFilterSampleColorScale(float3 color, int i)
{
    return color;
}

// object 2035
float3 FRadialFilterSampleColorScaleFade(float3 c, int i)
{
    float3 color = c;
    color *= ((float)FSampleCount() - (float)i) / (float)FSampleCount();
    return color;
}

// object 2036
float FRadialFilterMask(float2 maskuv)
{
    return tFilterTempMap1.Sample(SSRadialFilterClampLinear, maskuv).y;
}

// object 2037
float FRadialFilterMaskDisable(float2 maskuv)
{
    return 1.0;
}

// object 2038
float4 FRadialFilterAlpha(float4 color, float alpha)
{
    return float4(color.xyz, color.w * alpha);
}

// object 2039
float4 FRadialFilterAlphaColor(float4 color, float alpha)
{
    return float4(alpha * color.xyz, color.w);
}

// object 2040
float FRadialBlurWidth(float occ)
{
    return fRadialBlurWidth;
}

// object 2041
float FRadialBlurWidthOcclusion(float occ)
{
    return fRadialBlurWidth * saturate(fRadialBlurWidthScale * occ + fRadialBlurWidthOffset);
}

// object 2042
float FRadialBlurAlpha(float occ)
{
    return 1;
}

// object 2043
float FRadialBlurAlphaOcclusion(float occ)
{
    return occ;
}

// object 2044
RADIAL_BLUR_OUTPUT VS_RadialBlurFilter(float2 position : Position, float2 texcoord : TexCoord, float2 maskuv : TexCoord1)
{
    RADIAL_BLUR_OUTPUT O = (RADIAL_BLUR_OUTPUT)0;
    O.position = float4(position, 0, 1);
    float n = 1.0 / (float)(FSampleCount() - 1);
    texcoord -= fRadialBlurCenter;
    float occ = FFOcclusionFactor();
    float blur = FRadialBlurWidth(occ);
    [unroll] for (int i = 0; i < FSampleCount(); i++)
    {
        float scale = fRadialBlurStart + blur * (float)(i * n);
        float2 uv = texcoord * scale + fRadialBlurCenter;
        uv = min(max(uv, fFilterUVMin), fFilterUVMax);
        O.texcoord[i / 2][0 + i % 2 * 2] = uv.x;
        O.texcoord[i / 2][1 + i % 2 * 2] = uv.y;
    }
    O.texcoord[FSampleCount() / 2][0 + FSampleCount() % 2 * 2] = maskuv.x;
    O.texcoord[FSampleCount() / 2][1 + FSampleCount() % 2 * 2] = maskuv.y;
    O.occlusion = FRadialBlurAlpha(occ);
    return O;
}

// object 2045
float4 PS_RadialBlurFilter(float4 position : SV_POSITION, float occlusion : OCCLUSION, float4 texcoord[8] : TexCoord) : SV_Target
{
    float3 color = float3(0, 0, 0);
    float4 tc[8] = texcoord;
    float2 maskuv = float2(tc[FSampleCount() / 2][0 + FSampleCount() % 2 * 2], tc[FSampleCount() / 2][1 + FSampleCount() % 2 * 2]);
    float alpha = FRadialFilterMask(maskuv);
    [unroll] for (int i = 0; i < FSampleCount(); i++)
    {
        float2 uv;
        uv.x = tc[i / 2][0 + i % 2 * 2];
        uv.y = tc[i / 2][1 + i % 2 * 2];
        float3 c = tBaseMap.Sample(SSFilter, uv).xyz;
        c -= fRadialBlurThrethold;
        c = max(c, (float3)0);
        c = FRadialFilterSampleColorScale(c, i);
        color += c;
    }
    alpha *= occlusion;
    return FRadialFilterAlpha(float4(color * fRadialBlurColor.xyz, fRadialBlurColor.w), alpha);
}

// object 2046
float4 FFeedbackBlurFilter(FILTER_INPUT I)
{
    float2 texcoord = I.texcoord - fRadialBlurCenter;
    float4 col = tBaseMap.Sample(SSLinear, texcoord * fRadialBlurStart + fRadialBlurCenter);
    return col * I.color;
}

// object 2047
TVNOISE_FILTER_OUTPUT VS_TVNoiseFilter(IA_FILTER I)
{
    TVNOISE_FILTER_OUTPUT O = (TVNOISE_FILTER_OUTPUT)0;
    O.position = float4(I.position, 0, 1);
    O.texcoord0 = I.texcoord0;
    O.texcoord1 = I.texcoord1;
    return O;
}

// object 2048
float4 PS_TVNoiseFilter(TVNOISE_FILTER_OUTPUT I) : SV_TARGET
{
    float2 sync_noise_texcoord;
    float2 sync_x_texcoord = {fTVNoiseHVSync.w, I.texcoord1.y};
    float sync_x_w = (tTVNoiseMap.Sample(SSWrapPoint, sync_x_texcoord).x - 0.5) * 2 * fTVNoiseHVSync.x;
    sync_noise_texcoord = frac((I.texcoord0 + float2(sync_x_w, fTVNoiseHVSync.y)) / fTVNoiseBlankWidth) * fTVNoiseBlankWidth;
    float2 screen_uv_size = fFilterUVMax - fFilterUVMin;
    float3 color_org;
    if (sync_noise_texcoord.x >= 0.0 && sync_noise_texcoord.x <= 1.0 && sync_noise_texcoord.y >= 0.0 && sync_noise_texcoord.y <= 1.0)
    {
        float2 ltex = sync_noise_texcoord * screen_uv_size + fFilterUVMin;
        color_org = tBaseMap.Sample(SSPoint, ltex).xyz;
    }
    else
    {
        color_org = fTVNoiseBlankColor.xyz;
    }
    float4 tv_noise_y = tTVNoiseMap.Sample(SSWrapPoint, I.texcoord1 * fTVNoisePower.z + fTVNoiseUVOffset) - 0.5;
    float4 tv_noise_c = tTVNoiseMap.Sample(SSWrapPoint, I.texcoord1 * fTVNoisePower.w + fTVNoiseUVOffset) - 0.5;
    float3 tv_mask = tTVNoiseMaskMap.Sample(SSWrapPoint, I.texcoord1 / fTVNoiseScanline.x).xyz;
    const float3x3 rgb2yuv = {0.299, -0.169, 0.5, 0.587, -0.331, -0.419, 0.114, 0.5, -0.081};
    const float3x3 yuv2rgb = {1.0, 1.0, 1.0, 0.0, -0.344, 1.772, 1.402, -0.714, 0.0};
    float3 yuv = mul(color_org, rgb2yuv);
    float shock_noise_pow = fTVNoiseHVSync.z;
    tv_noise_y *= 1.0 + shock_noise_pow;
    tv_noise_c *= 1.0 + shock_noise_pow;
    yuv.x += fTVNoisePower.x * tv_noise_y.x;
    yuv.y += fTVNoisePower.y * tv_noise_c.y;
    yuv.z += fTVNoisePower.y * tv_noise_c.z;
    float alpha = (1.0 - tv_mask.x) * fTVNoiseScanline.y;
    float3 result = mul(yuv, yuv2rgb) * (1.0 - alpha);
    return float4(result, 1.0);
}

// object 2049
float4 FTVNoiseFilterScanLine(FILTER_INPUT I) : SV_TARGET
{
    return I.color;
}

// object 2050
float4 FFishEye(FILTER_INPUT I)
{
    float2 pos = I.texcoord * 2.0 - 1.0;
    float p = length(pos);
    pos = (1 + fFishEyeScale * p * p) / (1 + 2 * fFishEyeScale) * pos;
    return tBaseMap.Sample(SSLinear, pos * 0.5 + 0.5);
}

// object 2051
float4 FFilterColorCorrect(FILTER_INPUT I)
{
    float4 color = tBaseMap.Sample(SSPoint, I.texcoord);
    float3 rgb = color.xyz;
    color.xyz = mul(float4(color.xyz, 1), fColorCorrectMatrix).xyz;
    color.xyz = color.xyz * fColorCorrectColor.w + rgb * (1.0 - fColorCorrectColor.w);
    color.xyz = pow(max(color.xyz, 0), fColorCorrectGamma);
    return color;
}

// object 2052
float4 FFilterColorCorrectTable(FILTER_INPUT I)
{
    float4 color = tBaseMap.Sample(SSPoint, I.texcoord);
    float3 rgb = color.xyz;
    color.xyz = mul(float4(color.xyz, 1), fColorCorrectMatrix).xyz;
    color.x = tColorCorrectTableMap.Sample(SSPoint, color.x).x;
    color.y = tColorCorrectTableMap.Sample(SSPoint, color.y).y;
    color.z = tColorCorrectTableMap.Sample(SSPoint, color.z).z;
    color.xyz = color.xyz * fColorCorrectColor.w + rgb * (1.0 - fColorCorrectColor.w);
    return color;
}

// object 2053
void FFilterColorCorrectVolumeInterpolateHQ(inout float4 color)
{
    float3 fixed = floor(color * 31.0);
    float3 blend = saturate(color * 31.0 - fixed);
    float3 pos = fixed / 31.0;
    float3 bottom = tVolumeMap.Sample(SSClampPoint, pos);
    float3 top = tVolumeMap.Sample(SSClampPoint, pos + 1.0 / 31.0);
    color.xyz = lerp(bottom, top, blend);
}

// object 2054
void FFilterColorCorrectVolumeInterpolate(inout float4 color)
{
    color.xyz = tVolumeMap.Sample(SSClampLinear, color.xyz).xyz;
}

// object 2055
float4 FFilterColorCorrectVolume(FILTER_INPUT I)
{
    float4 color = tBaseMap.Sample(SSPoint, I.texcoord);
    float3 rgb = color.xyz;
    FFilterColorCorrectVolumeInterpolate(color);
    color.xyz = color.xyz * fColorCorrectColor.w + rgb * (1.0 - fColorCorrectColor.w);
    return color;
}

// object 2056
float4 FFilterColorCorrectVolumeSRGB(FILTER_INPUT I)
{
    float4 color = tBaseMap.Sample(SSPoint, I.texcoord);
    float3 rgb = color.xyz;
    color = encodeSRGB(color);
    FFilterColorCorrectVolumeInterpolate(color);
    color = decodeSRGB(color);
    color.xyz = color.xyz * fColorCorrectColor.w + rgb * (1.0 - fColorCorrectColor.w);
    return color;
}

// object 2057
float4 FFilterHermiteToneCurve(FILTER_INPUT I)
{
    float nm1_x = 0;
    float n_x = 0;
    float np1_x = 0;
    float np2_x = 0;
    float nm1_y = 0;
    float n_y = 0;
    float np1_y = 0;
    float np2_y = 0;
    float xx = I.texcoord.x;
    int n = 0;
    if (xx < fHermiteParam[1].x)
    {
        n = (int)(1 - 1);
        nm1_x = 0;
        n_x = fHermiteParam[0].x;
        np1_x = fHermiteParam[1].x;
        np2_x = fHermiteParam[2].x;
        nm1_y = 0;
        n_y = fHermiteParam[0].y;
        np1_y = fHermiteParam[1].y;
        np2_y = fHermiteParam[2].y;
    }
    else
        if (xx < fHermiteParam[2].x)
        {
            n = (int)(2 - 1);
            nm1_x = fHermiteParam[0].x;
            n_x = fHermiteParam[1].x;
            np1_x = fHermiteParam[2].x;
            np2_x = fHermiteParam[3].x;
            nm1_y = fHermiteParam[0].y;
            n_y = fHermiteParam[1].y;
            np1_y = fHermiteParam[2].y;
            np2_y = fHermiteParam[3].y;
        }
        else
            if (xx < fHermiteParam[3].x)
            {
                n = (int)(3 - 1);
                nm1_x = fHermiteParam[1].x;
                n_x = fHermiteParam[2].x;
                np1_x = fHermiteParam[3].x;
                np2_x = fHermiteParam[4].x;
                nm1_y = fHermiteParam[1].y;
                n_y = fHermiteParam[2].y;
                np1_y = fHermiteParam[3].y;
                np2_y = fHermiteParam[4].y;
            }
            else
                if (xx < fHermiteParam[4].x)
                {
                    n = (int)(4 - 1);
                    nm1_x = fHermiteParam[2].x;
                    n_x = fHermiteParam[3].x;
                    np1_x = fHermiteParam[4].x;
                    np2_x = fHermiteParam[5].x;
                    nm1_y = fHermiteParam[2].y;
                    n_y = fHermiteParam[3].y;
                    np1_y = fHermiteParam[4].y;
                    np2_y = fHermiteParam[5].y;
                }
                else
                    if (xx < fHermiteParam[5].x)
                    {
                        n = (int)(5 - 1);
                        nm1_x = fHermiteParam[3].x;
                        n_x = fHermiteParam[4].x;
                        np1_x = fHermiteParam[5].x;
                        np2_x = fHermiteParam[6].x;
                        nm1_y = fHermiteParam[3].y;
                        n_y = fHermiteParam[4].y;
                        np1_y = fHermiteParam[5].y;
                        np2_y = fHermiteParam[6].y;
                    }
                    else
                        if (xx < fHermiteParam[6].x)
                        {
                            n = (int)(6 - 1);
                            nm1_x = fHermiteParam[4].x;
                            n_x = fHermiteParam[5].x;
                            np1_x = fHermiteParam[6].x;
                            np2_x = fHermiteParam[7].x;
                            nm1_y = fHermiteParam[4].y;
                            n_y = fHermiteParam[5].y;
                            np1_y = fHermiteParam[6].y;
                            np2_y = fHermiteParam[7].y;
                        }
                        else
                            if (xx < fHermiteParam[7].x)
                            {
                                n = (int)(7 - 1);
                                nm1_x = fHermiteParam[5].x;
                                n_x = fHermiteParam[6].x;
                                np1_x = fHermiteParam[7].x;
                                np2_x = 0;
                                nm1_y = fHermiteParam[5].y;
                                n_y = fHermiteParam[6].y;
                                np1_y = fHermiteParam[7].y;
                                np2_y = 0;
                            }
    float y0 = n_y;
    float y1 = np1_y;
    float dt = np1_x - n_x;
    float d0;
    float d1;
    if (n)
    {
        float ym = nm1_y;
        d0 = (y1 - (ym + (y0 - ym) * (1.0 - dt / (n_x - nm1_x)))) * 0.5;
    }
    else
    {
        d0 = y1 - y0;
    }
    if (np1_x != 1.0)
    {
        float y2 = np2_y;
        d1 = (y1 + (y2 - y1) * (dt / (np2_x - np1_x)) - y0) * 0.5;
    }
    else
    {
        d1 = y1 - y0;
    }
    float t1 = (xx - n_x) / dt;
    float t2 = t1 * t1;
    float t3 = t1 * t2;
    float v = clamp((y0 * 2 + y1 * -2 + d0 + d1) * t3 + (y0 * -3 + y1 * 3 + d0 * -2 - d1) * t2 + d0 * t1 + y0, 0, 1);
    return float4(pow(v, fColorCorrectGamma.x), pow(v, fColorCorrectGamma.y), pow(v, fColorCorrectGamma.z), v);
}

// object 2058
float4 FVarianceFilter(float2 texcoord)
{
    return (float4)0;
}

// object 2059
float4 FCubeMapVarianceFilter(float3 dir0, float3 dir1)
{
    return (float4)0;
}

// object 2060
float3 FCubeMapVarianceFilterDir(float2 texcoord)
{
    return makeDirectionFromUV(texcoord);
}

// object 2061
float4 FVarianceFilterH(float2 texcoord)
{
    float2 moment = (float2)0;
    for (int i = 0; i < FSampleCount(); ++i)
    {
        float2 uv = texcoord + float2(fFilterSampleOffsets[i], 0);
        float2 m = tBaseMap.Sample(SSVariance, uv).xy;
        moment += m * fFilterSampleWeights[i];
    }
    return float4(moment, 0, 1);
}

// object 2062
float4 FVarianceFilterV(float2 texcoord)
{
    float2 moment = (float2)0;
    for (int i = 0; i < FSampleCount(); ++i)
    {
        float2 uv = texcoord + float2(0, fFilterSampleOffsets[i]);
        float2 m = tBaseMap.Sample(SSVariance, uv).xy;
        moment += m * fFilterSampleWeights[i];
    }
    return float4(moment, 0, 1);
}

// object 2063
float3 FVarianceFilterCubeDirH(float2 texcoord)
{
    float2 uv = texcoord + float2(1, 0);
    uv *= 2.0;
    uv -= 1.0;
    float4 vec = float4(-uv.x, -uv.y, -1.0, 0.0);
    return mul(fWorld, vec);
}

// object 2064
float4 FVarianceFilterCubeH(float3 dir0, float3 dir1)
{
    float2 moment = (float2)0;
    for (int i = 0; i < FSampleCount(); ++i)
    {
        float3 dir = dir0 + (dir1 - dir0) * fFilterSampleOffsets[i];
        float2 m = tCubeMap.SampleLevel(SSVariance, dir, 0).xy;
        moment += m * fFilterSampleWeights[i];
    }
    return float4(moment, 0, 1);
}

// object 2065
float3 FVarianceFilterCubeDirV(float2 texcoord)
{
    float2 uv = texcoord + float2(0, 1);
    uv *= 2.0;
    uv -= 1.0;
    float4 vec = float4(-uv.x, -uv.y, -1.0, 0.0);
    return mul(fWorld, vec);
}

// object 2066
float4 FVarianceFilterCubeV(float3 dir0, float3 dir1)
{
    float2 moment = (float2)0;
    for (int i = 0; i < FSampleCount(); ++i)
    {
        float3 dir = dir0 + (dir1 - dir0) * fFilterSampleOffsets[i];
        float2 m = tCubeMap.SampleLevel(SSVariance, dir, 0).xy;
        moment += m * fFilterSampleWeights[i];
    }
    return float4(moment, 0, 1);
}

// object 2067
float4 FVarianceMakeMipLevel(float2 texcoord)
{
    float2 moment = tBaseMap.SampleLevel(SSLinear, texcoord, fMipLevel).xy;
    return float4(moment, 0, 1);
}

// object 2068
float4 FVarianceMakeMipLevelCube(float3 dir0, float3 dir1)
{
    float2 moment = tCubeMap.SampleLevel(SSLinear, dir0, fMipLevel).xy;
    return float4(moment, 0, 1);
}

// object 2069
VARIANCE_FILTER_OUTPUT VS_VarianceFilter(IA_FILTER1 I)
{
    VARIANCE_FILTER_OUTPUT O = (VARIANCE_FILTER_OUTPUT)0;
    O.svposition = float4(I.position, 0, 1);
    O.texcoord = I.texcoord0;
    return O;
}

// object 2070
float4 PS_VarianceFilter(VARIANCE_FILTER_OUTPUT I) : SV_TARGET
{
    return FVarianceFilter(I.texcoord);
}

// object 2071
CUBEMAP_VARIANCE_FILTER_OUTPUT VS_CubeMapVarianceFilter(IA_FILTER1 I)
{
    CUBEMAP_VARIANCE_FILTER_OUTPUT O = (CUBEMAP_VARIANCE_FILTER_OUTPUT)0;
    O.svposition = float4(I.position, 0, 1);
    O.dir0 = makeDirectionFromUV(I.texcoord0);
    O.dir1 = FCubeMapVarianceFilterDir(I.texcoord0);
    return O;
}

// object 2072
float4 PS_CubeMapVarianceFilter(CUBEMAP_VARIANCE_FILTER_OUTPUT I) : SV_TARGET
{
    return FCubeMapVarianceFilter(I.dir0, I.dir1);
}

// object 2073
float4 FDepthToVariance(float2 texcoord)
{
    float d = tBaseMap.Sample(SSPoint, texcoord).x;
    return float4(d, d * d, 0, 0);
}

// object 2074
float4 PS_BloomFinalOut(float4 svposition : SV_Position, float2 texcoord : TexCoord) : SV_Target
{
    float3 glare = tBaseMap.Sample(SSLinear, texcoord).xyz;
    return float4(glare * fBloomColorScale + tBlendMap.Sample(SSPoint, texcoord).xyz, 1);
}

// object 2075
float4 PS_BloomExtraction(float4 svposition : SV_Position, float2 texcoord : TexCoord) : SV_Target
{
    float3 rgb = tBaseMap.Sample(SSPoint, texcoord).xyz * fHDRRelativeEncode;
    float y = max(max(rgb.x, rgb.y), rgb.z);
    float ty = y - fBloomThreshold;
    rgb *= max(ty, 0) / (y * max(ty, 1));
    return float4(rgb, 1);
}

// object 2076
float4 PS_BloomExtractionCTR(float4 svposition : SV_Position, float2 texcoord : TexCoord) : SV_Target
{
    float3 rgb = tBaseMap.Sample(SSPoint, texcoord).xyz * 0.5;
    float r = saturate(rgb.x - fBloomThreshold) * 2.0;
    float g = saturate(rgb.y - fBloomThreshold) * 2.0;
    float b = saturate(rgb.z - fBloomThreshold) * 2.0;
    float y = saturate((r + g + b) * 2.0);
    rgb *= y;
    return float4(rgb, 1);
}

// object 2077
float4 PS_BloomDownSample4(float4 svposition : SV_Position, float2 texcoord : TexCoord) : SV_Target
{
    return tBaseMap.Sample(SSLinear, texcoord);
}

// object 2078
BLOOM_FILTER_OUTPUT VS_BloomConeBlur(float2 position : Position, float2 texcoord : TexCoord)
{
    BLOOM_FILTER_OUTPUT O = (BLOOM_FILTER_OUTPUT)0;
    float2 ofs = fScreenInverseSize * 0.5;
    O.position = float4(position, 0, 1);
    O.texcoord0 = float4(texcoord + float2(-ofs.x, -ofs.y), texcoord + float2(+ofs.x, -ofs.y));
    O.texcoord1 = float4(texcoord + float2(-ofs.x, +ofs.y), texcoord + float2(+ofs.x, +ofs.y));
    return O;
}

// object 2079
BLOOM_FILTER_OUTPUT VS_BloomGaussBlur(float2 position : Position, float2 texcoord : TexCoord)
{
    BLOOM_FILTER_OUTPUT O = (BLOOM_FILTER_OUTPUT)0;
    O.position = float4(position, 0, 1);
    O.texcoord0 = float4(texcoord, 0, 0);
    O.texcoord1 = float4(texcoord - fBloomGaussOffsets[0].xy, texcoord + fBloomGaussOffsets[0].xy);
    O.texcoord2 = float4(texcoord - fBloomGaussOffsets[1].xy, texcoord + fBloomGaussOffsets[1].xy);
    O.texcoord3 = float4(texcoord - fBloomGaussOffsets[2].xy, texcoord + fBloomGaussOffsets[2].xy);
    O.texcoord4 = float4(texcoord - fBloomGaussOffsets[3].xy, texcoord + fBloomGaussOffsets[3].xy);
    O.texcoord5 = float4(texcoord - fBloomGaussOffsets[4].xy, texcoord + fBloomGaussOffsets[4].xy);
    O.texcoord6 = float4(texcoord - fBloomGaussOffsets[5].xy, texcoord + fBloomGaussOffsets[5].xy);
    O.texcoord7 = float4(texcoord - fBloomGaussOffsets[6].xy, texcoord + fBloomGaussOffsets[6].xy);
    return O;
}

// object 2080
float4 PS_BloomGaussBlur(BLOOM_FILTER_OUTPUT I) : SV_Target
{
    float3 c = fBloomGaussWeights[0].x * tBaseMap.Sample(SSBorderPoint, I.texcoord0.xy).xyz;
    c += fBloomGaussWeights[0].y * (tBaseMap.Sample(SSBorderPoint, I.texcoord1.xy).xyz + tBaseMap.Sample(SSBorderPoint, I.texcoord1.zw).xyz);
    c += fBloomGaussWeights[0].z * (tBaseMap.Sample(SSBorderPoint, I.texcoord2.xy).xyz + tBaseMap.Sample(SSBorderPoint, I.texcoord2.zw).xyz);
    c += fBloomGaussWeights[0].w * (tBaseMap.Sample(SSBorderPoint, I.texcoord3.xy).xyz + tBaseMap.Sample(SSBorderPoint, I.texcoord3.zw).xyz);
    c += fBloomGaussWeights[1].x * (tBaseMap.Sample(SSBorderPoint, I.texcoord4.xy).xyz + tBaseMap.Sample(SSBorderPoint, I.texcoord4.zw).xyz);
    c += fBloomGaussWeights[1].y * (tBaseMap.Sample(SSBorderPoint, I.texcoord5.xy).xyz + tBaseMap.Sample(SSBorderPoint, I.texcoord5.zw).xyz);
    c += fBloomGaussWeights[1].z * (tBaseMap.Sample(SSBorderPoint, I.texcoord6.xy).xyz + tBaseMap.Sample(SSBorderPoint, I.texcoord6.zw).xyz);
    c += fBloomGaussWeights[1].w * (tBaseMap.Sample(SSBorderPoint, I.texcoord7.xy).xyz + tBaseMap.Sample(SSBorderPoint, I.texcoord7.zw).xyz);
    return float4(c, 1);
}

// object 2081
float4 PS_BloomConeBlur(BLOOM_FILTER_OUTPUT I) : SV_Target
{
    float3 c;
    c = tBaseMap.Sample(SSBorderLinear, I.texcoord0.xy).xyz;
    c += tBaseMap.Sample(SSBorderLinear, I.texcoord0.zw).xyz;
    c += tBaseMap.Sample(SSBorderLinear, I.texcoord1.xy).xyz;
    c += tBaseMap.Sample(SSBorderLinear, I.texcoord1.zw).xyz;
    return float4(c * 0.25, 1);
}

// object 2082
float4 PS_BloomGather(float4 svposition : SV_Position, float2 texcoord : TexCoord) : SV_Target
{
    float3 glare = tBaseMap.Sample(SSLinear, texcoord).xyz + tFilterTempMap1.Sample(SSLinear, texcoord).xyz + tFilterTempMap2.Sample(SSLinear, texcoord).xyz + tBlendMap.Sample(SSPoint, texcoord).xyz;
    return float4(glare, 1);
}

// object 2083
FOG_OUT FBaseLightScattering(float3 wposition, float4 svposition)
{
    FOG_OUT O = (FOG_OUT)0;
    float3 viewdir = wposition - fCameraPos;
    float viewdist = length(viewdir);
    viewdir = normalize(viewdir);
    float cost = dot(viewdir, fLSSunDir);
    float3 fex = exp(fLSFactor0.xyz * viewdist);
    float3 br = (1 + cost * cost) * fLSFactor1.xyz;
    float3 bm = pow(fLSFactor1.w + fLSFactor0.w * cost, -1.5) * fLSFactor2.xyz;
    fex = lerp(1, fex, fFogDensity);
    float3 iex = 1.0 - fex;
    float3 lin = (br + bm) * iex;
    O.mulfactor = fex;
    O.addfactor = lin;
    O.effect = 1.0 - max(max(O.mulfactor.x, O.mulfactor.y), O.mulfactor.z);
    return O;
}

// object 2084
FOG_OUT FFogLightScattering(float3 wposition, float4 svposition)
{
    FOG_OUT O = FBaseLightScattering(wposition, svposition);
    FHeightFog(O, wposition, svposition);
    return O;
}

// object 2085
FOG_OUT FFogVTFLightScattering(float3 wposition, float4 svposition)
{
    FOG_OUT O = FBaseLightScattering(wposition, svposition);
    FHeightFogVTF(O, wposition, svposition);
    return O;
}

// object 2086
float4 FFilterLightScatteringMul(FILTER_INPUT I)
{
    float3 fex = exp(fLSFactor0.xyz * I.viewdist);
    return float4(lerp(1, fex, fFogDensity), 1);
}

// object 2087
float4 FFilterLightScatteringMulRC(FILTER_INPUT I)
{
    float3 fex = exp(fLSFactor0.xyz * I.viewdist);
    return float4(lerp(1, fex, fFogDensity) * fHDRCompressDecode, 1);
}

// object 2088
float4 FFilterLightScatteringAdd(FILTER_INPUT I)
{
    float cost = dot(I.viewdir, fLSSunDir);
    float3 fex = exp(fLSFactor0.xyz * I.viewdist);
    float3 br = (1 + cost * cost) * fLSFactor1.xyz;
    float3 bm = pow(fLSFactor1.w + fLSFactor0.w * cost, -1.5) * fLSFactor2.xyz;
    fex = lerp(1, fex, fFogDensity);
    float3 iex = 1.0 - fex;
    float3 lin = (br + bm) * iex;
    FOG_OUT O;
    O.effect = max(max(iex.x, iex.y), iex.z);
    O.addfactor = lin;
    O.mulfactor = 1.0;
    FHeightFog(O, I.wposition, I.svposition);
    return float4(O.addfactor, O.mulfactor.x);
}

// object 2089
float4 FFilterLightScattering(FILTER_INPUT I)
{
    float cost = dot(I.viewdir, fLSSunDir);
    float3 fex = exp(fLSFactor0.xyz * I.viewdist);
    float3 br = (1 + cost * cost) * fLSFactor1.xyz;
    float3 bm = pow(fLSFactor1.w + fLSFactor0.w * cost, -1.5) * fLSFactor2.xyz;
    fex = lerp(1, fex, fFogDensity);
    float3 iex = 1.0 - fex;
    float3 lin = (br + bm) * iex;
    FOG_OUT O;
    O.addfactor = lin;
    O.mulfactor = fex;
    O.effect = 1.0 - max(max(O.mulfactor.x, O.mulfactor.y), O.mulfactor.z);
    FHeightFog(O, I.wposition, I.svposition);
    float4 color = tBaseMap.Sample(SSPoint, I.texcoord);
    return float4(color.xyz * O.mulfactor + O.addfactor, color.w);
}

// object 2090
float3 FImageBlend(float3 Pa, float3 Pb)
{
    return Pb;
}

// object 2091
float3 FImageBlendScreen(float3 Pa, float3 Pb)
{
    return 1 - (1 - Pa) * (1 - Pb);
}

// object 2092
float3 FImageBlendOverlay(float3 Pa, float3 Pb)
{
    float3 t0 = Pa * Pb * 2;
    float3 t1 = 1 - 2 * (1 - Pa) * (1 - Pb);
    return lerp(t1, t0, step(Pa, 0.5));
}

// object 2093
float3 FImageBlendSoftLight(float3 Pa, float3 Pb)
{
    float3 t0 = pow(Pa, 2 * (1 - Pb));
    float3 t1 = pow(Pa, 1 / (2 * Pb));
    return lerp(t1, t0, step(Pb, 0.5));
}

// object 2094
float3 FImageBlendHardLight(float3 Pa, float3 Pb)
{
    float3 t0 = Pa * Pb * 2;
    float3 t1 = 1 - 2 * (1 - Pa) * (1 - Pb);
    return lerp(t1, t0, step(Pb, 0.5));
}

// object 2095
float3 FImageBlendDodge(float3 Pa, float3 Pb)
{
    return Pa / (1 - Pb);
}

// object 2096
float3 FImageBlendBurn(float3 Pa, float3 Pb)
{
    return 1 - saturate((1 - Pa) / max(Pb, 0.1));
}

// object 2097
float3 FImageBlendDarken(float3 Pa, float3 Pb)
{
    return lerp(Pa, Pb, step(Pb, Pa));
}

// object 2098
float3 FImageBlendLighten(float3 Pa, float3 Pb)
{
    return lerp(Pb, Pa, step(Pb, Pa));
}

// object 2099
float3 FImageBlendDifference(float3 Pa, float3 Pb)
{
    return abs(Pa - Pb);
}

// object 2100
float3 FImageBlendExclusion(float3 Pa, float3 Pb)
{
    return (1 - Pb) * Pa + (1 - Pa) * Pb;
}

// object 2101
IMAGE_PLANE_FILTER_OUT VS_ImagePlaneFilter(IA_FILTER I)
{
    IMAGE_PLANE_FILTER_OUT O = (IMAGE_PLANE_FILTER_OUT)0;
    float2 uv2d = mul(float4(I.texcoord0, 0, 1), fImagePlaneUVTransform).xy;
    float2 uv = I.texcoord0;
    uv *= 2.0;
    uv -= 1.0;
    float4 vec = float4(uv.x, -uv.y, -1.0, 0.0);
    float3 uvcube = mul(fWorld, vec);
    O.svposition = float4(I.position, 0, 1);
    O.texcoord1 = clamp((I.position + fScreenOffset) * fScreenScale, fFilterUVMin, fFilterUVMax);
    O.texcoord2 = uv2d;
    O.texcoord3 = uvcube;
    return O;
}

// object 2102
float4 PS_ImagePlaneFilterBase(IMAGE_PLANE_FILTER_OUT I) : SV_Target
{
    return tBaseMap.Sample(SSFilter, I.texcoord2) * fImagePlaneColor;
}

// object 2103
float4 PS_ImagePlaneFilterCube(IMAGE_PLANE_FILTER_OUT I) : SV_Target
{
    return tCubeMap.Sample(SSFilter, I.texcoord3) * fImagePlaneColor;
}

// object 2104
float4 PS_ImagePlaneFilterBaseEx(IMAGE_PLANE_FILTER_OUT I) : SV_Target
{
    float4 c = tBaseMap.Sample(SSFilter, I.texcoord2) * fImagePlaneColor;
    float3 t = tFilterTempMap1.Sample(SSFilter, I.texcoord1);
    float3 d = FImageBlend(c.xyz, t);
    return float4(lerp(t, d, c.w), 1);
}

// object 2105
float4 PS_ImagePlaneFilterCubeEx(IMAGE_PLANE_FILTER_OUT I) : SV_Target
{
    float4 c = tCubeMap.Sample(SSFilter, I.texcoord3) * fImagePlaneColor;
    float3 t = tFilterTempMap1.Sample(SSFilter, I.texcoord1);
    float3 d = FImageBlend(c.xyz, t);
    return float4(lerp(t, d, c.w), 1);
}

// object 2106
float4 FFilterHaze(FILTER_INPUT I)
{
    float hazeScale = tFilterTempMap1.Sample(SSLinear, I.texcoord).x;
    float3 pos = fHazeFilterUVWOffset.xyz;
    float4 vec = float4(I.texcoord.x, -I.texcoord.y, -1.0, 0.0);
    float3 dir = mul(vec, fViewI).xyz;
    float3 uvw = dir;
    uvw.xyz *= fHazeFilterUVWOffset.w;
    float2 noisy;
    noisy.x = tVolumeMap.Sample(SSWrapLinear, pos + uvw * 1.0).x * 0.5;
    noisy.x += tVolumeMap.Sample(SSWrapLinear, pos + uvw * 2.0).x * 0.25;
    noisy.x += tVolumeMap.Sample(SSWrapLinear, pos + uvw * 4.0).x * 0.125;
    noisy.x += tVolumeMap.Sample(SSWrapLinear, pos + uvw * 8.0).x * 0.0625;
    pos += 0.5;
    noisy.y = tVolumeMap.Sample(SSWrapLinear, pos + uvw * 1.0).x * 0.5;
    noisy.y += tVolumeMap.Sample(SSWrapLinear, pos + uvw * 2.0).x * 0.25;
    noisy.y += tVolumeMap.Sample(SSWrapLinear, pos + uvw * 4.0).x * 0.125;
    noisy.y += tVolumeMap.Sample(SSWrapLinear, pos + uvw * 8.0).x * 0.0625;
    noisy = noisy * 2.0 - 1.0;
    noisy *= hazeScale;
    noisy *= fHazeFilterScale;
    float3 color_haze = tBaseMap.Sample(SSPoint, I.texcoord + noisy).xyz;
    return float4(color_haze.xyz, 1.0);
}

// object 2107
float4 FFilterHazeInverse(FILTER_INPUT I)
{
    float hazeScale = 1.0 - tFilterTempMap1.Sample(SSLinear, I.texcoord).x;
    float3 pos = fHazeFilterUVWOffset.xyz;
    float4 vec = float4(I.texcoord.x, -I.texcoord.y, -1.0, 0.0);
    float3 dir = mul(vec, fViewI).xyz;
    float3 uvw = dir;
    uvw.xyz *= fHazeFilterUVWOffset.w;
    float2 noisy;
    noisy.x = tVolumeMap.Sample(SSWrapLinear, pos + uvw * 1.0).x * 0.5;
    noisy.x += tVolumeMap.Sample(SSWrapLinear, pos + uvw * 2.0).x * 0.25;
    noisy.x += tVolumeMap.Sample(SSWrapLinear, pos + uvw * 4.0).x * 0.125;
    noisy.x += tVolumeMap.Sample(SSWrapLinear, pos + uvw * 8.0).x * 0.0625;
    pos += 0.5;
    noisy.y = tVolumeMap.Sample(SSWrapLinear, pos + uvw * 1.0).x * 0.5;
    noisy.y += tVolumeMap.Sample(SSWrapLinear, pos + uvw * 2.0).x * 0.25;
    noisy.y += tVolumeMap.Sample(SSWrapLinear, pos + uvw * 4.0).x * 0.125;
    noisy.y += tVolumeMap.Sample(SSWrapLinear, pos + uvw * 8.0).x * 0.0625;
    noisy = noisy * 2.0 - 1.0;
    noisy *= hazeScale;
    noisy *= fHazeFilterScale;
    float3 color_haze = tBaseMap.Sample(SSPoint, I.texcoord + noisy).xyz;
    return float4(color_haze.xyz, 1.0);
}

// object 2108
float4 FFilterHazeDepth(FILTER_INPUT I)
{
    float depthFactor = (I.viewdist - fHazeFilterStart) * fHazeFilterInverseRange;
    float heightFactor = (I.wposition.y - fHazeFilterHeightStart) * fHazeFilterHeightInverseRange;
    float hazeScale = max(depthFactor, heightFactor);
    float3 pos = fHazeFilterUVWOffset.xyz;
    float3 dir = I.viewdir;
    float3 uvw = dir;
    uvw.xyz *= fHazeFilterUVWOffset.w;
    float2 noisy;
    noisy.x = tVolumeMap.Sample(SSWrapLinear, pos + uvw * 1.0).x * 0.5;
    noisy.x += tVolumeMap.Sample(SSWrapLinear, pos + uvw * 2.0).x * 0.25;
    noisy.x += tVolumeMap.Sample(SSWrapLinear, pos + uvw * 4.0).x * 0.125;
    noisy.x += tVolumeMap.Sample(SSWrapLinear, pos + uvw * 8.0).x * 0.0625;
    pos += 0.5;
    noisy.y = tVolumeMap.Sample(SSWrapLinear, pos + uvw * 1.0).x * 0.5;
    noisy.y += tVolumeMap.Sample(SSWrapLinear, pos + uvw * 2.0).x * 0.25;
    noisy.y += tVolumeMap.Sample(SSWrapLinear, pos + uvw * 4.0).x * 0.125;
    noisy.y += tVolumeMap.Sample(SSWrapLinear, pos + uvw * 8.0).x * 0.0625;
    noisy = noisy * 2.0 - 1.0;
    noisy *= hazeScale;
    noisy *= fHazeFilterScale;
    float Z_haze = tDepthMap.Sample(SSPoint, I.texcoord + noisy);
    float2 texcoord = I.texcoord;
    if (Z_haze > I.screendepth)
        texcoord += noisy;
    float3 color_haze = tBaseMap.Sample(SSPoint, texcoord).xyz;
    return float4(color_haze, 1.0);
}

// object 2109
float3 FToneMapLinear(float3 c)
{
    return c * fHDRRelativeEncode;
}

// object 2110
float3 FToneMapExposure(float3 c)
{
    c = 1 - exp(c * -fHDRRelativeEncode);
    return c;
}

// object 2111
float3 FToneMapExposureEx(float3 c)
{
    c = pow(1 - exp(c * -fHDRRelativeEncode * 2), 1.5);
    return c;
}

// object 2112
float3 FToneMapReinHard(float3 c)
{
    float3 LumScale = fHDRRelativeEncode * c;
    c = LumScale / (1.0 + LumScale);
    return c;
}

// object 2113
FILTER_OUTPUT_16 VS_AvgLogInit(IA_FILTER I)
{
    FILTER_OUTPUT_16 O = (FILTER_OUTPUT_16)0;
    float2 rhs = fScreenInverseSize * 0.5;
    O.position = float4(I.position, 0, 1);
    O.texcoord0 = float4(I.texcoord0 + float2(rhs.x * 0, rhs.y * 0), I.texcoord0 + float2(rhs.x * 1, rhs.y * 0));
    O.texcoord1 = float4(I.texcoord0 + float2(rhs.x * 0, rhs.y * 1), I.texcoord0 + float2(rhs.x * 1, rhs.y * 1));
    return O;
}

// object 2114
FILTER_OUTPUT_16 VS_AvgLog16(IA_FILTER I)
{
    FILTER_OUTPUT_16 O = (FILTER_OUTPUT_16)0;
    float2 rhs = fScreenInverseSize * 0.25;
    float2 texcoord = I.texcoord0;
    O.position = float4(I.position, 0, 1);
    O.texcoord0 = float4(texcoord + float2(rhs.x * 0, rhs.y * 0), texcoord + float2(rhs.x * 0, rhs.y * 1));
    O.texcoord1 = float4(texcoord + float2(rhs.x * 0, rhs.y * 2), texcoord + float2(rhs.x * 0, rhs.y * 3));
    O.texcoord2 = float4(texcoord + float2(rhs.x * 1, rhs.y * 0), texcoord + float2(rhs.x * 1, rhs.y * 1));
    O.texcoord3 = float4(texcoord + float2(rhs.x * 1, rhs.y * 2), texcoord + float2(rhs.x * 1, rhs.y * 3));
    O.texcoord4 = float4(texcoord + float2(rhs.x * 2, rhs.y * 0), texcoord + float2(rhs.x * 2, rhs.y * 1));
    O.texcoord5 = float4(texcoord + float2(rhs.x * 2, rhs.y * 2), texcoord + float2(rhs.x * 2, rhs.y * 3));
    O.texcoord6 = float4(texcoord + float2(rhs.x * 3, rhs.y * 0), texcoord + float2(rhs.x * 3, rhs.y * 1));
    O.texcoord7 = float4(texcoord + float2(rhs.x * 3, rhs.y * 2), texcoord + float2(rhs.x * 3, rhs.y * 3));
    return O;
}

// object 2115
float4 PS_AvgLog16(FILTER_OUTPUT_16 I) : SV_Target
{
    float l0 = tBaseMap.Sample(SSWrapPoint, I.texcoord0.xy);
    float l1 = tBaseMap.Sample(SSWrapPoint, I.texcoord0.zw);
    float l2 = tBaseMap.Sample(SSWrapPoint, I.texcoord1.xy);
    float l3 = tBaseMap.Sample(SSWrapPoint, I.texcoord1.zw);
    float l4 = tBaseMap.Sample(SSWrapPoint, I.texcoord2.xy);
    float l5 = tBaseMap.Sample(SSWrapPoint, I.texcoord2.zw);
    float l6 = tBaseMap.Sample(SSWrapPoint, I.texcoord3.xy);
    float l7 = tBaseMap.Sample(SSWrapPoint, I.texcoord3.zw);
    float l8 = tBaseMap.Sample(SSWrapPoint, I.texcoord4.xy);
    float l9 = tBaseMap.Sample(SSWrapPoint, I.texcoord4.zw);
    float l10 = tBaseMap.Sample(SSWrapPoint, I.texcoord5.xy);
    float l11 = tBaseMap.Sample(SSWrapPoint, I.texcoord5.zw);
    float l12 = tBaseMap.Sample(SSWrapPoint, I.texcoord6.xy);
    float l13 = tBaseMap.Sample(SSWrapPoint, I.texcoord6.zw);
    float l14 = tBaseMap.Sample(SSWrapPoint, I.texcoord7.xy);
    float l15 = tBaseMap.Sample(SSWrapPoint, I.texcoord7.zw);
    float lavg = (l0 + l1 + l2 + l3 + l4 + l5 + l6 + l7 + l8 + l9 + l10 + l11 + l12 + l13 + l14 + l15) * (1.0 / 16.0);
    return float4(lavg, 0, 0, 0);
}

// object 2116
float4 PS_AvgLogFinal(FILTER_OUTPUT_16 I) : SV_Target
{
    float l0 = tBaseMap.Sample(SSWrapPoint, float2(0.0, 0));
    float l1 = tBaseMap.Sample(SSWrapPoint, float2(0.25, 0));
    float l2 = tBaseMap.Sample(SSWrapPoint, float2(0.5, 0));
    float l3 = tBaseMap.Sample(SSWrapPoint, float2(0.75, 0));
    float l4 = tBaseMap.Sample(SSWrapPoint, float2(0.0, 0.25));
    float l5 = tBaseMap.Sample(SSWrapPoint, float2(0.25, 0.25));
    float l6 = tBaseMap.Sample(SSWrapPoint, float2(0.5, 0.25));
    float l7 = tBaseMap.Sample(SSWrapPoint, float2(0.75, 0.25));
    float l8 = tBaseMap.Sample(SSWrapPoint, float2(0.0, 0.5));
    float l9 = tBaseMap.Sample(SSWrapPoint, float2(0.25, 0.5));
    float l10 = tBaseMap.Sample(SSWrapPoint, float2(0.5, 0.5));
    float l11 = tBaseMap.Sample(SSWrapPoint, float2(0.75, 0.5));
    float l12 = tBaseMap.Sample(SSWrapPoint, float2(0.0, 0.75));
    float l13 = tBaseMap.Sample(SSWrapPoint, float2(0.25, 0.75));
    float l14 = tBaseMap.Sample(SSWrapPoint, float2(0.5, 0.75));
    float l15 = tBaseMap.Sample(SSWrapPoint, float2(0.75, 0.75));
    float lavg = exp(-(l0 + l1 + l2 + l3 + l4 + l5 + l6 + l7 + l8 + l9 + l10 + l11 + l12 + l13 + l14 + l15) * (1.0 / 16.0));
    l0 = tFilterTempMap1.Sample(SSWrapPoint, float2(0.0, 0));
    l1 = tFilterTempMap1.Sample(SSWrapPoint, float2(0.25, 0));
    l2 = tFilterTempMap1.Sample(SSWrapPoint, float2(0.5, 0));
    l3 = tFilterTempMap1.Sample(SSWrapPoint, float2(0.75, 0));
    l4 = tFilterTempMap1.Sample(SSWrapPoint, float2(0.0, 0.25));
    l5 = tFilterTempMap1.Sample(SSWrapPoint, float2(0.25, 0.25));
    l6 = tFilterTempMap1.Sample(SSWrapPoint, float2(0.5, 0.25));
    l7 = tFilterTempMap1.Sample(SSWrapPoint, float2(0.75, 0.25));
    l8 = tFilterTempMap1.Sample(SSWrapPoint, float2(0.0, 0.5));
    l9 = tFilterTempMap1.Sample(SSWrapPoint, float2(0.25, 0.5));
    l10 = tFilterTempMap1.Sample(SSWrapPoint, float2(0.5, 0.5));
    l11 = tFilterTempMap1.Sample(SSWrapPoint, float2(0.75, 0.5));
    l12 = tFilterTempMap1.Sample(SSWrapPoint, float2(0.0, 0.75));
    l13 = tFilterTempMap1.Sample(SSWrapPoint, float2(0.25, 0.75));
    l14 = tFilterTempMap1.Sample(SSWrapPoint, float2(0.5, 0.75));
    l15 = tFilterTempMap1.Sample(SSWrapPoint, float2(0.75, 0.75));
    float lavgc = exp(-((l0 + l1 + l2 + l3 + l4 + l5 + l6 + l7 + l8 + l9 + l10 + l11 + l12 + l13 + l14 + l15) * (1.0 / 16.0)));
    return float4(lerp(lavg, lavgc, fAvgLogBlend) * fAvgLogScale, 1, 1, 1);
}

// object 2117
float4 PS_AvgLogInit(FILTER_OUTPUT_16 I) : SV_Target
{
    const float3 RGB2Y = float3(+0.29901, +0.587, +0.114);
    const float EPSILON = 1e-5;
    float l0 = dot(RGB2Y, tBaseMap.Sample(SSWrapPoint, I.texcoord0.xy));
    float l1 = dot(RGB2Y, tBaseMap.Sample(SSWrapPoint, I.texcoord0.zw));
    float l2 = dot(RGB2Y, tBaseMap.Sample(SSWrapPoint, I.texcoord1.xy));
    float l3 = dot(RGB2Y, tBaseMap.Sample(SSWrapPoint, I.texcoord1.zw));
    float lavg = log(EPSILON + l0) + log(EPSILON + l1) + log(EPSILON + l2) + log(EPSILON + l3);
    return float4(lavg * 0.25, 0, 0, 0);
}

// object 2118
float4 PS_AverageCount(FILTER_INPUT I) : SV_Target
{
    float y = tBaseMap.Sample(SSWrapPoint, I.texcoord).x;
    float threshold = I.texcoord1.x + I.texcoord1.y;
    clip(y - threshold);
    return float4(1, 1, 1, 1);
}

// object 2119
float4 FFilterColorFog(FILTER_INPUT I)
{
    float depthFactor = FDistanceFog(I.viewdist);
    float factor = saturate(depthFactor);
    float3 fc = fFogColor;
    return float4(fc.xyz, factor * fFogColor.w);
}

// object 2120
float4 FFilterColorFogHeight(FILTER_INPUT I)
{
    float depthFactor = FDistanceFog(I.viewdist);
    float heightFactor = (I.wposition.y - fFogHStart) * fFogHInvRange;
    float factor = saturate(max(depthFactor, heightFactor));
    float3 fc = fFogColor;
    return float4(fc.xyz, factor * fFogColor.w);
}

// object 2121
CUBEMAP_FILTER_OUTPUT VS_CubicBlur(IA_CUBEMAP_FILTER I)
{
    CUBEMAP_FILTER_OUTPUT O;
    O.position = float4(I.position.x, I.position.y, 0, 1);
    O.view = I.view;
    return O;
}

// object 2122
float4 PS_CubicBlur(CUBEMAP_FILTER_OUTPUT I) : SV_Target
{
    float3 n = normalize(I.view);
    float3 t = normalize(cross(n, fCubeMapUpVector));
    float3 col = 0;
    float amount = 0;
    float3 texcoord = n - t * fCubeMapDelta * 4;
    for (int i = 0; i < 9; ++i)
    {
        float3 present_col = tCubeMap.SampleLevel(SSPoint, texcoord, fCubeMapMipLevel).xyz;
        float cos_theta_pow = pow(dot(normalize(texcoord), n), fCubeMapPow);
        col += present_col * cos_theta_pow;
        amount += cos_theta_pow;
        texcoord += t * fCubeMapDelta;
    }
    col /= amount;
    return float4(col.xyz, 1);
}

// object 2123
CUBEMAP_FILTER_OUTPUT VS_CubicBlend(IA_CUBEMAP_FILTER I)
{
    CUBEMAP_FILTER_OUTPUT O;
    O.position = float4(I.position.x, I.position.y, 0, 1);
    O.view = I.view;
    return O;
}

// object 2124
float4 PS_CubicBlend(CUBEMAP_FILTER_OUTPUT I) : SV_Target
{
    float4 col0 = tCubeMap.SampleLevel(SSPoint, I.view, fCubeMapMipLevel);
    float4 col1 = tCubeBlendMap.SampleLevel(SSPoint, I.view, fCubeMapMipLevel);
    return lerp(col0, col1, fCubeMapBlendFactor);
}

// object 2125
float4 FDOFFilterDownScale(FILTER_INPUT I)
{
    float3 col;
    col = tBaseMap.Sample(SSFilter, I.texcoord).xyz;
    float z = I.screendepth;
    if (z > fDOFFocus)
    {
        z = 1.0;
    }
    return float4(col, z);
}

// object 2126
float correctDepthSub(float fDepth)
{
    float fD2;
    float3 param_near = float3(fDOFCorrectParamNear, -fDOFNearLimit, 0);
    float3 param_far = float3(fDOFCorrectParamFar, 0, fDOFFarLimit);
    float3 param = fDepth < fDOFFocus ? param_near : param_far;
    fD2 = clamp((fDepth - fDOFFocus) * param.x, param.y, param.z);
    return fD2;
}

// object 2127
float4 FDOFFilterPoisson(FILTER_INPUT I)
{
    float fZ = I.screendepth;
    float fDepth = correctDepthSub(fZ);
    float fBlur = abs(fDepth);
    float fDiscRadius = abs(fZ * fDOFCoCScale - fDOFCoCBias);
    float fDiscRadiusL = fDiscRadius * fDOFRadiusScale;
    float4 vColSum = 0;
    ;
    for (int t = 0; t < 8; ++t)
    {
        float2 vCoordL = I.texcoord + fDiscRadiusL * fDOFPoissonOffsets[t].xy;
        float4 vColL = tDOFMap.Sample(SSLinear, vCoordL);
        vColL.xyz *= fDOFGradateColor.xyz;
        float fZL = vColL.w;
        float fDepthL = correctDepthSub(fZL);
        float fBlurL;
        if (fDepth > fDepthL && fDepthL < 0)
            fBlurL = max(abs(fDepthL), fBlur);
        else
            fBlurL = fBlur;
        float4 tap = float4(vColL.xyz, fBlurL);
        vColSum += tap;
    }
    vColSum = vColSum / 8;
    return float4(FToneMap(vColSum.xyz), vColSum.w);
}

// object 2128
float4 FDOFFilterLight(FILTER_INPUT I)
{
    float3 vColL = tDOFMap.Sample(SSLinear, I.texcoord).xyz;
    vColL *= fDOFGradateColor.xyz;
    float fZ = I.screendepth;
    float fDepth = correctDepthSub(fZ);
    float fBlur = abs(fDepth);
    return float4(FToneMap(vColL), fBlur);
}

// object 2129
float4 FDOFFilterLight2(FILTER_INPUT I)
{
    float fZ = I.screendepth;
    float fDepth = correctDepthSub(fZ);
    float4 vColL = tDOFMap.Sample(SSLinear, I.texcoord);
    vColL.xyz *= fDOFGradateColor.xyz;
    float fZL = vColL.w;
    float fDepthL = correctDepthSub(fZL);
    vColL.w = fDepthL;
    float fBlur;
    if (fDepth > fDepthL && fDepthL < 0)
        fBlur = max(abs(fDepthL), abs(fDepth));
    else
        fBlur = abs(fDepth);
    return float4(FToneMap(vColL), fBlur);
}

// object 2130
float4 FGSDOFCopy(FILTER_INPUT I)
{
    float4 color0 = tFilterTempMap2.SampleLevel(SSWrapLinear, I.texcoord * 0.5, 0);
    float4 color1 = tFilterTempMap2.SampleLevel(SSWrapLinear, I.texcoord * 0.5 + float2(0.5, 0), 0);
    color0 += tFilterTempMap2.SampleLevel(SSWrapLinear, I.texcoord * 0.25 + float2(0, 0.75), 0);
    color1 += tFilterTempMap2.SampleLevel(SSWrapLinear, I.texcoord * 0.25 + float2(0.5, 0.75), 0);
    float vz = tDepthMap.SampleLevel(SSBorderPoint, I.texcoord, 0).x - fDOFFocus;
    float df;
    if (vz < 0)
    {
        df = vz * fDOFCorrectParamNear * 4;
    }
    else
    {
        df = vz * fDOFCorrectParamFar * 4;
    }
    color1 *= clamp(df, 0, 1);
    float4 color = color0 + color1;
    float4 colortemp = color;
    if (color.w > 0)
    {
        color.xyz = color.xyz * (1.0 / color.w);
        color.w = min(color.w, 1);
    }
    else
    {
        color = float4(0, 0, 0, 0);
    }
    color.xyz *= fDOFGradateColor;
    return color;
}

// object 2131
GS_DOF_INPUT VS_GSDOFFilter(VS_DOF_INPUT I)
{
    GS_DOF_INPUT O = (GS_DOF_INPUT)0;
    int3 suv = int3(I.co * 2, I.ro * 2, 0);
    float depth = dot(tDepthMap.Load(suv), float4(256.0 / 65793.0, 1.0 / 65793.0, 0.0, 65536.0 / 65793.0));
    float vz = tDepthMap.Load(suv).x - fDOFFocus;
    float df;
    if (vz < 0)
    {
        df = clamp(vz * fDOFCorrectParamNear, 0, fDOFNearLimit);
        O.btri = 0;
    }
    else
    {
        df = clamp(vz * fDOFCorrectParamFar, 0, fDOFFarLimit);
        O.btri = 1;
    }
    float px = fDOFRadiusScale * df;
    if (px >= 1)
    {
        if (px > 8)
        {
            O.btri += 2;
        }
        float2 uv = (float2)suv.xy * fScreenInverseSize;
        float3 col = tBaseMap.Load(suv + int3(0, 0, 0));
        col += tBaseMap.Load(suv + int3(0, 1, 0));
        col += tBaseMap.Load(suv + int3(0, -1, 0));
        col += tBaseMap.Load(suv + int3(1, 0, 0));
        col += tBaseMap.Load(suv + int3(-1, 0, 0));
        col *= 0.2;
        O.position.x = uv.x * 2.0 - 1.0;
        O.position.y = uv.y * -2.0 + 1.0;
        O.position.z = 0;
        O.position.w = 1;
        O.position2 = O.position;
        O.position3 = O.position;
        float2 ofs = px * fScreenInverseSize * 2;
        O.position.x -= ofs.x * 3;
        O.position.y += ofs.y;
        O.position2.x += ofs.x;
        O.position2.y += ofs.y;
        O.position3.x += ofs.x;
        O.position3.y -= ofs.y * 3;
        O.color = float4(col.xyz, 1.0) * (1.0 / (px * 4));
    }
    else
    {
        O.btri = 5;
    }
    return O;
}

// object 2132
void GS_GSDOFFilter(GS_DOF_INPUT I, inout sampler so)
{
    GS_DOF_OUTPUT O;
    if (I[0].btri != 5)
    {
        O.VPIndex = I[0].btri;
        O.color = I[0].color;
        O.position = I[0].position;
        O.texuv = float2(-1, 0);
        so.Append(O);
        O.color = I[0].color;
        O.position = I[0].position2;
        O.texuv = float2(1, 0);
        so.Append(O);
        O.color = I[0].color;
        O.position = I[0].position3;
        O.texuv = float2(1, 2);
        so.Append(O);
        so.RestartStrip();
    }
}

// object 2133
float4 PS_GSDOFFilter(PS_DOF_INPUT I) : SV_TARGET
{
    return tFilterTempMap1.SampleLevel(SSBorderPoint, I.texuv, 0).x * I.color;
}

// object 2134
float FBokehAlpha(float depth, float count)
{
    float ret = saturate(depth * fBokehAlphaScale);
    return ret;
}

// object 2135
float FBokehCompressFactor()
{
    return 1;
}

// object 2136
float FBokehCompressRangeFactor()
{
    return fBokehRangeScale;
}

// object 2137
float FBokehBleeding(float depth)
{
    float visible = 1;
    if (depth < 0.0)
        visible = 0;
    return visible;
}

// object 2138
float FBokehAntiBleeding(float depth)
{
    return saturate(depth);
}

// object 2139
float4 FBokehMask(FILTER_INPUT I)
{
    float3 bokeh = (float3)0;
    float fZ = I.screendepth;
    float fDepth = correctDepthSub(fZ);
    float visible = FBokehBleeding(fDepth);
    float3 color = tBaseMap.Sample(SSLinear, I.texcoord);
    return float4(color * FBokehCompressFactor(), visible);
}

// object 2140
float4 FBokehMaskDither(FILTER_INPUT I)
{
    float3 bokeh = (float3)0;
    float fZ = I.screendepth;
    float fDepth = correctDepthSub(fZ);
    float visible = FBokehBleeding(fDepth);
    float3 color = tBaseMap.Sample(SSLinear, I.texcoord);
    float xx = fmod(floor(I.svposition.x), 2);
    float yy = fmod(floor(I.svposition.y), 2);
    if (xx == 0)
    {
        if (yy == 0)
        {
            color.xyz += fBokehDitherScale;
        }
    }
    else
    {
        if (yy == 0)
        {
            color.xyz -= fBokehDitherScale;
        }
        else
        {
            color.xyz += fBokehDitherScale * 2.0;
        }
    }
    return float4(color * FBokehCompressFactor(), visible);
}

// object 2141
float4 FBokehReductionBlend(FILTER_INPUT I)
{
    float fZ = I.screendepth;
    float fDepth = correctDepthSub(fZ);
    clip(fDepth);
    return tBaseMap.Sample(SSLinear, I.texcoord);
}

// object 2142
float4 FBokehNearCopy(FILTER_INPUT I)
{
    float4 color = tBaseMap.SampleLevel(SSLinear, I.texcoord, 0, int2(0, 0));
    color.w = tBaseMap.SampleLevel(SSLinear, I.texcoord, 0, int2(1, 1)).w + tBaseMap.SampleLevel(SSLinear, I.texcoord, 0, int2(-1, 1)).w + tBaseMap.SampleLevel(SSLinear, I.texcoord, 0, int2(1, -1)).w + tBaseMap.SampleLevel(SSLinear, I.texcoord, 0, int2(-1, -1)).w;
    color.w *= 0.25;
    return color;
}

// object 2143
float4 FBokehInflateMask(FILTER_INPUT I)
{
    float ret_depth = tBaseMap.SampleLevel(SSPoint, I.texcoord, 0, 0);
    float fZ = 1;
    float fDepth = correctDepthSub(fZ);
    float fDiscRadius = abs(fZ * fDOFCoCScale - fDOFCoCBias);
    float count = 1;
    [unroll] for (int i = 0; i < FSampleCount(); i++)
    {
        float2 uv = fBokehTap[i] * fDiscRadius + I.texcoord;
        float depth = tBaseMap.SampleLevel(SSPoint, uv, 0, 0);
        if (depth < fDOFFocus)
        {
            ret_depth += depth;
            count += 1;
        }
    }
    ret_depth /= count;
    return ret_depth;
}

// object 2144
float FBokehMaskValue(float mask, float dist)
{
    return mask;
}

// object 2145
float FBokehInverseMaskValue(float mask, float dist)
{
    return 1 - mask;
}

// object 2146
float FBokehAntiBleedingMaskValue(float mask, float dist)
{
    return sign(saturate(dist * 1.25 - mask));
}

// object 2147
float FBokehAntiBleedingInverseMaskValue(float mask, float dist)
{
    return 1 - sign(mask);
}

// object 2148
void FBokehCalculation(inout float3 bokeh, inout float count, float2 scr_uv, float radius, float dist)
{
    float mip_bias = max(0, fBokehMipBias + radius * fBokehMipScale);
    [unroll] for (int i = 0; i < FSampleCount(); i++)
    {
        float2 uv = fBokehTap[i] * radius + scr_uv;
        float4 col = tBaseMap.SampleLevel(SSLinear, uv, mip_bias, 0);
        float flag = FBokehMaskValue(col.w, dist);
        bokeh += flag * col.xyz;
        count += flag;
    }
    bokeh /= count * FBokehCompressFactor();
}

// object 2149
float FBokehDefaultFarZ(FILTER_INPUT I)
{
    return I.screendepth;
}

// object 2150
float FBokehReductionFarZ(FILTER_INPUT I)
{
    float Z = max(max(tDepthMap.SampleLevel(SSPoint, I.texcoord, 0, int2(1, 1)).x, tDepthMap.SampleLevel(SSPoint, I.texcoord, 0, int2(-1, 1)).x), max(tDepthMap.SampleLevel(SSPoint, I.texcoord, 0, int2(1, 1)).x, tDepthMap.SampleLevel(SSPoint, I.texcoord, 0, int2(1, 0)).x));
    float Z2 = max(max(tDepthMap.SampleLevel(SSPoint, I.texcoord, 0, int2(-1, 0)).x, tDepthMap.SampleLevel(SSPoint, I.texcoord, 0, int2(1, -1)).x), max(tDepthMap.SampleLevel(SSPoint, I.texcoord, 0, int2(0, -1)).x, tDepthMap.SampleLevel(SSPoint, I.texcoord, 0, int2(-1, -1)).x));
    return max(max(Z, Z2), I.screendepth);
}

// object 2151
float4 FBokehFarFilter(FILTER_INPUT I)
{
    float fZ = FBokehDefaultFarZ(I);
    float fDepth = correctDepthSub(fZ);
    float fBlur = abs(fDepth);
    float radius = abs(fZ * fDOFCoCScale - fDOFCoCBias) * fBlur;
    float3 bokeh = 0;
    float count = 0;
    float alpha = 0;
    [branch] if (fDepth >= 0.0001)
    {
        FBokehCalculation(bokeh, count, I.texcoord, radius, fDepth);
        alpha = FBokehAlpha(fDepth, count);
        alpha = min(saturate(radius * 3), alpha);
    }
    else
    {
        bokeh = tBaseMap.Sample(SSLinear, I.texcoord) / FBokehCompressFactor();
    }
    bokeh *= fDOFGradateColor;
    return float4(FToneMap(bokeh), alpha);
}

// object 2152
float4 FBokehNearFilter(FILTER_INPUT I)
{
    float fZ = tDepthMap.Sample(SSFilter, I.texcoord);
    float fDepth = correctDepthSub(fZ);
    float fBlur = abs(fDepth);
    float radius = abs(fZ * fDOFCoCScale - fDOFCoCBias) * fBlur;
    float3 bokeh = 0;
    float count = 0;
    float alpha = 0;
    [branch] if (fDepth <= 0.0001)
    {
        FBokehCalculation(bokeh, count, I.texcoord, radius, fDepth);
        alpha = FBokehAlpha(-fDepth, count) * 2.0;
        alpha *= count / (float)FSampleCount();
        alpha = min(saturate(radius * 3), alpha);
    }
    if (count == 0)
    {
        bokeh = tBaseMap.Sample(SSLinear, I.texcoord) / FBokehCompressFactor();
    }
    bokeh *= fDOFGradateColor;
    return float4(FToneMap(bokeh), alpha);
}

// object 2153
float FFilterEdgeAntiAliasingGetDepth(float2 uv, int2 offset)
{
    float Z = tDepthMap.Sample(SSPoint, uv, offset);
    return Z;
}

// object 2154
float FFilterEdgeAntiAliasingGetEdgeWeight(float2 screenPos)
{
    const int2 offsets[9] = {int2(0, 0), int2(-1, -1), int2(0, -1), int2(1, -1), int2(1, 0), int2(1, 1), int2(0, 1), int2(-1, 1), int2(-1, 0)};
    float Depth[9];
    for (int i = 0; i < 9; ++i)
    {
        Depth[i] = FFilterEdgeAntiAliasingGetDepth(screenPos, offsets[i]);
    }
    float4 Deltas1;
    float4 Deltas2;
    Deltas1.x = Depth[1];
    Deltas1.y = Depth[2];
    Deltas1.z = Depth[3];
    Deltas1.w = Depth[4];
    Deltas2.x = Depth[5];
    Deltas2.y = Depth[6];
    Deltas2.z = Depth[7];
    Deltas2.w = Depth[8];
    Deltas1 = abs(Deltas1 - Depth[0]);
    Deltas2 = abs(Depth[0] - Deltas2);
    float4 maxDeltas = max(Deltas1, Deltas2);
    float4 minDeltas = max(min(Deltas1, Deltas2), fFilterEdgeAntiAliasingDepthMinimum);
    float4 depthResults = step(minDeltas * fFilterEdgeAntiAliasingDepthFactor, maxDeltas);
    return (depthResults.x + depthResults.y + depthResults.z + depthResults.w) * 0.25;
}

// object 2155
float FFilterEdgeAntiAliasingGetEdgeWeightFast(float2 screenPos)
{
    const int2 offsets[5] = {int2(0, 0), int2(0, -1), int2(1, 0), int2(0, 1), int2(-1, 0)};
    float Depth[5];
    for (int i = 0; i < 5; ++i)
    {
        Depth[i] = FFilterEdgeAntiAliasingGetDepth(screenPos, offsets[i]);
    }
    float2 Deltas1;
    float2 Deltas2;
    Deltas1.x = Depth[1];
    Deltas1.y = Depth[2];
    Deltas2.x = Depth[3];
    Deltas2.y = Depth[4];
    Deltas1 = abs(Deltas1 - Depth[0]);
    Deltas2 = abs(Depth[0] - Deltas2);
    float2 maxDeltas = max(Deltas1, Deltas2);
    float2 minDeltas = max(min(Deltas1, Deltas2), fFilterEdgeAntiAliasingDepthMinimum);
    float2 depthResults = step(minDeltas * fFilterEdgeAntiAliasingDepthFactor, maxDeltas);
    return (depthResults.x + depthResults.y) * 0.5;
}

// object 2156
float4 FFilterEdgeAntiAliasing(FILTER_INPUT I)
{
    float weight = FFilterEdgeAntiAliasingGetEdgeWeight(I.texcoord);
    weight = saturate(weight);
    float2 offset = fFilterEdgeAntiAliasingSamplingFactor * weight * fScreenInverseSize;
    float4 s0 = tBaseMap.Sample(SSLinear, I.texcoord + float2(-offset.x, -offset.y));
    float4 s1 = tBaseMap.Sample(SSLinear, I.texcoord + float2(offset.x, -offset.y));
    float4 s2 = tBaseMap.Sample(SSLinear, I.texcoord + float2(-offset.x, offset.y));
    float4 s3 = tBaseMap.Sample(SSLinear, I.texcoord + float2(offset.x, offset.y));
    float4 s = 0.25 * (s0 + s1 + s2 + s3);
    return s;
}

// object 2157
float4 FFilterEdgeAntiAliasingDynamicBranch(FILTER_INPUT I)
{
    float weight = FFilterEdgeAntiAliasingGetEdgeWeight(I.texcoord);
    weight = saturate(weight);
    float4 s;
    if (weight <= 0.0)
    {
        s = 0;
        discard;
    }
    else
    {
        float2 offset = fFilterEdgeAntiAliasingSamplingFactor * weight * fScreenInverseSize;
        float4 s0 = tBaseMap.Sample(SSLinear, I.texcoord + float2(-offset.x, -offset.y));
        float4 s1 = tBaseMap.Sample(SSLinear, I.texcoord + float2(offset.x, -offset.y));
        float4 s2 = tBaseMap.Sample(SSLinear, I.texcoord + float2(-offset.x, offset.y));
        float4 s3 = tBaseMap.Sample(SSLinear, I.texcoord + float2(offset.x, offset.y));
        s = 0.25 * (s0 + s1 + s2 + s3);
    }
    return s;
}

// object 2158
float4 FFilterEdgeAntiAliasingOutputWeight(FILTER_INPUT I)
{
    float weight = FFilterEdgeAntiAliasingGetEdgeWeight(I.texcoord);
    weight = saturate(weight);
    return float4(weight.xxx, 1.0);
}

// object 2159
float FFilterGodRaysAlpha()
{
    return 1;
}

// object 2160
float FFilterGodRaysAlphaOcclusion()
{
    return FFOcclusionFactor();
}

// object 2161
float FFilterGodRaysScale()
{
    return 1;
}

// object 2162
float FFilterGodRaysScaleOcclusion()
{
    return saturate(fGodRaysBlurWidthScale * FFOcclusionFactor() + fGodRaysBlurWidthOffset);
}

// object 2163
float4 FFilterGodRaysSourceColor(float4 color)
{
    return color;
}

// object 2164
float4 FFilterGodRaysSourceGrayColor(float4 color)
{
    color.xyz = dot(color.xyz, float3(0.299, 0.587, 0.114)).xxx;
    return color;
}

// object 2165
float4 FFilterGodRaysThreshold(float2 uv, FILTER_INPUT I)
{
    float3 tmp = tBaseMap.Sample(SSBorderLinear, uv).xyz;
    float gray = dot(tmp.xyz, float3(0.299, 0.587, 0.114));
    float4 color;
    color.xyz = gray > fGodRaysThreshold ? tmp : 0;
    color.w = gray > fGodRaysShadowThreshold ? 1 : 0;
    return color;
}

// object 2166
float4 FFilterGodRaysThresholdWithZ(float2 uv, FILTER_INPUT I)
{
    float3 tmp = tBaseMap.Sample(SSBorderLinear, uv).xyz;
    float gray = dot(tmp.xyz, float3(0.299, 0.587, 0.114));
    float4 color;
    color.xyz = gray > fGodRaysThreshold ? tmp : 0;
    color.w = gray > fGodRaysShadowThreshold ? 0 : 1;
    float depth = tDepthMap.Sample(SSBorderPoint, uv);
    color = depth > fGodRaysOrigin.z ? color : 0;
    float weight = pow(saturate(1 - length((fGodRaysOrigin - uv) * float2(1, fScreenSize.y * fScreenInverseSize.x))), fGodRaysMaskWeight);
    return float4(color.xyz, 1.0 - color.w) * weight;
}

// object 2167
float4 FFilterGodRaysThreshold3DBoundMaskWeightZero(float2 uv, FILTER_INPUT I)
{
    float3 tmp = tBaseMap.Sample(SSBorderLinear, uv).xyz;
    float gray = dot(tmp.xyz, float3(0.299, 0.587, 0.114));
    float4 color;
    color.xyz = gray > fGodRaysThreshold ? tmp : 0;
    color.w = gray > fGodRaysShadowThreshold ? 0 : 1;
    return color;
}

// object 2168
float4 FFilterGodRaysThreshold3DBound(float2 uv, FILTER_INPUT I)
{
    float3 tmp = tBaseMap.Sample(SSBorderLinear, uv).xyz;
    float gray = dot(tmp.xyz, float3(0.299, 0.587, 0.114));
    float4 color;
    color.xyz = gray > fGodRaysThreshold ? tmp : 0;
    color.w = gray > fGodRaysShadowThreshold ? 0 : 1;
    float depth = saturate(tDepthMap.Sample(SSBorderPoint, uv));
    float4 wpos = mul(float4(I.sposition.xy, depth, 1), fViewProjI);
    float3 wposition = wpos.xyz / wpos.w;
    float weight = pow(saturate(1 - distance(fGodRaysWorldOrigin, wposition) / fGodRaysMaskRadius), fGodRaysMaskWeight);
    return color * weight;
}

// object 2169
float2 FGodRaysDirection(FILTER_INPUT I)
{
    float samples = fGodRaysSamples;
    float2 spos = fGodRaysOrigin;
    float2 dir = spos - I.texcoord;
    if (spos.x < 0)
    {
        float t = (0 - I.texcoord.x) / dir.x;
        spos.x = 0;
        spos.y = I.texcoord.y + dir.y * t;
    }
    if (spos.x > 1)
    {
        float t = (1 - I.texcoord.x) / dir.x;
        spos.x = 1;
        spos.y = I.texcoord.y + dir.y * t;
    }
    dir = spos - I.texcoord;
    if (spos.y < 0)
    {
        float t = (0 - I.texcoord.y) / dir.y;
        spos.y = 0;
        spos.x = I.texcoord.x + dir.x * t;
    }
    if (spos.y > 1)
    {
        float t = (1 - I.texcoord.y) / dir.y;
        spos.y = 1;
        spos.x = I.texcoord.x + dir.x * t;
    }
    dir = (spos - I.texcoord) / samples;
    return dir * FFilterGodRaysScale();
}

// object 2170
float4 FFilterGodRaysIteratorSC(FILTER_INPUT I)
{
    float2 ofs = float2(0, fScreenInverseSize.y * 0.5);
    float4 color = 0;
    float decay = fGodRaysDecay * FFilterGodRaysScale();
    color += tBaseMap.Sample(SSClampPoint, I.texcoord + ofs) * decay;
    color += tBaseMap.Sample(SSClampPoint, I.texcoord + ofs * 2) * decay * decay;
    color += tBaseMap.Sample(SSClampPoint, I.texcoord + ofs * 3) * decay * decay * decay;
    color += tBaseMap.Sample(SSClampPoint, I.texcoord + ofs * 4) * decay * decay * decay * decay;
    return color * 0.25;
}

// object 2171
float4 FFilterGodRaysBlend(FILTER_INPUT I)
{
    float4 color = 0;
    color.xyz += tFilterTempMap1.Sample(SSClampPoint, I.texcoord);
    color += tBaseMap.Sample(SSClampLinear, I.texcoord);
    return color;
}

// object 2172
float4 FFilterGodRaysP2O(FILTER_INPUT I)
{
    float2 dt = I.texcoord - fGodRaysOrigin;
    float oy = 1.0 - length(dt) / 2.0;
    float ox = atan2(dt.y, dt.x) / 3.1415927 * 0.5;
    float4 color = tBaseMap.Sample(SSP2O, float2(ox, oy));
    return color * fGodRaysColor * oy;
}

// object 2173
float4 FFilterGodRaysO2P(FILTER_INPUT I)
{
    float theta = I.texcoord.x * 3.1415927 * 2.0;
    float range = (1 - I.texcoord.y) * 2.0;
    float2 uv;
    sincos(I.texcoord.x * 3.1415927 * 2.0, uv.y, uv.x);
    uv = uv * range + fGodRaysOrigin;
    I.sposition.xy = uv * float2(2.0, -2.0) + float2(-1.0, 1.0);
    float4 Output = FFilterGodRaysThreshold(uv, I);
    return FFilterGodRaysSourceColor(Output);
}

// object 2174
float4 FFilterGodRaysBegin(FILTER_INPUT I)
{
    float2 spos = fGodRaysOrigin;
    float2 dir = spos - I.texcoord;
    if (spos.x < 0)
    {
        float t = (0 - I.texcoord.x) / dir.x;
        spos.x = 0;
        spos.y = I.texcoord.y + dir.y * t;
    }
    if (spos.x > 1)
    {
        float t = (1 - I.texcoord.x) / dir.x;
        spos.x = 1;
        spos.y = I.texcoord.y + dir.y * t;
    }
    dir = spos - I.texcoord;
    if (spos.y < 0)
    {
        float t = (0 - I.texcoord.y) / dir.y;
        spos.y = 0;
        spos.x = I.texcoord.x + dir.x * t;
    }
    if (spos.y > 1)
    {
        float t = (1 - I.texcoord.y) / dir.y;
        spos.y = 1;
        spos.x = I.texcoord.x + dir.x * t;
    }
    float coeff = length(spos - I.texcoord) / length(fGodRaysOrigin - I.texcoord);
    float4 Output = FFilterGodRaysThreshold(I.texcoord, I);
    Output.xyz *= coeff;
    return FFilterGodRaysSourceColor(Output);
}

// object 2175
float4 FFilterGodRays16SamplesIterator(FILTER_INPUT I)
{
    float2 dir = FGodRaysDirection(I);
    float4 color = 0;
    color += tBaseMap.Sample(SSBorderLinear, I.texcoord + dir * fGodRayParams[0].x) * fGodRayParams[0].y;
    color += tBaseMap.Sample(SSBorderLinear, I.texcoord + dir * fGodRayParams[0].z) * fGodRayParams[0].w;
    color += tBaseMap.Sample(SSBorderLinear, I.texcoord + dir * fGodRayParams[1].x) * fGodRayParams[1].y;
    color += tBaseMap.Sample(SSBorderLinear, I.texcoord + dir * fGodRayParams[1].z) * fGodRayParams[1].w;
    color += tBaseMap.Sample(SSBorderLinear, I.texcoord + dir * fGodRayParams[2].x) * fGodRayParams[2].y;
    color += tBaseMap.Sample(SSBorderLinear, I.texcoord + dir * fGodRayParams[2].z) * fGodRayParams[2].w;
    color += tBaseMap.Sample(SSBorderLinear, I.texcoord + dir * fGodRayParams[3].x) * fGodRayParams[3].y;
    color += tBaseMap.Sample(SSBorderLinear, I.texcoord + dir * fGodRayParams[3].z) * fGodRayParams[3].w;
    color += tBaseMap.Sample(SSBorderLinear, I.texcoord + dir * fGodRayParams[4].x) * fGodRayParams[4].y;
    color += tBaseMap.Sample(SSBorderLinear, I.texcoord + dir * fGodRayParams[4].z) * fGodRayParams[4].w;
    color += tBaseMap.Sample(SSBorderLinear, I.texcoord + dir * fGodRayParams[5].x) * fGodRayParams[5].y;
    color += tBaseMap.Sample(SSBorderLinear, I.texcoord + dir * fGodRayParams[5].z) * fGodRayParams[5].w;
    color += tBaseMap.Sample(SSBorderLinear, I.texcoord + dir * fGodRayParams[6].x) * fGodRayParams[6].y;
    color += tBaseMap.Sample(SSBorderLinear, I.texcoord + dir * fGodRayParams[6].z) * fGodRayParams[6].w;
    color += tBaseMap.Sample(SSBorderLinear, I.texcoord + dir * fGodRayParams[7].x) * fGodRayParams[7].y;
    color += tBaseMap.Sample(SSBorderLinear, I.texcoord + dir * fGodRayParams[7].z) * fGodRayParams[7].w;
    return color;
}

// object 2176
float4 FFilterGodRays8SamplesIterator(FILTER_INPUT I)
{
    float2 dir = FGodRaysDirection(I);
    float4 color = 0;
    color += tBaseMap.Sample(SSBorderLinear, I.texcoord + dir * fGodRayParams[0].x) * fGodRayParams[0].y;
    color += tBaseMap.Sample(SSBorderLinear, I.texcoord + dir * fGodRayParams[0].z) * fGodRayParams[0].w;
    color += tBaseMap.Sample(SSBorderLinear, I.texcoord + dir * fGodRayParams[1].x) * fGodRayParams[1].y;
    color += tBaseMap.Sample(SSBorderLinear, I.texcoord + dir * fGodRayParams[1].z) * fGodRayParams[1].w;
    color += tBaseMap.Sample(SSBorderLinear, I.texcoord + dir * fGodRayParams[2].x) * fGodRayParams[2].y;
    color += tBaseMap.Sample(SSBorderLinear, I.texcoord + dir * fGodRayParams[2].z) * fGodRayParams[2].w;
    color += tBaseMap.Sample(SSBorderLinear, I.texcoord + dir * fGodRayParams[3].x) * fGodRayParams[3].y;
    color += tBaseMap.Sample(SSBorderLinear, I.texcoord + dir * fGodRayParams[3].z) * fGodRayParams[3].w;
    return color;
}

// object 2177
float4 FFilterGodRaysCopy(FILTER_INPUT I)
{
    float4 Output = tBaseMap.Sample(SSBorderLinear, I.texcoord);
    Output *= fGodRaysColor * FFilterGodRaysAlpha();
    return Output;
}

// object 2178
float4 FFilterGodRaysGammaCopy(FILTER_INPUT I)
{
    float4 Output = tBaseMap.Sample(SSBorderLinear, I.texcoord);
    Output = pow(Output, fGodRaysGamma);
    Output *= fGodRaysColor * FFilterGodRaysAlpha();
    return Output;
}

// object 2179
void FBlurDistanceMask(FILTER_INPUT I, float mask)
{
}

// object 2180
void FBlurDistanceMaskEnable(FILTER_INPUT I, float mask)
{
    float atten = saturate(1.0 - distance(I.wposition, fCameraPos) * fDistanceMask);
    mask = max(atten, mask);
}

// object 2181
float4 FBlurAlphaMask(float4 color, float mask)
{
    color.w = pow(saturate(1.0 - mask), fMaskAttenuation);
    return color;
}

// object 2182
float4 FBlurAlphaMaskEnable(float4 color, float mask)
{
    color.w *= pow(saturate(1.0 - mask), fMaskAttenuation);
    return color;
}

// object 2183
float4 FBlurMaskFilter(FILTER_INPUT I)
{
    float mask = 0;
    for (int i = 0; i < FSampleCount(); ++i)
    {
        float atten = saturate(1.0 - distance(I.wposition, fSphereMask[i].xyz) * fSphereMask[i].w);
        mask = max(atten, mask);
    }
    float4 color = tBaseMap.Sample(SSFilter, I.texcoord) * I.color;
    color.w *= pow(saturate(1.0 - mask), fMaskAttenuation);
    return FBlurAlphaMask(color, mask);
}

// object 2184
float4 FBlurMaskCopyColor(FILTER_INPUT I)
{
    return tBaseMap.Sample(SSFilter, I.texcoord) * I.color * tFilterTempMap1.Sample(SSPoint, I.texcoord).w;
}

// object 2185
float2 FCAFishEye(FILTER_INPUT I)
{
    return I.texcoord * fCAScaler - fCAOffset;
}

// object 2186
float2 FCANormalMap(FILTER_INPUT I)
{
    return tNormalMap.Sample(SSLinear, I.texcoord).xy;
}

// object 2187
float4 FChromaticAberrationFilter(FILTER_INPUT I)
{
    float2 dir = FCAFishEye(I);
    float power = dot(dir, dir);
    dir *= power;
    float4 col = 0;
    float3 level = fRGBMipAberrationFactor * power;
    col.x = tBaseMap.SampleLevel(SSFilter, I.texcoord + dir * fRGBAberrationFactor.x, level.x, 0).x;
    col.y = tBaseMap.SampleLevel(SSFilter, I.texcoord + dir * fRGBAberrationFactor.y, level.y, 0).y;
    col.z = tBaseMap.SampleLevel(SSFilter, I.texcoord + dir * fRGBAberrationFactor.z, level.z, 0).z;
    return col;
}

// object 2188
float4 FChromaticAberrationFilterHQ(FILTER_INPUT I)
{
    float2 dir = FCAFishEye(I);
    float power = dot(dir, dir);
    dir *= power * fRGBAberrationFactor.x;
    float4 col = 0;
    float level = fRGBMipAberrationFactor.x * power;
    float3 sum_mask = 0;
    [unroll] for (int i = 0; i < FSampleCount(); ++i)
    {
        float param = (float)i / (float)FSampleCount();
        float3 mask = tColorCorrectTableMap.Sample(SSPoint, param);
        sum_mask += mask;
        col.xyz += mask * tBaseMap.SampleLevel(SSFilter, I.texcoord + dir * param, level, 0).xyz;
    }
    col.xyz /= sum_mask;
    return col;
}

// object 2189
float4 FChromaticAberrationFilterDownSample(FILTER_INPUT I) : SV_TARGET
{
    float4 col;
    float4 uv;
    uv.xy = fScreenInverseSize * 0.5;
    uv.zw = -uv.xy;
    col = tBaseMap.SampleLevel(SSLinear, I.texcoord + uv.xy, FSampleCount(), 0);
    col += tBaseMap.SampleLevel(SSLinear, I.texcoord + uv.xw, FSampleCount(), 0);
    col += tBaseMap.SampleLevel(SSLinear, I.texcoord + uv.zy, FSampleCount(), 0);
    col += tBaseMap.SampleLevel(SSLinear, I.texcoord + uv.zw, FSampleCount(), 0);
    return col * 0.25;
}

// object 2190
TANGENT_FILTER_OUT VS_TangentFilter(IA_FILTER I)
{
    TANGENT_FILTER_OUT O = (TANGENT_FILTER_OUT)0;
    O.position = float4(I.position, 0, 1);
    O.texcoord1 = I.texcoord0;
    return O;
}

// object 2191
float4 PS_TangentFilter_Blur4(TANGENT_FILTER_OUT I) : SV_Target
{
    float2 texuv = I.texcoord1;
    float4 w_velocity = tTangentMap.Sample(SSFilter, texuv);
    w_velocity = (w_velocity - 0.5) * 2.0 * fTangentVelocityScale;
    w_velocity.xy /= fScreenSize;
    float4 c0 = tBaseMap.Sample(SSFilter, texuv);
    float4 c1 = tBaseMap.Sample(SSFilter, texuv + w_velocity.xy * (1.0 / 3.0));
    float4 c2 = tBaseMap.Sample(SSFilter, texuv + w_velocity.xy * (2.0 / 3.0));
    float4 c3 = tBaseMap.Sample(SSFilter, texuv + w_velocity.xy * (3.0 / 3.0));
    float4 cout = (c0 + c1 + c2 + c3) * 0.25;
    return cout;
}

// object 2192
float4 PS_TangentFilter_Blur8(TANGENT_FILTER_OUT I) : SV_Target
{
    float2 texuv = I.texcoord1;
    float4 w_velocity = tTangentMap.Sample(SSFilter, texuv);
    w_velocity = (w_velocity - 0.5) * 2.0 * fTangentVelocityScale;
    w_velocity.xy /= fScreenSize;
    float4 c0 = tBaseMap.Sample(SSFilter, texuv);
    float4 c1 = tBaseMap.Sample(SSFilter, texuv + w_velocity.xy * (1.0 / 7.0));
    float4 c2 = tBaseMap.Sample(SSFilter, texuv + w_velocity.xy * (2.0 / 7.0));
    float4 c3 = tBaseMap.Sample(SSFilter, texuv + w_velocity.xy * (3.0 / 7.0));
    float4 c4 = tBaseMap.Sample(SSFilter, texuv + w_velocity.xy * (4.0 / 7.0));
    float4 c5 = tBaseMap.Sample(SSFilter, texuv + w_velocity.xy * (5.0 / 7.0));
    float4 c6 = tBaseMap.Sample(SSFilter, texuv + w_velocity.xy * (6.0 / 7.0));
    float4 c7 = tBaseMap.Sample(SSFilter, texuv + w_velocity.xy * (7.0 / 7.0));
    float4 cout = (c0 + c1 + c2 + c3 + c4 + c5 + c6 + c7) * 0.125;
    return cout;
}

// object 2193
float4 FTangentModifier(MATERIAL_CONTEXT mc, float4 color)
{
    FDepthTest(mc.svposition);
    FAlphaTest(mc.transparency);
    float4 s_tangent = mul(float4(mc.wposition + mc.tangent, 1.0), fViewProj);
    float4 e_tangent = mul(float4(mc.wposition, 1.0), fViewProj);
    float4 w_tangent = e_tangent - s_tangent;
    w_tangent = (w_tangent + 1.0) * 0.5;
    return w_tangent;
}

// object 2194
LIGHT_OUTPUT NullLightTexture(int no, LIGHT_PARAM param, MATERIAL_CONTEXT mc, LIGHT_OUTPUT O)
{
    return O;
}

// object 2195
LIGHT_OUTPUT SpotLightTexture(int no, LIGHT_PARAM param, MATERIAL_CONTEXT mc, LIGHT_OUTPUT O)
{
    float4 texcoord = mul(float4(mc.wposition, 1), param.fLightProjMat);
    float3 spot_proj_col = float3(1, 1, 1);
    if (no == 0)
        spot_proj_col = tSpotLightTexture0.Sample(SSWrapLinear, texcoord.xy / texcoord.w).xyz;
    if (no == 1)
        spot_proj_col = tSpotLightTexture1.Sample(SSWrapLinear, texcoord.xy / texcoord.w).xyz;
    if (no == 2)
        spot_proj_col = tSpotLightTexture2.Sample(SSWrapLinear, texcoord.xy / texcoord.w).xyz;
    if (no == 3)
        spot_proj_col = tSpotLightTexture3.Sample(SSWrapLinear, texcoord.xy / texcoord.w).xyz;
    if (no == 4)
        spot_proj_col = tSpotLightTexture4.Sample(SSWrapLinear, texcoord.xy / texcoord.w).xyz;
    if (no == 5)
        spot_proj_col = tSpotLightTexture5.Sample(SSWrapLinear, texcoord.xy / texcoord.w).xyz;
    if (no == 6)
        spot_proj_col = tSpotLightTexture6.Sample(SSWrapLinear, texcoord.xy / texcoord.w).xyz;
    if (no == 7)
        spot_proj_col = tSpotLightTexture7.Sample(SSWrapLinear, texcoord.xy / texcoord.w).xyz;
    O.diffuse *= spot_proj_col;
    O.specular *= spot_proj_col;
    return O;
}

// object 2196
LIGHT_OUTPUT PointLightTexture(int no, LIGHT_PARAM param, MATERIAL_CONTEXT mc, LIGHT_OUTPUT O)
{
    float3 dir = mul(float4(mc.wposition - param.fLightPos, 1), param.fLightProjMat).xyz;
    float3 point_proj_col = float3(1, 1, 1);
    if (no == 0)
        point_proj_col = tPointLightTexture0.Sample(SSLinear, dir).xyz;
    if (no == 1)
        point_proj_col = tPointLightTexture1.Sample(SSLinear, dir).xyz;
    if (no == 2)
        point_proj_col = tPointLightTexture2.Sample(SSLinear, dir).xyz;
    if (no == 3)
        point_proj_col = tPointLightTexture3.Sample(SSLinear, dir).xyz;
    if (no == 4)
        point_proj_col = tPointLightTexture4.Sample(SSLinear, dir).xyz;
    if (no == 5)
        point_proj_col = tPointLightTexture5.Sample(SSLinear, dir).xyz;
    if (no == 6)
        point_proj_col = tPointLightTexture6.Sample(SSLinear, dir).xyz;
    if (no == 7)
        point_proj_col = tPointLightTexture7.Sample(SSLinear, dir).xyz;
    O.diffuse *= point_proj_col;
    O.specular *= point_proj_col;
    return O;
}

// object 2197
LIGHT_OUTPUT SpotPointLightTexture(int no, LIGHT_PARAM param, MATERIAL_CONTEXT mc, LIGHT_OUTPUT O)
{
    float4 texcoord = mul(float4(mc.wposition, 1), param.fLightProjMat);
    float3 dir = mul(float4(mc.wposition - param.fLightPos, 1), param.fLightProjMat).xyz;
    float3 pcol = float3(1, 1, 1);
    if (no == 0)
        pcol = tSpotLightTexture0.Sample(SSWrapLinear, texcoord.xy / texcoord.w).xyz * tPointLightTexture0.Sample(SSLinear, dir).xyz;
    if (no == 1)
        pcol = tSpotLightTexture1.Sample(SSWrapLinear, texcoord.xy / texcoord.w).xyz * tPointLightTexture1.Sample(SSLinear, dir).xyz;
    if (no == 2)
        pcol = tSpotLightTexture2.Sample(SSWrapLinear, texcoord.xy / texcoord.w).xyz * tPointLightTexture2.Sample(SSLinear, dir).xyz;
    if (no == 3)
        pcol = tSpotLightTexture3.Sample(SSWrapLinear, texcoord.xy / texcoord.w).xyz * tPointLightTexture3.Sample(SSLinear, dir).xyz;
    if (no == 4)
        pcol = tSpotLightTexture4.Sample(SSWrapLinear, texcoord.xy / texcoord.w).xyz * tPointLightTexture4.Sample(SSLinear, dir).xyz;
    if (no == 5)
        pcol = tSpotLightTexture5.Sample(SSWrapLinear, texcoord.xy / texcoord.w).xyz * tPointLightTexture5.Sample(SSLinear, dir).xyz;
    if (no == 6)
        pcol = tSpotLightTexture6.Sample(SSWrapLinear, texcoord.xy / texcoord.w).xyz * tPointLightTexture6.Sample(SSLinear, dir).xyz;
    if (no == 7)
        pcol = tSpotLightTexture7.Sample(SSWrapLinear, texcoord.xy / texcoord.w).xyz * tPointLightTexture7.Sample(SSLinear, dir).xyz;
    O.diffuse *= pcol;
    O.specular *= pcol;
    return O;
}

// object 2198
MATERIAL_CONTEXT FBruteForceLighting(MATERIAL_CONTEXT mc) : Lighting
{
    {
        for (int i = 0; i < 8; ++i)
        {
            if (i >= iInfiniteLightLoopRange.x && i <= iInfiniteLightLoopRange.y)
            {
                LIGHT_PARAM param;
                if (i == 0)
                    param = sLightParam0;
                if (i == 1)
                    param = sLightParam1;
                if (i == 2)
                    param = sLightParam2;
                if (i == 3)
                    param = sLightParam3;
                if (i == 4)
                    param = sLightParam4;
                if (i == 5)
                    param = sLightParam5;
                if (i == 6)
                    param = sLightParam6;
                if (i == 7)
                    param = sLightParam7;
                LIGHT_OUTPUT O = FInfiniteLightB(param, mc.wposition, mc.light_mask);
                O = NullLightTexture(i, param, mc, O);
                mc = FBRDF(mc, O);
            }
        }
    }
    {
        for (int i = 0; i < 8; ++i)
        {
            if (i >= iPointLightLoopRange.x && i <= iPointLightLoopRange.y)
            {
                LIGHT_PARAM param;
                if (i == 0)
                    param = sLightParam0;
                if (i == 1)
                    param = sLightParam1;
                if (i == 2)
                    param = sLightParam2;
                if (i == 3)
                    param = sLightParam3;
                if (i == 4)
                    param = sLightParam4;
                if (i == 5)
                    param = sLightParam5;
                if (i == 6)
                    param = sLightParam6;
                if (i == 7)
                    param = sLightParam7;
                LIGHT_OUTPUT O = FPointLightBR(param, mc.wposition, mc.light_mask);
                O = PointLightTexture(i, param, mc, O);
                mc = FBRDF(mc, O);
            }
        }
    }
    {
        for (int i = 0; i < 8; ++i)
        {
            if (i >= iSpotLightLoopRange.x && i <= iSpotLightLoopRange.y)
            {
                LIGHT_PARAM param;
                if (i == 0)
                    param = sLightParam0;
                if (i == 1)
                    param = sLightParam1;
                if (i == 2)
                    param = sLightParam2;
                if (i == 3)
                    param = sLightParam3;
                if (i == 4)
                    param = sLightParam4;
                if (i == 5)
                    param = sLightParam5;
                if (i == 6)
                    param = sLightParam6;
                if (i == 7)
                    param = sLightParam7;
                LIGHT_OUTPUT O = FSpotLightBR(param, mc.wposition, mc.light_mask);
                O = SpotLightTexture(i, param, mc, O);
                mc = FBRDF(mc, O);
            }
        }
    }
    {
        for (int i = 0; i < 8; ++i)
        {
            if (i >= iCapsuleLightLoopRange.x && i <= iCapsuleLightLoopRange.y)
            {
                LIGHT_PARAM param;
                if (i == 0)
                    param = sLightParam0;
                if (i == 1)
                    param = sLightParam1;
                if (i == 2)
                    param = sLightParam2;
                if (i == 3)
                    param = sLightParam3;
                if (i == 4)
                    param = sLightParam4;
                if (i == 5)
                    param = sLightParam5;
                if (i == 6)
                    param = sLightParam6;
                if (i == 7)
                    param = sLightParam7;
                LIGHT_OUTPUT O = FCapsuleLight(param, mc.wposition, mc.light_mask);
                O = NullLightTexture(i, param, mc, O);
                mc = FBRDF(mc, O);
            }
        }
    }
    {
        for (int i = 0; i < 8; ++i)
        {
            if (i >= iCuboidLightLoopRange.x && i <= iCuboidLightLoopRange.y)
            {
                LIGHT_PARAM param;
                if (i == 0)
                    param = sLightParam0;
                if (i == 1)
                    param = sLightParam1;
                if (i == 2)
                    param = sLightParam2;
                if (i == 3)
                    param = sLightParam3;
                if (i == 4)
                    param = sLightParam4;
                if (i == 5)
                    param = sLightParam5;
                if (i == 6)
                    param = sLightParam6;
                if (i == 7)
                    param = sLightParam7;
                LIGHT_OUTPUT O = FCuboidLightB(param, mc.wposition, mc.light_mask);
                O = SpotLightTexture(i, param, mc, O);
                mc = FBRDF(mc, O);
            }
        }
    }
    return mc;
}

// object 2199
MATERIAL_CONTEXT FBruteForceLightingNullLightTexture(MATERIAL_CONTEXT mc) : Lighting
{
    {
        for (int i = 0; i < 8; ++i)
        {
            if (i >= iInfiniteLightLoopRange.x && i <= iInfiniteLightLoopRange.y)
            {
                LIGHT_PARAM param;
                if (i == 0)
                    param = sLightParam0;
                if (i == 1)
                    param = sLightParam1;
                if (i == 2)
                    param = sLightParam2;
                if (i == 3)
                    param = sLightParam3;
                if (i == 4)
                    param = sLightParam4;
                if (i == 5)
                    param = sLightParam5;
                if (i == 6)
                    param = sLightParam6;
                if (i == 7)
                    param = sLightParam7;
                LIGHT_OUTPUT O = FInfiniteLightB(param, mc.wposition, mc.light_mask);
                O = NullLightTexture(i, param, mc, O);
                mc = FBRDF(mc, O);
            }
        }
    }
    {
        for (int i = 0; i < 8; ++i)
        {
            if (i >= iPointLightLoopRange.x && i <= iPointLightLoopRange.y)
            {
                LIGHT_PARAM param;
                if (i == 0)
                    param = sLightParam0;
                if (i == 1)
                    param = sLightParam1;
                if (i == 2)
                    param = sLightParam2;
                if (i == 3)
                    param = sLightParam3;
                if (i == 4)
                    param = sLightParam4;
                if (i == 5)
                    param = sLightParam5;
                if (i == 6)
                    param = sLightParam6;
                if (i == 7)
                    param = sLightParam7;
                LIGHT_OUTPUT O = FPointLightBR(param, mc.wposition, mc.light_mask);
                O = NullLightTexture(i, param, mc, O);
                mc = FBRDF(mc, O);
            }
        }
    }
    {
        for (int i = 0; i < 8; ++i)
        {
            if (i >= iSpotLightLoopRange.x && i <= iSpotLightLoopRange.y)
            {
                LIGHT_PARAM param;
                if (i == 0)
                    param = sLightParam0;
                if (i == 1)
                    param = sLightParam1;
                if (i == 2)
                    param = sLightParam2;
                if (i == 3)
                    param = sLightParam3;
                if (i == 4)
                    param = sLightParam4;
                if (i == 5)
                    param = sLightParam5;
                if (i == 6)
                    param = sLightParam6;
                if (i == 7)
                    param = sLightParam7;
                LIGHT_OUTPUT O = FSpotLightBR(param, mc.wposition, mc.light_mask);
                O = NullLightTexture(i, param, mc, O);
                mc = FBRDF(mc, O);
            }
        }
    }
    {
        for (int i = 0; i < 8; ++i)
        {
            if (i >= iCapsuleLightLoopRange.x && i <= iCapsuleLightLoopRange.y)
            {
                LIGHT_PARAM param;
                if (i == 0)
                    param = sLightParam0;
                if (i == 1)
                    param = sLightParam1;
                if (i == 2)
                    param = sLightParam2;
                if (i == 3)
                    param = sLightParam3;
                if (i == 4)
                    param = sLightParam4;
                if (i == 5)
                    param = sLightParam5;
                if (i == 6)
                    param = sLightParam6;
                if (i == 7)
                    param = sLightParam7;
                LIGHT_OUTPUT O = FCapsuleLight(param, mc.wposition, mc.light_mask);
                O = NullLightTexture(i, param, mc, O);
                mc = FBRDF(mc, O);
            }
        }
    }
    {
        for (int i = 0; i < 8; ++i)
        {
            if (i >= iCuboidLightLoopRange.x && i <= iCuboidLightLoopRange.y)
            {
                LIGHT_PARAM param;
                if (i == 0)
                    param = sLightParam0;
                if (i == 1)
                    param = sLightParam1;
                if (i == 2)
                    param = sLightParam2;
                if (i == 3)
                    param = sLightParam3;
                if (i == 4)
                    param = sLightParam4;
                if (i == 5)
                    param = sLightParam5;
                if (i == 6)
                    param = sLightParam6;
                if (i == 7)
                    param = sLightParam7;
                LIGHT_OUTPUT O = FCuboidLightB(param, mc.wposition, mc.light_mask);
                O = NullLightTexture(i, param, mc, O);
                mc = FBRDF(mc, O);
            }
        }
    }
    return mc;
}

// object 2200
MATERIAL_CONTEXT FBruteForceApproximateLighting(MATERIAL_CONTEXT mc) : Lighting
{
    {
        for (int i = 0; i < 8; ++i)
        {
            if (i >= iSpotLightLoopRange.x && i <= iSpotLightLoopRange.y)
            {
                LIGHT_PARAM param;
                if (i == 0)
                    param = sLightParam0;
                if (i == 1)
                    param = sLightParam1;
                if (i == 2)
                    param = sLightParam2;
                if (i == 3)
                    param = sLightParam3;
                if (i == 4)
                    param = sLightParam4;
                if (i == 5)
                    param = sLightParam5;
                if (i == 6)
                    param = sLightParam6;
                if (i == 7)
                    param = sLightParam7;
                LIGHT_OUTPUT O = FSpotLightBR(param, mc.wposition, mc.light_mask);
                O = SpotPointLightTexture(i, param, mc, O);
                mc = FBRDF(mc, O);
            }
        }
    }
    {
        for (int i = 0; i < 8; ++i)
        {
            if (i >= iCapsuleLightLoopRange.x && i <= iCapsuleLightLoopRange.y)
            {
                LIGHT_PARAM param;
                if (i == 0)
                    param = sLightParam0;
                if (i == 1)
                    param = sLightParam1;
                if (i == 2)
                    param = sLightParam2;
                if (i == 3)
                    param = sLightParam3;
                if (i == 4)
                    param = sLightParam4;
                if (i == 5)
                    param = sLightParam5;
                if (i == 6)
                    param = sLightParam6;
                if (i == 7)
                    param = sLightParam7;
                LIGHT_OUTPUT O = FCapsuleLight(param, mc.wposition, mc.light_mask);
                O = NullLightTexture(i, param, mc, O);
                mc = FBRDF(mc, O);
            }
        }
    }
    {
        for (int i = 0; i < 8; ++i)
        {
            if (i >= iCuboidLightLoopRange.x && i <= iCuboidLightLoopRange.y)
            {
                LIGHT_PARAM param;
                if (i == 0)
                    param = sLightParam0;
                if (i == 1)
                    param = sLightParam1;
                if (i == 2)
                    param = sLightParam2;
                if (i == 3)
                    param = sLightParam3;
                if (i == 4)
                    param = sLightParam4;
                if (i == 5)
                    param = sLightParam5;
                if (i == 6)
                    param = sLightParam6;
                if (i == 7)
                    param = sLightParam7;
                LIGHT_OUTPUT O = FCuboidLightB(param, mc.wposition, mc.light_mask);
                O = SpotLightTexture(i, param, mc, O);
                mc = FBRDF(mc, O);
            }
        }
    }
    return mc;
}

// object 2201
float calcScreenZtoViewDepth(float pos_z)
{
    return fProj._m32 * (1.0 / (pos_z + fProj._m22));
}

// object 2202
float calcScreenUVtoViewDepth(float2 uv)
{
    float sz = tPrimDepthMap.Sample(SSPoint, uv).x;
    return fProj._m32 * (1.0 / (sz + fProj._m22));
}

// object 2203
FOG_OUT calcFog(float3 pos, float4 sv_pos)
{
    return FFog(pos, sv_pos);
}

// object 2204
float2 FPrimitiveCalcTexCoord(float2 itc)
{
    return itc / 4096.0;
}

// object 2205
float2 FPrimitiveCalcTexCoordNormalize(float2 itc)
{
    float2 ret = itc + float2(32767, 32767);
    return ret / 256.0;
}

// object 2206
float2 FPrimitiveCalcTexCoordTexel(float2 itc)
{
    return itc * fPrimInvTextureSize.xy;
}

// object 2207
float calcZOffset(float3 pos, float ofs, float pers)
{
    float zofs = (ofs - 32768.0) * -1.0;
    float4 z_dir = float4(pos + fViewI[2].xyz * zofs, 1.0);
    float w = dot(z_dir, float4(fViewProj._m03, fViewProj._m13, fViewProj._m23, fViewProj._m33));
    return dot(z_dir, float4(fViewProj._m02, fViewProj._m12, fViewProj._m22, fViewProj._m32) * pers / w);
}

// object 2208
float3 FPrimitiveCalcPos(PRIMITIVE_VS_INPUT I)
{
    return I.position;
}

// object 2209
float3 FPrimitiveCalcPosParticle(PRIMITIVE_VS_INPUT I)
{
    float3 pos = float3(0.0, 0.0, 0.0);
    float2 posr = float2(0.0, 0.0);
    float3 pos2 = float3(0.0, 0.0, 0.0);
    float scale = I.spr_scale / 256.0;
    float rotz = convZValue(I.spr_rot);
    float sin_rz = sin(rotz);
    float cos_rz = cos(rotz);
    pos.xy = float2(I.spr_w, I.spr_h) * 4.0 * scale;
    pos.x *= I.spr_ratio / 16.0;
    posr.x = pos.x * cos_rz - pos.y * sin_rz;
    posr.y = pos.x * sin_rz + pos.y * cos_rz;
    return mul(float4(posr, 0.0, 0.0), fViewI).xyz + I.position.xyz;
}

// object 2210
float3 FPrimitiveCalcPosParticleNT(PRIMITIVE_VS_INPUT I)
{
    float3 pos = float3(0.0, 0.0, 0.0);
    float2 posr = float2(0.0, 0.0);
    float3 pos2 = float3(0.0, 0.0, 0.0);
    float rotz = convZValue(I.nt_rot);
    float sin_rz = sin(rotz);
    float cos_rz = cos(rotz);
    pos.xy = I.nt_size;
    posr.x = pos.x * cos_rz - pos.y * sin_rz;
    posr.y = pos.x * sin_rz + pos.y * cos_rz;
    return mul(float4(posr, 0.0, 0.0), fViewI).xyz + I.position.xyz;
}

// object 2211
float3 FPrimitiveCalcPosPolyline(PRIMITIVE_VS_INPUT I)
{
    const float d_1_32 = 1.0 / 32.0;
    float scale = I.pln_w * d_1_32;
    float3 eye_vec = I.position - fCameraPos;
    float3 tangent = I.pln_tangent.xyz / 128.0;
    float3 v_side = normalize(cross(tangent, eye_vec)) * scale;
    return v_side + I.position;
}

// object 2212
float3 FPrimitiveCalcPosCloudBillboard(PRIMITIVE_VS_INPUT I)
{
    float2 pos = float2(I.cloud_aspect / 256.0, 1) * I.cloud_size * 0.5;
    return mul(float4(pos, 0.0, 0.0), fViewI).xyz + I.position + I.cloud_pos * I.cloud_scale / 256.0;
}

// object 2213
float3 FPrimitiveCalcPosCloud(PRIMITIVE_VS_INPUT I)
{
    return I.cloud_pos;
}

// object 2214
float FPrimitiveCalcDepthBlend(float3 pos, float alpha)
{
    return alpha;
}

// object 2215
float FPrimitiveCalcDepthBlendDefault(float3 pos, float alpha)
{
    float4 view_z = float4(-fView._m02, -fView._m12, -fView._m22, -fView._m32);
    float depth = dot(view_z, float4(pos, 1.0));
    float z_div = saturate((depth - fPrimDepthBlend.x) * fPrimDepthBlend.y);
    return alpha * z_div;
}

// object 2216
float FPrimitiveCalcVolumeBlend(float vol)
{
    return 0.0;
}

// object 2217
float FPrimitiveCalcVolumeBlendDefault(float vol)
{
    float ivol = vol + 128.0;
    float nvol = max(1e-6, ivol * fPrimVolumeScale);
    return 1.0 / nvol;
}

// object 2218
float FPrimitiveCalcVolumeBlendPS(float bm_alpha, float c_alpha, float2 ddxy, float3 s_pos, float depth_vol)
{
    return bm_alpha;
}

// object 2219
float FPrimitiveCalcVolumeBlendPSVolume(float bm_alpha, float c_alpha, float2 ddxy, float3 s_pos, float depth_vol)
{
    float vdist1 = calcScreenUVtoViewDepth(ddxy);
    float vdist2 = s_pos.z;
    float vrate = min(abs(vdist1 - vdist2) * depth_vol, 1.0);
    return bm_alpha * vrate;
}

// object 2220
float FPrimitiveCalcVolumeBlendPSInvVolume(float bm_alpha, float c_alpha, float2 ddxy, float3 s_pos, float depth_vol)
{
    float vdist1 = calcScreenUVtoViewDepth(ddxy);
    float vdist2 = s_pos.z;
    float vrate = min(abs(vdist1 - vdist2) * depth_vol, 1.0);
    return bm_alpha * (1.0 - abs(vrate - 0.5) * 2.0);
}

// object 2221
float FPrimitiveCalcVolumeBlendPSDepthVolume(float bm_alpha, float c_alpha, float2 ddxy, float3 s_pos, float depth_vol)
{
    float hdv = 0.5 / depth_vol;
    float vdist1 = calcScreenUVtoViewDepth(ddxy) - hdv;
    float vdist2 = s_pos.z;
    float delta = bm_alpha * hdv;
    float vnear = vdist2 - delta;
    float vfar = max(min(vdist2 + delta, vdist1), vnear);
    return c_alpha * saturate((vfar - vnear) * depth_vol);
}

// object 2222
float3 FPrimitiveCalcPosVolumeBlendDepthVolume(float vol, float3 pos)
{
    return pos;
}

// object 2223
float3 FPrimitiveCalcPosVolumeBlendDepthVolumeDefault(float vol, float3 pos)
{
    float ivol = (vol + 128.0) * fPrimVolumeScale;
    float3 v_dir = normalize(pos - fCameraPos);
    return pos - v_dir * ivol * 0.5;
}

// object 2224
PRIM_FOG_OUT FPrimitiveCalcFog(float3 w_pos, float4 color, float4 sv_pos)
{
    PRIM_FOG_OUT O = (PRIM_FOG_OUT)0;
    O.color = color;
    return O;
}

// object 2225
PRIM_FOG_OUT FPrimitiveCalcFogColor(float3 w_pos, float4 color, float4 sv_pos)
{
    PRIM_FOG_OUT ret;
    ret.color = color;
    ret.fog = FFogVTF(w_pos, sv_pos);
    return ret;
}

// object 2226
PRIM_FOG_OUT FPrimitiveCalcFogAlpha(float3 w_pos, float4 color, float4 sv_pos)
{
    PRIM_FOG_OUT ret;
    ret.fog = FFogVTF(w_pos, sv_pos);
    ret.color = color;
    ret.color.w = lerp(color.w, 0.0, ret.fog.effect);
    return ret;
}

// object 2227
PRIM_FOG_OUT FPrimitiveCalcFogBlend(float3 w_pos, float4 color, float4 sv_pos)
{
    PRIM_FOG_OUT ret;
    ret.fog = FFogVTF(w_pos, sv_pos);
    ret.color = color * (1.0 - ret.fog.effect);
    return ret;
}

// object 2228
float4 FPrimitiveCalcFogPS(float4 color, FOG_OUT fog)
{
    return color;
}

// object 2229
float4 FPrimitiveCalcFogPSDefault(float4 color, FOG_OUT fog)
{
    return FBlendFog(color, fog);
}

// object 2230
float3 FPrimitiveCalcShade(float3 color, float3 w_pos)
{
    return color;
}

// object 2231
float3 FPrimitiveCalcShadeColor(float3 color, float3 w_pos)
{
    float dd = distance(fPrimLightEntity.xyz, w_pos) - fPrimLightEntity.w;
    float att = max(dd, 0.0);
    float3 att_l = (float3(1.0, 1.0, 1.0) - fPrimLightColor.xyz) * fPrimLightColor.w;
    float3 exp_c = att_l * -att;
    return max(float3(0.1, 0.1, 0.1), exp(exp_c)) * color;
}

// object 2232
float3 FPrimitiveCalcShadeColorRatio(float3 color, float3 w_pos)
{
    float dd = distance(fPrimLightEntity.xyz, w_pos) - fPrimLightEntity.w;
    float att = max(dd, 0.0) * fPrimLightColor.w;
    float expv = exp(-att);
    float iexpv = 1.0 - expv;
    return fPrimLightColor.xyz * iexpv + color * expv;
}

// object 2233
PRIM_EYE_OUT FPrimitiveCalcEye(float3 w_pos)
{
    PRIM_EYE_OUT O = (PRIM_EYE_OUT)0;
    return O;
}

// object 2234
PRIM_EYE_OUT FPrimitiveCalcEyeDefault(float3 w_pos)
{
    PRIM_EYE_OUT O;
    O.e_vector = w_pos - fCameraPos;
    O.direction = normalize(O.e_vector);
    O.distance = length(O.e_vector);
    return O;
}

// object 2235
PRIM_NTB_OUT FPrimitiveCalcNTB(PRIMITIVE_VS_INPUT I)
{
    PRIM_NTB_OUT O = (PRIM_NTB_OUT)0;
    O.normal = float3(0.0, 0.0, 1.0);
    O.tangent = float3(1.0, 0.0, 0.0);
    O.binormal = float3(0.0, 1.0, 0.0);
    return O;
}

// object 2236
PRIM_NTB_OUT FPrimitiveCalcNTBPolygon(PRIMITIVE_VS_INPUT I)
{
    PRIM_NTB_OUT O;
    O.normal = normalize(I.ply_normal / 127.5);
    O.tangent = I.ply_tangent / 127.5;
    O.binormal = normalize(cross(O.tangent, O.normal));
    O.binormal = I.ply_binormal > 0.0 ? -1.0 * O.binormal : O.binormal;
    return O;
}

// object 2237
PRIM_NTB_OUT FPrimitiveCalcNTBParticle(PRIMITIVE_VS_INPUT I)
{
    PRIM_NTB_OUT O;
    float irotz = -1.0 * convZValue(I.prim_rot);
    float sv = sin(irotz);
    float cv = cos(irotz);
    O.normal = normalize(fCameraPos - I.position.xyz);
    O.tangent.x = dot(fViewI[0], float4(cv, -sv, 0.0, 0.0));
    O.tangent.y = dot(fViewI[1], float4(sv, cv, 0.0, 0.0));
    O.tangent.z = 0.0;
    O.binormal = normalize(cross(O.normal, O.tangent));
    return O;
}

// object 2238
PRIM_NTB_OUT FPrimitiveCalcNTBPolyline(PRIMITIVE_VS_INPUT I)
{
    PRIM_NTB_OUT O;
    O.normal = normalize(fCameraPos - I.position.xyz);
    O.tangent.x = fViewI[0].x;
    O.tangent.y = fViewI[1].x;
    O.tangent.z = 0.0;
    O.binormal = normalize(cross(O.normal, O.tangent));
    return O;
}

// object 2239
PRIM_NTB_OUT FPrimitiveCalcNTBTessParticle(PRIMITIVE_VS_INPUT I)
{
    PRIM_NTB_OUT O;
    O.normal.x = fView[0].z;
    O.normal.y = fView[1].z;
    O.normal.z = fView[2].z;
    O.tangent.x = fView[0].x;
    O.tangent.y = fView[1].x;
    O.tangent.z = fView[2].x;
    O.binormal.x = fView[0].y;
    O.binormal.y = fView[1].y;
    O.binormal.z = fView[2].y;
    return O;
}

// object 2240
float3 FPrimitiveCalcDiffuse(float3 normal, float3 color)
{
    return color;
}

// object 2241
float3 FPrimitiveCalcDiffuseNormalMap(float3 normal, float3 color)
{
    return FSHDiffuse(normal) * color;
}

// object 2242
float2 FPrimitiveUVClamp(float2 uv)
{
    return uv;
}

// object 2243
float2 FPrimitiveUVClampDefault(float2 uv)
{
    return clamp(uv, fPrimUVClamp.xy, fPrimUVClamp.zw);
}

// object 2244
float2 FPrimitiveParallax(PRIM_EYE_OUT eye, float3 normal, float3 tangent, float3 binormal, float parallax_scale, float2 uv, inout float2 idx, inout float2 idy)
{
    return uv;
}

// object 2245
float2 FPrimitiveParallaxDefault(PRIM_EYE_OUT eye, float3 normal, float3 tangent, float3 binormal, float parallax_scale, float2 uv, inout float2 idx, inout float2 idy)
{
    float2 ret = uv;
    float2 dx = idx;
    float2 dy = idy;
    float parallax_blend = saturate(eye.distance * fPrimParallaxFade.x + fPrimParallaxFade.y);
    [branch] if (parallax_blend < 1.0)
    {
        float3 dir = mul(float3x3(tangent, binormal, normal), eye.direction);
        int search_ctr = (int)lerp(fPrimParallaxFactor.z, fPrimParallaxFactor.y, saturate(-dir.z));
        float t = -1.0 / (dir.z * search_ctr);
        float3 search_step = dir * t;
        int ctr = 0;
        float4 height_map = tPrimNormalMap.SampleGrad(SSParallaxHeightMap, ret, dx, dy);
        float4 cur = float4(ret, 0.0, -(1.0 - height_map.w));
        search_step.xy *= parallax_scale;
        [branch] if (cur.w < 0.0)
        {
            float4 prev = float4(0.0, 0.0, 0.0, 0.0);
            [loop] while (ctr < search_ctr && cur.z > cur.w)
            {
                prev = cur;
                cur.xyz += search_step;
                cur.w = -(1.0 - tPrimNormalMap.SampleGrad(SSParallaxHeightMap, cur.xy, dx, dy).w);
                ctr++;
            }
            {
                float2 new_texcoord;
                float psub = prev.w - prev.z;
                float csub = cur.w - cur.z;
                float denom = psub - csub;
                if (denom == 0.0)
                {
                    new_texcoord = prev.xy;
                }
                else
                {
                    float t_c = psub / denom;
                    new_texcoord = lerp(prev.xy, cur.xy, t_c);
                }
                ret = lerp(new_texcoord, ret, parallax_blend);
            }
        }
    }
    idx = ddx(ret);
    idy = ddy(ret);
    return ret;
}

// object 2246
float FPrimitiveParallaxScale(PRIMITIVE_VS_INPUT I)
{
    return 0.0;
}

// object 2247
float FPrimitiveParallaxScaleDefault(PRIMITIVE_VS_INPUT I)
{
    float ivol = I.prim_prscale + 128.0;
    return ivol * fPrimParallaxFactor.x / 255.0;
}

// object 2248
float4 FPrimitiveCalcSpecular(float4 color, PRIM_EYE_OUT eye, float3 normal, float4 mask_map, float fresnel)
{
    return color;
}

// object 2249
float4 FPrimitiveCalcSpecularDefault(float4 color, PRIM_EYE_OUT eye, float3 normal, float4 mask_map, float fresnel)
{
    float3 w_reflect = reflect(eye.direction, normal);
    float4 spec = tGlobalEnvMap.SampleLevel(SSEnvMap, w_reflect, 0.0);
    float3 spec_fact = fresnel * mask_map.xyz * spec.xyz;
    return float4(color.xyz + spec_fact, color.w);
}

// object 2250
void FPrimitiveDepthComparison(float2 ddxy, float3 w_pos)
{
}

// object 2251
void FPrimitiveDepthComparisonEnable(float2 ddxy, float3 w_pos)
{
    float4 z_dir = float4(w_pos - fViewI[2].xyz * fPrimDepthLimit, 1.0);
    float ddepth = tPrimDepthMap.SampleLevel(SSPoint, FClampSceneUV(ddxy), 0.0).x;
    float4 cmp_z = mul(z_dir, fViewProj);
    float z_limit = cmp_z.z / cmp_z.w;
    clip(z_limit - ddepth);
}

// object 2252
void FPrimitiveCloudEnv(out float3 amb, out float3 dir, float3 pos, float3 cpos)
{
    amb = float3(0.0, 0.0, 0.0);
    dir = float3(0.0, 0.0, 0.0);
}

// object 2253
void FPrimitiveCloudEnvDefault(out float3 amb, out float3 dir, float3 pos, float3 cpos)
{
    float3 vcs = fPrimCloudSunDir;
    float3 vcv = normalize(cpos - pos);
    float cos_theta = dot(vcs, vcv);
    float3 dir_plus = lerp(fPrimCloudDirColorMed.xyz, fPrimCloudDirColorMax.xyz, cos_theta);
    float3 dir_negative = lerp(fPrimCloudDirColorMed.xyz, fPrimCloudDirColorMin.xyz, -cos_theta);
    dir = cos_theta > 0 ? dir_plus : dir_negative;
    float av = smoothstep(fPrimCloudHRange.y, fPrimCloudHRange.x, pos.y - cpos.y);
    amb = lerp(fPrimCloudHColor0.xyz, fPrimCloudHColor1.xyz, av);
}

// object 2254
float4 FPrimitiveCloudColor(float4 tex_color, float3 amb, float3 dir)
{
    return tex_color;
}

// object 2255
float4 FPrimitiveCloudColorDefault(float4 tex_color, float3 amb, float3 dir)
{
    return float4(amb + dir, 1.0) * tex_color;
}

// object 2256
PRIMITIVE_DS_OUTPUT FPrimitiveTessellate(PRIMITIVE_HS_CONST_DATA Input, float3 barycent_coord, PRIMITIVE_HS_CONTROL_POINT tri_patch)
{
    PRIMITIVE_DS_OUTPUT O = (PRIMITIVE_DS_OUTPUT)0;
    float3 world_pos = barycent_coord.x * tri_patch[0].position + barycent_coord.y * tri_patch[1].position + barycent_coord.z * tri_patch[2].position;
    float3 normal = barycent_coord.x * tri_patch[0].normal + barycent_coord.y * tri_patch[1].normal + barycent_coord.z * tri_patch[2].normal;
    normal = normalize(normal);
    float3 tangent = barycent_coord.x * tri_patch[0].tangent + barycent_coord.y * tri_patch[1].tangent + barycent_coord.z * tri_patch[2].tangent;
    tangent = normalize(tangent);
    float3 binormal = barycent_coord.x * tri_patch[0].binormal + barycent_coord.y * tri_patch[1].binormal + barycent_coord.z * tri_patch[2].binormal;
    binormal = normalize(binormal);
    O.tex_coord = barycent_coord.x * tri_patch[0].tex_coord + barycent_coord.y * tri_patch[1].tex_coord + barycent_coord.z * tri_patch[2].tex_coord;
    O.color = barycent_coord.x * tri_patch[0].color + barycent_coord.y * tri_patch[1].color + barycent_coord.z * tri_patch[2].color;
    O.depth_vol = barycent_coord.x * tri_patch[0].depth_vol + barycent_coord.y * tri_patch[1].depth_vol + barycent_coord.z * tri_patch[2].depth_vol;
    O.intensity = barycent_coord.x * tri_patch[0].intensity + barycent_coord.y * tri_patch[1].intensity + barycent_coord.z * tri_patch[2].intensity;
    O.fresnel = barycent_coord.x * tri_patch[0].fresnel + barycent_coord.y * tri_patch[1].fresnel + barycent_coord.z * tri_patch[2].fresnel;
    float normal_height = tPrimNormalMap.SampleLevel(SSLinear, O.tex_coord, fPrimTessellationFactor.z).w;
    normal_height = (normal_height - fPrimCenterValue) / (1.0 - fPrimCenterValue);
    float pos_height = fPrimDetailTessellationHScale.x * clamp(normal_height, 0.0, 1.0);
    float neg_height = fPrimDetailTessellationHScale.y * clamp(normal_height, -1.0, 0.0);
    world_pos += normal * pos_height;
    world_pos += normal * neg_height;
    O.w_pos = world_pos;
    O.position = FViewProj(world_pos);
    O.normal = normal;
    O.tangent = tangent;
    O.binormal = binormal;
    O.s_pos = O.position.xyz;
    O.s_pos.z = calcScreenZtoViewDepth(O.position.z / O.position.w);
    {
        PRIM_FOG_OUT o_fog = FPrimitiveCalcFog(world_pos, O.color, O.position);
        O.color = o_fog.color;
        O.fog = o_fog.fog;
    }
    return O;
}

// object 2257
PRIMITIVE_DS_OUTPUT FPrimitiveTessellateParticle(PRIMITIVE_HS_CONST_DATA Input, float3 barycent_coord, PRIMITIVE_HS_CONTROL_POINT tri_patch)
{
    PRIMITIVE_DS_OUTPUT O = (PRIMITIVE_DS_OUTPUT)0;
    float3 world_pos = barycent_coord.x * tri_patch[0].position + barycent_coord.y * tri_patch[1].position + barycent_coord.z * tri_patch[2].position;
    O.tex_coord = barycent_coord.x * tri_patch[0].tex_coord + barycent_coord.y * tri_patch[1].tex_coord + barycent_coord.z * tri_patch[2].tex_coord;
    float2 uv_pos = (O.tex_coord - Input.uv_center) * Input.uv_invdiff * fPrimSurfaceNormal;
    float3 normal = barycent_coord.x * tri_patch[0].normal + barycent_coord.y * tri_patch[1].normal + barycent_coord.z * tri_patch[2].normal;
    normal = normalize(normal);
    float3 tangent = barycent_coord.x * tri_patch[0].tangent + barycent_coord.y * tri_patch[1].tangent + barycent_coord.z * tri_patch[2].tangent;
    tangent = normalize(tangent);
    float3 binormal = barycent_coord.x * tri_patch[0].binormal + barycent_coord.y * tri_patch[1].binormal + barycent_coord.z * tri_patch[2].binormal;
    binormal = normalize(binormal);
    O.color = barycent_coord.x * tri_patch[0].color + barycent_coord.y * tri_patch[1].color + barycent_coord.z * tri_patch[2].color;
    O.depth_vol = barycent_coord.x * tri_patch[0].depth_vol + barycent_coord.y * tri_patch[1].depth_vol + barycent_coord.z * tri_patch[2].depth_vol;
    O.intensity = barycent_coord.x * tri_patch[0].intensity + barycent_coord.y * tri_patch[1].intensity + barycent_coord.z * tri_patch[2].intensity;
    O.fresnel = barycent_coord.x * tri_patch[0].fresnel + barycent_coord.y * tri_patch[1].fresnel + barycent_coord.z * tri_patch[2].fresnel;
    float3 h_n = float3(fView[0].z, fView[1].z, fView[2].z);
    float3 h_t = float3(fView[0].x, fView[1].x, fView[2].x);
    float3 h_b = float3(fView[0].y, fView[1].y, fView[2].y);
    float3 h_uv = normalize(h_n + h_t * uv_pos.x + h_b * -uv_pos.y);
    float normal_height = tBaseMap.SampleLevel(SSLinear, O.tex_coord, fPrimTessellationFactor.z).w;
    world_pos += h_uv * fPrimDetailTessellationHScale.x * (normal_height - fPrimDisplaceRatio);
    O.w_pos = world_pos;
    O.position = FViewProj(world_pos);
    O.normal = normal;
    O.tangent = tangent;
    O.binormal = binormal;
    O.s_pos = O.position.xyz;
    O.s_pos.z = calcScreenZtoViewDepth(O.position.z / O.position.w);
    {
        PRIM_FOG_OUT o_fog = FPrimitiveCalcFog(world_pos, O.color, O.position);
        O.color = o_fog.color;
        O.fog = o_fog.fog;
    }
    return O;
}

// object 2258
PRIMITIVE_VS_OUTPUT VS_Primitive(PRIMITIVE_VS_INPUT I)
{
    PRIMITIVE_VS_OUTPUT O = (PRIMITIVE_VS_OUTPUT)0;
    float occ_factor = FPrimitiveOcclusionFactor(O.ouv, O.ouvx, O.ouvy, O.od, O.oz);
    float3 c_pos = FPrimitiveCalcPos(I);
    O.w_pos = c_pos;
    c_pos = FPrimitiveCalcPosVolumeBlendDepthVolume(I.prim_vol, c_pos);
    O.position = FViewProj(c_pos);
    O.position.z = calcZOffset(c_pos, I.zoffset, O.position.w);
    O.s_pos = O.position.xyz;
    O.s_pos.z = calcScreenZtoViewDepth(O.position.z / O.position.w);
    O.color = I.color;
    O.color.w = FPrimitiveCalcDepthBlend(c_pos, O.color.w);
    O.color.xyz = FPrimitiveCalcColorInt(I, O.color.xyz);
    O.color.w *= occ_factor;
    {
        PRIM_FOG_OUT o_fog = FPrimitiveCalcFog(I.position, O.color, O.position);
        O.color = o_fog.color;
        O.fog = o_fog.fog;
    }
    O.tex_coord = FPrimitiveCalcTexCoord(I.tex_coord);
    O.depth_vol = FPrimitiveCalcVolumeBlend(I.prim_vol);
    {
        PRIM_NTB_OUT ntb = FPrimitiveCalcNTB(I);
        O.normal = ntb.normal;
        O.tangent = ntb.tangent;
        O.binormal = ntb.binormal;
    }
    O.intensity = FPrimitiveCalcIntensity(I);
    O.fresnel = FPrimitiveCalcFresnel(c_pos, O.normal, fCameraPos);
    O.parallax_scale = FPrimitiveParallaxScale(I);
    O.position.w = FPrimitiveVSAlphaClip(O.position.w, O.color.w);
    return O;
}

// object 2259
float4 PS_Primitive(float4 position : SV_POSITION, float4 color : VertexColor, float2 tex_coord : UV_BASEMAP, float intensity : Intensity, float fresnel : Fresnel, float depth_vol : DepthVol, float3 tangent : Tangent, float3 binormal : Binormal, float3 normal : Normal, float3 w_pos : WrlPosition, float3 s_pos : ScrPosition, float parallax_scale : ParaScale, float2 ouv : OccUV, float2 ouvx : OccUVX, float2 ouvy : OccUVY, float2 od : OccDist, float oz : OccZ, FOG_OUT fog_out : Fog) : SV_TARGET
{
    FDepthTest(position);
    float2 ddxy = position.xy * fScreenInverseSize;
    FPrimitiveDepthComparison(ddxy, w_pos);
    float4 f_color = color;
    float2 uv = tex_coord;
    float4 f_tex = float4(0.0, 0.0, 0.0, 0.0);
    float4 base_color = float4(0.0, 0.0, 0.0, 0.0);
    float4 mask_map = float4(1.0, 1.0, 1.0, 1.0);
    float3 w_normal = float3(0.0, 0.0, 0.0);
    PRIM_EYE_OUT eye = FPrimitiveCalcEye(w_pos);
    uv = FPrimitiveUVClamp(uv);
    float2 dx = ddx(uv);
    float2 dy = ddy(uv);
    f_color.w = FPrimitivePSOcclusion(color.w, ouv, ouvx, ouvy, od, oz);
    uv = FPrimitiveParallax(eye, normal, tangent, binormal, parallax_scale, uv, dx, dy);
    f_tex = FPrimitiveSample(uv, dx, dy);
    f_tex.w = FPrimitiveSampleAlphaMap(f_tex.w, uv, dx, dy);
    f_tex = FPrimitiveSceneSampler(color, f_tex, intensity, ddxy, w_pos);
    base_color = FPrimitiveColTexInfluence(f_color, f_tex);
    mask_map = FPrimitiveMaskMap(uv, dx, dy);
    w_normal = FPrimitiveCalcNormalMap(normal, tangent, binormal, uv, dx, dy);
    base_color.xyz = FPrimitiveCalcDiffuse(w_normal, base_color.xyz);
    base_color.w = FPrimitiveCalcVolumeBlendPS(base_color.w, f_color.w, ddxy, s_pos, depth_vol);
    base_color = FPrimitiveCalcSpecular(base_color, eye, w_normal, mask_map, fresnel);
    base_color.xyz = FPrimitiveCalcShade(base_color.xyz, w_pos);
    base_color.xyz = FPrimitiveToneMap(base_color.xyz);
    base_color = FPrimitiveLevelCorrection(base_color);
    base_color = FPrimitiveCalcFogPS(base_color, fog_out);
    base_color = FPrimitiveAlphaToColor(base_color);
    FAlphaTest(base_color.w);
    return base_color;
}

// object 2260
PRIMITIVE_VS_OUTPUT VS_CloudPrimitive(PRIMITIVE_VS_INPUT I)
{
    PRIMITIVE_VS_OUTPUT O = (PRIMITIVE_VS_OUTPUT)0;
    float3 c_pos = FPrimitiveCalcPos(I);
    O.w_pos = c_pos;
    O.position = FViewProj(c_pos);
    O.color = float4(1, 1, 1, I.cloud_alpha / 32767.0);
    {
        PRIM_FOG_OUT o_fog = FPrimitiveCalcFog(I.position, O.color, O.position);
        O.color = o_fog.color;
        O.fog = o_fog.fog;
    }
    O.tex_coord = FPrimitiveCalcTexCoord(I.tex_coord);
    float3 amb;
    float3 dir;
    FPrimitiveCloudEnv(amb, dir, I.position, c_pos);
    O.cac = amb;
    O.cdc = dir;
    return O;
}

// object 2261
float4 PS_CloudPrimitive(float4 position : SV_POSITION, float4 color : VertexColor, float2 tex_coord : UV_BASEMAP, float3 cac : CldAmb, float3 cdc : CldDir, FOG_OUT fog_out : Fog) : SV_TARGET
{
    float4 f_color = color;
    float2 uv = tex_coord;
    float4 f_tex = tBaseMap.Sample(SSWrapLinear, uv);
    float4 base_color;
    base_color = f_color * f_tex;
    base_color = FPrimitiveCloudColor(base_color, cac, cdc);
    base_color = FPrimitiveCalcFogPS(base_color, fog_out);
    return base_color;
}

// object 2262
PRIMITIVE_HS_INPUT VS_PrimitiveTessellate(PRIMITIVE_VS_INPUT I)
{
    PRIMITIVE_HS_INPUT O = (PRIMITIVE_HS_INPUT)0;
    O.position = FPrimitiveCalcPos(I);
    O.position = FPrimitiveCalcPosVolumeBlendDepthVolume(I.prim_vol, O.position);
    O.color = I.color;
    O.color.w = FPrimitiveCalcDepthBlend(O.position, O.color.w);
    O.color.xyz = FPrimitiveCalcColorInt(I, O.color.xyz);
    O.tex_coord = FPrimitiveCalcTexCoord(I.tex_coord);
    {
        PRIM_NTB_OUT ntb = FPrimitiveCalcNTB(I);
        O.normal = ntb.normal;
        O.tangent = ntb.tangent;
        O.binormal = ntb.binormal;
    }
    O.depth_vol = FPrimitiveCalcVolumeBlend(I.prim_vol);
    O.intensity = FPrimitiveCalcIntensity(I);
    O.fresnel = FPrimitiveCalcFresnel(O.position, O.normal, fCameraPos);
    return O;
}

// object 2263
PRIMITIVE_HS_CONST_DATA PrimitiveConstHS(sampler input_patch, uint PatchID : SV_PrimitiveID)
{
    PRIMITIVE_HS_CONST_DATA O = (PRIMITIVE_HS_CONST_DATA)0;
    float2 edge_tess;
    float2 uv_min;
    float2 uv_max;
    float dist = length(fPrimTessellationGenPos.xyz - fCameraPos);
    float factor = saturate((dist - fPrimTessellationMinMax.y) / (fPrimTessellationMinMax.x - fPrimTessellationMinMax.y));
    edge_tess = clamp(fPrimTessellationFactor.xy * factor, float2(1.0, 1.0), fPrimTessellationFactor.xy);
    O.edges[0] = edge_tess.x;
    O.edges[1] = edge_tess.x;
    O.edges[2] = edge_tess.x;
    O.inside = edge_tess.y;
    uv_min = input_patch[0].tex_coord;
    uv_min = min(uv_min, input_patch[1].tex_coord);
    uv_min = min(uv_min, input_patch[2].tex_coord);
    O.uv_min = uv_min;
    uv_max = input_patch[0].tex_coord;
    uv_max = max(uv_max, input_patch[1].tex_coord);
    uv_max = max(uv_max, input_patch[2].tex_coord);
    O.uv_max = uv_max;
    float2 diff = (uv_max - uv_min) * 0.5;
    O.uv_center = uv_min + diff;
    O.uv_invdiff = 1.0 / diff;
    return O;
}

// object 2264
PRIMITIVE_HS_CONTROL_POINT HS_PrimitiveTessellate(sampler input_patch, uint ctrl_pnt_id : SV_OutputControlPointID)
{
    PRIMITIVE_HS_CONTROL_POINT O = (PRIMITIVE_HS_CONTROL_POINT)0;
    O.position = input_patch[ctrl_pnt_id].position;
    O.color = input_patch[ctrl_pnt_id].color;
    O.tex_coord = input_patch[ctrl_pnt_id].tex_coord;
    O.normal = input_patch[ctrl_pnt_id].normal;
    O.tangent = input_patch[ctrl_pnt_id].tangent;
    O.binormal = input_patch[ctrl_pnt_id].binormal;
    O.depth_vol = input_patch[ctrl_pnt_id].depth_vol;
    O.intensity = input_patch[ctrl_pnt_id].intensity;
    O.fresnel = input_patch[ctrl_pnt_id].fresnel;
    return O;
}

// object 2265
PRIMITIVE_DS_OUTPUT DS_PrimitiveTessellate(PRIMITIVE_HS_CONST_DATA Input, float3 barycent_coord : SV_DomainLocation, const sampler tri_patch)
{
    PRIMITIVE_HS_CONTROL_POINT patch;
    patch[0] = tri_patch[0];
    patch[1] = tri_patch[1];
    patch[2] = tri_patch[2];
    return FPrimitiveTessellate(Input, barycent_coord, patch);
}

// object 2266
float4 PS_PrimitiveTessellate(PRIMITIVE_DS_OUTPUT I) : SV_TARGET
{
    float2 ddxy = I.position.xy * fScreenInverseSize;
    float4 f_color = I.color;
    float2 uv = I.tex_coord;
    float4 f_tex = float4(0.0, 0.0, 0.0, 0.0);
    float4 base_color = float4(0.0, 0.0, 0.0, 0.0);
    float4 mask_map = float4(1.0, 1.0, 1.0, 1.0);
    PRIM_EYE_OUT eye = FPrimitiveCalcEye(I.w_pos);
    uv = FPrimitiveUVClamp(uv);
    float2 dx = ddx(uv);
    float2 dy = ddy(uv);
    f_tex = FPrimitiveSample(uv, dx, dy);
    f_tex.w = FPrimitiveSampleAlphaMap(f_tex.w, uv, dx, dy);
    f_tex = FPrimitiveSceneSampler(f_color, f_tex, I.intensity, ddxy, I.w_pos);
    base_color = FPrimitiveColTexInfluence(f_color, f_tex);
    mask_map = FPrimitiveMaskMap(uv, dx, dy);
    float3 w_normal = FPrimitiveCalcNormalMap(I.normal, I.tangent, I.binormal, uv, dx, dy);
    base_color.xyz = FPrimitiveCalcDiffuse(w_normal, base_color.xyz);
    base_color.w = FPrimitiveCalcVolumeBlendPS(base_color.w, f_color.w, ddxy, I.s_pos, I.depth_vol);
    base_color.xyz = FPrimitiveToneMap(base_color.xyz);
    base_color = FPrimitiveCalcSpecular(base_color, eye, w_normal, mask_map, I.fresnel);
    base_color.xyz = FPrimitiveCalcShade(base_color.xyz, I.w_pos);
    base_color.xyz = FPrimitiveToneMap(base_color.xyz);
    base_color = FPrimitiveLevelCorrection(base_color);
    base_color = FPrimitiveCalcFogPS(base_color, I.fog);
    base_color = FPrimitiveAlphaToColor(base_color);
    return base_color;
}

// object 2267
float calcZOffset2D(float ofs)
{
    return ofs - 32768.0;
}

// object 2268
float2 FPrimitive2DVirtualScreen(float2 pos)
{
    const float2 view_offset = float2(-1.0, 1.0);
    float2 vpsz_2 = 2.0 * fPrimInvViewportSize.xy;
    return pos * vpsz_2 + view_offset;
}

// object 2269
float2 FPrimitive2DVirtualScreenFullScreen(float2 pos)
{
    const float2 view_offset = float2(-1.0, 1.0);
    float2 vpsz_2 = 2.0 * fPrimInvVScreen.xy;
    return pos * vpsz_2 + view_offset;
}

// object 2270
float2 FPrimitive2DVirtualScreenPanScan(float2 pos)
{
    const float2 view_offset = float2(-1.0, 1.0);
    float2 vpsz_2 = 2.0 * fPrimInvVScreen.xy;
    float2 ret = pos * vpsz_2 + view_offset;
    float rr = fPrimInvVScreen.w / fPrimInvViewportSize.w;
    rr /= fPrimInvVScreen.x / fPrimInvViewportSize.x;
    ret.x *= rr;
    return ret;
}

// object 2271
float2 FPrimitive2DVirtualScreenLetterBox(float2 pos)
{
    const float2 view_offset = float2(-1.0, 1.0);
    float2 vpsz_2 = 2.0 * fPrimInvVScreen.xy;
    float2 ret = pos * vpsz_2 + view_offset;
    float rr = fPrimInvVScreen.x / fPrimInvViewportSize.x;
    rr /= fPrimInvVScreen.w / fPrimInvViewportSize.w;
    ret.y *= rr;
    return ret;
}

// object 2272
float4 FPrimitive2DCalcPos(PRIMITIVE_VS_INPUT I, float occ_scl)
{
    float2 pos = FPrimitive2DVirtualScreen(I.position.xy);
    return float4(pos, I.position.z, 1.0);
}

// object 2273
float4 FPrimitive2DCalcPosPolyline(PRIMITIVE_VS_INPUT I, float occ_scl)
{
    const float d_1_32 = 1.0 / 32.0;
    float scale = I.pln_w * d_1_32;
    float2 tangent = I.pln_tangent.xy / 128.0;
    float2 v_side = float2(-tangent.y, tangent.x) * scale;
    v_side += I.position.xy;
    v_side = FPrimitive2DVirtualScreen(v_side);
    return float4(v_side, I.position.z, 1.0);
}

// object 2274
float4 FPrimitive2DCalcPosSprite(PRIMITIVE_VS_INPUT I, float occ_scl)
{
    const float d_pi_2048 = 3.1415927 / 2048.0;
    float3 pos = float3(0.0, 0.0, 0.0);
    float2 posr = float2(0.0, 0.0);
    float scale = I.spr_scale / 256.0;
    float rotz = I.spr_rot * d_pi_2048;
    float sin_rz = sin(rotz);
    float cos_rz = cos(rotz);
    pos.xy = float2(I.spr_w, I.spr_h) * 4.0 * scale;
    pos.x *= I.spr_ratio / 16.0;
    posr.x = pos.x * cos_rz - pos.y * sin_rz;
    posr.y = pos.x * sin_rz + pos.y * cos_rz;
    posr += I.position.xy;
    posr = FPrimitive2DVirtualScreen(posr);
    return float4(posr, I.position.z, 1.0);
}

// object 2275
float4 FPrimitive2DCalcPosLensFlare(PRIMITIVE_VS_INPUT I, float occ_scl)
{
    const float d_pi_2048 = 3.1415927 / 2048.0;
    float occ_factor = min(0.999999, (I.spr_volume + 127.0) / 254.0);
    float sat_of;
    if (occ_factor >= 0)
        sat_of = saturate((occ_scl - occ_factor) / (1.0 - occ_factor));
    else
        sat_of = 1.0;
    float occ = max(fPrimLensFlareSclLimit, sat_of);
    float3 pos = float3(0.0, 0.0, 0.0);
    float2 posr = float2(0.0, 0.0);
    float scale = I.spr_scale / 256.0 * occ;
    float rotz = I.spr_rot * d_pi_2048;
    float sin_rz = sin(rotz);
    float cos_rz = cos(rotz);
    pos.xy = float2(I.spr_w, I.spr_h) * 4.0 * scale;
    pos.x *= I.spr_ratio / 16.0;
    posr.x = pos.x * cos_rz - pos.y * sin_rz;
    posr.y = pos.x * sin_rz + pos.y * cos_rz;
    posr += I.position.xy;
    posr = FPrimitive2DVirtualScreen(posr);
    return float4(posr, I.position.z, 1.0);
}

// object 2276
half2 FPrimitive2DCalcTexCoord(float2 itc)
{
    return itc / 4096.0;
}

// object 2277
half2 FPrimitive2DCalcTexCoordNormalize(float2 itc)
{
    float2 ret = itc + float2(32767, 32767);
    return ret / 256.0;
}

// object 2278
half2 FPrimitive2DCalcTexCoordTexel(float2 itc)
{
    return itc * fPrimInvTextureSize;
}

// object 2279
float3 FPrimitive2DLensFlareIntensity(float3 intensity)
{
    return intensity;
}

// object 2280
float3 FPrimitive2DLensFlareIntensityDefault(float3 intensity)
{
    float4 opos = mul(float4(fPrimLensFlareOccSphere.xyz, 1.0), fViewProj);
    float2 h_pos = opos.xy / opos.w;
    float len = length(h_pos);
    float ii = saturate(len / max(1e-6, fPrimLensFlareRadDist));
    return intensity * lerp(fPrimLensFlareIntMax, fPrimLensFlareIntMin, ii);
}

// object 2281
PRIMITIVE_VS_OUTPUT VS_Primitive2D(PRIMITIVE_VS_INPUT I)
{
    PRIMITIVE_VS_OUTPUT O = (PRIMITIVE_VS_OUTPUT)0;
    float occ_factor = FPrimitiveOcclusionFactor(O.ouv, O.ouvx, O.ouvy, O.od, O.oz);
    O.position = FPrimitive2DCalcPos(I, occ_factor);
    O.position.z += calcZOffset2D(I.zoffset);
    O.color = I.color;
    O.color.xyz = FPrimitiveCalcColorInt(I, O.color.xyz);
    O.color.xyz = FPrimitive2DLensFlareIntensity(O.color.xyz);
    O.color.w *= occ_factor;
    O.tex_coord = FPrimitive2DCalcTexCoord(I.tex_coord);
    {
        PRIM_NTB_OUT ntb = FPrimitiveCalcNTB(I);
        O.normal = ntb.normal;
        O.tangent = ntb.tangent;
        O.binormal = ntb.binormal;
    }
    O.intensity = FPrimitiveCalcIntensity(I);
    O.fresnel = FPrimitiveCalcFresnel(I.position, O.normal, float3(0.0, 0.0, -1.0));
    O.position.w = FPrimitiveVSAlphaClip(O.position.w, O.color.w);
    return O;
}

// object 2282
float4 PS_Primitive2D(float4 position : SV_POSITION, float4 color : VertexColor, float2 tex_coord : UV_BASEMAP, float intensity : Intensity, float fresnel : Fresnel, float3 tangent : Tangent, float3 binormal : Binormal, float3 normal : Normal, float3 w_pos : WrlPosition, float3 s_pos : ScrPosition, float2 ouv : OccUV, float2 ouvx : OccUVX, float2 ouvy : OccUVY, float2 od : OccDist, float oz : OccZ, float3 shade_pos : ShdPosition) : SV_TARGET
{
    PRIM_EYE_OUT eye;
    float2 ddxy = position.xy * fScreenInverseSize;
    float4 f_color = color;
    float2 uv = tex_coord;
    float4 f_tex = float4(0.0, 0.0, 0.0, 0.0);
    float4 base_color = float4(0.0, 0.0, 0.0, 0.0);
    float4 mask_map = float4(1.0, 1.0, 1.0, 1.0);
    float3 w_normal = float3(0.0, 0.0, 0.0);
    eye.e_vector = float3(0.0, 0.0, 0.0);
    eye.direction = float3(0.0, 0.0, -1.0);
    eye.distance = 1.0;
    uv = FPrimitiveUVClamp(uv);
    float2 dx = ddx(uv);
    float2 dy = ddy(uv);
    f_color.w = FPrimitivePSOcclusion(color.w, ouv, ouvx, ouvy, od, oz);
    f_tex = FPrimitiveSample(uv, dx, dy);
    f_tex.w = FPrimitiveSampleAlphaMap(f_tex.w, uv, dx, dy);
    f_tex = FPrimitiveSceneSampler(color, f_tex, intensity, ddxy, w_pos);
    base_color = FPrimitiveColTexInfluence(f_color, f_tex);
    mask_map = FPrimitiveMaskMap(uv, dx, dy);
    w_normal = FPrimitiveCalcNormalMap(normal, tangent, binormal, uv, dx, dy);
    base_color = FPrimitiveCalcSpecular(base_color, eye, w_normal, mask_map, intensity);
    base_color.xyz = FPrimitiveToneMap(base_color.xyz);
    base_color = FPrimitiveLevelCorrection(base_color);
    base_color = FPrimitiveAlphaToColor(base_color);
    FAlphaTest(base_color.w);
    return base_color;
}

// object 2283
float4 FWaterWPosProt(float3 ipos, float3 wpos)
{
    return float4(ipos.xz / 500.0, 0.5, 1.0);
}

// object 2284
float4 FWaterWPosProtFromModel(float3 ipos, float3 wpos)
{
    return float4(wpos.xz * fWaterQuantScale + fWaterQuantOffset, 0.5, 1.0);
}

// object 2285
float2 FWaterUnitProt(float3 ipos, float3 wpos)
{
    return ipos.xz * float2(0.001, -0.001) + 0.5;
}

// object 2286
float2 FWaterUnitProtFromModel(float3 ipos, float3 wpos)
{
    return wpos.xz * fWaterQuantScale + fWaterQuantOffset;
}

// object 2287
void calcWavePhase(float3 wp, out float4 phase_x, out float4 phase_z)
{
    float4 dot_x;
    float4 dot_z;
    dot_x = fWaterWaveDir0 * wp.x + fWaterWaveDir1 * wp.z;
    dot_z = fWaterWaveDir2 * wp.x + fWaterWaveDir3 * wp.z;
    phase_x = fWaterWavePhase + dot_x * fWaterWaveScale;
    phase_z = fWaterWavePhase + dot_z * fWaterWaveScale;
}

// object 2288
float calcWaveHeight(float4 phase_x, float4 phase_z)
{
    float4 height = sin(phase_x) * sin(phase_z) * fWaterWaveHeight;
    return height.x + height.y + height.z + height.w;
}

// object 2289
void calcWavePlane(float3 wp, float center_h, out float3 n, out float3 t, out float3 b)
{
    float4 phase_x;
    float4 phase_z;
    float3 p0 = wp + float3(fWaterGridWidth.x, 0, 0);
    float3 p1 = wp + float3(0, 0, fWaterGridWidth.y);
    calcWavePhase(p0, phase_x, phase_z);
    float dx_h = calcWaveHeight(phase_x, phase_z) - center_h;
    calcWavePhase(p1, phase_x, phase_z);
    float dz_h = calcWaveHeight(phase_x, phase_z) - center_h;
    t = float3(fWaterGridWidth.x, dx_h, 0);
    b = float3(0, dz_h, fWaterGridWidth.y);
    n = cross(b, t);
}

// object 2290
float2 FWaterDetailCoodinate(float3 wp, float2 texcoord)
{
    return (float2)0;
}

// object 2291
float2 FWaterDetailWorldCoodinate(float3 wp, float2 texcoord)
{
    return wp.xz;
}

// object 2292
float2 FWaterDetailTextureCoodinate(float3 wp, float2 texcoord)
{
    return texcoord;
}

// object 2293
float3 FWaterRipple(float3 wpos)
{
    float4 spos = mul(float4(wpos.x, fWaterRippleHeight, wpos.z, 1), fWaterRippleProjection);
    spos.xy /= spos.w;
    float2 tex = spos.xy * float2(0.5, -0.5) + 0.5;
    float2 edge_scale = smoothstep(1.0, 0.5, abs(spos.xy));
    float2 nrm = tWaterRipple.Sample(SSLinear, tex).xy * edge_scale.x * edge_scale.y;
    return float3(nrm, 0);
}

// object 2294
float3 FWaterRippleFrustum(float3 wpos)
{
    float4 spos = mul(float4(wpos.x, fWaterRippleHeight, wpos.z, 1), fWaterRippleProjection);
    spos.xy /= spos.w;
    float2 tex = spos.xy * float2(0.5, -0.5) + 0.5;
    float2 nrm = tWaterRipple.Sample(SSLinear, tex).xy;
    return float3(nrm, 0);
}

// object 2295
float3 FWaterRippleDisable(float3 wpos)
{
    return float3(0, 0, 0);
}

// object 2296
float3 FWaterNormal(WATER_OUTPUT I)
{
    return float3(0, 0, 1);
}

// object 2297
float3 FWaterDetailNormal(WATER_OUTPUT I)
{
    float2 nrm_tex = fWaterDetailPhase + I.texcoord * fWaterDetailScale;
    float3 nrm_t = tWaterDetail.Sample(SSWrapLinear, nrm_tex);
    nrm_t.xy *= fWaterDetailHeight;
    return normalize(nrm_t);
}

// object 2298
float3 FWaterDetailNormalMulti(WATER_OUTPUT I)
{
    float2 nrm_tex = fWaterDetailPhase + I.texcoord * fWaterDetailScale;
    float3 nrm_t = tWaterDetail.Sample(SSWrapLinear, nrm_tex);
    nrm_t.xy *= fWaterDetailHeight;
    float2 nrm_tex2 = fWaterDetailPhase2 + I.texcoord * fWaterDetailScale2;
    float3 nrm_t2 = tWaterDetail2.Sample(SSWrapLinear, nrm_tex2);
    nrm_t2.xy *= fWaterDetailHeight2;
    return normalize(nrm_t + float3(nrm_t2.xy, 0));
}

// object 2299
float2 calcFluctuation(float2 vpos, float vw, float3 view, float3 ref)
{
    float2 edge_factor = saturate((1.0 - abs(vpos)) * 10.0);
    float dist_factor = fWaterFluctuationBase / vw;
    float2 view_rl = mul(float4(view.x, -view.y, view.z, 0), fView).xy;
    float2 ref_rl = mul(float4(ref, 0), fView).xy;
    float2 flu = (ref_rl - view_rl) * edge_factor * dist_factor;
    return flu;
}

// object 2300
float4 FWaterCaustics(float3 water_pos, float3 geom_pos)
{
    float3 cp = geom_pos - fWaterCausticsCenter;
    float2 tb = float2(dot(fWaterCausticsTangent, cp), dot(fWaterCausticsBinormal, cp));
    float2 ctex = tb * fWaterCausticsScale;
    float4 col = tWaterCaustics.Sample(SSWrapLinear, ctex) * fWaterCausticsColor;
    float3 d = float3(max(0, cp.y * fWaterCausticsDir.y), abs(cp.xz) * fWaterCausticsRange);
    float3 coef0 = float3(fWaterCausticsDecay.xz, -10.0);
    float3 coef1 = float3(fWaterCausticsDecay.yw, 10.0);
    float4 decay = saturate(d.xxyz * coef0.xyzz + coef1.xyzz);
    col.w *= decay.x * decay.y * decay.z * decay.w;
    float dist = distance(fCameraPos, water_pos);
    col.w *= saturate(dist * fWaterCausticsDistAttn.x + fWaterCausticsDistAttn.y);
    return col;
}

// object 2301
float4 FWaterCausticsDisable(float3 water_pos, float3 geom_pos)
{
    return (float4)0;
}

// object 2302
float4 FWaterCausticsFilter(FILTER_INPUT I)
{
    float depth = I.screendepth;
    float4 vpos = float4(I.sposition.xy, depth, 1);
    float4 geom_pos = mul(vpos, fViewProjI);
    geom_pos.xyz /= geom_pos.w;
    float3 water_pos = float3(geom_pos.x, fWaterCausticsCenter.y, geom_pos.z);
    float4 col = FWaterCaustics(water_pos, geom_pos);
    return col;
}

// object 2303
float3 FWaterReflection(float3 ref, float2 vpos, float2 flu)
{
    float2 tex = (float2(vpos.x, -vpos.y) + fScreenOffset) * fScreenScale;
    float2 rl_flu = flu * fWaterReflectionScale;
    float2 rl_tex = clamp(tex + rl_flu, fWaterUVMin, fWaterUVMax);
    float3 rl_col = tWaterReflection.Sample(SSLinear, rl_tex).xyz;
    return rl_col * fWaterReflectionColor;
}

// object 2304
float3 FWaterReflectionEnvironmentMap(float3 ref, float2 texcoord, float2 flu)
{
    float3 rl_col = tWaterEnvironment.Sample(SSLinear, ref).xyz;
    return rl_col * fWaterReflectionColor;
}

// object 2305
float3 FWaterRefraction(float2 texcoord, float3 water_pos, float3 geom_pos, float dist, float2 flu, float flu_factor)
{
    float2 rr_flu = -flu * fWaterRefractionScale * flu_factor;
    float2 rr_tex = clamp(texcoord + rr_flu, fWaterUVMin, fWaterUVMax);
    float3 rr_col = tWaterRefraction.Sample(SSLinear, rr_tex).xyz;
    return rr_col;
}

// object 2306
float3 FWaterRefractionScene(float2 texcoord, float3 water_pos, float3 geom_pos, float dist, float2 flu, float flu_factor)
{
    float2 rr_flu = -flu * fWaterRefractionScale * flu_factor;
    float2 rr_tex = clamp(texcoord + rr_flu, fWaterUVMin, fWaterUVMax);
    float3 rr_col;
    float4 temp_col = tWaterRefraction.Sample(SSLinear, rr_tex);
    float l_dist;
    float3 l_wpos;
    if (temp_col.w > 0)
    {
        rr_col = tWaterRefraction.Sample(SSLinear, texcoord);
        l_dist = dist;
        l_wpos = geom_pos;
        rr_tex = texcoord;
    }
    else
    {
        rr_col = temp_col.xyz;
        float l_depth = tWaterDepthMap.Sample(SSPoint, rr_tex).x;
        float4 temp_pos = mul(float4(rr_tex / fScreenScale - fScreenOffset, l_depth, 1), fViewProjI);
        l_wpos = temp_pos.xyz / temp_pos.w;
        l_dist = distance(water_pos, l_wpos);
    }
    float4 caustics = FWaterCaustics(water_pos, l_wpos);
    rr_col.xyz += caustics.xyz * caustics.w;
    float t = clamp((l_dist - fWaterFogStart) * fWaterFogInvRange, 0, fWaterFogEffect);
    rr_col = lerp(rr_col, fWaterFogColor, t);
    return rr_col;
}

// object 2307
float3 FWaterRefractionOcean(float2 texcoord, float3 water_pos, float3 geom_pos, float dist, float2 flu, float flu_factor)
{
    return fWaterFogColor;
}

// object 2308
float4 FWaterBubbleCoordinate(float3 wposition, float2 uv)
{
    return uv.xyxy;
}

// object 2309
float4 FWaterBubbleWorldCoordinate(float3 wposition, float2 uv)
{
    float4 texcoord = wposition.xzxz * fWaterBubbleScale.xxyy + wposition.yyyy * fWaterBubblePhase.xxyy + fWaterBubbleOffset;
    return texcoord;
}

// object 2310
float4 FWaterBubbleTextureCoordinate(float3 wposition, float2 uv)
{
    float4 texcoord = uv.xyxy * fWaterBubbleScale.xxyy + wposition.yyyy * fWaterBubblePhase.xxyy + fWaterBubbleOffset;
    return texcoord;
}

// object 2311
float4 getBubbleColor(float4 texcoord)
{
    float4 bubble_col0 = tWaterBubble.Sample(SSWrapLinear, texcoord.xy);
    return bubble_col0;
}

// object 2312
float4 FWaterBubbleMask(float3 wposition, float4 texcoord, float2 unit_texcoord, float bubble_mask_not_use_param)
{
    float4 bubble_col = tWaterBubble2.Sample(SSWrapLinear, texcoord.zw);
    float bubble_mask = tWaterBubbleMask.Sample(SSWrapLinear, wposition.xz * fWaterBubbleMaskScale + fWaterBubbleMaskOffset).w;
    bubble_col.w = bubble_col.w * saturate(bubble_mask * fWaterBubbleMaskThreshold.y + fWaterBubbleMaskThreshold.x);
    return bubble_col;
}

// object 2313
float4 FWaterBubbleMapMask(float3 wposition, float4 texcoord, float2 unit_texcoord, float bubble_mask)
{
    float4 bubble_col = tWaterBubble2.Sample(SSWrapLinear, texcoord.zw);
    bubble_col.w = bubble_col.w * saturate(bubble_mask * fWaterBubbleMaskThreshold.y + fWaterBubbleMaskThreshold.x);
    return bubble_col;
}

// object 2314
float3 FWaterBubble(float3 col, float3 wposition, float2 uv, float dist, float height, float fl_factor, float3 wn, float2 unit_texcoord, float bubble_mask)
{
    return col;
}

// object 2315
float3 FWaterBubbleNormal(float3 col, float3 wposition, float2 uv, float dist, float height, float fl_factor, float3 wn, float2 unit_texcoord, float bubble_factor)
{
    float4 texcoord = FWaterBubbleCoordinate(wposition, uv);
    float4 bubble_col = getBubbleColor(texcoord);
    float4 bubble_mask = FWaterBubbleMask(wposition, texcoord, unit_texcoord, bubble_factor);
    float bubble_rate = bubble_col.w * saturate(dot(wn, -fWaterBubbleDir) * fWaterBubbleFactor.x + fWaterBubbleFactor.y);
    return lerp(lerp(col, bubble_col.xyz, bubble_rate), bubble_mask.xyz, bubble_mask.w);
}

// object 2316
float3 FWaterBubbleDepth(float3 col, float3 wposition, float2 uv, float dist, float height, float fl_factor, float3 wn, float2 unit_texcoord, float bubble_factor)
{
    float4 texcoord = FWaterBubbleCoordinate(wposition, uv);
    float4 bubble_col = getBubbleColor(texcoord);
    float4 bubble_mask = FWaterBubbleMask(wposition, texcoord, unit_texcoord, bubble_factor);
    float bubble_rate = lerp(bubble_col.w, 0, saturate(dist * fWaterBubbleFactor.x + fWaterBubbleFactor.y)) * fl_factor;
    return lerp(lerp(col, bubble_col.xyz, bubble_rate), bubble_mask.xyz, bubble_mask.w);
}

// object 2317
float3 FWaterBubbleHeight(float3 col, float3 wposition, float2 uv, float dist, float height, float fl_factor, float3 wn, float2 unit_texcoord, float bubble_factor)
{
    float4 texcoord = FWaterBubbleCoordinate(wposition, uv);
    float4 bubble_col = getBubbleColor(texcoord);
    float4 bubble_mask = FWaterBubbleMask(wposition, texcoord, unit_texcoord, bubble_factor);
    float bubble_rate = lerp(0, bubble_col.w, saturate(height * fWaterBubbleFactor.x + fWaterBubbleFactor.y));
    return lerp(lerp(col, bubble_col.xyz, bubble_rate), bubble_mask.xyz, bubble_mask.w);
}

// object 2318
float3 FWaterShadow(float3 rr_col, float2 texcoord)
{
    float2 _shadow = tWaterShadow.Sample(SSLinear, texcoord).zw;
    float shadow = max(_shadow.x, _shadow.y);
    rr_col = lerp(rr_col, fWaterShadowFogColor, shadow);
    return rr_col;
}

// object 2319
float3 FWaterShadowDisable(float3 rr_col, float2 texcoord)
{
    return rr_col;
}

// object 2320
float FWaterVolumeBlend(float value)
{
    return value;
}

// object 2321
float FWaterVolumeBlendDisable(float value)
{
    return 1;
}

// object 2322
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

// object 2323
void WaterWindEffect(inout float3 effect_wind, float3 wp, float4 wind_direction, float4 wind_param)
{
    float len = dot(wp, wind_direction.xyz);
    float angle = len * wind_param.y + wind_param.z;
    float2 power = FWindSinCosCurve(angle);
    effect_wind.y += power.y * wind_param.x;
    effect_wind.xz += wind_direction.xz * power.x / wind_param.y;
}

// object 2324
void FWaterWindTransform(inout float3 wp, out float3 n, out float3 t, out float3 b, float2 unit_texcoord, inout WATER_OUTPUT O)
{
    float3 p0 = wp + float3(fWaterGridWidth.x, 0, 0);
    float3 p1 = wp + float3(0, 0, fWaterGridWidth.y);
    {
        float3 wp_wind = 0;
        float3 p0_wind = 0;
        float3 p1_wind = 0;
        for (int no = fWindNum.x * 0.1; no < fWindNum.x; no++)
        {
            if (no >= fWindNum.x)
                break;
            WaterWindEffect(wp_wind, wp, fWinds[no], fWindParams[no]);
            WaterWindEffect(p0_wind, p0, fWinds[no], fWindParams[no]);
            WaterWindEffect(p1_wind, p1, fWinds[no], fWindParams[no]);
        }
        wp_wind.xz *= fWaterPeakFactor;
        p0_wind.xz *= fWaterPeakFactor;
        p1_wind.xz *= fWaterPeakFactor;
        wp += wp_wind;
        p0 += p0_wind;
        p1 += p1_wind;
    }
    n = 0;
    t = 0;
    b = 0;
    t = normalize(p0 - wp);
    b = normalize(p1 - wp);
    n = cross(b, t);
    O.bubble_mask = 1.0;
}

// object 2325
void FWaterTransformVTF(inout float3 wp, out float3 wn, out float3 wt, out float3 wb, float2 unit_texcoord, inout WATER_OUTPUT O)
{
    float4 pa;
    pa = tWaterSurfaceMap.SampleLevel(SSPoint, unit_texcoord, 0, int2(0, 0));
    wp = pa.xyz;
    wt = tWaterSurfaceMap.SampleLevel(SSPoint, unit_texcoord, 0, int2(1, 0)).xyz;
    wt = normalize(wt - wp);
    wb = tWaterSurfaceMap.SampleLevel(SSPoint, unit_texcoord, 0, int2(0, -1)).xyz;
    wb = normalize(wb - wp);
    wn = cross(wb, wt);
    O.bubble_mask = pa.w;
}

// object 2326
WATER_OUTPUT VS_Water(IA_WATER_VCOLOR I)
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

// object 2327
float4 PS_Water(WATER_OUTPUT I) : SV_TARGET
{
    float3 detail_nrm = FWaterNormal(I);
    float3 ripple_nrm = FWaterRipple(I.wposition);
    float3 wn = normalize(I.normal);
    float3 wt = normalize(I.tangent);
    float3 wb = normalize(I.binormal);
    float3 nrm_t = detail_nrm + ripple_nrm;
    float3 nrm = normalize(wt * nrm_t.x + wb * nrm_t.y + wn * nrm_t.z);
    float3 eye = I.wposition - fCameraPos;
    float3 view = normalize(eye);
    float3 vpos = I.vposition.xyz / I.vposition.w;
    float2 vtex = I.svposition.xy * fScreenInverseSize;
    float depth = tWaterDepthMap.Sample(SSPoint, vtex).x;
    float4 wpos = mul(float4(vpos.xy, depth, 1), fViewProjI);
    wpos.xyz /= wpos.w;
    float dist = max(0, dot(view, wpos.xyz - I.wposition));
    float fl_factor = saturate(fWaterDepthFactor.x * dist + fWaterDepthFactor.y) * I.valpha;
    float3 ref = reflect(view, nrm);
    float2 flu = calcFluctuation(vpos.xy, I.vposition.w, view, ref);
    MATERIAL_CONTEXT mc = (MATERIAL_CONTEXT)0;
    mc.wposition = I.wposition;
    mc.normal = nrm;
    mc.eye_dir = view;
    mc.reflect_dir = ref;
    mc.shininess = fWaterSpecularShininess;
    mc = FLighting(mc);
    float3 rl_col = FWaterReflection(ref, vpos.xy, flu) + mc.specular;
    float3 rr_col = FWaterRefraction(vtex, I.wposition, wpos.xyz, dist, flu, fl_factor);
    rr_col = FWaterShadow(rr_col, vtex);
    float fresnel = saturate(pow(1.0 - dot(nrm, -view), fWaterFresnelExp) * fWaterFresnelFactor + fWaterFresnelBias);
    float3 combine_col = lerp(rr_col, rl_col, fresnel);
    combine_col *= I.vcolor;
    combine_col = FWaterBubble(combine_col, I.wposition, I.texcoord, dist, I.height, fl_factor, wn, I.unit_texcoord, I.bubble_mask);
    FOG_OUT fog = FFog(I.wposition, I.svposition);
    return FBlendFog(float4(combine_col, FWaterVolumeBlend(fl_factor)), fog);
}

// object 2328
WATER_OUTPUT VS_WaterMask(IA_WATER I)
{
    WATER_OUTPUT O = (WATER_OUTPUT)0;
    float3 wp = mul(fWorld, float4(I.position, 1));
    float3 wn = 0;
    float3 wt = 0;
    float3 wb = 0;
    float2 unit_texcoord = FWaterUnitProt(I.position, wp);
    FWaterTransform(wp, wn, wt, wb, unit_texcoord, O);
    O.svposition = mul(float4(wp, 1), fViewProj);
    return O;
}

// object 2329
float4 PS_WaterMask(float4 svposition : SV_Position) : SV_TARGET
{
    return {0, 0, 0, 0};
}

// object 2330
float4 FWaterCombiner(MATERIAL_CONTEXT mc)
{
    float2 tpos = mc.svposition.xy * fScreenInverseSize;
    float depth = tWaterDepthMap.Sample(SSPoint, tpos).x;
    clip(mc.svposition.z - depth);
    FAlphaTest(mc.transparency);
    float4 color = float4(mc.albedo * mc.diffuse + mc.specular, mc.transparency);
    float2 vpos = tpos / fScreenScale - fScreenOffset;
    float4 wpos = mul(float4(vpos, depth, 1), fViewProjI);
    wpos.xyz /= wpos.w;
    float4 caustics_col = FWaterCaustics(wpos.xyz, mc.wposition);
    color.xyz += caustics_col.xyz * caustics_col.w;
    float dist = length(mc.wposition - wpos.xyz);
    float effect = saturate((dist - fFogStart) * fFogInvRange) * fFogDensity;
    float3 addfactor = fFogColor * effect;
    float3 mulfactor = 1.0 - effect;
    color = float4(color.xyz * mulfactor + addfactor, color.w);
    return color;
}

// object 2331
WATER_OUTPUT VS_WaterShadowMap(IA_WATER I)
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

// object 2332
float4 PS_WaterShadowMap(float4 svposition : SV_Position, float4 vposition : ViewPosition) : SV_TARGET
{
    float3 pos = vposition.xyz / vposition.w;
    pos.x = pos.x * 0.5 + 0.5;
    pos.y = -pos.y * 0.5 + 0.5;
    float it = 0;
    clip(pos.xyzz);
    clip(float4(1, 1, 1, 1) - pos.xyzz);
    pos.y = pos.y * fWaterShadowMapScale + fWaterShadowMapOffset;
    float depth = tWaterDepthMap.Sample(SSPoint, pos.xy).x;
    if (depth < pos.z)
    {
        it = 1;
    }
    return it.xxxx;
}

// object 2333
float FWaterShadowFace(ShadowReceiveParam param, float3 wpos, float3 wn)
{
    return 1;
}

// object 2334
float FWaterShadowReceiveCascadeLSM(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    clip(param.fShadowRange.z - I.viewz);
    float2 t_near = I.t_near.xy / I.t_near.w;
    float2 t_middle = I.t_middle.xy / I.t_middle.w;
    float2 t_far = I.t_far.xy / I.t_far.w;
    float near_it = tShadowMapCombine.Sample(SSLinear, t_near).x;
    float middle_it = tShadowMapCombine.Sample(SSLinear, t_middle).x;
    float far_it = tShadowMapCombine.Sample(SSLinear, t_far).x;
    float it = lerp(near_it, middle_it, smoothstep(param.fShadowRange.x * 0.9, param.fShadowRange.x, I.viewz));
    it = lerp(it, far_it, smoothstep(param.fShadowRange.y * 0.9, param.fShadowRange.y, I.viewz));
    return it;
}

// object 2335
float FWaterShadowReceiveSingleLSM(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    clip(param.fShadowRange.z - I.viewz);
    float2 tex = I.t_near.xy / I.t_near.w;
    float it = tShadowMapCombine.Sample(SSLinear, tex).x;
    return it;
}

// object 2336
float FWaterShadowReceive(ShadowReceiveContext context, ShadowReceiveParam param, SHADOWRECEIVE_OUTPUT I)
{
    clip(param.fShadowRange.z - I.viewz);
    float3 tex = I.t_near.xyz / I.t_near.w;
    clip(tex.xyzz);
    clip(float4(1, 1, 1, 1) - tex.xyzz);
    float it = tShadowMapCombine.Sample(SSLinear, tex).x;
    return it;
}

// object 2337
float4 encodeRippleHeight(float h)
{
    h = h / fWaterRippleHeight;
    return float4(max(0, h), max(0, -h), 0, 0);
}

// object 2338
float decodeRippleHeight(float4 color)
{
    return color.x - color.y;
}

// object 2339
WATER_RIPPLE_OUTPUT VS_WaterRipple(IA_WATER_RIPPLE I)
{
    WATER_RIPPLE_OUTPUT O;
    float4 vpos = mul(float4(I.position, 1), fWaterRippleProjection);
    O.svposition = vpos;
    O.texcoord = float2(I.texcoord * fWaterRippleMapScale);
    O.height = I.height;
    return O;
}

// object 2340
float4 PS_WaterRipple(WATER_RIPPLE_OUTPUT I) : SV_TARGET
{
    float h = tBaseMap.Sample(SSAnisotoropic, I.texcoord).x - 32.0 / 63.0;
    if (abs(h) < 1.0 / 63.0)
    {
        h = 0;
    }
    h *= 2.0 * I.height;
    return encodeRippleHeight(h);
}

// object 2341
float4 FWaterHeight2Normal(FILTER_INPUT I)
{
    float center_h = decodeRippleHeight(tBaseMap.Sample(SSPoint, I.texcoord));
    float right_h = decodeRippleHeight(tBaseMap.Sample(SSPoint, I.texcoord, int2(1, 0)));
    float below_h = decodeRippleHeight(tBaseMap.Sample(SSPoint, I.texcoord, int2(0, 1)));
    float2 deliver = (float2(right_h, below_h) - center_h.xx) * fWaterRippleDetailScale;
    float3 t_x = float3(1.0, 0.0, deliver.x);
    float3 t_z = float3(0.0, 1.0, deliver.y);
    float3 nrm = normalize(cross(t_x, t_z));
    float4 col = float4(nrm, center_h);
    return col;
}

// object 2342
WATER_OUTPUT VS_WaterWPosB(IA_WATER_VCOLOR I)
{
    WATER_OUTPUT O = (WATER_OUTPUT)0;
    O.wposition = mul(fWorld, float4(I.position, 1));
    (O.svposition = O.vposition) = FWaterWPosProt(I.position, O.wposition);
    O.texcoord = I.texcoord;
    return O;
}

// object 2343
WATER_POSITION_OUTPUT PS_WaterWPosB(WATER_OUTPUT I) : SV_TARGET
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
    col.w = saturate(I.height * fWaterBubbleFactor.x + fWaterBubbleFactor.y);
    WATER_POSITION_OUTPUT O;
    col.w = min(1.0, tWaterSurfaceMap.Sample(SSPoint, I.vposition.xy * float2(0.5, -0.5) + 0.5).w * fWaterBubbleBlendFactor + col.w);
    O.color0 = col;
    return O;
}

// object 2344
float4 FGUICalcPosition(float4 pos)
{
    return pos;
}

// object 2345
float4 FGUICalcPosition2D(float4 pos)
{
    float4 ret = mul(pos, fGUIMatrix);
    ret.xy = ret.xy * fGUIWMatrix[0].xy + fGUIWMatrix[0].zw;
    float4 zpos = mul(float4(0.0, 0.0, -fGUIMatrix[3].z, 1.0), fProj);
    ret.z = zpos.z / zpos.w;
    ret.z = min(ret.z, 1.0);
    ret.w = 1.0;
    return ret;
}

// object 2346
float4 FGUICalcPosition3D(float4 pos)
{
    float zbias = pos.z;
    pos.z = 0.0;
    float4 ret = mul(pos, fGUIMatrix);
    ret = mul(ret, fGUIWMatrix);
    ret = mul(ret, fViewProj);
    ret.z = ret.z + ret.z * zbias * 0.0001;
    return ret;
}

// object 2347
float4 FGUICalcPositionDev(float4 pos)
{
    return pos;
}

// object 2348
float4 FGUICalcPositionDev2D(float4 pos)
{
    float4 ret = mul(pos, fGUIMatrix);
    ret.xy = ret.xy * fGUIWMatrix[0].xy + fGUIWMatrix[0].zw;
    float4 zpos = mul(float4(0.0, 0.0, -fGUIMatrix[3].z, 1.0), fProj);
    ret.z = zpos.z / zpos.w;
    ret.z = min(ret.z, 1.0);
    ret.w = 1.0;
    return ret;
}

// object 2349
float4 FGUICalcPositionDev3D(float4 pos)
{
    float4 ret = mul(pos, fGUIMatrix);
    ret = mul(ret, fGUIWMatrix);
    ret = mul(ret, fViewProj);
    return ret;
}

// object 2350
float2 FGUICalcUV(float2 uv)
{
    return uv;
}

// object 2351
float2 FGUICalcUVWrap(float2 uv)
{
    return fmod(uv, fGUIUVClamp.zw - fGUIUVClamp.xy) + fGUIUVClamp.xy;
}

// object 2352
float2 FGUICalcUVClamp(float2 uv)
{
    return clamp(uv + fGUIUVClamp.xy, fGUIUVClamp.xy, fGUIUVClamp.zw);
}

// object 2353
float2 FGUICalcUVAlphaMask(float4 pos)
{
    float2 uv = float2(0.0, 0.0);
    return uv;
}

// object 2354
float2 FGUICalcUVAlphaMaskOn(float4 pos)
{
    float2 uv = float2((pos.x + 1.0) * 0.5, 1.0 - (pos.y + 1.0) * 0.5);
    uv = uv * fGUIAlphaMaskRect.zw + fGUIAlphaMaskRect.xy;
    return uv;
}

// object 2355
float4 FGUIGetVertexColor(float4 col)
{
    return float4(FLinearColor(col.xyz), col.w);
}

// object 2356
float4 FGUIGetVertexColorStatic(float4 col)
{
    return float4(FLinearColor(fGUIStaticColor.xyz), fGUIStaticColor.w);
}

// object 2357
float4 FGUICalcColorScaling(float4 col)
{
    return col;
}

// object 2358
float4 FGUICalcColorScalingOn(float4 col)
{
    return col * fGUIColorScale + fGUIAmbientColor;
}

// object 2359
float4 FGUICalcColorAttribute(float4 col)
{
    return col;
}

// object 2360
float4 FGUICalcColorAttributeOn(float4 col)
{
    float4 coefficient = float4(0.2989, 0.5866, 0.1145, 0.0);
    float4 satulation = dot(col, coefficient);
    return lerp(col, satulation, fGUISaturationParam);
}

// object 2361
float4 FGUICalcColorAlphaMask(VS_OUT_GUI I, float4 col)
{
    return col;
}

// object 2362
float4 FGUICalcColorAlphaMaskWrite(VS_OUT_GUI I, float4 col)
{
    float4 Color = col.w;
    return Color;
}

// object 2363
float4 FGUICalcColorAlphaMaskApply(VS_OUT_GUI I, float4 col)
{
    float4 Color = col;
    float4 maskColor = tGUIAlphaMap.Sample(SSGUI, I.TexCoord1);
    Color.w *= maskColor.x;
    return Color;
}

// object 2364
float4 FGUICalcColor(VS_OUT_GUI I, float4 col)
{
    float4 Color = FGUICalcColorScaling(col);
    Color = FGUICalcColorAttribute(Color);
    Color = FGUICalcColorAlphaMask(I, Color);
    FAlphaTest(Color.w);
    return Color;
}

// object 2365
float4 FGUITextureSampling(float2 uv)
{
    return tGUIBaseMap.Sample(SSGUI, uv);
}

// object 2366
VS_OUT_GUI VS_GUI_Polygon(IA_GUI I)
{
    VS_OUT_GUI O = (VS_OUT_GUI)0;
    O.Position = FGUICalcPosition(float4(I.Position.x, I.Position.y, I.Position.z, 1));
    O.TexCoord0.x = 0.0;
    O.TexCoord0.y = 0.0;
    O.Color0 = FGUIGetVertexColor(I.Color);
    O.TexCoord1.xy = FGUICalcUVAlphaMask(O.Position);
    return O;
}

// object 2367
VS_OUT_GUI VS_GUI_Texture(IA_GUI I)
{
    VS_OUT_GUI O = (VS_OUT_GUI)0;
    O.Position = FGUICalcPosition(float4(I.Position.x, I.Position.y, I.Position.z, 1));
    O.TexCoord0 = I.TexCoord * fGUIInvTextureSize;
    O.Color0 = FGUIGetVertexColor(I.Color);
    O.TexCoord1.xy = FGUICalcUVAlphaMask(O.Position);
    return O;
}

// object 2368
VS_OUT_GUI VS_GUI_Blend(IA_GUI I)
{
    VS_OUT_GUI O = (VS_OUT_GUI)0;
    O.Position = FGUICalcPosition(float4(I.Position.x, I.Position.y, I.Position.z, 1));
    O.TexCoord0 = I.TexCoord * fGUIInvTextureSize;
    O.Color0 = FGUIGetVertexColor(I.Color);
    if (fGUIFF0.x == 0.0)
    {
        float v = I.Position.y - fGUIFF0.z;
        O.TexCoord1.x = 0.0;
        O.TexCoord1.y = v * fGUIFF0.w;
    }
    else
        if (fGUIFF0.x == 1.0)
        {
            O.TexCoord1.xy = I.Position.xy * fGUIFF0.zw;
        }
        else
            if (fGUIFF0.x == 2.0)
            {
                float2 temp = I.Position.xy - fGUIFF1.xy;
                O.TexCoord1.xy = temp * fGUIFF0.zw;
            }
    return O;
}

// object 2369
VS_OUT_GUI VS_GUI_Dev(IA_GUI I)
{
    VS_OUT_GUI O = (VS_OUT_GUI)0;
    O.Position = FGUICalcPositionDev(float4(I.Position.x, I.Position.y, I.Position.z, 1));
    O.TexCoord0.x = 0.0;
    O.TexCoord0.y = 0.0;
    O.Color0 = FGUIGetVertexColor(I.Color);
    return O;
}

// object 2370
float4 PS_GUI_Polygon(VS_OUT_GUI I) : SV_TARGET
{
    return FGUICalcColor(I, I.Color0);
}

// object 2371
float4 PS_GUI_Texture(VS_OUT_GUI I) : SV_TARGET
{
    float2 uv = FGUICalcUV(I.TexCoord0);
    float4 Color = FGUITextureSampling(uv);
    Color = Color * I.Color0;
    return FGUICalcColor(I, Color);
}

// object 2372
float4 PS_GUI_Blend(VS_OUT_GUI I) : SV_TARGET
{
    float2 uv = FGUICalcUV(I.TexCoord0);
    float4 Color = FGUITextureSampling(uv);
    float4 go = tGUIBlendMap.Sample(SSGUI, float2(I.TexCoord1.x, I.TexCoord1.y));
    Color = Color * I.Color0 * go;
    return FGUICalcColor(I, Color);
}

// object 2373
float4 PS_GUI_Dev(VS_OUT_GUI I) : SV_TARGET
{
    float4 Color = I.Color0;
    FAlphaTest(Color.w);
    return Color;
}

// object 2374
float3 FDegamma(float3 rgb)
{
    return rgb <= 0.0031308 ? rgb / 12.92 : pow((rgb + 0.055) / 1.055, 2.4);
}

// object 2375
float3 FDegammaDesable(float3 rgb)
{
    return rgb;
}

// object 2376
float4 FYUVDecoder(float2 texcoord)
{
    float y = tYUVDecoderY.Sample(SSLinear, texcoord).w - 16.0 / 256.0;
    float u = tYUVDecoderU.Sample(SSLinear, texcoord).w - 0.5;
    float v = tYUVDecoderV.Sample(SSLinear, texcoord).w - 0.5;
    float4 col = float4(y * 1.164, y * 1.164, y * 1.164, 1);
    col.x += v * 1.596;
    col.y += -u * 0.391 - v * 0.813;
    col.z += u * 2.018;
    col.xyz = FDegamma(col.xyz);
    return col;
}

// object 2377
float4 FProjectionTextureColor(float4 col, float alpha)
{
    return float4(col.xyz, col.w * alpha);
}

// object 2378
float4 FProjectionTextureColorR(float4 col, float alpha)
{
    return col.xxxx * alpha;
}

// object 2379
float4 FProjectionTextureColorG(float4 col, float alpha)
{
    return col.yyyy * alpha;
}

// object 2380
float4 FProjectionTextureColorB(float4 col, float alpha)
{
    return col.zzzz * alpha;
}

// object 2381
float4 FProjectionTextureColorA(float4 col, float alpha)
{
    return col.wwww * alpha;
}

// object 2382
float4 getProjectionTexture(float3 tp)
{
    float2 tex = (tp.xy + fProjectionTextureWrapParam.xy) * fProjectionTextureWrapParam.z;
    float2 z_fade = smoothstep(fProjectionTextureFadeParam.xy, fProjectionTextureFadeParam.zw, tp.zz);
    float2 uv_fade = 1.0 - smoothstep(fProjectionTextureRangeParam.xx, 1, abs(tp.xy * 2.0 - 1.0));
    float alpha = z_fade.x * z_fade.y * uv_fade.x * uv_fade.y;
    float4 col = FProjectionTextureColor(tBaseMap.Sample(SSWrapLinear, tex) * fProjectionTextureColor, alpha);
    return col;
}

// object 2383
float4 FProjectionTexture(FILTER_INPUT I)
{
    float4 wp = mul(float4(I.sposition, I.screendepth, 1), fViewProjI);
    float4 tp = mul(wp, fProjectionTextureMatrix);
    tp /= tp.w;
    clip(tp.xyz);
    clip(1.0 - tp.xyz);
    return getProjectionTexture(tp);
}

// object 2384
TEXTURE_BLEND_OUTPUT VS_TextureBlend(float2 position : Position, float2 texcoord : Texcoord, float3 view : Direction)
{
    TEXTURE_BLEND_OUTPUT O;
    O.svposition = float4(position, 0, 1);
    O.texcoord = texcoord;
    O.view = view;
    return O;
}

// object 2385
float4 PS_TextureBlend(float4 svposition : SV_Position, float2 texcoord : Texcoord) : SV_Target
{
    float4 col0 = tTextureBlendSource0.SampleLevel(SSLinearMipPoint, texcoord, fMipLevel);
    float4 col1 = tTextureBlendSource1.SampleLevel(SSLinearMipPoint, texcoord, fMipLevel);
    return lerp(col0, col1, fTextureBlendFactor);
}

// object 2386
float4 PS_TextureBlendCube(float4 svposition : SV_Position, float3 view : Direction) : SV_Target
{
    float4 col0 = tTextureBlendSourceCube0.SampleLevel(SSLinearMipPoint, view, fMipLevel);
    float4 col1 = tTextureBlendSourceCube1.SampleLevel(SSLinearMipPoint, view, fMipLevel);
    return lerp(col0, col1, fTextureBlendFactor);
}

// object 2387
float convRot(float z)
{
    const float d_pi_2048 = 3.1415927 / 2048.0;
    return z * d_pi_2048;
}

// object 2388
float3 FGPUParticleCalcPos(GPU_PARTICLE_VS_INPUT I)
{
    return I.position;
}

// object 2389
float3 FGPUParticleCalcPosParticle(GPU_PARTICLE_VS_INPUT I)
{
    float2 pos = float2(0.0, 0.0);
    float2 posr = float2(0.0, 0.0);
    float rotz = convRot(I.rotation);
    float sin_rz = sin(rotz);
    float cos_rz = cos(rotz);
    float scale = I.scale / 256.0;
    pos.xy = I.uv_scale * fPatternSize.zz * 0.5 * scale;
    posr.x = pos.x * cos_rz - pos.y * sin_rz;
    posr.y = pos.x * sin_rz + pos.y * cos_rz;
    return mul(float4(posr, 0.0, 0.0), fViewI).xyz + I.position.xyz;
}

// object 2390
float3 FGPUParticleCalcPosLineParticle(GPU_PARTICLE_VS_INPUT I)
{
    float scale = I.scale / 256.0;
    float3 dir_scl = I.dir * scale;
    return I.position + dir_scl;
}

// object 2391
float3 FGPUParticleCalcPosPolylineParticle(GPU_PARTICLE_VS_INPUT I)
{
    const float d_1_32 = 1.0 / 32.0;
    float scale = I.width * I.scale * d_1_32;
    float3 eye_vec = I.position - fCameraPos;
    float3 tangent = I.tangent.xyz / 128.0;
    float3 v_side = normalize(cross(tangent, eye_vec)) * scale;
    v_side += I.position;
    return v_side;
}

// object 2392
float4 FGPUParticleIntensity(float intensity, float4 col)
{
    return col;
}

// object 2393
float4 FGPUParticleIntensityDefault(float intensity, float4 col)
{
    float4 ret = col;
    ret.xyz *= intensity / 256.0;
    return ret;
}

// object 2394
float2 FGPUParticleCalcTexCoord(GPU_PARTICLE_VS_INPUT I)
{
    return float2(0.0, 0.0);
}

// object 2395
float2 FGPUParticleCalcTexCoordNone(GPU_PARTICLE_VS_INPUT I)
{
    return float2(0.0, 0.0);
}

// object 2396
float2 FGPUParticleCalcTexCoordDefault(GPU_PARTICLE_VS_INPUT I)
{
    float idx = I.index;
    float total = fPatternTotalNum;
    float _row = fPatternRowNum;
    float pat_idx = min(idx, total);
    float cc = fmod(pat_idx, _row);
    float rr = floor(pat_idx / _row);
    float2 base_uv = float2(fPatternSize.x + fPatternSize.z * cc, fPatternSize.y + fPatternSize.z * rr) * fTextureInvSize;
    float2 ofs_uv = fPatternSize.zz * fTextureInvSize;
    float2 uv = (I.uv_scale + float2(1.0, 1.0)) * 0.5;
    uv.y = 1.0 - uv.y;
    return base_uv + ofs_uv * uv;
}

// object 2397
float2 FGPUParticleCalcTexCoordPolyline(GPU_PARTICLE_VS_INPUT I)
{
    return I.uv * fTextureInvSize;
}

// object 2398
float4 FGPUParticleSample(float2 uv)
{
    return float4(0.0, 0.0, 0.0, 0.0);
}

// object 2399
float4 FGPUParticleSampleNoTexture(float2 uv)
{
    return float4(1.0, 1.0, 1.0, 1.0);
}

// object 2400
float4 FGPUParticleSampleBaseMap(float2 uv)
{
    return tBaseMap.Sample(SSPoint, uv);
}

// object 2401
float4 FGPUParticleSampleBaseMapLin(float2 uv)
{
    return tBaseMap.Sample(SSLinear, uv);
}

// object 2402
float3 FGPUParticleToneMap(float3 color)
{
    return color;
}

// object 2403
float3 FGPUParticleToneMapDefault(float3 color)
{
    return color;
}

// object 2404
float3 FGPUParticleToneMapNone(float3 color)
{
    return color * fHDRRelativeDecode;
}

// object 2405
float FGPUParticleCalcDepthBlend(float3 pos, float alpha)
{
    return alpha;
}

// object 2406
float FGPUParticleCalcDepthBlendNone(float3 pos, float alpha)
{
    return alpha;
}

// object 2407
float FGPUParticleCalcDepthBlendDefault(float3 pos, float alpha)
{
    float4 view_z = float4(-fView._m02, -fView._m12, -fView._m22, -fView._m32);
    float depth = dot(view_z, float4(pos, 1.0));
    float z_div = max(0.0, fDepthBlend.y - fDepthBlend.x);
    return alpha * saturate((depth - fDepthBlend.x) / z_div);
}

// object 2408
FOG_OUT FGPUParticleFogVS(inout float4 color, float3 w_pos, float4 sv_pos)
{
    FOG_OUT O = (FOG_OUT)0;
    return O;
}

// object 2409
FOG_OUT FGPUParticleFogVSColor(inout float4 color, float3 w_pos, float4 sv_pos)
{
    return FFogVTF(w_pos, sv_pos);
}

// object 2410
FOG_OUT FGPUParticleFogVSAlpha(inout float4 color, float3 w_pos, float4 sv_pos)
{
    FOG_OUT f_out = FFogVTF(w_pos, sv_pos);
    color.w = lerp(color.w, 0.0, f_out.effect);
    return f_out;
}

// object 2411
FOG_OUT FGPUParticleFogVSBlend(inout float4 color, float3 w_pos, float4 sv_pos)
{
    FOG_OUT f_out = FFogVTF(w_pos, sv_pos);
    color = color * (1.0 - f_out.effect);
    return f_out;
}

// object 2412
float4 FGPUParticleFogPS(float4 color, FOG_OUT fog)
{
    return color;
}

// object 2413
float4 FGPUParticleFogPSDefault(float4 color, FOG_OUT fog)
{
    return FBlendFog(color, fog);
}

// object 2414
float FGPUParticleVSAlphaClip(float ww, float aa)
{
    return ww;
}

// object 2415
float FGPUParticleVSAlphaClipDefault(float ww, float aa)
{
    return aa < 1e-6 ? 0.0 : ww;
}

// object 2416
float4 FGpuParticleLevelCorrection(float4 color)
{
    return color;
}

// object 2417
float4 FGpuParticleLevelCorrectionLinear(float4 color)
{
    float lv = fLvCorrColorConst.x * color.x + fLvCorrColorConst.y * color.y + fLvCorrColorConst.z * color.z;
    float cc = (lv - fLvCorrValue.x) / (fLvCorrValue.y - fLvCorrValue.x);
    cc = saturate(cc);
    return float4(color.xyz, color.w * cc);
}

// object 2418
float4 FGpuParticleLevelCorrectionNeg(float4 color)
{
    float lv = fLvCorrColorConst.x * color.x + fLvCorrColorConst.y * color.y + fLvCorrColorConst.z * color.z;
    float cc = (lv - fLvCorrValue.x) / (fLvCorrValue.y - fLvCorrValue.x);
    cc = saturate(cc);
    cc = exp((1.0 - cc) * 4.0 * fLvCorrValue.z);
    return float4(color.xyz, color.w * cc);
}

// object 2419
float4 FGpuParticleLevelCorrectionPos(float4 color)
{
    float lv = fLvCorrColorConst.x * color.x + fLvCorrColorConst.y * color.y + fLvCorrColorConst.z * color.z;
    float cc = (lv - fLvCorrValue.x) / (fLvCorrValue.y - fLvCorrValue.x);
    cc = saturate(cc);
    cc = 1.0 - exp(cc * -4.0 * fLvCorrValue.z);
    return float4(color.xyz, color.w * cc);
}

// object 2420
GPU_PARTICLE_PS_INPUT VS_GpuParticle(GPU_PARTICLE_VS_INPUT I)
{
    GPU_PARTICLE_PS_INPUT O = (GPU_PARTICLE_PS_INPUT)0;
    float3 c_pos = FGPUParticleCalcPos(I);
    O.position = FViewProj(c_pos);
    O.color = FGPUParticleIntensity(I.intensity, I.color);
    O.color.w = FGPUParticleCalcDepthBlend(c_pos, O.color.w);
    O.position.w = FGPUParticleVSAlphaClip(O.position.w, O.color.w);
    O.fog = FGPUParticleFogVS(O.color, c_pos, O.position);
    O.texcoord = FGPUParticleCalcTexCoord(I);
    return O;
}

// object 2421
GPU_PARTICLE_VS_INPUT VS_GpuParticle2(GPU_PARTICLE_VS_INPUT I)
{
    return I;
}

// object 2422
float3 calcPos(float2 v, float scale, float sin_rz, float cos_rz)
{
    float2 pos = float2(0.0, 0.0);
    float2 posr = float2(0.0, 0.0);
    pos.xy = v * fPatternSize.zz * 0.5 * scale;
    posr.x = pos.x * cos_rz - pos.y * sin_rz;
    posr.y = pos.x * sin_rz + pos.y * cos_rz;
    return mul(float4(posr, 0.0, 0.0), fViewI).xyz;
}

// object 2423
void GS_GpuParticle(GPU_PARTICLE_VS_INPUT I, inout sampler so)
{
    GPU_PARTICLE_PS_INPUT O = (GPU_PARTICLE_PS_INPUT)0;
    float rotz = convRot(I[0].rotation);
    float sin_rz = sin(rotz);
    float cos_rz = cos(rotz);
    float scale = I[0].scale / 256.0;
    float idx = I[0].index;
    float total = fPatternTotalNum;
    float _row = fPatternRowNum;
    float pat_idx = min(idx, total);
    float cc = fmod(pat_idx, _row);
    float rr = floor(pat_idx / _row);
    float2 base_uv = float2(fPatternSize.x + fPatternSize.z * cc, fPatternSize.y + fPatternSize.z * rr + fPatternSize.z) * fTextureInvSize;
    float2 texcoord = base_uv;
    float4 color = I[0].color;
    color.xyz *= I[0].intensity / 256.0;
    float3 c_pos = calcPos(float2(-1.0, -1.0), scale, sin_rz, cos_rz) + I[0].position.xyz;
    O.position = FViewProj(c_pos);
    O.color = color;
    O.color.w = FGPUParticleCalcDepthBlend(c_pos, O.color.w);
    O.position.w = FGPUParticleVSAlphaClip(O.position.w, O.color.w);
    O.fog = FGPUParticleFogVS(O.color, c_pos, O.position);
    O.texcoord = texcoord;
    so.Append(O);
    c_pos = calcPos(float2(1.0, -1.0), scale, sin_rz, cos_rz) + I[0].position.xyz;
    O.position = FViewProj(c_pos);
    O.color = color;
    O.color.w = FGPUParticleCalcDepthBlend(c_pos, O.color.w);
    O.position.w = FGPUParticleVSAlphaClip(O.position.w, O.color.w);
    O.fog = FGPUParticleFogVS(O.color, c_pos, O.position);
    O.texcoord = float2(texcoord.x + fPatternSize.z * fTextureInvSize.x, texcoord.y);
    so.Append(O);
    c_pos = calcPos(float2(-1.0, 1.0), scale, sin_rz, cos_rz) + I[0].position.xyz;
    O.position = FViewProj(c_pos);
    O.color = color;
    O.color.w = FGPUParticleCalcDepthBlend(c_pos, O.color.w);
    O.position.w = FGPUParticleVSAlphaClip(O.position.w, O.color.w);
    O.fog = FGPUParticleFogVS(O.color, c_pos, O.position);
    O.texcoord = float2(texcoord.x, texcoord.y - fPatternSize.z * fTextureInvSize.y);
    so.Append(O);
    c_pos = calcPos(float2(1.0, 1.0), scale, sin_rz, cos_rz) + I[0].position.xyz;
    O.position = FViewProj(c_pos);
    O.color = color;
    O.color.w = FGPUParticleCalcDepthBlend(c_pos, O.color.w);
    O.position.w = FGPUParticleVSAlphaClip(O.position.w, O.color.w);
    O.fog = FGPUParticleFogVS(O.color, c_pos, O.position);
    O.texcoord = float2(texcoord.x + fPatternSize.z * fTextureInvSize.x, texcoord.y - fPatternSize.z * fTextureInvSize.y);
    so.Append(O);
    so.RestartStrip();
}

// object 2424
float4 PS_GpuParticle(GPU_PARTICLE_PS_INPUT I) : SV_TARGET
{
    float4 o_color = I.color;
    float4 o_tex = FGPUParticleSample(I.texcoord);
    o_color *= o_tex;
    o_color.xyz = FGPUParticleToneMap(o_color.xyz);
    o_color = FGpuParticleLevelCorrection(o_color);
    o_color = FGPUParticleFogPS(o_color, I.fog);
    FAlphaTest(o_color.w);
    return o_color;
}

// object 2425
LIGHTSHAFT_OUTPUT VS_LightShaft(IA_LIGHTSHAFT_INPUT I)
{
    LIGHTSHAFT_OUTPUT O;
    O.position = FViewProj(I.position);
    O.wposition = I.position;
    O.vposition = O.position;
    O.texcoord = mul(float4(I.position, 1), fLightShaftProj).xyw;
    O.plane_dist0.x = dot(fLightShaftPlane[0], float4(I.position, 1));
    O.plane_dist0.y = dot(fLightShaftPlane[1], float4(I.position, 1));
    O.plane_dist0.z = dot(fLightShaftPlane[2], float4(I.position, 1));
    O.plane_dist1.x = dot(fLightShaftPlane[3], float4(I.position, 1));
    O.plane_dist1.y = dot(fLightShaftPlane[4], float4(I.position, 1));
    O.plane_dist1.z = dot(fLightShaftPlane[5], float4(I.position, 1));
    return O;
}

// object 2426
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

// object 2427
float4 PS_LightShaft(LIGHTSHAFT_OUTPUT I) : SV_TARGET
{
    float3 eye_vec = I.wposition - fCameraPos;
    float eye_len = length(eye_vec);
    float3 eye_dir = eye_vec / eye_len;
    float dist = dot(fLightShaftDir, I.wposition - fLightShaftPos);
    float t = calcLightShaftSearchLength(I.plane_dist0, I.plane_dist1);
    float len = t * eye_len;
    float3 view = eye_dir * len;
    float3 end_pos = I.wposition + view;
    float3 end_tex = mul(float4(end_pos, 1), fLightShaftProj).xyw;
    float2 vpos = I.vposition.xy / I.vposition.w;
    float scene_depth = tDepthMap.Sample(SSPoint, (vpos + fScreenOffset) * fScreenScale);
    float4 scene_pos = mul(float4(vpos, scene_depth, 1), fViewProjI);
    float vz = dot(eye_dir, I.wposition);
    float scene_vz = dot(eye_dir, scene_pos.xyz / scene_pos.w);
    float dt = 1.0 / (float)FSampleCount();
    float3 col = 0;
    float3 current_tex = I.texcoord;
    float3 delta_tex = (end_tex - current_tex) * dt;
    float2 current_decay = float2(dist, vz);
    float2 delta_decay = float2(dot(fLightShaftDir, view), dot(eye_dir, view)) * dt;
    current_tex += delta_tex * 0.5;
    current_decay += delta_decay * 0.5;
    float uc = (float)FSampleCount() / len;
    float2 decay_scale = float2(fLightShaftDecayFactor.x, -uc);
    float2 decay_add = float2(fLightShaftDecayFactor.y, scene_vz * uc);
    for (int i = 0; i < FSampleCount(); ++i)
    {
        float2 decay = saturate(current_decay * decay_scale + decay_add);
        float2 tex = current_tex.xy / current_tex.z;
        float3 c = tBaseMap.Sample(SSLinear, tex).xyz;
        col += c * decay.x * decay.y;
        current_tex += delta_tex;
        current_decay += delta_decay;
    }
    col *= len / fLightShaftSearchDistance;
    return float4(col * fLightShaftColor.xyz * dt, fLightShaftColor.w);
}

// object 2428
float3 FMarkPoint(float3 world_position, int no)
{
    float att = distance(world_position, fMark[no].xyz) / fMark[no].w;
    return saturate(float3(pow(att, fMarkParams[no].x), pow(att, fMarkParams[no].y), pow(att, fMarkParams[no].z)));
}

// object 2429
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

// object 2430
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

// object 2431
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

// object 2432
float3 FMarkDisable(float3 world_position)
{
    return 1;
}

// object 2433
float3 FMark(float3 world_position)
{
    float3 param = (float3)1.0;
    param *= FMarkLoopPoint(world_position);
    param *= FMarkLoopLine(world_position);
    return param;
}

// object 2434
float3 FGrassMaterialNormal(float3 normal, float3 tangent, float3 binormal, float2 uv)
{
    float2 tv = tNormalMap.Sample(SSNormalMap, uv).xy + tDetailNormalMap.Sample(SSDetailNormalMap, uv * fGrassDetailNormalWrap).xy * fGrassDetailNormalFactor;
    float3 tN = float3(tv, sqrt(1.0 - tv.x * tv.x - tv.y * tv.y));
    return normalize(tangent * tN.x + binormal * tN.y + normal * tN.z);
}

// object 2435
void FGrassInput(inout GRASS_INPUT I)
{
    I.vert_no *= 15.5;
}

// object 2436
void FGrassCompressedInput(inout GRASS_INPUT I)
{
    float value = I.vno_cb * 16;
    I.vert_no = floor(value);
    I.color_blend = frac(value);
}

// object 2437
float4 FGrassPosition(int vert_no)
{
    return 0;
}

// object 2438
float4 FGrassBillboardPosition(int vert_no)
{
    return fBillboard[vert_no];
}

// object 2439
float4 FGrassChainPosition(int vert_no)
{
    return fChain[vert_no];
}

// object 2440
float2 FGrassUV(int vert_no)
{
    return 0;
}

// object 2441
float2 FGrassBillboardUV(int vert_no)
{
    return fBillboardUV[vert_no];
}

// object 2442
float2 FGrassChainUV(int vert_no)
{
    return fChainUV[vert_no];
}

// object 2443
float3 FGrassNormal(int vert_no)
{
    return float3(0, 1, 0);
}

// object 2444
float3 FGrassBillboardNormal(int vert_no)
{
    return float3(0, 1, 0);
}

// object 2445
float3 FGrassChainNormal(int vert_no)
{
    return fChainNormal[vert_no];
}

// object 2446
float3 FGrassTangent(int vert_no)
{
    return float3(1, 0, 0);
}

// object 2447
float3 FGrassBillboardTangent(int vert_no)
{
    return float3(1, 0, 0);
}

// object 2448
float3 FGrassChainTangent(int vert_no)
{
    return fChainTangent[vert_no];
}

// object 2449
float2 FGrassCosSin(float2 cos_sin, float theta)
{
    return normalize(cos_sin);
}

// object 2450
float2 FGrassCosSinFromAngle(float2 cos_sin, float angle)
{
    float2 curve;
    sincos(angle * 6.2831855, curve.x, curve.y);
    return curve;
}

// object 2451
float3 FGrassShapeInvisible(int vert_no, float2 cos_sin)
{
    return float3(0, 0, 0);
}

// object 2452
float3 FGrassXZRotate(float3 pt, float2 cos_sin)
{
    return pt;
}

// object 2453
float3 FGrassXZRotateEnable(float3 pt, float2 cos_sin)
{
    pt.xz = float2(dot(float2(cos_sin.y, -cos_sin.x), pt.xz), dot(cos_sin.xy, pt.xz));
    return pt;
}

// object 2454
float2 FGrassUVSwitchDisable(float2 uv, float angle)
{
    return uv;
}

// object 2455
float2 FGrassUVSwitch(float2 uv, float angle)
{
    angle = floor(angle * fPatternNum) * fInvPatternNum;
    uv.x = uv.x * fInvPatternNum + angle;
    return uv;
}

// object 2456
float2 FGrassUVMixer(float2 uv, float3 pos, GRASS_INPUT I)
{
    return uv;
}

// object 2457
float2 FGrassUVMixerEnable(float2 uv, float3 pos, GRASS_INPUT I)
{
    float2 cos_sin = FGrassCosSin(I.cos_sin, I.angle);
    float2 t = FGrassXZRotateEnable(pos - fCameraPos, cos_sin).xz;
    float angle = frac(atan2(t.x, t.y) * 0.15915494 + fPatternOffset);
    return FGrassUVSwitch(uv, angle);
}

// object 2458
float FPerVertexShadowFilter4x4(ShadowReceiveContext context, ShadowReceiveParam param, float2 uv, float z)
{
    float4 dmap_depth0;
    float4 dmap_depth1;
    float4 dmap_depth2;
    float4 dmap_depth3;
    dmap_depth0.x = sampleDepth(context, param, uv, int2(-2, -2));
    dmap_depth0.y = sampleDepth(context, param, uv, int2(-1, -2));
    dmap_depth0.z = sampleDepth(context, param, uv, int2(0, -2));
    dmap_depth0.w = sampleDepth(context, param, uv, int2(1, -2));
    dmap_depth1.x = sampleDepth(context, param, uv, int2(-2, -1));
    dmap_depth1.y = sampleDepth(context, param, uv, int2(-1, -1));
    dmap_depth1.z = sampleDepth(context, param, uv, int2(0, -1));
    dmap_depth1.w = sampleDepth(context, param, uv, int2(1, -1));
    dmap_depth2.x = sampleDepth(context, param, uv, int2(-2, 0));
    dmap_depth2.y = sampleDepth(context, param, uv, int2(-1, 0));
    dmap_depth2.z = sampleDepth(context, param, uv, int2(0, 0));
    dmap_depth2.w = sampleDepth(context, param, uv, int2(1, 0));
    dmap_depth3.x = sampleDepth(context, param, uv, int2(-2, 1));
    dmap_depth3.y = sampleDepth(context, param, uv, int2(-1, 1));
    dmap_depth3.z = sampleDepth(context, param, uv, int2(0, 1));
    dmap_depth3.w = sampleDepth(context, param, uv, int2(1, 1));
    half4 occ0 = step(dmap_depth0, z.xxxx);
    half4 occ1 = step(dmap_depth1, z.xxxx);
    half4 occ2 = step(dmap_depth2, z.xxxx);
    half4 occ3 = step(dmap_depth3, z.xxxx);
    float2 tex_frac = frac(uv * param.fShadowMapSize.xy);
    float percent = 1.0 / 9.0;
    half4 occ4 = occ0 * (1.0 - tex_frac.y) + occ1 + occ2 + occ3 * tex_frac.y;
    occ4.x *= 1 - tex_frac.x;
    occ4.w *= tex_frac.x;
    return dot(occ4, percent.xxxx);
}

// object 2459
void getDepthColumn6(out float3 depth0, out float3 depth1, float2 uv, int _row, ShadowReceiveContext context, ShadowReceiveParam param)
{
    depth0.x = sampleDepth(context, param, uv, int2(-3, _row));
    depth0.y = sampleDepth(context, param, uv, int2(-2, _row));
    depth0.z = sampleDepth(context, param, uv, int2(-1, _row));
    depth1.x = sampleDepth(context, param, uv, int2(0, _row));
    depth1.y = sampleDepth(context, param, uv, int2(1, _row));
    depth1.z = sampleDepth(context, param, uv, int2(2, _row));
}

// object 2460
float FPerVertexShadowFilter6x6(ShadowReceiveContext context, ShadowReceiveParam param, float2 uv, float z)
{
    float3 dmap_depth0;
    float3 dmap_depth1;
    float2 tex_frac = frac(uv * param.fShadowMapSize.xy);
    half3 occ3_left;
    half3 occ3_right;
    getDepthColumn6(dmap_depth0, dmap_depth1, uv, -3, context, param);
    occ3_left = step(dmap_depth0, z.xxx) * (1.0 - tex_frac.y);
    occ3_right = step(dmap_depth1, z.xxx) * (1.0 - tex_frac.y);
    getDepthColumn6(dmap_depth0, dmap_depth1, uv, -2, context, param);
    occ3_left += step(dmap_depth0, z.xxx);
    occ3_right += step(dmap_depth1, z.xxx);
    getDepthColumn6(dmap_depth0, dmap_depth1, uv, -1, context, param);
    occ3_left += step(dmap_depth0, z.xxx);
    occ3_right += step(dmap_depth1, z.xxx);
    getDepthColumn6(dmap_depth0, dmap_depth1, uv, 0, context, param);
    occ3_left += step(dmap_depth0, z.xxx);
    occ3_right += step(dmap_depth1, z.xxx);
    getDepthColumn6(dmap_depth0, dmap_depth1, uv, 1, context, param);
    occ3_left += step(dmap_depth0, z.xxx);
    occ3_right += step(dmap_depth1, z.xxx);
    getDepthColumn6(dmap_depth0, dmap_depth1, uv, 2, context, param);
    occ3_left += step(dmap_depth0, z.xxx) * tex_frac.y;
    occ3_right += step(dmap_depth1, z.xxx) * tex_frac.y;
    float percent = 1.0 / 25.0;
    occ3_left.x *= 1 - tex_frac.x;
    occ3_right.z *= tex_frac.x;
    return dot(occ3_left + occ3_right, percent.xxx);
}

// object 2461
void getDepthColumn8(out float4 depth0, out float4 depth1, float2 uv, int _row, ShadowReceiveContext context, ShadowReceiveParam param)
{
    depth0.x = sampleDepth(context, param, uv, int2(-4, _row));
    depth0.y = sampleDepth(context, param, uv, int2(-3, _row));
    depth0.z = sampleDepth(context, param, uv, int2(-2, _row));
    depth0.w = sampleDepth(context, param, uv, int2(-1, _row));
    depth1.x = sampleDepth(context, param, uv, int2(0, _row));
    depth1.y = sampleDepth(context, param, uv, int2(1, _row));
    depth1.z = sampleDepth(context, param, uv, int2(2, _row));
    depth1.w = sampleDepth(context, param, uv, int2(3, _row));
}

// object 2462
float FPerVertexShadowFilter8x8(ShadowReceiveContext context, ShadowReceiveParam param, float2 uv, float z)
{
    float4 dmap_depth0;
    float4 dmap_depth1;
    float2 tex_frac = frac(uv * param.fShadowMapSize.xy);
    half4 occ4_left;
    half4 occ4_right;
    getDepthColumn8(dmap_depth0, dmap_depth1, uv, -4, context, param);
    occ4_left = step(dmap_depth0, z.xxxx) * (1.0 - tex_frac.y);
    occ4_right = step(dmap_depth1, z.xxxx) * (1.0 - tex_frac.y);
    getDepthColumn8(dmap_depth0, dmap_depth1, uv, -3, context, param);
    occ4_left += step(dmap_depth0, z.xxxx);
    occ4_right += step(dmap_depth1, z.xxxx);
    getDepthColumn8(dmap_depth0, dmap_depth1, uv, -2, context, param);
    occ4_left += step(dmap_depth0, z.xxxx);
    occ4_right += step(dmap_depth1, z.xxxx);
    getDepthColumn8(dmap_depth0, dmap_depth1, uv, -1, context, param);
    occ4_left += step(dmap_depth0, z.xxxx);
    occ4_right += step(dmap_depth1, z.xxxx);
    getDepthColumn8(dmap_depth0, dmap_depth1, uv, 0, context, param);
    occ4_left += step(dmap_depth0, z.xxxx);
    occ4_right += step(dmap_depth1, z.xxxx);
    getDepthColumn8(dmap_depth0, dmap_depth1, uv, 1, context, param);
    occ4_left += step(dmap_depth0, z.xxxx);
    occ4_right += step(dmap_depth1, z.xxxx);
    getDepthColumn8(dmap_depth0, dmap_depth1, uv, 2, context, param);
    occ4_left += step(dmap_depth0, z.xxxx);
    occ4_right += step(dmap_depth1, z.xxxx);
    getDepthColumn8(dmap_depth0, dmap_depth1, uv, 3, context, param);
    occ4_left += step(dmap_depth0, z.xxxx) * tex_frac.y;
    occ4_right += step(dmap_depth1, z.xxxx) * tex_frac.y;
    float percent = 1.0 / 49.0;
    occ4_left.x *= 1 - tex_frac.x;
    occ4_right.w *= tex_frac.x;
    return dot(occ4_left + occ4_right, percent.xxxx);
}

// object 2463
float2 FFixedCoordinate(float2 uv)
{
    return floor(fPointMapHalfSize.xy * uv) * fPointMapHalfSize.zw;
}

// object 2464
float3 FGrassDiffuse(float color_factor)
{
    return fGrassColor[1] * color_factor + fGrassColor[0];
}

// object 2465
float FGrassFade(float3 world_position)
{
    float camera_distance = length(world_position - fCameraPos);
    float fade = saturate(fFadeParams.x + camera_distance * fFadeParams.y);
    if (fNearClipDistance > camera_distance)
        fade = -1;
    return fade;
}

// object 2466
MATERIAL_CONTEXT FBRDFGrassDiffuse(MATERIAL_CONTEXT mc, LIGHT_OUTPUT light_param)
{
    float nl = dot(mc.normal, light_param.direction);
    nl = nl < 0.0 ? -fGrassTranslucent * nl : nl;
    mc.diffuse += light_param.diffuse * nl;
    return mc;
}

// object 2467
MATERIAL_CONTEXT FBRDFGrassDefault(MATERIAL_CONTEXT mc, LIGHT_OUTPUT light_param)
{
    float3 h = normalize(light_param.direction - mc.eye_dir);
    float nl = dot(mc.normal, light_param.direction);
    float flg = sign(saturate(nl));
    nl = nl < 0.0 ? -fGrassTranslucent * nl : nl;
    mc.diffuse += light_param.diffuse * nl;
    mc.specular += flg * light_param.specular * pow(max(dot(mc.normal, h), 1e-5), mc.shininess);
    return mc;
}

// object 2468
void FGrassAdjustNormal(inout float3 normal, float3 eye_dir)
{
    if (dot(eye_dir, normal) > 0)
        normal = -normal;
}

// object 2469
void FGrassAdjustNormalDisable(inout float3 normal, float3 eye_dir)
{
}

// object 2470
GRASS_REFLECTION FGrassIllumination(float3 world_position, float3 world_normal, float2 mask)
{
    GRASS_REFLECTION ret = (GRASS_REFLECTION)0;
    MATERIAL_CONTEXT mc = (MATERIAL_CONTEXT)0;
    mc.wposition = world_position;
    mc.normal = normalize(world_normal);
    mc.eye_dir = normalize(world_position - fCameraPos);
    mc.shininess = fGrassSpecularPower;
    mc.light_mask = mask;
    FGrassAdjustNormal(mc.normal, mc.eye_dir);
    mc = FLighting(mc);
    ret.diffuse += mc.diffuse;
    ret.specular += mc.specular;
    ret.diffuse += getSHdiffuse(world_normal);
    ret.lightmask = mask;
    return ret;
}

// object 2471
float2 FGrassLightMask(float3 world_position, float2 sv_position)
{
    return 0;
}

// object 2472
float2 FGrassPerVertexLightMask(float3 world_position, float2 sv_position)
{
    sv_position = FFixedCoordinate(sv_position);
    float2 uv = sv_position * float2(0.5, -0.5) + 0.5 + fPointMapHalfPixel;
    return tLightMaskMap.SampleLevel(SSPoint, uv, 0, int2(0, 0)).zw * fGrassLightMaskBlendFactor;
}

// object 2473
GRASS_REFLECTION FGrassPerVertexShading(float3 world_position, float3 world_normal, float2 sv_position, float occlusion)
{
    float2 mask = FGrassLightMask(world_position, sv_position);
    GRASS_REFLECTION reflection = FGrassIllumination(world_position, world_normal, mask);
    reflection.diffuse *= occlusion;
    reflection.specular *= occlusion;
    return reflection;
}

// object 2474
float2 FGrassPerPixelLightMask(float3 world_position, float2 sv_position)
{
    return tLightMaskMap.Sample(SSLinear, sv_position.xy * fScreenInverseSize).zw * fGrassLightMaskBlendFactor;
}

// object 2475
float2 FGrassUsePosition(float2 world_position, float2 point_position)
{
    return world_position;
}

// object 2476
float2 FGrassUsePointPosition(float2 world_position, float2 point_position)
{
    return point_position;
}

// object 2477
GRASS_REFLECTION FGrassPerPixelShading(float3 world_position, float3 world_normal, float2 sv, float occlusion)
{
    float2 mask = FGrassLightMask(world_position, sv.xy);
    GRASS_REFLECTION reflection = FGrassIllumination(world_position, world_normal, mask);
    reflection.diffuse *= occlusion;
    reflection.specular *= occlusion;
    return reflection;
}

// object 2478
GRASS_REFLECTION FGrassShadingDisable(float3 world_position, float3 world_normal, float2 sv, float occlusion)
{
    GRASS_REFLECTION ret = (GRASS_REFLECTION)0;
    return ret;
}

// object 2479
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

// object 2480
float3 FGrassGlobalWind(float3 quant_position, float3 world_position)
{
    float u = quant_position.x * 0.5 + 0.5;
    float v = quant_position.z * 0.5 + 0.5;
    float3 wind1 = lerp(lerp(fGlobalWind[0], fGlobalWind[1], u), lerp(fGlobalWind[2], fGlobalWind[3], u), v);
    float3 wind2 = lerp(lerp(fGlobalWind[4], fGlobalWind[5], u), lerp(fGlobalWind[6], fGlobalWind[7], u), v);
    return lerp(FDirectionalWind(world_position, normalize(wind1), min(fGlobalWindParam.x, length(wind1)), fGlobalWindParam.y, fGlobalWindParam.z), FDirectionalWind(world_position, normalize(wind2), min(fGlobalWindParam.x, length(wind2)), fGlobalWindParam.y, fGlobalWindParam.z), fGlobalWindParam.w);
}

// object 2481
float3 FGrassGlobalWind_Disable(float3 quant_position, float3 world_position)
{
    return float3(0, 0, 0);
}

// object 2482
float2 FDynamicEditMapCoordinate(float3 world_position)
{
    return float2(0, 0);
}

// object 2483
float4 FDynamicEditMapReject(float4 output_position, float2 uv)
{
    return output_position;
}

// object 2484
float FDynamicEditMapFade(float fade, float2 uv)
{
    return fade;
}

// object 2485
float3 FDynamicEditMapScaling(float3 shape, float3 scale, float2 uv)
{
    return shape * scale;
}

// object 2486
float3 FDynamicEditMapLying(float3 shape, float2 uv)
{
    return shape;
}

// object 2487
float2 FDynamicEditMapCoordinateEnable(float3 world_position)
{
    float4 dmvp = mul(float4(world_position, 1), fDynamicEditMapViewProj);
    dmvp.xy /= dmvp.w;
    dmvp.xy = dmvp.xy * float2(0.5, -0.5) + 0.5;
    return dmvp.xy;
}

// object 2488
float4 FDynamicEditMapRejectEnable(float4 output_position, float2 uv)
{
    float4 state = tDynamicEditMap.SampleLevel(SSPoint, uv, 0, int2(0, 0));
    if (state.x == 0)
        output_position = float4(-10, -10, -10, 1);
    return output_position;
}

// object 2489
float FDynamicEditMapFadeEnable(float fade, float2 uv)
{
    float4 state = tDynamicEditMap.SampleLevel(SSPoint, uv, 0, int2(0, 0));
    fade *= saturate(state.x);
    return fade;
}

// object 2490
float3 FDynamicEditMapScalingEnable(float3 shape, float3 scale, float2 uv)
{
    float4 state = tDynamicEditMap.SampleLevel(SSPoint, uv, 0, int2(0, 0));
    return shape * min(scale, state.y * 0.8 + 0.2);
}

// object 2491
float3 FDynamicEditMapLyingEnable(float3 shape, float2 uv)
{
    float2 cos_sin;
    float4 state = tDynamicEditMap.SampleLevel(SSPoint, uv, 0, int2(0, 0));
    sincos(1.5707964 * state.z, cos_sin.x, cos_sin.y);
    shape.xy = float2(dot(float2(cos_sin.x, -cos_sin.y), shape.xy), dot(cos_sin.yx, shape.xy));
    return shape;
}

// object 2492
float3 FGrassConstraint(float3 movement)
{
    return movement;
}

// object 2493
float3 FGrassConstraintBillboard(float3 movement)
{
    return fBillboardDirection * movement;
}

// object 2494
GRASS_INFOMATION FGrassInfo(int no, float3 wpos, float2 mpos, GRASS_INPUT I)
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
    float len = length(info.position);
    float3 movement = 0;
    movement = FGrassGlobalWind(I.position, wpos);
    movement += FLocalWind(wpos);
    info.position.xz += FGrassConstraint(movement).xz * info.weight;
    float3 to = normalize(info.position);
    info.position = len * to;
    info.position = FDynamicEditMapScaling(info.position, I.width_height.xyx, mpos);
    return info;
}

// object 2495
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

// object 2496
GRASS_OUTPUT VS_GrassLowest(GRASS_INPUT I, INSTANCING_INPUT ISI)
{
    GRASS_OUTPUT O = (GRASS_OUTPUT)0;
    int vert_no = I.vert_no;
    float3 pos = FGrassPosition(vert_no);
    float3 normal = FGrassNormal(vert_no);
    float3 tangent = FGrassTangent(vert_no);
    float3 wpos = float3(ISI.instance_wmat[0].w, ISI.instance_wmat[1].w, ISI.instance_wmat[2].w);
    float2 uv = FGrassUV(vert_no);
    float2 t = mul(float4(wpos - fCameraPos, 0), ISI.instance_wmat).xz;
    float angle = frac(atan2(t.x, t.y) * 0.15915494 + fPatternOffset + 0.5);
    O.uv_basemap = FGrassUVSwitch(uv, angle);
    wpos += pos;
    O.position = mul(float4(wpos, 1), fViewProj);
    O.color = 1;
    O.diffuse = 1;
    O.specular = 0;
    O.reflection = 1;
    O.world_position = wpos;
    O.world_normal = normal;
    O.world_tangent = tangent;
    O.world_binormal = cross(tangent, normal);
    O.color_tweak = 0;
    O.origin = 0;
    O.fog = FFogVTF(wpos, O.position);
    return O;
}

// object 2497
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

// object 2498
float4 PS_Grass(float4 position : SV_POSITION, float2 origin : GRASS_ORIGIN, float4 reflection : REFLECTION, FOG_OUT fog : FOG, float occlusion : AMBIENT_OCCLUSION, float color_tweak : COLOR_TWEAK = 1.0, float3 vnormal : WORLD_NORMAL = float3(0.0, 0.0, 1.0), float3 vtangent : WORLD_TANGENT = float3(1.0, 0.0, 0.0), float3 vbinormal : WORLD_BINORMAL = float3(0.0, 1.0, 0.0), float3 wposition : WORLD_POSITION = float3(0.0, 0.0, 0.0), float2 uv_basemap : UV_BASEMAP = float2(0.0, 0.0)) : SV_TARGET
{
    float4 color = tGrassAlbedoMap.Sample(SSGrass, uv_basemap.xy);
    color *= reflection;
    FAlphaTest(color.w);
    float3 mask = tMaskMap.Sample(SSGrass, uv_basemap.xy);
    float3 wn = normalize(vnormal);
    float3 wt = normalize(vtangent);
    float3 wb = normalize(vbinormal);
    float2 UV = FGrassUsePosition(position, origin);
    GRASS_REFLECTION ppr = FGrassPerPixelShading(wposition, wn, UV, occlusion);
    ppr.specular *= mask;
    color.xyz += color.xyz * ppr.diffuse + ppr.specular;
    return FBlendFog(color, fog, ppr.diffuse);
}

// object 2499
float4 PS_GrassFinalCombiner(float4 position : SV_POSITION, float2 origin : GRASS_ORIGIN, float occlusion : AMBIENT_OCCLUSION, float3 diffuse : DIFFUSE = float3(0.0, 0.0, 0.0), float3 specular : SPECULAR = float3(0.0, 0.0, 0.0), float3 vnormal : WORLD_NORMAL = float3(0.0, 0.0, 1.0), float3 vtangent : WORLD_TANGENT = float3(1.0, 0.0, 0.0), float3 vbinormal : WORLD_BINORMAL = float3(0.0, 1.0, 0.0), float3 wposition : WORLD_POSITION = float3(0.0, 0.0, 0.0), float2 uv_basemap : UV_BASEMAP = float2(0.0, 0.0), float4 vertex_color : GRASS_COLOR = float4(0.0, 0.0, 0.0, 1.0)) : SV_TARGET
{
    float4 color;
    float3 wn = normalize(vnormal);
    float3 wt = normalize(vtangent);
    float3 wb = normalize(vbinormal);
    float4 albedo = tGrassAlbedoMap.Sample(SSGrass, uv_basemap.xy) * vertex_color;
    float3 mask = tMaskMap.Sample(SSGrass, uv_basemap.xy);
    float2 UV = FGrassUsePosition(position, origin);
    GRASS_REFLECTION reflection = FGrassPerPixelShading(wposition, wn, UV, occlusion);
    diffuse += reflection.diffuse;
    specular += reflection.specular * mask;
    MATERIAL_CONTEXT mc = initMaterialContext(position, wposition, wn, wt, wb, uv_basemap, uv_basemap, uv_basemap, uv_basemap);
    mc.albedo = albedo.xyz;
    mc.diffuse = diffuse;
    mc.specular = specular;
    mc.transparency = albedo.w;
    return FFinalCombiner(mc);
}

// object 2500
GRASS_SHADOWRECEIVE_OUTPUT VS_GrassShadowReceive(GRASS_INPUT I)
{
    GRASS_SHADOWRECEIVE_OUTPUT O = (GRASS_SHADOWRECEIVE_OUTPUT)0;
    ShadowReceiveParam param = sShadowReceiveParam;
    float3 wpos = I.position * fQuantScale + fQuantOffset;
    O.fade = FGrassFade(wpos);
    float2 mpos = FDynamicEditMapCoordinate(wpos);
    O.fade = FDynamicEditMapFade(O.fade, mpos);
    [branch] if (O.fade > 0)
    {
        I.width_height *= I.scaling;
        FGrassInput(I);
        int vert_no = I.vert_no;
        GRASS_INFOMATION grass = FGrassInfoWithNormal(vert_no, wpos, mpos, I);
        O.texcoord = FGrassUVMixer(FGrassUV(vert_no), wpos, I);
        wpos += grass.position;
        O.position = mul(float4(wpos, 1), fViewProj);
        O.wposition = wpos;
        float3 sloped_pos = wpos - O.position.w * param.fShadowLightDir * param.fShadowDistanceScaledDepthBias;
        O.t_near = mul(float4(sloped_pos, 1), param.fShadowProjectNear);
        O.t_middle = mul(float4(sloped_pos, 1), param.fShadowProjectMiddle);
        O.t_far = mul(float4(sloped_pos, 1), param.fShadowProjectFar);
        O.viewz = -mul(float4(wpos, 1), fView).z;
    }
    return O;
}

// object 2501
float4 PS_GrassShadowReceiveTransparent(GRASS_SHADOWRECEIVE_OUTPUT I) : SV_TARGET
{
    float alpha = tGrassAlbedoMap.Sample(SSGrass, I.texcoord).w * I.fade;
    FAlphaTest(alpha);
    SHADOWRECEIVE_OUTPUT SO = (SHADOWRECEIVE_OUTPUT)0;
    SO.position = I.position;
    SO.wposition = I.wposition;
    SO.uv_primary = I.texcoord;
    SO.t_near = I.t_near;
    SO.t_middle = I.t_middle;
    SO.t_far = I.t_far;
    SO.wnormal = float3(0, 1, 0);
    SO.viewz = I.viewz;
    return PS_ShadowReceive(SO);
}

// object 2502
float4 PS_GrassShadowReceiveZPass(GRASS_SHADOWRECEIVE_OUTPUT I) : SV_TARGET
{
    float alpha = tGrassAlbedoMap.Sample(SSGrass, I.texcoord).w * I.fade;
    FAlphaTest(alpha);
    return 0;
}

// object 2503
GRASS_SHADOWRECEIVE_OUTPUT VS_GrassPointMap(GRASS_INPUT I)
{
    GRASS_SHADOWRECEIVE_OUTPUT O = (GRASS_SHADOWRECEIVE_OUTPUT)0;
    FGrassInput(I);
    int vert_no = I.vert_no;
    float3 wpos = I.position * fQuantScale + fQuantOffset;
    float2 mpos = FDynamicEditMapCoordinate(wpos);
    O.position = mul(float4(wpos, 1), fPointViewProj);
    O.position.xyzw /= O.position.w;
    O.position.xy = FFixedCoordinate(O.position.xy);
    O.wposition = wpos;
    O.texcoord = 0;
    ShadowReceiveParam param = sShadowReceiveParam;
    float3 sloped_pos = wpos - O.position.w * param.fShadowLightDir * (fPointMapBias + param.fShadowDistanceScaledDepthBias);
    O.t_near = mul(float4(sloped_pos, 1), param.fShadowProjectNear);
    O.t_middle = mul(float4(sloped_pos, 1), param.fShadowProjectMiddle);
    O.t_far = mul(float4(sloped_pos, 1), param.fShadowProjectFar);
    O.viewz = -mul(float4(wpos, 1), fView).z;
    O.position = FDynamicEditMapReject(O.position, mpos);
    return O;
}

// object 2504
float4 PS_GrassPointMap(GRASS_SHADOWRECEIVE_OUTPUT I) : SV_TARGET
{
    SHADOWRECEIVE_OUTPUT SO;
    SO.position = I.position;
    SO.wposition = I.wposition;
    SO.uv_primary = I.texcoord;
    SO.t_near = I.t_near;
    SO.t_middle = I.t_middle;
    SO.t_far = I.t_far;
    SO.wnormal = float3(0, 1, 0);
    SO.viewz = I.viewz;
    return PS_ShadowReceive(SO);
}

// object 2505
DYNAMICEDIT_OUTPUT VS_TransitionDynamicEdit(DYNAMICEDIT_INPUT I)
{
    DYNAMICEDIT_OUTPUT O = (DYNAMICEDIT_OUTPUT)0;
    O.position = float4(I.position.xy, 0, 1);
    O.uv = I.position.zw;
    return O;
}

// object 2506
float4 PS_TransitionDynamicEdit(DYNAMICEDIT_OUTPUT I) : SV_TARGET
{
    return float4(tDynamicEditMap.Sample(SSGrass, I.uv).xyz, 1);
}

// object 2507
DYNAMICEDIT_OUTPUT VS_DynamicEdit(DYNAMICEDIT_INPUT I)
{
    DYNAMICEDIT_OUTPUT O = (DYNAMICEDIT_OUTPUT)0;
    int vert_no = floor(I.position.w);
    float power = frac(I.position.w);
    const float2 uv[4] = {float2(0, 1), float2(1, 1), float2(0, 0), float2(1, 0)};
    O.position = mul(float4(I.position.xyz, 1), fViewProj);
    O.uv = uv[vert_no];
    O.power = power;
    return O;
}

// object 2508
float4 PS_DynamicEdit(DYNAMICEDIT_OUTPUT I) : SV_TARGET
{
    float mask = tMaskMap.Sample(SSGrass, I.uv);
    clip(mask - 0.5);
    return I.power;
}

// object 2509
GRASS_OUTPUT VS_Grass_Deferred(GRASS_INPUT I)
{
    GRASS_OUTPUT O = (GRASS_OUTPUT)0;
    float3 wpos = I.position * fQuantScale + fQuantOffset;
    O.color.w = FGrassFade(wpos);
    float2 mpos = FDynamicEditMapCoordinate(wpos);
    O.color.w = FDynamicEditMapFade(O.color.w, mpos);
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
        O.position = mul(float4(wpos, 1), fViewProj);
        O.color.xyz = FGrassDiffuse(I.color_blend) * O.ambient_occlusion;
        O.world_position = wpos;
        O.world_normal = grass.normal;
        O.world_tangent = grass.tangent;
        O.world_binormal = cross(grass.tangent, grass.normal);
    }
    return O;
}

// object 2510
DEFERRED_MATERIAL_PS_OUTPUT PS_Grass_Deferred(float4 position : SV_POSITION, float3 vnormal : WORLD_NORMAL = float3(0.0, 0.0, 1.0), float3 vtangent : WORLD_TANGENT = float3(1.0, 0.0, 0.0), float3 vbinormal : WORLD_BINORMAL = float3(0.0, 1.0, 0.0), float3 wposition : WORLD_POSITION = float3(0.0, 0.0, 0.0), float2 uv_basemap : UV_BASEMAP = float2(0.0, 0.0), float4 vertex_color : GRASS_COLOR = float4(0.0, 0.0, 0.0, 1.0))
{
    float4 albedo = tGrassAlbedoMap.Sample(SSGrass, uv_basemap.xy) * vertex_color;
    FAlphaTest(albedo.w);
    float3 wn = normalize(vnormal);
    float3 wt = normalize(vtangent);
    float3 wb = normalize(vbinormal);
    MATERIAL_CONTEXT mc = (MATERIAL_CONTEXT)0;
    mc.normal = normalize(wn);
    mc.shininess = fGrassSpecularPower;
    DEFERRED_MATERIAL_PS_OUTPUT Output = (DEFERRED_MATERIAL_PS_OUTPUT)0;
    float4 encoded_param = FDeferredLightingEncodeParameter(mc, float4(0, 0, 0, 1));
    Output.color0 = encoded_param;
    Output.color1 = albedo + fAmbientOcclusionFactor.z;
    return Output;
}

// object 2511
float4 FFilterDeferredRendering(FILTER_INPUT I)
{
    float4 albedo = tBaseMap.Sample(SSFilter, I.texcoord);
    float3 diffuse = 0;
    float3 specular = 0;
    float4 color;
    color.xyz = albedo.xyz * (diffuse + specular + fAmbientOcclusionFactor.w);
    color.w = albedo.w;
    FAlphaTest(color.w);
    return color;
}

// object 2512
GRASS_OUTPUT VS_GrassOutsourceing(GRASS_INPUT I, GRASS_OUTSOURCING_INPUT OI)
{
    GRASS_OUTPUT O = (GRASS_OUTPUT)0;
    float3 wpos = I.position * fQuantScale + fQuantOffset;
    O.color.w = FGrassFade(wpos);
    float2 mpos = FDynamicEditMapCoordinate(wpos);
    O.color.w = FDynamicEditMapFade(O.color.w, mpos);
    [branch] if (O.color.w > 0)
    {
        int vert_no = I.vert_no * 15.5;
        float4 vpw = mul(float4(wpos, 1), fPointViewProj);
        float2 ppos = vpw.xy / vpw.w;
        wpos += OI.os_position;
        O.ambient_occlusion = I.ambient_occlusion * fAmbientOcclusionFactor.x + fAmbientOcclusionFactor.y;
        GRASS_REFLECTION reflection = FGrassPerVertexShading(wpos + float3(0.0, 0.125, 0.0), float3(0, 1, 0), ppos, O.ambient_occlusion);
        reflection.diffuse += I.lightmap * fAmbientOcclusionFactor.z + fAmbientOcclusionFactor.w;
        O.position = mul(float4(wpos, 1), fViewProj);
        O.color.xyz = FGrassDiffuse(I.color_blend);
        O.uv_basemap = FGrassUV(vert_no);
        O.diffuse = reflection.diffuse;
        O.specular = reflection.specular;
        O.reflection.xyz = O.diffuse * O.color.xyz + O.specular;
        O.reflection.w = O.color.w;
        O.world_position = wpos;
        O.world_normal = float3(0, 1, 0);
        O.world_tangent = float3(1, 0, 0);
        O.world_binormal = float3(0, 0, 1);
        O.origin = ppos;
        O.fog = FFog(wpos, O.position);
    }
    return O;
}

// object 2513
GRASS_OUTPUT VS_GrassDummy(GRASS_INPUT I)
{
    GRASS_OUTPUT O = (GRASS_OUTPUT)0;
    int vert_no = I.vert_no * 15.5;
    float3 wpos = I.position * fQuantScale + fQuantOffset;
    float3 pivot = FGrassPosition(vert_no);
    pivot *= I.width_height.xyx;
    wpos += pivot;
    float static_lighting = I.lightmap * fAmbientOcclusionFactor.z + fAmbientOcclusionFactor.w;
    O.position = mul(float4(wpos, 1), fViewProj);
    O.color.xyz = FGrassDiffuse(I.color_blend) * (I.ambient_occlusion * fAmbientOcclusionFactor.x + fAmbientOcclusionFactor.y) * static_lighting;
    O.color.w = FGrassFade(wpos);
    O.uv_basemap = FGrassUV(vert_no);
    return O;
}

// object 2514
float4 PS_GrassDummy(float4 position : SV_POSITION, float4 color : GRASS_COLOR, float2 uv_basemap : UV_BASEMAP = float2(0.0, 0.0)) : SV_TARGET
{
    float4 diffuse = tGrassAlbedoMap.Sample(SSGrass, uv_basemap.xy) * color;
    clip(diffuse.w - 0.5);
    return diffuse;
}

// object 2515
GRASS_OUTPUT VS_GrassShadowDummy(GRASS_INPUT I)
{
    GRASS_OUTPUT O = (GRASS_OUTPUT)0;
    O.position = float4(-2.0, -2.0, -2.0, 1);
    return O;
}

// object 2516
float4 PS_GrassShadowDummy(float4 position : SV_POSITION) : SV_TARGET
{
    return 0;
}

// object 2517
float4 FMirageModColor(float4 col)
{
    return col;
}

// object 2518
float4 FMirageModColorDebug(float4 col)
{
    float4 ret = col;
    ret.xyz *= 0.7;
    return ret;
}

// object 2519
float4 FMirageSampleScene(float2 uv)
{
    return tMirageSceneMap.Sample(SSPoint, uv + fScreenInverseSize);
}

// object 2520
float4 FMirageSampleSceneRefractionMap(float2 uv)
{
    return tMirageRefractionMap.Sample(SSLinear, uv + fScreenInverseSize);
}

// object 2521
float2 FMirageRefract(float v_dist)
{
    return float2(0.0, 0.0);
}

// object 2522
float2 FMirageRefractDefault(float v_dist)
{
    float2 refr = float2(0.0, fMirageRefractConst);
    refr = refr * (1.0 - v_dist);
    return refr;
}

// object 2523
float4 FMirageCalcOutput(float2 uv, float2 refr, float pstep)
{
    return FMirageSampleScene(uv + refr * pstep);
}

// object 2524
float4 FMirageCalcOutputNoise(float2 uv, float2 refr, float pstep)
{
    float2 noisy;
    float3 pos = fMirageNoiseOffset;
    float4 vec = float4(uv.x, -uv.y, -1.0, 0.0);
    float3 uvw = mul(vec, fViewI).xyz * fMirageNoiseScale;
    noisy.x = tMirageNoiseMap.Sample(SSWrapLinear, pos + uvw * 1.0).x * 0.5;
    noisy.x += tMirageNoiseMap.Sample(SSWrapLinear, pos + uvw * 2.0).x * 0.25;
    noisy.x += tMirageNoiseMap.Sample(SSWrapLinear, pos + uvw * 4.0).x * 0.125;
    noisy.x += tMirageNoiseMap.Sample(SSWrapLinear, pos + uvw * 8.0).x * 0.0625;
    pos += float3(0.5, 0.5, 0.5);
    noisy.y = tMirageNoiseMap.Sample(SSWrapLinear, pos + uvw * 1.0).x * 0.5;
    noisy.y += tMirageNoiseMap.Sample(SSWrapLinear, pos + uvw * 2.0).x * 0.25;
    noisy.y += tMirageNoiseMap.Sample(SSWrapLinear, pos + uvw * 4.0).x * 0.125;
    noisy.y += tMirageNoiseMap.Sample(SSWrapLinear, pos + uvw * 8.0).x * 0.0625;
    noisy = noisy * 2.0 - 1.0;
    noisy *= fMirageBias;
    return FMirageSampleScene(uv + (noisy + refr) * pstep);
}

// object 2525
float4 FMirageDepthBlend(float2 uv, float4 col, float vd)
{
    return col;
}

// object 2526
float4 FMirageDepthBlendDefault(float2 uv, float4 col, float vd)
{
    float4 ret = tMirageSceneMap.Sample(SSLinear, uv);
    ret = lerp(ret, col, smoothstep(0.0, fMirageDepth, vd));
    return ret;
}

// object 2527
float4 FMirageSectCombiner(MATERIAL_CONTEXT mc)
{
    float2 tpos = mc.svposition.xy * fScreenInverseSize;
    float depth = tMirageDepthMap.SampleLevel(SSPoint, tpos, 0.0).x;
    float curr_depth = mc.svposition.z;
    clip(curr_depth - depth);
    FAlphaTest(mc.transparency);
    float4 color = float4(mc.albedo * mc.diffuse + mc.specular, mc.transparency);
    FOG_OUT fog = FFog(mc.wposition, mc.svposition);
    color = FBlendFog(color, fog);
    return color;
}

// object 2528
float FMirageClamp(float val)
{
    return val;
}

// object 2529
float FMirageClampNearFar(float val)
{
    return clamp(val, fMirageNear, fMirageFar);
}

// object 2530
MIRAGE_FILTER_PS_INPUT VS_Mirage(MIRAGE_FILTER_VS_INPUT I)
{
    MIRAGE_FILTER_PS_INPUT O;
    float4 depth = float4(fCameraPos + fCameraDir * I.position.z, 1.0);
    depth = FViewProj(depth);
    depth.z /= depth.w;
    O.svposition = float4(I.position.xy, depth.z, 1.0);
    O.position = I.position;
    O.texcoord = I.texcoord0;
    float4 wp = mul(O.svposition, fViewProjI);
    O.w_pos = wp.xyz / wp.w;
    return O;
}

// object 2531
float4 PS_Mirage(MIRAGE_FILTER_PS_INPUT I) : SV_TARGET
{
    float4 ret;
    float z_val = tMirageDepthMap.SampleLevel(SSPoint, I.texcoord + fScreenInverseSize, 0.0).x;
    float4 pp = mul(float4(I.position.xy, z_val, 1.0), fViewProjI);
    float3 spos = pp.xyz / pp.w;
    float clamp_zp = FMirageClamp(spos.z);
    float diff_vd = clamp(spos.y, fMirageMinAltitude, fMirageMaxAltitude);
    float vd_norm = diff_vd / (fMirageMaxAltitude - fMirageMinAltitude);
    float max_step = step(fMirageMaxAltitude, spos.y);
    float min_step = step(fMirageMinAltitude, spos.y);
    float wstep_val = 1.0 - max_step + min_step;
    float2 refr = FMirageRefract(vd_norm);
    wstep_val = wstep_val - 1.0;
    clip(wstep_val - 0.5);
    max_step = smoothstep(fMirageMaxThresholdAltitude, fMirageMaxAltitude, spos.y);
    min_step = smoothstep(fMirageMinAltitude, fMirageMinThresholdAltitude, spos.y);
    wstep_val = 1.0 - max_step + min_step;
    wstep_val = wstep_val - 1.0;
    ret = FMirageCalcOutput(I.texcoord, refr, wstep_val);
    ret = FMirageDepthBlend(I.texcoord, ret, clamp_zp);
    ret = FMirageModColor(ret);
    return ret;
}

// object 2532
MIRAGE_FILTER_PS_INPUT VS_MirageSect(MIRAGE_FILTER_VS_INPUT I)
{
    MIRAGE_FILTER_PS_INPUT O;
    float4 depth = float4(fCameraPos + fCameraDir * I.position.z, 1.0);
    depth = FViewProj(depth);
    depth.z /= depth.w;
    O.svposition = float4(I.position.xy, depth.z, 1.0);
    O.position = I.position;
    O.texcoord = I.texcoord0;
    return O;
}

// object 2533
float4 PS_MirageSect(MIRAGE_FILTER_PS_INPUT I) : SV_TARGET
{
    return float4(0.0, 0.0, 0.0, 1.0);
}

// object 2534
MIRAGE_HEAT_PS_INPUT VS_HeatDepth(MIRAGE_HEAT_VS_INPUT I)
{
    MIRAGE_HEAT_PS_INPUT O;
    float3 wp = mul(fWorld, float4(I.position, 1.0)).xyz;
    O.svposition = FViewProj(float4(wp, 1.0));
    return O;
}

// object 2535
float4 PS_HeatDepth(MIRAGE_HEAT_PS_INPUT I) : SV_TARGET
{
    float4 ret = float4(0.0, 0.0, 1.0, 1.0);
    return ret;
}

// object 2536
SIMWATER_FOR_VIEW_VS_OUTPUT FSimWaterSimpleTexVS(IA_SIMWATER_FOR_VIEW_VS_INPUT I)
{
    SIMWATER_FOR_VIEW_VS_OUTPUT O = (SIMWATER_FOR_VIEW_PS_INPUT)0;
    float3 wpos = mul(fWorld, float4(I.position.xyz, 1.0));
    O.position = mul(float4(wpos, 1.0), fViewProj);
    O.color = I.color;
    O.texcoord2 = I.texcoord2;
    return O;
}

// object 2537
float4 FSimWaterSimpleTexPS(SIMWATER_FOR_VIEW_VS_OUTPUT I) : SV_TARGET
{
    return tSimWaterForView.Sample(SSWrapLinear, I.texcoord2);
}

// object 2538
float SbPositionToTexCoordX(float x, float w)
{
    return 0.5 * (1 + x) + fSbEpsilon / w;
}

// object 2539
float SbPositionToTexCoordY(float y, float h)
{
    return 0.5 * (1 - y) + fSbEpsilon / h;
}

// object 2540
float2 SbPositionToTexCoord(float2 XY, float2 WH)
{
    return float2(SbPositionToTexCoordX(XY.x, WH.x), SbPositionToTexCoordY(XY.y, WH.y));
}

// object 2541
float SbTexCoordToPositionX(float x, float w)
{
    return 2 * x - 1 - fSbEpsilon / w;
}

// object 2542
float SbTexCoordToPositionY(float y, float h)
{
    return -2 * y + 1 + fSbEpsilon / h;
}

// object 2543
float2 SbTexCoordToPosition(float2 XY, float2 WH)
{
    return float2(SbTexCoordToPositionX(XY.x, WH.x), SbTexCoordToPositionY(XY.y, WH.y));
}

// object 2544
float2 SbIdxToTexUV(float idx, float w)
{
    float v = floor(idx / w);
    float u = idx - w * v;
    return float2(u, v);
}

// object 2545
float2 SbIdxToTexCoord(float idx, float2 WH)
{
    float v = floor(idx / WH.x);
    float u = idx - WH.x * v;
    return float2((u + fSbEpsilon) / WH.x, (v + fSbEpsilon) / WH.y);
}

// object 2546
float2 SbIdxToPosition(float idx, float2 WH)
{
    float2 texCoord = SbIdxToTexCoord(idx, WH);
    return SbTexCoordToPosition(texCoord, WH);
}

// object 2547
float SbNormalPackF16(float3 a)
{
    float2 s;
    s.x = atan2(a.y, a.x) / 3.1415927;
    s.y = a.z;
    s = floor((s + 1.0) * 0.5 * 255.0);
    return s.x + s.y * 256.0;
}

// object 2548
float3 SbNormalUnpackF16(float a)
{
    float2 sinCosPhi;
    float2 s;
    s.y = floor(a / 256.0);
    a = a - s.y * 256.0;
    s.x = floor(a);
    s = s / 255.0 * 2.0 - 1.0;
    sincos(s.x * 3.1415927, sinCosPhi.x, sinCosPhi.y);
    float2 sinCosTheta = float2(sqrt(1.0 - s.y * s.y), s.y);
    return float3(sinCosPhi.y * sinCosTheta.x, sinCosPhi.x * sinCosTheta.x, sinCosTheta.y);
}

// object 2549
float SbNormalPackF32(float3 a)
{
    float first8Bit = floor((a.x + 1.0) * 0.5 * 255.0);
    float second8Bit = floor((a.y + 1.0) * 0.5 * 255.0);
    float third7Bit = floor((a.z + 1.0) * 0.5 * 127.0);
    return first8Bit + second8Bit * 256.0 + third7Bit * 65536.0;
}

// object 2550
float3 SbNormalUnpackF32(float a)
{
    float third7Bit = floor(a / 65536.0);
    a = a - third7Bit * 65536.0;
    float second8Bit = floor(a / 256.0);
    a = a - second8Bit * 256.0;
    float first8Bit = floor(a);
    return float3(first8Bit / 255.0 * 2.0 - 1.0, second8Bit / 255.0 * 2.0 - 1.0, third7Bit / 127.0 * 2.0 - 1.0);
}

// object 2551
float fSbRand(float4 t)
{
    float a = t.x + t.z * 0.0001 + 0.27272728 - floor(t.x);
    a *= a;
    float b = t.y + a;
    b -= floor(b);
    float c = t.z + b;
    c -= floor(c);
    return c;
}

// object 2552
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

// object 2553
int2 unpackU8U8(float Input)
{
    int2 Output;
    Output.y = (int)floor(Input / 256.0);
    Input = Input - (float)Output.y * 256.0;
    Output.x = (int)floor(Input);
    return Output;
}

// object 2554
SB_OUTPUT SbPassThroughVS(SB_INPUT I)
{
    SB_OUTPUT O = (SB_OUTPUT)0;
    O.position = float4(I.XY, 0, 1);
    O.texCoord = SbPositionToTexCoord(I.XY, float2(fSbRTW, fSbRTH));
    return O;
}

// object 2555
float4 SbApplyWorldOffsetPS(SB_OUTPUT IN) : SV_TARGET
{
    float4 x = {0.0, 0.0, 0.0, 0.0};
    x = tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0));
    x.x += fSbWorldOffsetX;
    x.y += fSbWorldOffsetY;
    x.z += fSbWorldOffsetZ;
    return x;
}

// object 2556
SB_PSMRTOUT SbApplyWorldOffsetPS_XBOX(SB_OUTPUT IN) : SV_TARGET
{
    SB_PSMRTOUT Output;
    float4 x = {0.0, 0.0, 0.0, 0.0};
    x = float4(tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xy, tSoftBodySrcTex2.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xy);
    x.x += fSbWorldOffsetX;
    x.y += fSbWorldOffsetY;
    x.z += fSbWorldOffsetZ;
    Output.Color0 = float4(x.xy, 0.0, 1.0);
    Output.Color1 = float4(x.zw, 0.0, 1.0);
    return Output;
}

// object 2557
float4 SbToLocalSpacePS(SB_OUTPUT IN) : SV_TARGET
{
    float4 x = {0.0, 0.0, 0.0, 0.0};
    x = tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0));
    x.xyz = mul(fSbDiffMatrixInv, float4(x.xyz, 1));
    return x;
}

// object 2558
SB_PSMRTOUT SbToLocalSpacePS_XBOX(SB_OUTPUT IN) : SV_TARGET
{
    SB_PSMRTOUT Output;
    float4 x = {0.0, 0.0, 0.0, 0.0};
    x = float4(tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xy, tSoftBodySrcTex2.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xy);
    x.xyz = mul(fSbDiffMatrixInv, float4(x.xyz, 1));
    Output.Color0 = float4(x.xy, 0.0, 1.0);
    Output.Color1 = float4(x.zw, 0.0, 1.0);
    return Output;
}

// object 2559
float4 SbInitPS(SB_OUTPUT IN) : SV_TARGET
{
    float4 x = {0.0, 0.0, 0.0, 0.0};
    x.xyz = tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xyz;
    x.w = tSoftBodySrcTex2.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).w;
    return x;
}

// object 2560
SB_PSMRTOUT SbInitPS_XBOX(SB_OUTPUT IN) : SV_TARGET
{
    SB_PSMRTOUT Output;
    float4 x = {0.0, 0.0, 0.0, 0.0};
    x.xyz = float3(tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xy, tSoftBodySrcTex3.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).x);
    x.w = tSoftBodySrcTex2.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).w;
    Output.Color0 = float4(x.xy, 0.0, 1.0);
    Output.Color1 = float4(x.zw, 0.0, 1.0);
    return Output;
}

// object 2561
float4 SbLodTransPS(SB_OUTPUT IN) : SV_TARGET
{
    float4 transCrd = {0.0, 0.0, 0.0, 0.0};
    float4 transIdx = {0.0, 0.0, 0.0, 0.0};
    float4 x = {0.0, 0.0, 0.0, 0.0};
    transCrd = tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0));
    transIdx = tSoftBodySrcTex2.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0));
    float3 wnv0 = tSoftBodySrcTex3.SampleLevel(SSPoint, SbIdxToTexCoord(transIdx.x, float2(fSbSRW, fSbSRH)), 0, int2(0, 0)).xyz;
    float3 wnv1 = tSoftBodySrcTex3.SampleLevel(SSPoint, SbIdxToTexCoord(transIdx.y, float2(fSbSRW, fSbSRH)), 0, int2(0, 0)).xyz;
    float3 wnv2 = tSoftBodySrcTex3.SampleLevel(SSPoint, SbIdxToTexCoord(transIdx.z, float2(fSbSRW, fSbSRH)), 0, int2(0, 0)).xyz;
    x.w = tSoftBodySrcTex4.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).w;
    float3 n = normalize(cross(wnv2 - wnv0, wnv1 - wnv0));
    float3 c = (wnv0 + wnv1 + wnv2) * (1.0 / 3.0);
    float3 npos = c + n * 5.0;
    x.xyz = wnv0 * transCrd.x + wnv1 * transCrd.y + wnv2 * transCrd.z + npos * transCrd.w;
    return x;
}

// object 2562
SB_PSMRTOUT SbLodTransPS_XBOX(SB_OUTPUT IN) : SV_TARGET
{
    SB_PSMRTOUT Output;
    float4 transCrd = {0.0, 0.0, 0.0, 0.0};
    float4 transIdx = {0.0, 0.0, 0.0, 0.0};
    float4 x = {0.0, 0.0, 0.0, 0.0};
    transCrd = tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0));
    transIdx = tSoftBodySrcTex2.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0));
    float3 wnv0 = float3(tSoftBodySrcTex3.SampleLevel(SSPoint, SbIdxToTexCoord(transIdx.x, float2(fSbSRW, fSbSRH)), 0, int2(0, 0)).xy, tSoftBodySrcTex5.SampleLevel(SSPoint, SbIdxToTexCoord(transIdx.x, float2(fSbSRW, fSbSRH)), 0, int2(0, 0)).x);
    float3 wnv1 = float3(tSoftBodySrcTex3.SampleLevel(SSPoint, SbIdxToTexCoord(transIdx.y, float2(fSbSRW, fSbSRH)), 0, int2(0, 0)).xy, tSoftBodySrcTex5.SampleLevel(SSPoint, SbIdxToTexCoord(transIdx.y, float2(fSbSRW, fSbSRH)), 0, int2(0, 0)).x);
    float3 wnv2 = float3(tSoftBodySrcTex3.SampleLevel(SSPoint, SbIdxToTexCoord(transIdx.z, float2(fSbSRW, fSbSRH)), 0, int2(0, 0)).xy, tSoftBodySrcTex5.SampleLevel(SSPoint, SbIdxToTexCoord(transIdx.z, float2(fSbSRW, fSbSRH)), 0, int2(0, 0)).x);
    x.w = tSoftBodySrcTex4.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).w;
    float3 n = normalize(cross(wnv2 - wnv0, wnv1 - wnv0));
    float3 c = (wnv0 + wnv1 + wnv2) * (1.0 / 3.0);
    float3 npos = c + n * 5.0;
    x.xyz = wnv0 * transCrd.x + wnv1 * transCrd.y + wnv2 * transCrd.z + npos * transCrd.w;
    Output.Color0 = float4(x.xy, 0.0, 1.0);
    Output.Color1 = float4(x.zw, 0.0, 1.0);
    return Output;
}

// object 2563
SB_PSMRTOUT SbPsSkinningPS(SB_OUTPUT IN) : SV_TARGET
{
    SB_PSMRTOUT Output;
    float3 wpos = {0, 0, 0};
    float3 wn = {0, 0, 0};
    float4 position = tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0));
    float4 joint = tSoftBodySrcTex2.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0));
    float4 weight = tSoftBodySrcTex3.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0));
    float4 normal = tSoftBodySrcTex4.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0));
    float joints[8] = {unpackU8U8(joint.x), unpackU8U8(joint.y), unpackU8U8(joint.z), unpackU8U8(joint.w)};
    float weights[8] = {unpackU8U8(weight.x) / 255.0, unpackU8U8(weight.y) / 255.0, unpackU8U8(weight.z) / 255.0, unpackU8U8(weight.w) / 255.0};
    {
        SKINNING_INPUT in_skin = (SKINNING_INPUT)0;
        in_skin.weights = weights;
        in_skin.joints = joints;
        float3x4 wmat = FSkinning(in_skin);
        float4x4 m1;
        float4x4 m2;
        m1._m00 = wmat._m00;
        m1._m01 = wmat._m01;
        m1._m02 = wmat._m02;
        m1._m03 = wmat._m03;
        m1._m10 = wmat._m10;
        m1._m11 = wmat._m11;
        m1._m12 = wmat._m12;
        m1._m13 = wmat._m13;
        m1._m20 = wmat._m20;
        m1._m21 = wmat._m21;
        m1._m22 = wmat._m22;
        m1._m23 = wmat._m23;
        m1._m30 = 0;
        m1._m31 = 0;
        m1._m32 = 0;
        m1._m33 = 1;
        m2._m00 = fSbLWMatrix._m00;
        m2._m01 = fSbLWMatrix._m01;
        m2._m02 = fSbLWMatrix._m02;
        m2._m03 = fSbLWMatrix._m03;
        m2._m10 = fSbLWMatrix._m10;
        m2._m11 = fSbLWMatrix._m11;
        m2._m12 = fSbLWMatrix._m12;
        m2._m13 = fSbLWMatrix._m13;
        m2._m20 = fSbLWMatrix._m20;
        m2._m21 = fSbLWMatrix._m21;
        m2._m22 = fSbLWMatrix._m22;
        m2._m23 = fSbLWMatrix._m23;
        m2._m30 = 0;
        m2._m31 = 0;
        m2._m32 = 0;
        m2._m33 = 1;
        float4x4 m = mul(m2, m1);
        m1._m00 = fSbDiffMatrix._m00;
        m1._m01 = fSbDiffMatrix._m01;
        m1._m02 = fSbDiffMatrix._m02;
        m1._m03 = fSbDiffMatrix._m03;
        m1._m10 = fSbDiffMatrix._m10;
        m1._m11 = fSbDiffMatrix._m11;
        m1._m12 = fSbDiffMatrix._m12;
        m1._m13 = fSbDiffMatrix._m13;
        m1._m20 = fSbDiffMatrix._m20;
        m1._m21 = fSbDiffMatrix._m21;
        m1._m22 = fSbDiffMatrix._m22;
        m1._m23 = fSbDiffMatrix._m23;
        m1._m30 = 0;
        m1._m31 = 0;
        m1._m32 = 0;
        m1._m33 = 1;
        m = mul(m1, m);
        wmat._m00 = m._m00;
        wmat._m01 = m._m01;
        wmat._m02 = m._m02;
        wmat._m03 = m._m03;
        wmat._m10 = m._m10;
        wmat._m11 = m._m11;
        wmat._m12 = m._m12;
        wmat._m13 = m._m13;
        wmat._m20 = m._m20;
        wmat._m21 = m._m21;
        wmat._m22 = m._m22;
        wmat._m23 = m._m23;
        wpos = mul(wmat, float4(position.xyz, 1));
        wn = mul(wmat, float4(normal.xyz, 0));
    }
    Output.Color0 = float4(wpos, position.w);
    Output.Color1 = float4(wn, 0);
    return Output;
}

// object 2564
SB_PSMRTOUT2 SbPsSkinningPS_XBOX(SB_OUTPUT IN) : SV_TARGET
{
    SB_PSMRTOUT2 Output;
    float3 wpos = {0, 0, 0};
    float3 wn = {0, 0, 0};
    float4 position = tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0));
    float4 joint = tSoftBodySrcTex2.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0));
    float4 weight = tSoftBodySrcTex3.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0));
    float4 normal = tSoftBodySrcTex4.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0));
    float joints[8] = {unpackU8U8(joint.x), unpackU8U8(joint.y), unpackU8U8(joint.z), unpackU8U8(joint.w)};
    float weights[8] = {unpackU8U8(weight.x) / 255.0, unpackU8U8(weight.y) / 255.0, unpackU8U8(weight.z) / 255.0, unpackU8U8(weight.w) / 255.0};
    {
        SKINNING_INPUT in_skin = (SKINNING_INPUT)0;
        in_skin.weights = weights;
        in_skin.joints = joints;
        float3x4 wmat = FSkinning(in_skin);
        float4x4 m1;
        float4x4 m2;
        m1._m00 = wmat._m00;
        m1._m01 = wmat._m01;
        m1._m02 = wmat._m02;
        m1._m03 = wmat._m03;
        m1._m10 = wmat._m10;
        m1._m11 = wmat._m11;
        m1._m12 = wmat._m12;
        m1._m13 = wmat._m13;
        m1._m20 = wmat._m20;
        m1._m21 = wmat._m21;
        m1._m22 = wmat._m22;
        m1._m23 = wmat._m23;
        m1._m30 = 0;
        m1._m31 = 0;
        m1._m32 = 0;
        m1._m33 = 1;
        m2._m00 = fSbLWMatrix._m00;
        m2._m01 = fSbLWMatrix._m01;
        m2._m02 = fSbLWMatrix._m02;
        m2._m03 = fSbLWMatrix._m03;
        m2._m10 = fSbLWMatrix._m10;
        m2._m11 = fSbLWMatrix._m11;
        m2._m12 = fSbLWMatrix._m12;
        m2._m13 = fSbLWMatrix._m13;
        m2._m20 = fSbLWMatrix._m20;
        m2._m21 = fSbLWMatrix._m21;
        m2._m22 = fSbLWMatrix._m22;
        m2._m23 = fSbLWMatrix._m23;
        m2._m30 = 0;
        m2._m31 = 0;
        m2._m32 = 0;
        m2._m33 = 1;
        float4x4 m = mul(m2, m1);
        m1._m00 = fSbDiffMatrix._m00;
        m1._m01 = fSbDiffMatrix._m01;
        m1._m02 = fSbDiffMatrix._m02;
        m1._m03 = fSbDiffMatrix._m03;
        m1._m10 = fSbDiffMatrix._m10;
        m1._m11 = fSbDiffMatrix._m11;
        m1._m12 = fSbDiffMatrix._m12;
        m1._m13 = fSbDiffMatrix._m13;
        m1._m20 = fSbDiffMatrix._m20;
        m1._m21 = fSbDiffMatrix._m21;
        m1._m22 = fSbDiffMatrix._m22;
        m1._m23 = fSbDiffMatrix._m23;
        m1._m30 = 0;
        m1._m31 = 0;
        m1._m32 = 0;
        m1._m33 = 1;
        m = mul(m1, m);
        wmat._m00 = m._m00;
        wmat._m01 = m._m01;
        wmat._m02 = m._m02;
        wmat._m03 = m._m03;
        wmat._m10 = m._m10;
        wmat._m11 = m._m11;
        wmat._m12 = m._m12;
        wmat._m13 = m._m13;
        wmat._m20 = m._m20;
        wmat._m21 = m._m21;
        wmat._m22 = m._m22;
        wmat._m23 = m._m23;
        wpos = mul(wmat, float4(position.xyz, 1));
        wn = mul(wmat, float4(normal.xyz, 0));
    }
    Output.Color0 = float4(wpos.xy, 0.0, 1.0);
    Output.Color1 = float4(wpos.z, position.w, 0.0, 1.0);
    Output.Color2 = float4(wn.xy, 0.0, 1.0);
    Output.Color3 = float4(wn.z, 0.0, 0.0, 1.0);
    return Output;
}

// object 2565
float4 SbPsSkinningAddPosPS(SB_OUTPUT IN) : SV_TARGET
{
    float4 x = tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0));
    float3 xPrev = tSoftBodySrcTex2.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xyz;
    float3 skin = tSoftBodySrcTex3.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xyz;
    if (abs(x.w) < 0.0001)
    {
        x.xyz = skin;
    }
    else
    {
        float3 diff = x.xyz - xPrev;
        if (length(diff) > fSbScaleHint * 0.07)
        {
            diff = normalize(diff) * fSbScaleHint * 0.07;
        }
        x.xyz += diff * fSbExtrapolation * fSbDamp;
    }
    return x;
}

// object 2566
SB_PSMRTOUT SbPsSkinningAddPosPS_XBOX(SB_OUTPUT IN) : SV_TARGET
{
    SB_PSMRTOUT Output;
    float4 x = float4(tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xy, tSoftBodySrcTex4.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xy);
    float3 xPrev = float3(tSoftBodySrcTex2.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xy, tSoftBodySrcTex5.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).x);
    float3 skin = float3(tSoftBodySrcTex3.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xy, tSoftBodySrcTex6.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).x);
    if (abs(x.w) < 0.0001)
    {
        x.xyz = skin;
    }
    else
    {
        float3 diff = x.xyz - xPrev;
        if (length(diff) > fSbScaleHint * 0.07)
        {
            diff = normalize(diff) * fSbScaleHint * 0.07;
        }
        x.xyz += diff * fSbExtrapolation * fSbDamp;
    }
    Output.Color0 = float4(x.xy, 0.0, 1.0);
    Output.Color1 = float4(x.zw, 0.0, 1.0);
    return Output;
}

// object 2567
SB_PSMRTOUT SbIntegratePS(SB_OUTPUT IN) : SV_TARGET
{
    SB_PSMRTOUT Output;
    float3 xPrev = {0.0, 0.0, 0.0};
    float4 xCurr = {0.0, 0.0, 0.0, 0.0};
    float3 xNext = {0.0, 0.0, 0.0};
    xPrev = tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xyz;
    xCurr = tSoftBodySrcTex2.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xyzw;
    float3 a = float3(0, 0, 0);
    a += mul(fSbLWMatrix, float4(fSbGravity.xyz, 0));
    if (fSbGrassWind > 0.5)
    {
        float rnd = fSbRand(float4(xCurr.xz, xPrev.xz));
        int idx = fSbWindRefIdx;
        xNext = tSoftBodySrcTex2.SampleLevel(SSPoint, SbIdxToTexCoord(idx, float2(fSbRTW, fSbRTH)), 0, int2(0, 0)).xyz;
        xNext = mul(fSbLWMatrixInv, float4(xNext, 1));
        a += FLocalWind(xNext) * (rnd + 0.5);
    }
    float4 windNormal = {0.0, 0.0, 0.0, 0.0};
    windNormal = tSoftBodySrcTex3.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0));
    if (fSbDetailWind > 0.5)
    {
        float3 wnv0 = tSoftBodySrcTex2.SampleLevel(SSPoint, SbIdxToTexCoord(windNormal.x, float2(fSbRTW, fSbRTH)), 0, int2(0, 0)).xyz;
        float3 wnv1 = tSoftBodySrcTex2.SampleLevel(SSPoint, SbIdxToTexCoord(windNormal.y, float2(fSbRTW, fSbRTH)), 0, int2(0, 0)).xyz;
        float3 wnv2 = tSoftBodySrcTex2.SampleLevel(SSPoint, SbIdxToTexCoord(windNormal.z, float2(fSbRTW, fSbRTH)), 0, int2(0, 0)).xyz;
        float3 windn = normalize(cross(wnv0 - wnv1, wnv0 - wnv2));
        if (abs(fSbRayPower0) < 0.01 && abs(fSbRayPower1) < 0.01)
        {
            {
                a += dot(mul(fSbLWMatrix, float4(fSbWindHeading, 0)), windn) * fSbWindStrength * windn;
            }
            [unroll] for (uint i = 0; i < 8; ++i)
            {
                float3 windPos = mul(fSbLWMatrix, float4(fSbDirectGrassWind[i].xyz, 1));
                float windRadius = fSbDirectGrassWind[i].w * 2.0;
                float windStrength = fSbDirectGrassWindStrength[i];
                float3 windHeading = xCurr.xyz - windPos;
                if (length(windHeading) < windRadius)
                {
                    windHeading = normalize(windHeading);
                    a += dot(windHeading, windn) * windStrength * windn;
                }
            }
        }
        if (abs(fSbRayPower0) >= 0.01)
        {
            float3 position = mul(fSbLWMatrixInv, float4(xCurr.xyz, 1));
            float3 normal = mul(fSbLWMatrixInv, float4(windn, 0));
            float d = -dot(position, normal);
            float v = dot(fSbRayDirection0, normal);
            if (abs(v) > 1.0 - 6)
            {
                float h = -(dot(fSbRayStartPos0, normal) + d) / v;
                if (h > 0.0 && h <= fSbDistCoM0)
                {
                    float3 p = fSbRayStartPos0 + (h + fSbRayRadius0) * fSbRayDirection0;
                    float3 windPos = mul(fSbLWMatrix, float4(p, 1));
                    float3 windHeading = xCurr.xyz - windPos;
                    float dist = length(windHeading);
                    if (dist < fSbRayRadius0)
                    {
                        float radius = max(0.01, fSbRayRadius0);
                        float power = exp(-saturate(dist / radius) * 5.0 * saturate(fSbRayAttenuator0)) * fSbRayPower0;
                        windHeading = normalize(windHeading);
                        a += dot(windHeading, windn) * power * windHeading;
                    }
                }
            }
        }
        if (abs(fSbRayPower1) >= 0.01)
        {
            float3 position = mul(fSbLWMatrixInv, float4(xCurr.xyz, 1));
            float3 normal = mul(fSbLWMatrixInv, float4(windn, 0));
            float d = -dot(position, normal);
            float v = dot(fSbRayDirection1, normal);
            if (abs(v) > 1.0 - 6)
            {
                float h = -(dot(fSbRayStartPos1, normal) + d) / v;
                if (h > 0.0 && h <= fSbDistCoM1)
                {
                    float3 p = fSbRayStartPos1 + (h + fSbRayRadius1) * fSbRayDirection1;
                    float3 windPos = mul(fSbLWMatrix, float4(p, 1));
                    float3 windHeading = xCurr.xyz - windPos;
                    float dist = length(windHeading);
                    if (dist < fSbRayRadius1)
                    {
                        float radius = max(0.01, fSbRayRadius1);
                        float power = exp(-saturate(dist / radius) * 5.0 * saturate(fSbRayAttenuator1)) * fSbRayPower1;
                        windHeading = normalize(windHeading);
                        a += dot(windHeading, windn) * power * windHeading;
                    }
                }
            }
        }
    }
    if (isnan(a.x) == 1 || isnan(a.y) == 1 || isnan(a.z) == 1)
    {
        a = float3(0, 0, 0);
    }
    xNext = xCurr.xyz * (1.0 + fSbDamp) - xPrev * fSbDamp + a * fSbInverseMass * fSbT2;
    float sound_diff = length(xNext - xCurr.xyz);
    Output.Color0 = float4(xNext, xCurr.w);
    Output.Color1 = float4(sound_diff, windNormal.w, 0.0, 1.0);
    return Output;
}

// object 2568
SB_PSMRTOUT3 SbIntegratePS_XBOX(SB_OUTPUT IN) : SV_TARGET
{
    SB_PSMRTOUT3 Output;
    float3 xPrev = {0.0, 0.0, 0.0};
    float4 xCurr = {0.0, 0.0, 0.0, 0.0};
    float3 xNext = {0.0, 0.0, 0.0};
    xPrev = float3(tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xy, tSoftBodySrcTex4.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).x);
    xCurr = float4(tSoftBodySrcTex2.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xy, tSoftBodySrcTex5.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xy);
    float3 a = float3(0, 0, 0);
    a += mul(fSbLWMatrix, float4(fSbGravity.xyz, 0));
    if (fSbGrassWind > 0.5)
    {
        float rnd = fSbRand(float4(xCurr.xz, xPrev.xz));
        int idx = fSbWindRefIdx;
        xNext = float3(tSoftBodySrcTex2.SampleLevel(SSPoint, SbIdxToTexCoord(idx, float2(fSbRTW, fSbRTH)), 0, int2(0, 0)).xy, tSoftBodySrcTex5.SampleLevel(SSPoint, SbIdxToTexCoord(idx, float2(fSbRTW, fSbRTH)), 0, int2(0, 0)).x);
        xNext = mul(fSbLWMatrixInv, float4(xNext, 1));
        a += FLocalWind(xNext) * (rnd + 0.5);
    }
    float4 windNormal = {0.0, 0.0, 0.0, 0.0};
    windNormal = tSoftBodySrcTex3.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0));
    if (fSbDetailWind > 0.5)
    {
        float2 idxx = SbIdxToTexCoord(windNormal.x, float2(fSbRTW, fSbRTH));
        float2 idxy = SbIdxToTexCoord(windNormal.y, float2(fSbRTW, fSbRTH));
        float2 idxz = SbIdxToTexCoord(windNormal.z, float2(fSbRTW, fSbRTH));
        float3 wnv0 = float3(tSoftBodySrcTex2.SampleLevel(SSPoint, idxx, 0, int2(0, 0)).xy, tSoftBodySrcTex5.SampleLevel(SSPoint, idxx, 0, int2(0, 0)).x);
        float3 wnv1 = float3(tSoftBodySrcTex2.SampleLevel(SSPoint, idxy, 0, int2(0, 0)).xy, tSoftBodySrcTex5.SampleLevel(SSPoint, idxy, 0, int2(0, 0)).x);
        float3 wnv2 = float3(tSoftBodySrcTex2.SampleLevel(SSPoint, idxz, 0, int2(0, 0)).xy, tSoftBodySrcTex5.SampleLevel(SSPoint, idxz, 0, int2(0, 0)).x);
        float3 windn = normalize(cross(wnv0 - wnv1, wnv0 - wnv2));
        if (abs(fSbRayPower0) < 0.01 && abs(fSbRayPower1) < 0.01)
        {
            {
                a += dot(mul(fSbLWMatrix, float4(fSbWindHeading, 0)), windn) * fSbWindStrength * windn;
            }
            [unroll] for (uint i = 0; i < 8; ++i)
            {
                float3 windPos = mul(fSbLWMatrix, float4(fSbDirectGrassWind[i].xyz, 1));
                float windRadius = fSbDirectGrassWind[i].w * 2.0;
                float windStrength = fSbDirectGrassWindStrength[i];
                float3 windHeading = xCurr.xyz - windPos;
                if (length(windHeading) < windRadius)
                {
                    windHeading = normalize(windHeading);
                    a += dot(windHeading, windn) * windStrength * windn;
                }
            }
        }
        if (abs(fSbRayPower0) >= 0.01)
        {
            float3 position = mul(fSbLWMatrixInv, float4(xCurr.xyz, 1));
            float3 normal = mul(fSbLWMatrixInv, float4(windn, 0));
            float d = -dot(position, normal);
            float v = dot(fSbRayDirection0, normal);
            if (abs(v) > 1.0 - 6)
            {
                float h = -(dot(fSbRayStartPos0, normal) + d) / v;
                if (h > 0.0 && h <= fSbDistCoM0)
                {
                    float3 p = fSbRayStartPos0 + (h + fSbRayRadius0) * fSbRayDirection0;
                    float3 windPos = mul(fSbLWMatrix, float4(p, 1));
                    float3 windHeading = xCurr.xyz - windPos;
                    float dist = length(windHeading);
                    if (dist < fSbRayRadius0)
                    {
                        float radius = max(0.01, fSbRayRadius0);
                        float power = exp(-saturate(dist / radius) * 5.0 * saturate(fSbRayAttenuator0)) * fSbRayPower0;
                        windHeading = normalize(windHeading);
                        a += dot(windHeading, windn) * power * windHeading;
                    }
                }
            }
        }
        if (abs(fSbRayPower1) >= 0.01)
        {
            float3 position = mul(fSbLWMatrixInv, float4(xCurr.xyz, 1));
            float3 normal = mul(fSbLWMatrixInv, float4(windn, 0));
            float d = -dot(position, normal);
            float v = dot(fSbRayDirection1, normal);
            if (abs(v) > 1.0 - 6)
            {
                float h = -(dot(fSbRayStartPos1, normal) + d) / v;
                if (h > 0.0 && h <= fSbDistCoM1)
                {
                    float3 p = fSbRayStartPos1 + (h + fSbRayRadius1) * fSbRayDirection1;
                    float3 windPos = mul(fSbLWMatrix, float4(p, 1));
                    float3 windHeading = xCurr.xyz - windPos;
                    float dist = length(windHeading);
                    if (dist < fSbRayRadius1)
                    {
                        float radius = max(0.01, fSbRayRadius1);
                        float power = exp(-saturate(dist / radius) * 5.0 * saturate(fSbRayAttenuator1)) * fSbRayPower1;
                        windHeading = normalize(windHeading);
                        a += dot(windHeading, windn) * power * windHeading;
                    }
                }
            }
        }
    }
    if (isnan(a.x) == 1 || isnan(a.y) == 1 || isnan(a.z) == 1)
    {
        a = float3(0, 0, 0);
    }
    xNext = xCurr.xyz * (1.0 + fSbDamp) - xPrev * fSbDamp + a * fSbInverseMass * fSbT2;
    float sound_diff = length(xNext - xCurr.xyz);
    Output.Color0 = float4(xNext.xy, 0.0, 1.0);
    Output.Color1 = float4(xNext.z, xCurr.w, 0.0, 1.0);
    Output.Color2 = float4(sound_diff, windNormal.w, 0.0, 1.0);
    return Output;
}

// object 2569
float3 SbPlaneConstraint(float3 position, float3 normal, float dist)
{
    float distance = dot(position, normal) + dist;
    if (distance < 0)
    {
        return -distance * normal;
    }
    else
        return 0;
}

// object 2570
float3 SbSphereConstraint(float3 position, float3 center, float radius, float myr)
{
    float3 delta = position - center;
    float distance = length(delta);
    if (distance < radius + myr)
        return (radius - distance + myr) * delta / distance;
    else
        return 0;
}

// object 2571
float3 SbCapsuleConstraint(float3 position, float3 origin, float3 axis, float length, float radius, float myr)
{
    float3 delta = position - origin;
    float l = clamp(dot(delta, axis), 0, length);
    float3 center = origin + l * axis;
    return SbSphereConstraint(position, center, radius, myr);
}

// object 2572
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

// object 2573
float3 SbTriangleConstraint(float3 q, float3 p0, float3 p1, float3 p2, float h, float3 rndSeed)
{
    float3 delta = float3(0.0, 0.0, 0.0);
    float3 v01 = p1 - p0;
    float3 v20 = p2 - p0;
    float3 normal = normalize(cross(v01, v20));
    float d = -dot(normal, p0);
    float randomize = fSbRand2(rndSeed) * fSbAvoidZFight;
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

// object 2574
float4 SbIscCalcFt(float4 xArg, float4 localPos, float3 viewVecInv, float4 depthNormTex)
{
    float4 xCurr = xArg;
    float4 depthNorm = depthNormTex;
    depthNorm.xyz = SbNormalUnpackF16(depthNormTex.x);
    depthNorm.w = depthNormTex.y;
    localPos.z = saturate(localPos.z);
    depthNorm.w = saturate(depthNorm.w);
    float boxDepth = length(viewVecInv);
    viewVecInv = normalize(viewVecInv);
    if (localPos.z >= depthNorm.w)
    {
        float bias = 1.0;
        float diff = abs(localPos.z - depthNorm.w);
        bias = abs(dot(depthNorm.xyz, viewVecInv));
        float3 aveNorm = depthNorm.xyz;
        xCurr.xyz += aveNorm * (boxDepth * diff);
    }
    return xCurr;
}

// object 2575
float4 SbIscCalcBk(float4 xArg, float4 localPos, float3 viewVecInv, float4 depthNormTex)
{
    float4 xCurr = xArg;
    float4 depthNorm = float4(0, 0, 0, 0);
    depthNorm.xyz = -SbNormalUnpackF16(depthNormTex.z);
    depthNorm.w = depthNormTex.w;
    localPos.z = saturate(localPos.z);
    depthNorm.w = saturate(depthNorm.w);
    float boxDepth = length(viewVecInv);
    viewVecInv = -normalize(viewVecInv);
    if (localPos.z <= depthNorm.w)
    {
        float bias = 1.0;
        float diff = abs(localPos.z - depthNorm.w);
        bias = abs(dot(depthNorm.xyz, viewVecInv));
        float3 aveNorm = bias * depthNorm.xyz + (1.0 - bias) * viewVecInv;
        diff = clamp(diff, 0, boxDepth * 0.1);
        xCurr.xyz += aveNorm * (boxDepth * diff);
    }
    return xCurr;
}

// object 2576
float3 SbPrimCollision(float3 xArg, float3 xRndSeed)
{
    float3 xCurr = xArg;
    int i;
    float myr = fSbVtxColSize;
    for (i = 0; i < fSbSphereListSize && i < 8; ++i)
    {
        float4 sphere = float4(0, 0, 0, 0);
        sphere = tSoftBodyTexSphere.SampleLevel(SSPoint, fSbDsp * (i + 0.5), 0, 0);
        float3 center = sphere.xyz;
        float radius = sphere.w;
        xCurr.xyz += SbSphereConstraint(xCurr.xyz, center, radius, myr);
    }
    for (i = 0; i < fSbBoxListSize && i < 8; ++i)
    {
        float3 normals[3];
        float dist[3];
        float extent[3];
        float4 plane0 = float4(0, 0, 0, 0);
        float4 plane1 = float4(0, 0, 0, 0);
        float4 plane2 = float4(0, 0, 0, 0);
        plane0 = tSoftBodyTexBox.SampleLevel(SSPoint, fSbDbo * (3 * i + 0.5), 0, 0);
        plane1 = tSoftBodyTexBox.SampleLevel(SSPoint, fSbDbo * (3 * i + 0.5), 0, 1);
        plane2 = tSoftBodyTexBox.SampleLevel(SSPoint, fSbDbo * (3 * i + 0.5), 0, 2);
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
    for (i = 0; i < fSbCapsuleListSize && i < 8; ++i)
    {
        float4 capsule0 = float4(0, 0, 0, 0);
        float4 capsule1 = float4(0, 0, 0, 0);
        capsule0 = tSoftBodyTexCapsule.SampleLevel(SSPoint, fSbDca * (2 * i + 0.5), 0, 0);
        capsule1 = tSoftBodyTexCapsule.SampleLevel(SSPoint, fSbDca * (2 * i + 0.5), 0, 1);
        xCurr.xyz += SbCapsuleConstraint(xCurr.xyz, capsule0.xyz, capsule1.xyz, capsule0.w, capsule1.w, myr);
    }
    if (fSbTerrainListSize == 1)
    {
        float TEX_DEPTH_NORM_SIZE = 32;
        float4x4 viewProj = fSbViewProj2;
        float3 viewVecInv = fSbViewVecInv2;
        float4 localPos = mul(float4(xCurr.xyz, 1), viewProj);
        float2 texCoord = SbPositionToTexCoord(localPos.xy, float2(TEX_DEPTH_NORM_SIZE, TEX_DEPTH_NORM_SIZE));
        texCoord = clamp(texCoord, 0.0 + 0.25 / TEX_DEPTH_NORM_SIZE, 1.0 - 0.25 / TEX_DEPTH_NORM_SIZE);
        float4 depthNormTex = tSoftBodyTexTerrain.SampleLevel(SSLinear, texCoord, 0, int2(0, 0));
        if (localPos.z >= depthNormTex.y)
        {
            float diff = abs(localPos.z - depthNormTex.y);
            float boxDepth = length(viewVecInv);
            xCurr.y += boxDepth * diff;
        }
    }
    float triDeltaSq = 9999999.0;
    float3 triDelta = {0.0, 0.0, 0.0};
    for (i = 0; i < fSbTriangleListSize && i < 16; ++i)
    {
        float3 p0 = float3(0, 0, 0);
        float3 p1 = float3(0, 0, 0);
        float3 p2 = float3(0, 0, 0);
        p0 = tSoftBodyTexTriangle.SampleLevel(SSPoint, fSbDtr * (3 * i + 0.5), 0, 0).xyz;
        p1 = tSoftBodyTexTriangle.SampleLevel(SSPoint, fSbDtr * (3 * i + 0.5), 0, 1).xyz;
        p2 = tSoftBodyTexTriangle.SampleLevel(SSPoint, fSbDtr * (3 * i + 0.5), 0, 2).xyz;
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

// object 2577
float4 SbSolveConstPS(SB_OUTPUT IN) : SV_TARGET
{
    float4 xCurr = {0.0, 0.0, 0.0, 0.0};
    float4 xSkin = {0.0, 0.0, 0.0, 0.0};
    float4 xColN = {0.0, 0.0, 0.0, 0.0};
    xCurr = tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xyzw;
    xSkin = tSoftBodySrcTex2.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xyzw;
    xColN = tSoftBodySrcTex3.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xyzw;
    float weight = 1.0;
    if (xCurr.w < 0)
        weight = (abs(xCurr.w) - 0.17) * fSbWeightScale + fSbWeightOffset;
    else
        weight = abs(xCurr.w) * fSbWeightScale + fSbWeightOffset;
    weight = clamp(weight, 0, 1);
    xCurr.xyz = xCurr.xyz * weight + xSkin.xyz * (1.0 - weight);
    if (weight < 1e-5)
    {
        return xCurr;
    }
    xCurr.xyz = SbPrimCollision(xCurr.xyz, xSkin.xyz);
    if (fSbNcol > 0.5)
    {
        float3 normal = normalize(xColN.xyz);
        float distance = dot(xCurr.xyz, normal) - dot(normal, xSkin.xyz);
        distance -= xColN.w;
        distance -= fSbNCGlobalWeight;
        if (distance < 0)
            xCurr.xyz -= normal * distance;
    }
    return xCurr;
}

// object 2578
SB_PSMRTOUT SbSolveConstPS_XBOX(SB_OUTPUT IN) : SV_TARGET
{
    SB_PSMRTOUT Output;
    float4 xCurr = {0.0, 0.0, 0.0, 0.0};
    float4 xSkin = {0.0, 0.0, 0.0, 0.0};
    float4 xColN = {0.0, 0.0, 0.0, 0.0};
    xCurr = float4(tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xy, tSoftBodySrcTex4.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xy);
    xSkin = float4(tSoftBodySrcTex2.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xy, tSoftBodySrcTex5.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xy);
    xColN = float4(tSoftBodySrcTex3.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xy, tSoftBodySrcTex6.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xy);
    float weight = 1.0;
    if (xCurr.w < 0)
        weight = (abs(xCurr.w) - 0.17) * fSbWeightScale + fSbWeightOffset;
    else
        weight = abs(xCurr.w) * fSbWeightScale + fSbWeightOffset;
    weight = clamp(weight, 0, 1);
    xCurr.xyz = xCurr.xyz * weight + xSkin.xyz * (1.0 - weight);
    if (weight < 1e-5)
    {
        Output.Color0 = float4(xCurr.xy, 0.0, 1.0);
        Output.Color1 = float4(xCurr.zw, 0.0, 1.0);
        return Output;
    }
    xCurr.xyz = SbPrimCollision(xCurr.xyz, xSkin.xyz);
    if (fSbNcol > 0.5)
    {
        float3 normal = normalize(xColN.xyz);
        float distance = dot(xCurr.xyz, normal) - dot(normal, xSkin.xyz) - xColN.w - fSbNCGlobalWeight;
        if (distance < 0)
            xCurr.xyz -= normal * distance;
    }
    Output.Color0 = float4(xCurr.xy, 0.0, 1.0);
    Output.Color1 = float4(xCurr.zw, 0.0, 1.0);
    return Output;
}

// object 2579
float4 SbSolveEdgeConst2PS(SB_OUTPUT IN) : SV_TARGET
{
    float4 xCurr = {0.0, 0.0, 0.0, 0.0};
    float4 xNeighbor = {0.0, 0.0, 0.0, 0.0};
    float4 neighborConst = {0.0, 0.0, 0.0, 0.0};
    float3 xSkin = {0.0, 0.0, 0.0};
    float3 xSkinNe = {0.0, 0.0, 0.0};
    neighborConst = tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0));
    xCurr = tSoftBodySrcTex2.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0));
    xSkin = tSoftBodySrcTex4.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xyz;
    if (neighborConst.x >= 0)
    {
        float2 texcoord = SbIdxToTexCoord(neighborConst.x, float2(fSbRTW, fSbRTH));
        xNeighbor = tSoftBodySrcTex2.SampleLevel(SSPoint, texcoord, 0, int2(0, 0));
        xSkinNe = tSoftBodySrcTex4.SampleLevel(SSPoint, texcoord, 0, int2(0, 0)).xyz;
        float3 delta = xCurr.xyz - xNeighbor.xyz;
        float deltaSq = dot(delta, delta);
        float3 restdelta = xSkin - xSkinNe;
        float restlengthSq = dot(restdelta, restdelta);
        float w = abs(xCurr.w) + neighborConst.z * 10.0;
        float nw = abs(xNeighbor.w) + neighborConst.w * 10.0;
        delta *= w * (deltaSq - restlengthSq) / (w * (deltaSq + restlengthSq) + nw * (deltaSq + restlengthSq));
        xCurr.xyz += -delta * fSbAlpha;
        if (deltaSq > 20.0 * restlengthSq)
            xCurr.w = -abs(xCurr.w);
        else
            xCurr.w = abs(xCurr.w);
    }
    return xCurr;
}

// object 2580
SB_PSMRTOUT SbSolveEdgeConst2PS_XBOX(SB_OUTPUT IN) : SV_TARGET
{
    SB_PSMRTOUT Output;
    float4 xCurr = {0.0, 0.0, 0.0, 0.0};
    float4 xNeighbor = {0.0, 0.0, 0.0, 0.0};
    float4 neighborConst = {0.0, 0.0, 0.0, 0.0};
    float3 xSkin = {0.0, 0.0, 0.0};
    float3 xSkinNe = {0.0, 0.0, 0.0};
    neighborConst = tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0));
    xCurr = float4(tSoftBodySrcTex2.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xy, tSoftBodySrcTex3.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xy);
    xSkin = float3(tSoftBodySrcTex4.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xy, tSoftBodySrcTex5.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).x);
    if (neighborConst.x >= 0)
    {
        float2 texcoord = SbIdxToTexCoord(neighborConst.x, float2(fSbRTW, fSbRTH));
        xNeighbor = float4(tSoftBodySrcTex2.SampleLevel(SSPoint, texcoord, 0, int2(0, 0)).xy, tSoftBodySrcTex3.SampleLevel(SSPoint, texcoord, 0, int2(0, 0)).xy);
        xSkinNe = float3(tSoftBodySrcTex4.SampleLevel(SSPoint, texcoord, 0, int2(0, 0)).xy, tSoftBodySrcTex5.SampleLevel(SSPoint, texcoord, 0, int2(0, 0)).x);
        float3 delta = xCurr.xyz - xNeighbor.xyz;
        float deltaSq = dot(delta, delta);
        float3 restdelta = xSkin - xSkinNe;
        float restlengthSq = dot(restdelta, restdelta);
        float w = abs(xCurr.w) + neighborConst.z * 10.0;
        float nw = abs(xNeighbor.w) + neighborConst.w * 10.0;
        delta *= w * (deltaSq - restlengthSq) / (w * (deltaSq + restlengthSq) + nw * (deltaSq + restlengthSq));
        xCurr.xyz += -delta * fSbAlpha;
        if (deltaSq > 20.0 * restlengthSq)
            xCurr.w = -abs(xCurr.w);
        else
            xCurr.w = abs(xCurr.w);
    }
    Output.Color0 = float4(xCurr.xy, 0.0, 1.0);
    Output.Color1 = float4(xCurr.zw, 0.0, 1.0);
    return Output;
}

// object 2581
float4 SbIscConstraint(float4 xArg, float iscBit)
{
    float4 xCurr = xArg;
    float4 depthNormTex = float4(0, 0, 0, 0);
    float TEX_DEPTH_NORM_SIZE = 32;
    float bitCheck = iscBit;
    bitCheck = iscBit - 8;
    if (bitCheck >= 0)
    {
        iscBit = bitCheck;
        float4x4 viewProj = fSbViewProj2;
        float3 viewVecInv = fSbViewVecInv2;
        float4 localPos = mul(float4(xCurr.xyz, 1), viewProj);
        float2 texCoord = SbPositionToTexCoord(localPos.xy, float2(TEX_DEPTH_NORM_SIZE, TEX_DEPTH_NORM_SIZE));
        texCoord = clamp(texCoord, 0.0 + 0.25 / TEX_DEPTH_NORM_SIZE, 1.0 - 0.25 / TEX_DEPTH_NORM_SIZE);
        depthNormTex = tSoftBodyTexDepthNorm2.SampleLevel(SSPoint, texCoord, 0, int2(0, 0));
        xCurr = SbIscCalcBk(xCurr, localPos, viewVecInv, depthNormTex);
    }
    bitCheck = iscBit - 4;
    if (bitCheck >= 0)
    {
        iscBit = bitCheck;
        float4x4 viewProj = fSbViewProj2;
        float3 viewVecInv = fSbViewVecInv2;
        float4 localPos = mul(float4(xCurr.xyz, 1), viewProj);
        float2 texCoord = SbPositionToTexCoord(localPos.xy, float2(TEX_DEPTH_NORM_SIZE, TEX_DEPTH_NORM_SIZE));
        texCoord = clamp(texCoord, 0.0 + 0.25 / TEX_DEPTH_NORM_SIZE, 1.0 - 0.25 / TEX_DEPTH_NORM_SIZE);
        depthNormTex = tSoftBodyTexDepthNorm2.SampleLevel(SSPoint, texCoord, 0, int2(0, 0));
        xCurr = SbIscCalcFt(xCurr, localPos, viewVecInv, depthNormTex);
    }
    bitCheck = iscBit - 2;
    if (bitCheck >= 0)
    {
        iscBit = bitCheck;
        float4x4 viewProj = fSbViewProj1;
        float3 viewVecInv = fSbViewVecInv1;
        float4 localPos = mul(float4(xCurr.xyz, 1), viewProj);
        float2 texCoord = SbPositionToTexCoord(localPos.xy, float2(TEX_DEPTH_NORM_SIZE, TEX_DEPTH_NORM_SIZE));
        texCoord = clamp(texCoord, 0.0 + 0.25 / TEX_DEPTH_NORM_SIZE, 1.0 - 0.25 / TEX_DEPTH_NORM_SIZE);
        depthNormTex = tSoftBodyTexDepthNorm1.SampleLevel(SSPoint, texCoord, 0, int2(0, 0));
        xCurr = SbIscCalcBk(xCurr, localPos, viewVecInv, depthNormTex);
    }
    bitCheck = iscBit - 1;
    if (bitCheck >= 0)
    {
        iscBit = bitCheck;
        float4x4 viewProj = fSbViewProj1;
        float3 viewVecInv = fSbViewVecInv1;
        float4 localPos = mul(float4(xCurr.xyz, 1), viewProj);
        float2 texCoord = SbPositionToTexCoord(localPos.xy, float2(TEX_DEPTH_NORM_SIZE, TEX_DEPTH_NORM_SIZE));
        texCoord = clamp(texCoord, 0.0 + 0.25 / TEX_DEPTH_NORM_SIZE, 1.0 - 0.25 / TEX_DEPTH_NORM_SIZE);
        depthNormTex = tSoftBodyTexDepthNorm1.SampleLevel(SSPoint, texCoord, 0, int2(0, 0));
        xCurr = SbIscCalcFt(xCurr, localPos, viewVecInv, depthNormTex);
    }
    return xCurr;
}

// object 2582
float4 SbSolveConstIscPS(SB_OUTPUT IN) : SV_TARGET
{
    float4 xCurr = {0.0, 0.0, 0.0, 0.0};
    float iscBit = 0;
    xCurr = tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0));
    iscBit = tSoftBodySrcTex2.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).w;
    xCurr = SbIscConstraint(xCurr, iscBit);
    return xCurr;
}

// object 2583
SB_PSMRTOUT SbSolveConstIscPS_XBOX(SB_OUTPUT IN) : SV_TARGET
{
    SB_PSMRTOUT Output;
    float4 xCurr = {0.0, 0.0, 0.0, 0.0};
    float iscBit = 0;
    xCurr = float4(tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xy, tSoftBodySrcTex3.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).xy);
    iscBit = tSoftBodySrcTex4.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0)).y;
    xCurr = SbIscConstraint(xCurr, iscBit);
    Output.Color0 = float4(xCurr.xy, 0.0, 1.0);
    Output.Color1 = float4(xCurr.zw, 0.0, 1.0);
    return Output;
}

// object 2584
SB_IC_OUTPUT SbCreateDepthNormVS(MATERIAL_INPUT I, SWING_INPUT SWI, MORPH_INPUT MI, SOFTBODY_INPUT SI)
{
    SB_IC_OUTPUT O = (SB_IC_OUTPUT)0;
    float3 wpos = {0, 0, 0};
    float3 wn = {0, 0, 0};
    SKINNING_INPUT in_skin = (SKINNING_INPUT)0;
    in_skin.weights = I.weights;
    in_skin.joints = I.joints;
    float3x4 wmat = FSkinning(in_skin);
    wpos = mul(wmat, float4(I.position, 1));
    wn = mul(wmat, float4(I.normal, 0));
    float3 zn = normalize(fSbViewVecInv1);
    wn = faceforward(-wn, zn, wn);
    O.position = mul(float4(wpos, 1), fSbViewProj1);
    O.normal = wn;
    O.depth = O.position.z;
    return O;
}

// object 2585
float4 SbCreateDepthNormFrontPS(SB_IC_OUTPUT IN) : SV_TARGET
{
    float3 wn = {0, 0, 0};
    wn = normalize(IN.normal);
    float pack = SbNormalPackF16(wn);
    float d = IN.depth - 0.01;
    return float4(pack, d, 0, 0);
}

// object 2586
float4 SbCreateDepthNormBackPS(SB_IC_OUTPUT IN) : SV_TARGET
{
    float3 wn = {0, 0, 0};
    wn = normalize(IN.normal);
    float pack = SbNormalPackF16(wn);
    float d = IN.depth + 0.01;
    return float4(0, 0, pack, d);
}

// object 2587
float4 SbFilterDepthNormPS(SB_OUTPUT IN) : SV_TARGET
{
    float4 depthNorm = tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 0));
    if (!(depthNorm.w < 1))
        return depthNorm;
    float depth = 36.0 / 256.0 * depthNorm.w;
    depth += 1.0 / 256.0 * tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(-2, -2)).w;
    depth += 1.0 / 256.0 * tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(2, -2)).w;
    depth += 1.0 / 256.0 * tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(-2, 2)).w;
    depth += 1.0 / 256.0 * tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(2, 2)).w;
    depth += 16.0 / 256.0 * tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(-1, -1)).w;
    depth += 16.0 / 256.0 * tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(1, -1)).w;
    depth += 16.0 / 256.0 * tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(-1, 1)).w;
    depth += 16.0 / 256.0 * tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(1, 1)).w;
    depth += 6.0 / 256.0 * tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(-2, 0)).w;
    depth += 24.0 / 256.0 * tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(-1, 0)).w;
    depth += 24.0 / 256.0 * tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(1, 0)).w;
    depth += 6.0 / 256.0 * tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(2, 0)).w;
    depth += 6.0 / 256.0 * tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, -2)).w;
    depth += 24.0 / 256.0 * tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, -1)).w;
    depth += 24.0 / 256.0 * tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 1)).w;
    depth += 6.0 / 256.0 * tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(0, 2)).w;
    depth += 4.0 / 256.0 * tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(-2, 1)).w;
    depth += 4.0 / 256.0 * tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(2, 1)).w;
    depth += 4.0 / 256.0 * tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(-2, -1)).w;
    depth += 4.0 / 256.0 * tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(2, -1)).w;
    depth += 4.0 / 256.0 * tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(1, -2)).w;
    depth += 4.0 / 256.0 * tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(1, 2)).w;
    depth += 4.0 / 256.0 * tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(-1, -2)).w;
    depth += 4.0 / 256.0 * tSoftBodySrcTex1.SampleLevel(SSPoint, IN.texCoord, 0, int2(-1, 2)).w;
    return float4(depthNorm.xyz, depth);
}

// object 2588
float2 FTattooUV(MATERIAL_INPUT I)
{
    return I.uv_primary;
}

// object 2589
float2 FTattooUVNormalMap(MATERIAL_INPUT I)
{
    return I.uv_secondary;
}

// object 2590
TATTOO_OUTPUT VS_Tattoo(MATERIAL_INPUT I)
{
    TATTOO_OUTPUT O = (TATTOO_OUTPUT)0;
    float3 wpos = mul(fWorld, float4(I.position, 1));
    float2 uv = FTattooUV(I);
    O.position = float4(uv.x * 2.0 - 1.0, (1.0 - uv.y) * 2.0 - 1.0, 0, 1);
    O.wnormal = I.normal;
    O.pcoord = mul(float4(wpos, 1), fViewProj);
    return O;
}

// object 2591
float4 FTattooOutput(float4 col)
{
    return col * fTattooBlendFactor;
}

// object 2592
float4 FTattooOutputHeight(float4 col)
{
    float h = col.x - 32.0 / 63.0;
    if (abs(h) < 1.0 / 63.0)
    {
        h = 0;
    }
    h *= 2.0 * fTattooBlendFactor.x;
    return float4(max(0, h), max(0, -h), 0, 1);
}

// object 2593
float4 PS_Tattoo(float4 position : SV_POSITION, float3 wnormal : WorldNormal, float4 pcoord : ProjectionCoord = float4(0.0, 0.0, 0.0, 1.0)) : SV_TARGET
{
    clip(dot(normalize(wnormal), -fCameraDir).xxxx);
    float3 tpos = pcoord.xyz / pcoord.w;
    clip(tpos.xyzz);
    clip(1.0 - tpos.xyzz);
    return FTattooOutput(tBaseMap.Sample(SSLinear, tpos.xy));
}

// object 2594
float getTattooHeight(float2 uv, int2 off)
{
    float2 h = tBaseMap.Sample(SSPoint, uv, off).xy;
    return h.x - h.y;
}

// object 2595
float4 FTattooHeightToNormal(float2 uv)
{
    float ch = getTattooHeight(uv, int2(0, 0));
    float4 h;
    h.x = getTattooHeight(uv, int2(+1, 0));
    h.y = getTattooHeight(uv, int2(0, +1));
    h.z = getTattooHeight(uv, int2(-1, 0));
    h.w = getTattooHeight(uv, int2(0, -1));
    float4 delta_h = (h - ch.xxxx) * fTattooHeightScale;
    float4 abs_h = abs(delta_h);
    float2 adj_h = abs_h.xy < abs_h.zw ? delta_h.xy : -delta_h.zw;
    float3 vec_x = float3(1.0, 0, adj_h.x);
    float3 vec_y = float3(0, 1.0, adj_h.y);
    float3 normal = cross(vec_x, vec_y);
    return float4(normal, 1);
}

// object 2596
TATTOO_BLEND2D_OUTPUT VS_TattooNormalBlend2D(float2 position : Position, float2 texcoord : Texcoord, float3 view : Direction)
{
    TATTOO_BLEND2D_OUTPUT O;
    O.svposition = float4(position, 0, 1);
    O.texcoord = texcoord;
    O.view = view;
    return O;
}

// object 2597
float4 PS_TattooNormalBlend2D(float4 svposition : SV_Position, float2 texcoord : Texcoord) : SV_Target
{
    float2 tv = tNormalMap.SampleLevel(SSLinearMipPoint, texcoord, fMipLevel).xy + tDetailNormalMap.SampleLevel(SSLinearMipPoint, texcoord, fMipLevel).xy * fTattooHeightScale;
    float3 tN = float3(tv.xy, sqrt(1.0 - saturate(tv.x * tv.x + tv.y * tv.y)));
    tN = normalize(tN);
    return float4(tN.xyz, 1);
}

// object 2598
float4 FBuilderSample(float2 uv)
{
    return float4(1.0, 1.0, 1.0, 1.0);
}

// object 2599
float4 FBuilderSampleBaseMap(float2 uv)
{
    return tBuilderBaseMap.Sample(SSWrapPoint, uv);
}

// object 2600
BUILDER_PS_INPUT VS_Builder(BUILDER_VS_INPUT I)
{
    BUILDER_PS_INPUT O = (BUILDER_PS_INPUT)0;
    O.position = float4(I.position, 1.0);
    O.color = I.color;
    O.texcoord = I.texcoord;
    return O;
}

// object 2601
float4 PS_Builder(BUILDER_PS_INPUT I) : SV_TARGET
{
    float4 tex = FBuilderSample(I.texcoord);
    return I.color * tex;
}

// object 2602
float getOpticalDepth(float2 p, float2 step, float average, int cnt)
{
    float od = 0;
    float2 cp = p + step;
    float fh = max(0, length(cp) - fEarthRadius);
    float od_prev = exp(-fh / average);
    for (int i = 0; i < cnt; ++i)
    {
        cp += step;
        float h = max(0, length(cp) - fEarthRadius);
        float od_cur = exp(-h / average);
        od += (od_prev + od_cur) * 0.5;
        od_prev = od_cur;
    }
    return od;
}

// object 2603
float2 getCrossPoint(float2 begin, float2 dir, float r)
{
    float a = 1;
    float b = 2.0 * dot(begin, dir);
    float c = dot(begin, begin) - r * r;
    float d = b * b - 4.0 * a * c;
    float srd = sqrt(d);
    float2 t;
    t.x = (-b - srd) / (2.0 * a);
    t.y = (-b + srd) / (2.0 * a);
    t = d < 0 ? -1 : t;
    return t;
}

// object 2604
float4 FRayleighDepthMap(float2 texcoord)
{
    float h = texcoord.x * fAtmosphereHeight;
    float2 begin = float2(0, fEarthRadius + h);
    float cos_t = texcoord.y * 2.0 - 1.0;
    float2 dir = float2(sqrt(1.0 - cos_t * cos_t), cos_t);
    float t = getCrossPoint(begin, dir, fEarthRadius + fAtmosphereHeight).y;
    float ds = t / (float)FSampleCount();
    float2 step = dir * ds;
    float depth = getOpticalDepth(begin, step, fAtmosphereAverageDensityHeight, FSampleCount()) * ds;
    return float4(depth.xxx, 1);
}

// object 2605
float4 FMieDepthMap(float2 texcoord)
{
    float h = texcoord.x * fAerosolHeight;
    float2 begin = float2(0, fEarthRadius + h);
    float cos_t = texcoord.y * 2.0 - 1.0;
    float2 dir = float2(sqrt(1.0 - cos_t * cos_t), cos_t);
    float t = getCrossPoint(begin, dir, fEarthRadius + fAerosolHeight).y;
    float ds = t / (float)FSampleCount();
    float2 step = dir * ds;
    float depth = getOpticalDepth(begin, step, fAerosolAverageDensityHeight, FSampleCount()) * ds;
    return float4(depth.xxx, 1);
}

// object 2606
float getAtmosphereDepth(float h, float dot_dir)
{
    float atm_h = h / fAtmosphereHeight;
    float2 atm_uv = float2(atm_h, dot_dir * 0.5 + 0.5);
    float h0 = tRayleighDepthMap.SampleLevel(SSPoint, atm_uv, 0).x;
    float h1 = tRayleighDepthMap.SampleLevel(SSPoint, atm_uv, 0, int2(1, 0)).x;
    float h2 = tRayleighDepthMap.SampleLevel(SSPoint, atm_uv, 0, int2(0, 1)).x;
    float h3 = tRayleighDepthMap.SampleLevel(SSPoint, atm_uv, 0, int2(1, 1)).x;
    float2 st = frac(atm_uv * fOpticalDepthMapSize);
    float fh = lerp(lerp(h0, h1, st.x), lerp(h2, h3, st.x), st.y);
    return fh;
}

// object 2607
float getAerosolDepth(float h, float dot_dir)
{
    float ars_h = h / fAerosolHeight;
    float2 ars_uv = float2(ars_h, dot_dir * 0.5 + 0.5);
    float h0 = tMieDepthMap.SampleLevel(SSPoint, ars_uv, 0).x;
    float h1 = tMieDepthMap.SampleLevel(SSPoint, ars_uv, 0, int2(1, 0)).x;
    float h2 = tMieDepthMap.SampleLevel(SSPoint, ars_uv, 0, int2(0, 1)).x;
    float h3 = tMieDepthMap.SampleLevel(SSPoint, ars_uv, 0, int2(1, 1)).x;
    float2 st = frac(ars_uv * fOpticalDepthMapSize);
    float fh = lerp(lerp(h0, h1, st.x), lerp(h2, h3, st.x), st.y);
    return fh;
}

// object 2608
float4 getRayleighScatter(float2 uv)
{
    float4 sc0 = tRayleighScatterMap.SampleLevel(SSPoint, uv, 0);
    float4 sc1 = tRayleighScatterMap.SampleLevel(SSPoint, uv, 0, int2(1, 0));
    float4 sc2 = tRayleighScatterMap.SampleLevel(SSPoint, uv, 0, int2(0, 1));
    float4 sc3 = tRayleighScatterMap.SampleLevel(SSPoint, uv, 0, int2(1, 1));
    float2 st = frac(uv * fScatterMapSize);
    float4 sc = lerp(lerp(sc0, sc1, st.x), lerp(sc2, sc3, st.x), st.y);
    return sc;
}

// object 2609
float4 getMieScatter(float2 uv)
{
    float4 sc0 = tMieScatterMap.SampleLevel(SSPoint, uv, 0);
    float4 sc1 = tMieScatterMap.SampleLevel(SSPoint, uv, 0, int2(1, 0));
    float4 sc2 = tMieScatterMap.SampleLevel(SSPoint, uv, 0, int2(0, 1));
    float4 sc3 = tMieScatterMap.SampleLevel(SSPoint, uv, 0, int2(1, 1));
    float2 st = frac(uv * fScatterMapSize);
    float4 sc = lerp(lerp(sc0, sc1, st.x), lerp(sc2, sc3, st.x), st.y);
    return sc;
}

// object 2610
float4 getCloudScatter(float2 uv)
{
    float4 sc0 = tCloudScatterMap.SampleLevel(SSPoint, uv, 0);
    float4 sc1 = tCloudScatterMap.SampleLevel(SSPoint, uv, 0, int2(1, 0));
    float4 sc2 = tCloudScatterMap.SampleLevel(SSPoint, uv, 0, int2(0, 1));
    float4 sc3 = tCloudScatterMap.SampleLevel(SSPoint, uv, 0, int2(1, 1));
    float2 st = frac(uv * fScatterMapSize);
    float4 sc = lerp(lerp(sc0, sc1, st.x), lerp(sc2, sc3, st.x), st.y);
    return sc;
}

// object 2611
float4 getOpticalDepthMap(float h, float n_sun, float n_dir)
{
    float4 depth;
    depth.x = getAtmosphereDepth(h, n_sun);
    depth.y = getAerosolDepth(h, n_sun);
    depth.z = getAtmosphereDepth(h, n_dir);
    depth.w = getAerosolDepth(h, n_dir);
    return depth;
}

// object 2612
float4 updateDepth(inout float4 depth_prev, float h, float n_sun, float n_dir)
{
    float4 depth_cur = getOpticalDepthMap(h, n_sun, n_dir);
    float4 depth = (depth_cur + depth_prev) * 0.5;
    depth_prev = depth_cur;
    return depth;
}

// object 2613
float2 updateDensity(inout float2 density_prev, float2 rh)
{
    float2 density_cur = exp(rh);
    float2 density = (density_cur + density_prev) * 0.5;
    density_prev = density_cur;
    return density;
}

// object 2614
float3 getCloudDepth2(float h, float2 dir2)
{
    float2 cp = float2(0, fEarthRadius + h);
    float2 t_hi = getCrossPoint(cp, dir2, fEarthRadius + fCloudHeightMax);
    float2 t_lo = getCrossPoint(cp, dir2, fEarthRadius + fCloudHeightMin);
    float2 t;
    float t_lh = t_lo.x < 0 ? t_hi.y : t_lo.x;
    t = t_hi.x < 0 ? 0 : float2(t_hi.x, t_lh);
    t = h > fCloudHeightMax ? t : float2(0, t_lh);
    t = h < fCloudHeightMin ? float2(t_lo.y, t_hi.y) : t;
    float l = max(0, t.y - t.x);
    return float3(l, t);
}

// object 2615
float3 getCloudDepth(float h, float cos_t)
{
    return getCloudDepth2(h, float2(sqrt(1.0 - cos_t * cos_t), cos_t));
}

// object 2616
float2 updateCloudDepth(inout float2 cloud_depth_prev, float h, float n_sun, float n_dir)
{
    float2 cloud_depth_cur = float2(getCloudDepth(h, n_sun).x, getCloudDepth(h, n_dir).x);
    float2 cloud_depth = (cloud_depth_prev + cloud_depth_cur) * 0.5;
    cloud_depth_prev = cloud_depth_cur;
    return cloud_depth;
}

// object 2617
void calcScatter(inout float3 rayleigh_scatter, inout float3 mie_scatter, inout float3 cloud_scatter, float3 depth, float2 density, float3 pv_depth)
{
    float3 in_depth = fRayleighScatteringK * depth.x + fMieScatteringK * depth.y + fCloudScatteringK * depth.z;
    float3 in_scatter = exp(-in_depth);
    float3 r_in_2nd = in_scatter * density.x * fRayleighSecondaryScatterK;
    float3 m_in_2nd = in_scatter * density.y * fMieSecondaryScatterK;
    float3 c_in_2nd = in_scatter * fCloudSecondaryScatterK;
    float3 out_depth = fRayleighScatteringK * pv_depth.x;
    out_depth += fMieScatteringK * pv_depth.y;
    out_depth += fCloudScatteringK.xxx * pv_depth.z;
    float3 out_scatter = exp(-out_depth);
    float3 r_sc = (in_scatter * density.x + r_in_2nd) * out_scatter;
    float3 m_sc = (in_scatter * density.y + m_in_2nd) * out_scatter;
    float3 c_sc = (in_scatter + c_in_2nd) * out_scatter;
    rayleigh_scatter += r_sc;
    mie_scatter += m_sc;
    cloud_scatter += c_sc;
}

// object 2618
float2 calcScattering(out float3 rayleigh_scatter, out float3 mie_scatter, out float3 cloud_scatter, float3 pa, float t, float3 dir)
{
    float rev_dir = dir.y < 0 ? -1 : 1;
    float pa_h = length(pa) - fEarthRadius;
    float ds = t / (float)FSampleCount();
    float3 step = dir * ds;
    float3 pa_n = normalize(pa);
    float pa_n_dir = dot(pa_n, dir);
    float2 iave_h = -1.0 / float2(fAtmosphereAverageDensityHeight, fAerosolAverageDensityHeight);
    float2 density_prev = exp(iave_h * pa_h);
    float pa_n_sun = dot(pa_n, fSunDirection);
    float pa_cloud_depth = getCloudDepth(pa_h, pa_n_dir).x;
    float2 cloud_depth_prev = float2(getCloudDepth(pa_h, pa_n_sun).x, pa_cloud_depth);
    pa_n_dir *= rev_dir;
    float4 depth_prev;
    depth_prev = getOpticalDepthMap(pa_h, pa_n_sun, pa_n_dir);
    float2 papb_depth = depth_prev.zw;
    rayleigh_scatter = 0;
    mie_scatter = 0;
    cloud_scatter = 0;
    float3 p = pa;
    [isolate] for (int i = 0; i < FSampleCount(); ++i)
    {
        p += step;
        float h = max(0, length(p) - fEarthRadius);
        float3 n = normalize(p);
        float n_sun = dot(n, fSunDirection);
        float n_dir = dot(n, dir);
        float2 cloud_depth = updateCloudDepth(cloud_depth_prev, h, n_sun, n_dir);
        n_dir *= rev_dir;
        float4 depth = updateDepth(depth_prev, h, n_sun, n_dir);
        float2 pv_depth = abs(papb_depth - depth.zw);
        float2 density = updateDensity(density_prev, iave_h * h);
        calcScatter(rayleigh_scatter, mie_scatter, cloud_scatter, float3(depth.xy, cloud_depth.x), density, float3(pv_depth, max(0, pa_cloud_depth - cloud_depth.y)));
    }
    rayleigh_scatter = fRayleighScatteringPhaseK * rayleigh_scatter * ds;
    mie_scatter = fMieScatteringPhaseK * mie_scatter * ds;
    cloud_scatter = t > 0 ? fCloudScatteringPhaseK * cloud_scatter * ds : 0;
    float2 pb_depth = abs(papb_depth - depth_prev.zw);
    return pb_depth;
}

// object 2619
float4 FSkyMapBeginEnd(float camera_height, float3 dir, float2 dir2)
{
    return 0;
}

// object 2620
float4 FSkyMapBeginEndRayleigh(float camera_height, float3 dir, float2 dir2)
{
    float y = fEarthRadius + camera_height;
    float t = getCrossPoint(float2(0, y), dir2, fEarthRadius + fAtmosphereHeight).y;
    return float4(0, y, 0, t);
}

// object 2621
float4 FSkyMapBeginEndMie(float camera_height, float3 dir, float2 dir2)
{
    float y = fEarthRadius + camera_height;
    float t = getCrossPoint(float2(0, y), dir2, fEarthRadius + fAerosolHeight).y;
    return float4(0, y, 0, t);
}

// object 2622
float4 FSkyMapBeginEndCloud(float camera_height, float3 dir, float2 dir2)
{
    float3 t = getCloudDepth2(camera_height, dir2);
    float3 begin = float3(0, fEarthRadius + camera_height, 0) + dir * t.y;
    return float4(begin, t.x);
}

// object 2623
float4 FSkyMapOutputSelect(float4 r, float4 m, float4 c)
{
    return float4(0, 0, 0, 0);
}

// object 2624
float4 FSkyMapOutputSelectRayleigh(float4 r, float4 m, float4 c)
{
    return r;
}

// object 2625
float4 FSkyMapOutputSelectMie(float4 r, float4 m, float4 c)
{
    return m;
}

// object 2626
float4 FSkyMapOutputSelectCloud(float4 r, float4 m, float4 c)
{
    return c;
}

// object 2627
float3 FSkyCorrectHorizon(out float2 correct_spos, float3 dir, float2 spos)
{
    correct_spos = spos;
    return dir;
}

// object 2628
float3 FSkyCorrectHorizonDisable(out float2 correct_spos, float3 dir, float2 spos)
{
    correct_spos = spos;
    return dir;
}

// object 2629
float3 FSkyCorrectHorizonEnable(out float2 correct_spos, float3 dir, float2 spos)
{
    float4 tspos0 = mul(float4(spos.x, 1, 0, 1), fViewProjI);
    float3 tdir0 = normalize(tspos0.xyz / tspos0.w - fCameraPos);
    float y0 = tdir0.y;
    float4 tspos1 = mul(float4(spos.x, -1, 0, 1), fViewProjI);
    float3 tdir1 = normalize(tspos1.xyz / tspos1.w - fCameraPos);
    float y1 = tdir1.y;
    float max_y = max(0, max(y0, y1));
    float min_y = max(-0.01, min(y0, y1));
    float scale = max(max_y - min_y, 1e-6);
    float t = max(0, dir.y - min_y);
    float3 adir = dir;
    adir.y = min_y + t * t / scale;
    float4 nspos = mul(float4(fCameraPos + normalize(adir) * 1000, 1), fViewProj);
    nspos /= nspos.w;
    float a = abs(spos.y);
    correct_spos.x = spos.x;
    correct_spos.y = a < 0.99 ? nspos.y : spos.y;
    float4 nwpos = mul(float4(correct_spos, 0, 1), fViewProjI);
    return normalize(nwpos.xyz / nwpos.w - fCameraPos);
}

// object 2630
SKY_MAP_VS_OUT VS_SkyMap(float2 position : Position)
{
    SKY_MAP_VS_OUT O = (SKY_MAP_VS_OUT)0;
    float4 wp = mul(float4(position, 0, 1), fViewProjI);
    wp.xyz /= wp.w;
    O.position = float4(position, 1, 1);
    O.wposition = wp.xyz;
    O.sposition = position;
    return O;
}

// object 2631
float4 PS_SkyMap(SKY_MAP_VS_OUT I) : SV_Target
{
    float3 dir = normalize(I.wposition - fCameraPos);
    float2 dummy_spos;
    float3 adir = FSkyCorrectHorizon(dummy_spos, dir, I.sposition);
    float c_h = (fCameraPos.y + fSkyHeightOffset) * 0.01;
    float xz_length = sqrt(1.0 - adir.y * adir.y);
    float2 dir2 = float2(xz_length, adir.y);
    float4 pl = FSkyMapBeginEnd(c_h, adir, dir2);
    float3 pa = pl.xyz;
    float t = pl.w;
    float3 rayleigh_scatter = 0;
    float3 mie_scatter = 0;
    float3 cloud_scatter = 0;
    calcScattering(rayleigh_scatter, mie_scatter, cloud_scatter, pa, t, adir);
    float4 o_rayleigh_scatter = float4(rayleigh_scatter, 1);
    float4 o_mie_scatter = float4(mie_scatter, 1);
    float4 o_cloud_scatter = float4(cloud_scatter, 1);
    float4 Output = FSkyMapOutputSelect(o_rayleigh_scatter, o_mie_scatter, o_cloud_scatter);
    return Output;
}

// object 2632
FOG_OUT FSkyFog(float3 wposition, float4 sv_position)
{
    FOG_OUT O = (FOG_OUT)0;
    float3 view = wposition - fCameraPos;
    float3 dir = normalize(view);
    float n_dir = dir.y;
    float l = length(view) * 0.01;
    float cos_t = dot(fSkyFogSunDirection, dir);
    float cos2t_1 = 1.0 + cos_t * cos_t;
    float rayleigh_phase = cos2t_1;
    float mie_phase = pow(fSkyFogEccentricity.x + fSkyFogEccentricity.y * cos_t, -1.5);
    float3 out_scatter = exp(-l * fSkyFogCombinedScatteringK);
    float3 in_scatter_phase = fSkyFogRayleighScatteringPhaseK * rayleigh_phase + fSkyFogMieScatteringPhaseK * mie_phase;
    float3 in_scatter = in_scatter_phase * fSkyFogInverseCombinedScatteringK * (1.0 - out_scatter);
    O.addfactor = fSkyFogSunColor * in_scatter;
    O.mulfactor = out_scatter;
    O.effect = 1.0 - max(max(O.mulfactor.x, O.mulfactor.y), O.mulfactor.z);
    return O;
}

// object 2633
float3 FSkyFinalCombiner(float3 col, float3 dir)
{
    return col;
}

// object 2634
SKY_OUT VS_Sky(float2 position : Position)
{
    SKY_OUT O = (SKY_OUT)0;
    float4 wp = mul(float4(position, 0, 1), fViewProjI);
    wp.xyz /= wp.w;
    float3 dir = normalize(wp.xyz - fCameraPos);
    float2 correct_spos;
    float3 adir = FSkyCorrectHorizon(correct_spos, dir, position);
    O.position = float4(correct_spos, 1, 1);
    O.dir = adir;
    O.texcoord = float2(position.x * 0.5 + 0.5, -position.y * 0.5 + 0.5);
    return O;
}

// object 2635
float4 PS_Sky(SKY_OUT I) : SV_TARGET
{
    float3 dir = normalize(I.dir);
    float cos_t = dot(fSunDirection, dir);
    float cos2t_1 = 1.0 + cos_t * cos_t;
    float rayleigh_phase = cos2t_1;
    float mie_phase = pow(fEccentricity.x + fEccentricity.y * cos_t, -1.5);
    float cloud_phase = pow(fCloudEccentricity.x + fCloudEccentricity.y * cos_t, -1.5);
    float3 rayleigh_scatter = getRayleighScatter(I.texcoord).xyz;
    float3 mie_scatter = getMieScatter(I.texcoord).xyz;
    float3 cloud_scatter = getCloudScatter(I.texcoord).xyz;
    float3 scatter = rayleigh_scatter * rayleigh_phase + mie_scatter * mie_phase + cloud_scatter * cloud_phase;
    float3 starry_sky_color = tStarrySkyMap.Sample(SSLinear, dir.y).xyz * fStarrySkyIntensity * fStarrySkyBlendFactor;
    return float4(FSkyFinalCombiner(max(0, fSunColor * scatter + starry_sky_color), dir), 1);
}

// object 2636
float3 getAstralScattering(float2 sposition, float3 dir)
{
    dir = normalize(dir);
    float cos_t = dot(fSunDirection, dir);
    float cos2t_1 = 1.0 + cos_t * cos_t;
    float rayleigh_phase = cos2t_1;
    float mie_phase = pow(fEccentricity.x + fEccentricity.y * cos_t, -1.5);
    float cloud_phase = pow(fCloudEccentricity.x + fCloudEccentricity.y * cos_t, -1.5);
    float2 stex = sposition;
    stex.x = stex.x * 0.5 + 0.5;
    stex.y = -stex.y * 0.5 + 0.5;
    float3 rayleigh_scatter = getRayleighScatter(stex).xyz;
    float3 mie_scatter = getMieScatter(stex).xyz;
    float3 cloud_scatter = getCloudScatter(stex).xyz;
    float3 scatter = rayleigh_scatter * rayleigh_phase + mie_scatter * mie_phase + cloud_scatter * cloud_phase;
    float3 starry_sky_color = tStarrySkyMap.Sample(SSLinear, dir.y).xyz * fStarrySkyIntensity * fStarrySkyBlendFactor;
    return fSunColor * scatter + starry_sky_color;
}

// object 2637
ASTRAL_BODY_VS_OUT VS_SkyAstralBody(float3 position : Position, float2 texcoord : TexCoord)
{
    ASTRAL_BODY_VS_OUT O = (ASTRAL_BODY_VS_OUT)0;
    float4 cp = mul(float4(position, 1), fViewProj);
    cp.y += fAstralBodyScale * cp.w;
    cp = mul(cp, fViewProjI);
    cp /= cp.w;
    float l = distance(position, cp.xyz);
    float2 offset = float2(texcoord * 2.0 - 1.0);
    offset.y = -offset.y;
    float3 wp = position;
    wp += fAstralBodyAxisX * offset.x * l;
    wp += fAstralBodyAxisY * offset.y * l;
    float4 vp = mul(float4(wp, 1), fViewProj);
    O.position = float4(vp.xy, vp.ww);
    O.texcoord = texcoord;
    O.sposition = vp;
    O.dir = wp - fCameraPos;
    return O;
}

// object 2638
float4 PS_SkySunBody(float4 svposition : SV_Position, float2 texcoord : TexCoord, float3 dir : Direction, float4 sposition : ScreenPosition) : SV_Target
{
    float4 col = tBaseMap.Sample(SSLinear, texcoord);
    float2 correct_spos;
    dir = FSkyCorrectHorizon(correct_spos, normalize(dir), sposition.xy / sposition.w);
    float3 scatter = getAstralScattering(correct_spos, dir);
    return float4(scatter + fAstralBodyColor * col.xyz, col.w);
}

// object 2639
float4 PS_SkyMoonBody(float4 svposition : SV_Position, float2 texcoord : TexCoord, float3 dir : Direction, float4 sposition : ScreenPosition) : SV_Target
{
    float4 col = tBaseMap.Sample(SSLinear, texcoord);
    float3 ln;
    ln.x = texcoord.x * 2.0 - 1.0;
    ln.y = -(texcoord.y * 2.0 - 1.0);
    ln.z = sqrt(1.0 - ln.x * ln.x - ln.y * ln.y);
    float3 wn = fAstralBodyAxisX * ln.x + fAstralBodyAxisY * ln.y + fAstralBodyAxisZ * ln.z;
    float shade = max(0, dot(fSunDirforMoon, wn));
    float2 correct_spos;
    dir = FSkyCorrectHorizon(correct_spos, normalize(dir), sposition.xy / sposition.w);
    float3 scatter = getAstralScattering(correct_spos, dir);
    return float4(scatter + (fAstralBodyColor * shade + fEarthShineColor) * col.xyz, col.w);
}

// object 2640
SKY_STAR_OUT VS_SkyStar(IA_SKY_STAR I)
{
    SKY_STAR_OUT O = (SKY_STAR_OUT)0;
    float4 center = mul(float4(I.position * 5000000, 1), fSkyStarMatrix);
    float2 size = fSkyStarSize * center.w;
    O.position = float4(center.xy + (1.0 + I.offset) * size, center.ww);
    O.texcoord = I.offset * 0.5 + 0.5;
    float twinkle = sin((I.color.x + I.color.y + I.color.z + fSkyTwinklePhase) * 2.0 * 3.1415927) * fSkyTwinkleAmplitude;
    float intensity = fSkyStarIntensity * (1.0 + twinkle);
    O.color = float4(I.color * intensity, fStarrySkyBlendFactor);
    return O;
}

// object 2641
float4 PS_SkyStar(SKY_STAR_OUT I) : SV_TARGET
{
    float4 col = tBaseMap.Sample(SSLinear, I.texcoord);
    return col * I.color;
}

// object 2642
SKY_STARRY_SKY_OUT VS_SkyStarrySkyColor(float2 position : Position)
{
    SKY_STARRY_SKY_OUT O = (SKY_STARRY_SKY_OUT)0;
    O.position = float4(position, 0, 1);
    O.sposition = position.x * 0.5 + 0.5;
    return O;
}

// object 2643
float4 PS_SkyStarrySkyColor(SKY_STARRY_SKY_OUT I) : SV_TARGET
{
    float t = I.sposition;
    float3 col = 0;
    if (t > fSkyStarrySkyColorT1)
    {
        col = lerp(fSkyStarrySkyColor0, fSkyStarrySkyColor1, smoothstep(1.0, fSkyStarrySkyColorT1, t));
    }
    else
        if (t > fSkyStarrySkyColorT2)
        {
            col = lerp(fSkyStarrySkyColor1, fSkyStarrySkyColor2, smoothstep(fSkyStarrySkyColorT1, fSkyStarrySkyColorT2, t));
        }
        else
        {
            col = lerp(fSkyStarrySkyColor2, fSkyStarrySkyColor3, smoothstep(fSkyStarrySkyColorT2, 0, t));
        }
    return float4(col, 1);
}

// object 2644
float FDiffuseReflectanceModel(float3 normal, float3 tangent, float3 binormal, float3 eye_dir, float specularpow, LIGHT_OUTPUT light_param)
{
    return saturate(dot(normal, light_param.direction));
}

// object 2645
half FTexSinTan(float2 uv)
{
    float nl = saturate(uv.x) * 2.0 - 1.0;
    float ne = saturate(uv.y) * 2.0 - 1.0;
    float M1 = acos(max(nl, ne));
    float M2 = acos(min(nl, ne));
    return half(sin(M2) * tan(M1));
}

// object 2646
half FTexOrenNayar(float d)
{
    float D2 = d * d;
    float A = 1 - 0.5 * (D2 / (D2 + 0.33));
    float B = 0.45 * (D2 / (D2 + 0.09));
    return half2(A, B);
}

// object 2647
float FOrenNayarModel(float3 normal, float3 tangent, float3 binormal, float3 eye_dir, float specularpow, LIGHT_OUTPUT light_param)
{
    float3 l = light_param.direction;
    float3 e = -eye_dir;
    float3 n = normal;
    float nl = dot(n, l);
    float ne = dot(n, e);
    float D2 = fRoughness * fRoughness;
    float A = 1 - 0.5 * (D2 / (D2 + 0.33));
    float B = 0.45 * (D2 / (D2 + 0.09));
    float3 al = normalize(l - nl * n);
    float3 ae = normalize(e - ne * n);
    float C = max(0, dot(al, ae));
    float sintan = FTexSinTan(float2(nl, ne) * 0.5 + 0.5);
    return saturate(nl) * (A + B * C * sintan);
}

// object 2648
float3 FOrenNayarRGBModel(float3 normal, float3 tangent, float3 binormal, float3 eye_dir, float specularpow, LIGHT_OUTPUT light_param)
{
    float3 l = light_param.direction;
    float3 e = -eye_dir;
    float3 n = normal;
    float nl = dot(n, l);
    float ne = dot(n, e);
    float3 D2 = fRoughnessRGB * fRoughnessRGB;
    float3 A = 1 - 0.5 * (D2 / (D2 + 0.33));
    float3 B = 0.45 * (D2 / (D2 + 0.09));
    float3 al = normalize(l - nl * n);
    float3 ae = normalize(e - ne * n);
    float C = max(0, dot(al, ae));
    float sintan = FTexSinTan(float2(nl, ne) * 0.5 + 0.5);
    return saturate(nl) * (A + B * C * sintan);
}

// object 2649
float FSpecularReflectanceModel(float3 normal, float3 tangent, float3 binormal, float3 eye_dir, float specularpow, LIGHT_OUTPUT light_param)
{
    float3 h = normalize(light_param.direction - eye_dir);
    return pow(max(dot(normal, h), 1e-5), specularpow);
}

// object 2650
half FTexBeckmannModel(float2 c_smooth)
{
    float c = saturate(c_smooth.x);
    float smoothness = saturate(c_smooth.y);
    float refrectance = 0;
    if (c > 0)
    {
        float c2 = c * c;
        float s = sqrt(1 - c2);
        float t = s / c;
        float val = t / smoothness;
        refrectance = exp(-val * val) / max(0.0001, 4 * smoothness * smoothness * c2 * c2);
    }
    return refrectance;
}

// object 2651
float FBeckmannModel(float3 normal, float3 tangent, float3 binormal, float3 eye_dir, float specularpow, LIGHT_OUTPUT light_param)
{
    float3 h = normalize(light_param.direction - eye_dir);
    float c = dot(normal, h);
    float smoothness = 1.0 / specularpow;
    return FTexBeckmannModel(float2(c, smoothness));
}

// object 2652
float FCookTorranceModel(float3 normal, float3 tangent, float3 binormal, float3 eye_dir, float specularpow, LIGHT_OUTPUT light_param)
{
    float3 l = light_param.direction;
    float3 n = normal;
    float nl = dot(n, l);
    float reflectance = 0;
    if (nl > 0)
    {
        float3 h = normalize(light_param.direction - eye_dir);
        float3 e = -eye_dir;
        float ne = dot(n, e);
        float nh = dot(n, h);
        float eh = dot(e, h);
        float D = FBeckmannModel(normal, tangent, binormal, eye_dir, specularpow, light_param);
        float G_coef = 2 * nh / eh;
        float G_dash1 = G_coef * ne;
        float G_dash2 = G_coef * nl;
        float G = min(1, min(G_dash1, G_dash2));
        reflectance = max(0, D * G / ne);
    }
    return reflectance;
}

// object 2653
float FKelemenSzirmayModel(float3 normal, float3 tangent, float3 binormal, float3 eye_dir, float specularpow, LIGHT_OUTPUT light_param)
{
    float3 l = light_param.direction;
    float3 n = normal;
    float nl = dot(n, l);
    float reflectance = 0;
    if (nl > 0)
    {
        float3 h = normalize(light_param.direction - eye_dir);
        float3 e = -eye_dir;
        float ne = dot(n, e);
        float nh = dot(n, h);
        float eh = dot(e, h);
        float ph = FBeckmannModel(normal, tangent, binormal, eye_dir, specularpow, light_param);
        float base = 1.0 - dot(h, e);
        float expo = pow(base, 5.0);
        float f = expo + 0.028 * (1.0 - expo);
        float frSpec = max(ph * f / dot(h, h), 0);
        reflectance = nl * frSpec;
    }
    return reflectance;
}

// object 2654
float StrandSpecular(float3 t, float3 h, float exponent)
{
    float th = dot(t, h);
    float sine = sqrt(1 - th * th);
    float atten = smoothstep(-1.0, 0.0, th);
    return atten * pow(sine, exponent);
}

// object 2655
float3 FScheuermannModel(MATERIAL_CONTEXT mc, LIGHT_OUTPUT light_param, float ln)
{
    float3 t1 = mc.tangent_primary;
    float3 t2 = mc.tangent_secondary;
    float3 h = normalize(light_param.direction - mc.eye_dir);
    float att = smoothstep(0, 1, ln);
    return (StrandSpecular(t1, h, fPrimaryExpo * mc.shininess) * fPrimaryColor + StrandSpecular(t2, h, fSecondaryExpo * mc.shininess) * fSecondaryColor) * att;
}

// object 2656
float FTexAnisotropicPhongSpecularModel(float2 nh_tmp)
{
    float nh = max(0.0001, nh_tmp.x);
    float tmp = saturate(nh_tmp.y) * 50.0 / (1 - nh * nh);
    return pow(nh, tmp) / (8 * 3.1415927);
}

// object 2657
float FTex2AnisotropicPhongSpecularModel(float2 hk_nk)
{
    float hk = saturate(hk_nk.x);
    float hknk = max(0.0001, hk * saturate(hk_nk.y));
    float F = fSmoothness + (1 - fSmoothness) * pow(1 - saturate(hk), 5);
    return F / hknk;
}

// object 2658
float FAnisotropicPhongSpecularModel(float3 normal, float3 tangent, float3 binormal, float3 eye_dir, float specularpow, LIGHT_OUTPUT light_param)
{
    float3 h = normalize(light_param.direction - eye_dir);
    float3 k1 = light_param.direction;
    float3 k2 = -eye_dir;
    float3 n = normal;
    float3 bi = normalize(cross(tangent, normal));
    float3 ta = normalize(cross(normal, bi));
    float nk1 = dot(n, k1);
    float nk2 = dot(n, k2);
    float nh = dot(n, h);
    float hk = dot(h, k1);
    float hu = dot(h, ta);
    float hv = dot(h, bi);
    float nk = max(nk1, nk2);
    float2 exponent = fAnistropicUV.xy * specularpow;
    float coef = sqrt((1 + exponent.x) * (1 + exponent.y));
    float tmp = exponent.x * hu * hu + exponent.y * hv * hv;
    return coef * saturate(nk1) * FTexAnisotropicPhongSpecularModel(float2(nh, tmp / 50)) * FTex2AnisotropicPhongSpecularModel(float2(hk, nk));
}

// object 2659
float FTexAnisotropicPhongDiffusegModel(float2 nk1nk2)
{
    float pi = 3.1415927;
    float nk1 = saturate(nk1nk2.x);
    float nk2 = saturate(nk1nk2.y);
    return (1 - fSmoothness) * fRoughness * (1 - pow(1 - nk1 * 0.5, 5)) * (1 - pow(1 - nk2 * 0.5, 5)) * saturate(nk1);
}

// object 2660
float FAnisotropicPhongDiffusegModel(float3 normal, float3 tangent, float3 binormal, float3 eye_dir, float specularpow, LIGHT_OUTPUT light_param)
{
    float pi = 3.1415927;
    float3 k1 = light_param.direction;
    float3 k2 = -eye_dir;
    float3 n = normal;
    float nk1 = dot(n, k1);
    float nk2 = dot(n, k2);
    return FTexAnisotropicPhongDiffusegModel(float2(nk1, nk2));
}

// object 2661
MATERIAL_CONTEXT FBRDFCray(MATERIAL_CONTEXT mc, LIGHT_OUTPUT light_param) : BRDF
{
    if (light_param.diffuse_enable)
    {
        mc.diffuse += light_param.diffuse * FOrenNayarModel(mc.normal, mc.tangent, mc.binormal, mc.eye_dir, mc.shininess, light_param);
    }
    if (light_param.specular_enable)
    {
        mc.specular += light_param.specular * FSpecularReflectanceModel(mc.normal, mc.tangent, mc.binormal, mc.eye_dir, mc.shininess, light_param);
    }
    return mc;
}

// object 2662
MATERIAL_CONTEXT FBRDFBeckmann(MATERIAL_CONTEXT mc, LIGHT_OUTPUT light_param) : BRDF
{
    float ln = saturate(dot(mc.normal, light_param.direction));
    if (light_param.diffuse_enable)
    {
        mc.diffuse += light_param.diffuse * ln;
    }
    if (light_param.specular_enable)
    {
        mc.specular += light_param.specular * FBeckmannModel(mc.normal, mc.tangent, mc.binormal, mc.eye_dir, mc.shininess, light_param) * ln;
    }
    return mc;
}

// object 2663
MATERIAL_CONTEXT FBRDFMetal(MATERIAL_CONTEXT mc, LIGHT_OUTPUT light_param) : BRDF
{
    if (light_param.diffuse_enable)
    {
        mc.diffuse += light_param.diffuse * saturate(dot(mc.normal, light_param.direction));
    }
    if (light_param.specular_enable)
    {
        mc.specular += light_param.specular * FCookTorranceModel(mc.normal, mc.tangent, mc.binormal, mc.eye_dir, mc.shininess, light_param);
    }
    return mc;
}

// object 2664
MATERIAL_CONTEXT FBRDFSkin(MATERIAL_CONTEXT mc, LIGHT_OUTPUT light_param) : BRDF
{
    if (light_param.diffuse_enable)
    {
        mc.diffuse += light_param.diffuse * FOrenNayarRGBModel(mc.normal, mc.tangent, mc.binormal, mc.eye_dir, mc.shininess, light_param);
    }
    if (light_param.specular_enable)
    {
        mc.specular += light_param.specular * FKelemenSzirmayModel(mc.normal, mc.tangent, mc.binormal, mc.eye_dir, mc.shininess, light_param);
    }
    return mc;
}

// object 2665
MATERIAL_CONTEXT FBRDFHair(MATERIAL_CONTEXT mc, LIGHT_OUTPUT light_param) : BRDF
{
    float ln = dot(mc.normal, light_param.direction);
    if (light_param.diffuse_enable)
    {
        mc.diffuse += light_param.diffuse * saturate(lerp(0.25, 1.0, ln));
    }
    if (light_param.specular_enable)
    {
        mc.specular += light_param.specular * FScheuermannModel(mc, light_param, ln);
    }
    return mc;
}

// object 2666
MATERIAL_CONTEXT FBRDFHairHalfLambert(MATERIAL_CONTEXT mc, LIGHT_OUTPUT light_param) : BRDF
{
    float ln = dot(mc.normal, light_param.direction);
    if (light_param.diffuse_enable)
    {
        float d = dot(mc.normal, light_param.direction);
        mc.diffuse += light_param.diffuse * lerp(max(0, d), pow(d * 0.5 + 0.5, 2.7), fHalfLambertBlendCoeff);
    }
    if (light_param.specular_enable)
    {
        mc.specular += light_param.specular * FScheuermannModel(mc, light_param, ln);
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

// object 2667
MATERIAL_CONTEXT FBRDFAnisotropicPhong(MATERIAL_CONTEXT mc, LIGHT_OUTPUT light_param) : BRDF
{
    if (light_param.diffuse_enable)
    {
        mc.diffuse += light_param.diffuse * FAnisotropicPhongDiffusegModel(mc.normal, mc.tangent, mc.binormal, mc.eye_dir, mc.shininess, light_param);
    }
    if (light_param.specular_enable)
    {
        mc.specular += light_param.specular * FAnisotropicPhongSpecularModel(mc.normal, mc.tangent, mc.binormal, mc.eye_dir, mc.shininess, light_param);
    }
    return mc;
}

// object 2668
AMBIENT_SHADOW_OUT VS_AmbientShadow(float4 position : Position)
{
    AMBIENT_SHADOW_OUT O;
    O.position = mul(position, fAmbientShadowProj);
    return O;
}

// object 2669
float FAmbientShadowDecay(float4 tex)
{
    return 1;
}

// object 2670
float FAmbientShadowDecayUniform(float4 tex)
{
    float it = saturate(tex.z * fAmbientShadowInverseStartDecay);
    it *= saturate((1.0 - tex.z) * fAmbientShadowInverseEndDecay);
    return it;
}

// object 2671
float FAmbientShadowDecayPerspective(float4 tex)
{
    float t = (tex.w - fAmbientShadowStart) * fAmbientShadowInverseDepth;
    float it = saturate(t * fAmbientShadowInverseStartDecay);
    it *= saturate((1.0 - t) * fAmbientShadowInverseEndDecay);
    return it;
}

// object 2672
float FAmbientShadowImage(float2 tex)
{
    return 1.0;
}

// object 2673
float FAmbientShadowTexture(float2 tex)
{
    return tAmbientShadowMap.SampleLevel(SSLinear, tex, 0).x;
}

// object 2674
float FAmbientShadowCircular(float2 tex)
{
    return length(tex.xy - 0.5) < 0.5 ? 1 : 0;
}

// object 2675
float FAmbientShadowCircularSpread(float2 tex)
{
    return saturate((0.5 - length(tex.xy - 0.5)) * fAmbientShadowInverseSpread);
}

// object 2676
float4 PS_AmbientShadow(AMBIENT_SHADOW_OUT I) : SV_Target
{
    float2 spos = I.position.xy * fScreenInverseSize;
    float z = tDepthMap.Sample(SSPoint, spos);
    float4 tex = mul(float4(spos, z, 1), fAmbientShadowTextureProj);
    tex.xyz /= tex.w;
    float it = FAmbientShadowImage(tex.xy);
    it *= FAmbientShadowDecay(tex);
    it *= fAmbientShadowIntensity;
    return it.xxxx;
}

// object 2677
float4 PS_AmbientShadowAlpha(AMBIENT_SHADOW_OUT I) : SV_Target
{
    float2 spos = I.position.xy * fScreenInverseSize;
    float z = tDepthMap.Sample(SSPoint, spos);
    float4 tex = mul(float4(spos, z, 1), fAmbientShadowTextureProj);
    tex.xyz /= tex.w;
    float it = FAmbientShadowImage(tex.xy);
    it *= FAmbientShadowDecay(tex);
    it *= fAmbientShadowIntensity;
    return float4(1, 1, 1, it);
}

// object 2678
OCCLUSION_QUERY_VS_OUTPUT VS_OcclusinQuery_Basic(float3 position : POSITION)
{
    OCCLUSION_QUERY_VS_OUTPUT O = (OCCLUSION_QUERY_VS_OUTPUT)0;
    float3 wpos = mul(fWorld, float4(position, 1));
    O.position = FViewProj(wpos);
    return O;
}

// object 2679
float4 PS_OcclusinQuery_Basic(float4 position : SV_POSITION) : SV_TARGET
{
    return float4(1.0, 0.0, 0.0, 1.0);
}

// object 2680
float4 FOutputTexcoord(float2 uv)
{
    return float4(uv.x * 2.0 - 1.0, 1.0 - uv.y * 2.0, 0.1, 1);
}

// object 2681
float4 FMRTNormalCombinear(float2 texcoord)
{
    float3 positive = tBaseMap.Sample(SSPoint, texcoord);
    float3 negative = tNormalMap.Sample(SSPoint, texcoord);
    return float4(normalize(positive - negative), 1);
}

// object 2682
TRIANGLE_OUTPUT FTriangleVertexSelector(TRIANGLE_INPUT I)
{
    TRIANGLE_OUTPUT O;
    O.position = FOutputTexcoord(I.idx0);
    O.idx0 = I.idx0;
    O.idx1 = I.idx1;
    O.idx2 = I.idx2;
    return O;
}

// object 2683
TRIANGLE_OUTPUT FTriangleVertex1(TRIANGLE_INPUT I)
{
    TRIANGLE_OUTPUT O;
    O.position = FOutputTexcoord(I.idx1);
    O.idx0 = I.idx0;
    O.idx1 = I.idx1;
    O.idx2 = I.idx2;
    return O;
}

// object 2684
TRIANGLE_OUTPUT FTriangleVertex2(TRIANGLE_INPUT I)
{
    TRIANGLE_OUTPUT O;
    O.position = FOutputTexcoord(I.idx2);
    O.idx0 = I.idx0;
    O.idx1 = I.idx1;
    O.idx2 = I.idx2;
    return O;
}

// object 2685
MATERIAL_OUTPUT VS_VertexOutput(MATERIAL_INPUT I, SWING_INPUT SWI, MORPH_INPUT MI, SOFTBODY_INPUT SI, LATTICE_DEFORM_INPUT LDI, INSTANCING_INPUT ISI, PROJECTION_INPUT VPI, int instance_id : SV_InstanceID = 0)
{
    MATERIAL_OUTPUT O = (MATERIAL_OUTPUT)0;
    float3 wpos = {0, 0, 0};
    float3 wn = {0, 0, 0};
    float3 wt = {0, 0, 0};
    float3 wb = {0, 0, 0};
    WORLD_COORDINATE_INPUT W = (WORLD_COORDINATE_INPUT)0;
    W.position = I.position;
    W.normal = I.normal;
    W.tangent = I.tangent;
    W.weights = I.weights;
    W.joints = I.joints;
    W.SWI = SWI;
    W.MI = MI;
    W.SI = SI;
    W.LDI = LDI;
    W.ISI = ISI;
    W.VPI = VPI;
    W.instance_id = instance_id;
    FWorldCoordinate(wpos, wn, wt, wb, W);
    O.position = FOutputTexcoord(VPI.proj_idx);
    O.wnormal = normalize(wn);
    O.wtangent = wt;
    O.wbinormal = wb;
    O.wposition = wpos;
    return O;
}

// object 2686
MRTOutput PS_VertexOutput(MATERIAL_OUTPUT I, bool isfrontface : SV_IsFrontFace = true) : SV_TARGET
{
    MRTOutput O = (MRTOutput)0;
    O.Target0.xyz = I.wposition;
    O.Target1.xyz = I.wtangent;
    return O;
}

// object 2687
MRTOutput3T PS_VertexOutput3T(MATERIAL_OUTPUT I, bool isfrontface : SV_IsFrontFace = true) : SV_TARGET
{
    MRTOutput3T O = (MRTOutput3T)0;
    O.Target0.xy = I.wposition;
    O.Target2.x = I.wposition.z;
    O.Target2.y = I.wtangent.z;
    O.Target1.xy = I.wtangent.xy;
    return O;
}

// object 2688
TRIANGLE_OUTPUT VS_ModelNormalize(TRIANGLE_INPUT I)
{
    return FTriangleVertexSelector(I);
}

// object 2689
float4 PS_ModelNormalize(TRIANGLE_OUTPUT I) : SV_TARGET
{
    float3 v0 = tVertexPositionMap.Sample(SSPoint, I.idx0);
    float3 v1 = tVertexPositionMap.Sample(SSPoint, I.idx1);
    float3 v2 = tVertexPositionMap.Sample(SSPoint, I.idx2);
    return float4(normalize(cross(v1 - v0, v2 - v0)), 0);
}

// object 2690
MRTOutput PS_NormalizedSeparation(TRIANGLE_OUTPUT I)
{
    float3 v0 = float3(tVertexPositionMap.Sample(SSPoint, I.idx0).xy, tVertexPositionSubMap.Sample(SSPoint, I.idx0).x);
    float3 v1 = float3(tVertexPositionMap.Sample(SSPoint, I.idx1).xy, tVertexPositionSubMap.Sample(SSPoint, I.idx1).x);
    float3 v2 = float3(tVertexPositionMap.Sample(SSPoint, I.idx2).xy, tVertexPositionSubMap.Sample(SSPoint, I.idx2).x);
    float4 normal = float4(normalize(cross(v1 - v0, v2 - v0)), 0) * 0.025;
    MRTOutput O;
    O.Target0 = saturate(normal);
    O.Target1 = saturate(-normal);
    return O;
}

// object 2691
float4 FMirrorFilter(MIRROR_FILTER filter)
{
    return filter.reflection_color;
}

// object 2692
MIRROR_OUTPUT VS_Mirror(MATERIAL_INPUT I, SWING_INPUT SWI, MORPH_INPUT MI, SOFTBODY_INPUT SI, LATTICE_DEFORM_INPUT LDI, INSTANCING_INPUT ISI, PROJECTION_INPUT VPI, int instance_id : SV_InstanceID = 0)
{
    MIRROR_OUTPUT O = (MIRROR_OUTPUT)0;
    O.position = mul(float4(I.position, 1), fViewProj);
    O.projection = mul(float4(I.position, 1), fMirrorViewProj);
    O.normal = normalize(I.normal);
    O.texcoord = I.uv_primary;
    return O;
}

// object 2693
float4 PS_Mirror(MIRROR_OUTPUT I) : SV_TARGET
{
    float2 uv = I.projection.xy / I.projection.w;
    uv = uv * float2(0.5, -0.5) + 0.5;
    MIRROR_FILTER filter;
    filter.reflection_color = tBaseMap.Sample(SSAlbedoMap, uv);
    filter.reflection_uv = uv;
    filter.texcoord = I.texcoord;
    filter.normal = I.normal;
    return FMirrorFilter(filter);
}

// object 2694
float calcPRNG(float2 rand_co)
{
    return frac(sin(dot(rand_co.xy, float2(12.9898, 78.2333))) * 43758.547);
}

// object 2695
float4x4 calcCurvePosition(float4x4 c_matrix, float3 pos)
{
    float4x4 curve_mtr;
    float4x4 path = float4x4(fParticlePath[0].x, fParticlePath[0].y, fParticlePath[0].z, 1.0, fParticlePath[1].x, fParticlePath[1].y, fParticlePath[1].z, 1.0, fParticlePath[2].x, fParticlePath[2].y, fParticlePath[2].z, 1.0, fParticlePath[3].x, fParticlePath[3].y, fParticlePath[3].z, 1.0);
    float4x4 wp = mul(path, fGenWMatrix);
    float4 bb_0 = float4(fBoundingBox[0].x * pos.x + wp[0].x, fBoundingBox[1].x * pos.x + wp[1].x, fBoundingBox[2].x * pos.x + wp[2].x, fBoundingBox[3].x * pos.x + wp[3].x);
    float4 bb_1 = float4(fBoundingBox[0].y * pos.y + wp[0].y, fBoundingBox[1].y * pos.y + wp[1].y, fBoundingBox[2].y * pos.y + wp[2].y, fBoundingBox[3].y * pos.y + wp[3].y);
    float4 bb_2 = float4(fBoundingBox[0].z * pos.z + wp[0].z, fBoundingBox[1].z * pos.z + wp[1].z, fBoundingBox[2].z * pos.z + wp[2].z, fBoundingBox[3].z * pos.z + wp[3].z);
    bb_0 = mul(bb_0, c_matrix);
    bb_1 = mul(bb_1, c_matrix);
    bb_2 = mul(bb_2, c_matrix);
    curve_mtr[0] = float4(bb_0.x, bb_1.x, bb_2.x, 0.0);
    curve_mtr[1] = float4(bb_0.y, bb_1.y, bb_2.y, 0.0);
    curve_mtr[2] = float4(bb_0.z, bb_1.z, bb_2.z, 0.0);
    curve_mtr[3] = float4(bb_0.w, bb_1.w, bb_2.w, 0.0);
    return curve_mtr;
}

// object 2696
float calcParticleRatio(float birth, float life_time, float time_shift)
{
    float c_time = fmod(fCurrentLoop + time_shift, fLoopLength);
    float total_lt = birth + life_time;
    float rem_v = fmod(c_time, total_lt);
    return max(rem_v - birth, 0.0) / life_time;
}

// object 2697
float4 calcParticleIntensity(float intensity, float4 col)
{
    float4 ret = col;
    ret.xyz *= intensity / 256.0 * fParticleIntScale;
    return ret;
}

// object 2698
float3 FInfParticleRandomizePos(float3 pos, float birth, float life_time, float time_shift, float sz)
{
    return pos;
}

// object 2699
float3 FInfParticleRandomizePosDefault(float3 pos, float birth, float life_time, float time_shift, float sz)
{
    float3 ret = pos * float3(0.9493, 0.8085, 0.3157) * abs(sz);
    float c_time = fmod(fCurrentLoop + time_shift, fLoopLength);
    float total_lt = birth + life_time;
    float rem_v = floor(c_time / total_lt);
    ret.x = calcPRNG(float2(ret.x, rem_v)) * ret.x / abs(ret.x);
    ret.y = calcPRNG(float2(ret.y, rem_v)) * ret.y / abs(ret.y);
    ret.z = calcPRNG(float2(ret.z, rem_v)) * ret.z / abs(ret.z);
    return ret;
}

// object 2700
float3 FInfParticlePos(float3 pos, float ratio)
{
    return pos;
}

// object 2701
float3 FInfParticlePosSpline(float3 pos, float ratio)
{
    float t_ratio = ratio * 3.0;
    const float4x4 SplineMatrix = {1.0, -11.0 / 6.0, 1.0, -1.0 / 6.0, 0.0, 3.0, -5.0 / 2.0, 1.0 / 2.0, 0.0, -3.0 / 2.0, 2.0, -1.0 / 2.0, 0.0, 1.0 / 3.0, -1.0 / 2.0, 1.0 / 6.0};
    float4x4 curve_mtr = calcCurvePosition(SplineMatrix, pos);
    return (curve_mtr[0] + (curve_mtr[1] + (curve_mtr[2] + curve_mtr[3] * t_ratio) * t_ratio) * t_ratio).xyz;
}

// object 2702
float3 FInfParticlePosBezier(float3 pos, float ratio)
{
    const float4x4 BezierMatrix = {-1.0, 3.0, -3.0, 1.0, 3.0, -6.0, 3.0, 0.0, -3.0, 3.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0};
    float4x4 curve_mtr = calcCurvePosition(BezierMatrix, pos);
    return (curve_mtr[3] + (curve_mtr[2] + (curve_mtr[1] + curve_mtr[0] * ratio) * ratio) * ratio).xyz;
}

// object 2703
float4 FInfParticleColor(float4 clr, float ratio)
{
    return clr;
}

// object 2704
float4 FInfParticleColorConstant(float4 clr, float ratio)
{
    return fNodeColor[0];
}

// object 2705
float4 FInfParticleColorConstantBlend(float4 clr, float ratio)
{
    return fNodeColor[0] * clr;
}

// object 2706
float4 FInfParticleColorLerp(float4 clr, float ratio)
{
    float r_ratio = ratio * 3.0;
    float3 c_ratio;
    float3 n_ratio;
    float4 ret;
    c_ratio.x = step(2.0, r_ratio);
    c_ratio.y = step(1.0, r_ratio) - c_ratio.x;
    c_ratio.z = 1.0 - (c_ratio.x + c_ratio.y);
    n_ratio = min(max(float3(3.0, 2.0, 1.0) - r_ratio, 0.0), 1.0);
    ret = lerp(fNodeColor[3], fNodeColor[2], n_ratio.x) * c_ratio.x;
    ret += lerp(fNodeColor[2], fNodeColor[1], n_ratio.y) * c_ratio.y;
    ret += lerp(fNodeColor[1], fNodeColor[0], n_ratio.z) * c_ratio.z;
    return ret;
}

// object 2707
float4 FInfParticleColorLerpBlend(float4 clr, float ratio)
{
    float r_ratio = ratio * 3.0;
    float3 c_ratio;
    float3 n_ratio;
    float4 ret;
    c_ratio.x = step(2.0, r_ratio);
    c_ratio.y = step(1.0, r_ratio) - c_ratio.x;
    c_ratio.z = 1.0 - (c_ratio.x + c_ratio.y);
    n_ratio = min(max(float3(3.0, 2.0, 1.0) - r_ratio, 0.0), 1.0);
    ret = lerp(fNodeColor[3], fNodeColor[2], n_ratio.x) * c_ratio.x;
    ret += lerp(fNodeColor[2], fNodeColor[1], n_ratio.y) * c_ratio.y;
    ret += lerp(fNodeColor[1], fNodeColor[0], n_ratio.z) * c_ratio.z;
    return ret * clr;
}

// object 2708
float4 calcParticleRotation(float4 pos, float rot)
{
    float c_rot = rot / 127.5 - 1.0;
    c_rot *= 3.1415927 * 2.0;
    float sin_rz = sin(c_rot);
    float cos_rz = cos(c_rot);
    float4 posr = pos;
    posr.x = pos.x * cos_rz - pos.y * sin_rz;
    posr.y = pos.x * sin_rz + pos.y * cos_rz;
    return posr;
}

// object 2709
float4 FInfParticleSample(float2 uv)
{
    return float4(1.0);
}

// object 2710
float4 FInfParticleSampleAlbedo(float2 uv)
{
    return tBaseMap.Sample(SSInfParticle, uv);
}

// object 2711
float2 FInfParticleCalcTexCoord(int ipn, float2 scl)
{
    return float2(0.0);
}

// object 2712
float2 FInfParticleCalcTexCoordPattern(int ipn, float2 scl)
{
    float2 uv = scl / abs(scl);
    int pcn = fInfParticlePatternColumnNum;
    int prn = fInfParticlePatternRowNum;
    int cn = ipn % pcn;
    int rn = (ipn - cn) / prn;
    float2 sz = fInfParticlePatternRect.zw - fInfParticlePatternRect.xy;
    float2 pat_sz = sz / float2(fInfParticlePatternColumnNum, fInfParticlePatternRowNum);
    float2 pat_uv = pat_sz * float2(cn, rn);
    uv *= 0.5;
    uv += float2(0.5, -0.5);
    uv *= float2(1.0, -1.0);
    uv = pat_uv + uv * pat_sz;
    uv += fInfParticlePatternRect.xy;
    return uv;
}

// object 2713
int FInfParticleTexturePattern(int ipn, int pat_num)
{
    int pnum = fInfParticlePatternNum;
    int pcn = fInfParticlePatternConst;
    return pcn % pnum;
}

// object 2714
int FInfParticleTexturePatternIndependent(int ipn, int pat_num)
{
    int pnum = fInfParticlePatternNum;
    return ipn % pnum;
}

// object 2715
int FInfParticleTexturePatternAnimate(int ipn, int pat_num)
{
    int pnum = fInfParticlePatternNum;
    int i_frame = fCurrentLoop;
    int curr_pat = i_frame % pat_num;
    curr_pat += ipn;
    curr_pat = curr_pat % pnum;
    return curr_pat;
}

// object 2716
float FInfParticleVSAlphaClip(float aa)
{
    return 1.0;
}

// object 2717
float FInfParticleVSAlphaClipDefault(float aa)
{
    return step(1e-6, aa);
}

// object 2718
INF_PARTICLE_PS_INPUT VS_InfParticle(INF_PARTICLE_VS_INPUT I)
{
    INF_PARTICLE_PS_INPUT O = (INF_PARTICLE_PS_INPUT)0;
    int tc;
    float4 color;
    float ratio = calcParticleRatio(I.life[0], I.life[1], I.attr1.x);
    float3 rand_pos = FInfParticleRandomizePos(I.position.xyz, I.life[0], I.life[1], I.attr1.x, I.scale[0]);
    float4 pos = calcParticleRotation(float4(I.scale, 0.0, 0.0), I.attr0.y);
    float3 r_pos = FInfParticlePos(rand_pos, ratio);
    float3 c_pos = mul(pos, fViewI).xyz + r_pos;
    color = FInfParticleColor(I.color, ratio);
    O.color = calcParticleIntensity(I.attr1.y, color);
    O.position = FViewProj(c_pos);
    O.position.w *= step(1e-6, ratio) * FInfParticleVSAlphaClip(color.w);
    O.fog = FGPUParticleFogVS(O.color, r_pos, O.position);
    tc = FInfParticleTexturePattern((int)I.attr0.x, (int)I.attr0.w);
    O.texcoord = FInfParticleCalcTexCoord(tc, I.scale);
    return O;
}

// object 2719
INF_PARTICLE_VS_INPUT VS_InfParticle2(INF_PARTICLE_VS_INPUT I)
{
    return I;
}

// object 2720
float2 calcTexcoord(float2 scl, float2 pat_uv, float2 pat_sz)
{
    float2 uv = scl / abs(scl);
    uv *= 0.5;
    uv += float2(0.5, -0.5);
    uv *= float2(1.0, -1.0);
    uv = pat_uv + uv * pat_sz;
    uv += fInfParticlePatternRect.xy;
    return uv;
}

// object 2721
void GS_InfParticle(INF_PARTICLE_VS_INPUT I, inout sampler so)
{
    INF_PARTICLE_PS_INPUT O = (INF_PARTICLE_PS_INPUT)0;
    int tc;
    float4 color;
    float ratio = calcParticleRatio(I[0].life[0], I[0].life[1], I[0].attr1.x);
    float3 rand_pos = FInfParticleRandomizePos(I[0].position.xyz, I[0].life[0], I[0].life[1], I[0].attr1.x, I[0].scale[0]);
    float3 r_pos = FInfParticlePos(rand_pos, ratio);
    color = FInfParticleColor(I[0].color, ratio);
    O.color = calcParticleIntensity(I[0].attr1.y, color);
    float dw = step(1e-6, ratio) * FInfParticleVSAlphaClip(color.w);
    tc = FInfParticleTexturePattern((int)I[0].attr0.x, (int)I[0].attr0.w);
    int ipn = tc;
    int pcn = fInfParticlePatternColumnNum;
    int prn = fInfParticlePatternRowNum;
    int cn = ipn % pcn;
    int rn = (ipn - cn) / prn;
    float2 sz = fInfParticlePatternRect.zw - fInfParticlePatternRect.xy;
    float2 pat_sz = sz / float2(fInfParticlePatternColumnNum, fInfParticlePatternRowNum);
    float2 pat_uv = pat_sz * float2(cn, rn);
    float2 scale = I[0].scale * float2(-1.0, 1.0);
    float4 pos = calcParticleRotation(float4(scale, 0.0, 0.0), I[0].attr0.y);
    float3 c_pos = mul(pos, fViewI).xyz + r_pos;
    O.position = FViewProj(c_pos);
    O.position.w *= dw;
    O.fog = FGPUParticleFogVS(O.color, r_pos, O.position);
    O.texcoord = calcTexcoord(scale, pat_uv, pat_sz);
    so.Append(O);
    scale = I[0].scale * float2(-1.0, -1.0);
    pos = calcParticleRotation(float4(scale, 0.0, 0.0), I[0].attr0.y);
    c_pos = mul(pos, fViewI).xyz + r_pos;
    O.position = FViewProj(c_pos);
    O.position.w *= dw;
    O.fog = FGPUParticleFogVS(O.color, r_pos, O.position);
    O.texcoord = calcTexcoord(scale, pat_uv, pat_sz);
    so.Append(O);
    scale = I[0].scale * float2(1.0, 1.0);
    pos = calcParticleRotation(float4(scale, 0.0, 0.0), I[0].attr0.y);
    c_pos = mul(pos, fViewI).xyz + r_pos;
    O.position = FViewProj(c_pos);
    O.position.w *= dw;
    O.fog = FGPUParticleFogVS(O.color, r_pos, O.position);
    O.texcoord = calcTexcoord(scale, pat_uv, pat_sz);
    so.Append(O);
    scale = I[0].scale * float2(1.0, -1.0);
    pos = calcParticleRotation(float4(scale, 0.0, 0.0), I[0].attr0.y);
    c_pos = mul(pos, fViewI).xyz + r_pos;
    O.position = FViewProj(c_pos);
    O.position.w *= dw;
    O.fog = FGPUParticleFogVS(O.color, r_pos, O.position);
    O.texcoord = calcTexcoord(scale, pat_uv, pat_sz);
    so.Append(O);
    so.RestartStrip();
}

// object 2722
float4 PS_InfParticle(INF_PARTICLE_PS_INPUT I) : SV_TARGET
{
    float4 o_color = I.color;
    float4 tex = FInfParticleSample(I.texcoord);
    o_color *= tex;
    o_color.xyz = FGPUParticleToneMap(o_color.xyz);
    o_color = FGpuParticleLevelCorrection(o_color);
    o_color = FGPUParticleFogPS(o_color, I.fog);
    FAlphaTest(o_color.w);
    return o_color;
}

// object 2723
float2 FUVAlbedoBurnMap(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_secondary;
}

// object 2724
float FDamageCalcBlendRate(float alpha)
{
    if (fBBlendAlphaBand == 0.0)
    {
        return step(fBBlendAlphaThreshold, alpha);
    }
    else
    {
        return saturate((alpha - fBBlendAlphaThreshold) / fBBlendAlphaBand);
    }
}

// object 2725
float FBurnCalcBlendRate(float alpha, float clip_alpha)
{
    clip(clip_alpha - fBAlphaClipThreshold);
    return FDamageCalcBlendRate(alpha);
}

// object 2726
float3 FBurnCalcBlendColor(float3 color)
{
    return color * lerp(1, color, fBAlbedoBlendRate) * fBBlendMapColor;
}

// object 2727
float3 FBurnCalcEditBaseColor(float3 color, float alpha)
{
    return color * lerp(1, color, fBAlbedoBlendRate) * lerp(1, color, fBAlbedoBlendRate2 * (1 - alpha));
}

// object 2728
float3 FBurnCalcEditBlendColor(float3 color)
{
    return color * fAlbedoBlendColor.xyz;
}

// object 2729
float FEmissionBlendRate(float alpha, float threashold, float band)
{
    if (threashold == 0.0)
    {
        return 0.0;
    }
    if (alpha < threashold)
    {
        return 0.0;
    }
    else
    {
        if (band == 0.0)
        {
            return 0.0;
        }
        else
        {
            if (alpha < threashold + band)
            {
                return 1.0 - (alpha - threashold) / band;
            }
            else
            {
                return 0.0;
            }
        }
    }
    return 0.0;
}

// object 2730
MATERIAL_CONTEXT FBurnAlbedoMapBurnMap(MATERIAL_CONTEXT mc) : Albedo
{
    float4 ab0 = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc));
    float4 ab1 = tAlbedoBlendMap.Sample(SSAlbedoMap, FUVAlbedoBlendMap(mc));
    float4 ab2 = tAlbedoBurnMap.Sample(SSAlbedoMap, FUVAlbedoBurnMap(mc));
    ab0.xyz *= fAlbedoColor;
    ab1.xyz *= fAlbedoBlendColor.xyz;
    float4 b = lerp(ab0, ab1, ab1.w * fAlbedoBlendColor.w);
    mc.albedo = b.xyz;
    float bf = FBurnCalcBlendRate(ab2.w, ab2.w);
    mc.albedo = lerp(ab2.xyz * fBBlendMapColor, mc.albedo, bf);
    mc.transparency *= ab0.w;
    return mc;
}

// object 2731
MATERIAL_CONTEXT FDamageAlbedoMap(MATERIAL_CONTEXT mc) : Albedo
{
    float4 ab0 = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc));
    float4 ab1 = tAlbedoBlendMap.Sample(SSAlbedoMap, FUVAlbedoBlendMap(mc));
    float bf = FDamageCalcBlendRate(ab0.w);
    ab0.xyz *= fAlbedoColor;
    ab1.xyz *= fAlbedoBlendColor.xyz;
    mc.albedo = lerp(ab1.xyz * fBBlendMapColor, ab0.xyz, bf);
    mc.transparency *= ab0.w;
    return mc;
}

// object 2732
MATERIAL_CONTEXT FDamageAlbedoMapBurnMap(MATERIAL_CONTEXT mc) : Albedo
{
    float4 ab0 = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc));
    float4 ab1 = tAlbedoBlendMap.Sample(SSAlbedoMap, FUVAlbedoBlendMap(mc));
    float4 ab2 = tAlbedoBurnMap.Sample(SSAlbedoMap, FUVAlbedoBurnMap(mc));
    ab0.xyz *= fAlbedoColor;
    ab1.xyz *= fAlbedoBlendColor.xyz;
    float4 b = lerp(ab0, ab1, ab1.w * fAlbedoBlendColor.w);
    mc.albedo = b.xyz;
    float bf = FDamageCalcBlendRate(ab2.w);
    mc.albedo = lerp(ab2.xyz * fBBlendMapColor, mc.albedo, bf);
    mc.transparency *= ab0.w;
    return mc;
}

// object 2733
MATERIAL_CONTEXT FDamageAlbedoMapAddBurnMap(MATERIAL_CONTEXT mc) : Albedo
{
    float4 ab0 = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc));
    float4 ab1 = tAlbedoBlendMap.Sample(SSAlbedoMap, FUVAlbedoBlendMap(mc));
    float4 ab2 = tAlbedoBurnMap.Sample(SSAlbedoMap, FUVAlbedoBurnMap(mc));
    ab0.xyz *= fAlbedoColor;
    ab1.xyz *= fAlbedoBlendColor.xyz;
    float4 b = ab0 + ab1 * fAlbedoBlendColor.w * ab1.w;
    mc.albedo = b.xyz;
    float bf = FDamageCalcBlendRate(ab2.w);
    mc.albedo = lerp(ab2.xyz * fBBlendMapColor, mc.albedo, bf);
    mc.transparency *= ab0.w;
    return mc;
}

// object 2734
MATERIAL_CONTEXT FDamageBumpDetailNormalMap(MATERIAL_CONTEXT mc) : Bump
{
    float4 ab2 = tAlbedoBurnMap.Sample(SSAlbedoMap, FUVAlbedoBurnMap(mc));
    float bf = FDamageCalcBlendRate(ab2.w);
    float2 tv0 = tNormalMap.Sample(SSNormalMap, FUVNormalMap(mc)).xy;
    float2 tv1 = tNormalBurnMap.Sample(SSNormalMap, FUVNormalMap(mc)).xy;
    float2 tv = lerp(tv1, tv0, bf);
    float3 tN = float3(tv, sqrt(1.0 - tv.x * tv.x - tv.y * tv.y));
    mc.normal = normalize(mc.tangent * tN.x + mc.binormal * tN.y + mc.normal * tN.z);
    mc.reflect_dir = reflect(mc.eye_dir, mc.normal);
    return mc;
}

// object 2735
MATERIAL_CONTEXT FDamageSpecularMap(MATERIAL_CONTEXT mc) : Specular
{
    float4 ab2 = tAlbedoBurnMap.Sample(SSAlbedoMap, FUVAlbedoBurnMap(mc));
    float bf = FDamageCalcBlendRate(ab2.w);
    float4 s0 = FChannelSpecularMap(tSpecularMap.Sample(SSSpecularMap, FUVSpecularMap(mc)));
    float4 s1 = FChannelSpecularMap(tSpecularBurnMap.Sample(SSSpecularMap, FUVSpecularMap(mc)));
    float4 s = lerp(s1, s0, bf);
    mc.specular = (mc.specular * fSpecularColor + FReflect(mc)) * s * mc.occlusion;
    mc.fresnel = FFresnel(mc);
    return mc;
}

// object 2736
MATERIAL_CONTEXT FBurnSimpleAlbedoMapBurnMap(MATERIAL_CONTEXT mc) : Albedo
{
    float4 ab0 = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc));
    float4 ab1 = tAlbedoBlendMap.Sample(SSAlbedoMap, FUVAlbedoBlendMap(mc));
    float4 ab2 = tAlbedoBurnMap.Sample(SSAlbedoMap, FUVAlbedoBurnMap(mc));
    ab0.xyz *= fAlbedoColor;
    ab1.xyz *= fAlbedoBlendColor.xyz;
    float4 b = lerp(ab0, ab1, ab1.w * fAlbedoBlendColor.w);
    mc.albedo = b.xyz;
    float bf = FBurnCalcBlendRate(ab2.w, ab2.w);
    mc.albedo = lerp(FBurnCalcBlendColor(mc.albedo), mc.albedo, bf);
    mc.transparency *= ab0.w;
    return mc;
}

// object 2737
MATERIAL_CONTEXT FBurnSimpleAlbedoMapBurnMapEx(MATERIAL_CONTEXT mc) : Albedo
{
    float4 ab0 = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc));
    float4 ab1 = ab0;
    float4 ab2 = tAlbedoBurnMap.Sample(SSAlbedoMap, FUVAlbedoBurnMap(mc));
    ab0.xyz *= fAlbedoColor;
    ab1.xyz *= fAlbedoBlendColor.xyz;
    float4 b = lerp(ab0, ab1, ab1.w * fAlbedoBlendColor.w);
    mc.albedo = b.xyz;
    float bf = FBurnCalcBlendRate(ab2.w, ab2.w);
    mc.albedo = lerp(FBurnCalcBlendColor(mc.albedo), mc.albedo, bf);
    mc.transparency *= ab0.w;
    return mc;
}

// object 2738
MATERIAL_CONTEXT FBurnSimpleAlbedoMapAddBurnMap(MATERIAL_CONTEXT mc) : Albedo
{
    float4 ab0 = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc));
    float4 ab1 = tAlbedoBlendMap.Sample(SSAlbedoMap, FUVAlbedoBlendMap(mc));
    float4 ab2 = tAlbedoBurnMap.Sample(SSAlbedoMap, FUVAlbedoBurnMap(mc));
    ab0.xyz *= fAlbedoColor;
    ab1.xyz *= fAlbedoBlendColor.xyz;
    float4 b = ab0 + ab1 * fAlbedoBlendColor.w * ab1.w;
    mc.albedo = b.xyz;
    float bf = FBurnCalcBlendRate(ab2.w, ab2.w);
    mc.albedo = lerp(FBurnCalcBlendColor(mc.albedo), mc.albedo, bf);
    mc.transparency *= ab0.w;
    return mc;
}

// object 2739
MATERIAL_CONTEXT FDamageSimpleAlbedoMap(MATERIAL_CONTEXT mc) : Albedo
{
    float4 ab0 = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc));
    float bf = FDamageCalcBlendRate(ab0.w);
    ab0.xyz *= fAlbedoColor;
    mc.albedo = lerp(FBurnCalcBlendColor(ab0.xyz), ab0.xyz, bf);
    mc.transparency *= ab0.w;
    return mc;
}

// object 2740
MATERIAL_CONTEXT FDamageSimpleAlbedoMapAlphaMap(MATERIAL_CONTEXT mc) : Albedo
{
    float4 ab0 = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc));
    float4 ab1 = tAlbedoBlendMap.Sample(SSAlbedoMap, FUVAlbedoBlendMap(mc));
    float bf = FDamageCalcBlendRate(ab1.w);
    ab0.xyz *= fAlbedoColor;
    mc.albedo = lerp(FBurnCalcBlendColor(ab0.xyz), ab0.xyz, bf);
    mc.transparency *= ab0.w;
    return mc;
}

// object 2741
MATERIAL_CONTEXT FDamageSimpleAlbedoMapBurnMap(MATERIAL_CONTEXT mc) : Albedo
{
    float4 ab0 = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc));
    float4 ab1 = tAlbedoBlendMap.Sample(SSAlbedoMap, FUVAlbedoBlendMap(mc));
    float4 ab2 = tAlbedoBurnMap.Sample(SSAlbedoMap, FUVAlbedoBurnMap(mc));
    ab0.xyz *= fAlbedoColor;
    ab1.xyz *= fAlbedoBlendColor.xyz;
    float4 b = lerp(ab0, ab1, ab1.w * fAlbedoBlendColor.w);
    mc.albedo = b.xyz;
    float bf = FDamageCalcBlendRate(ab2.w);
    mc.albedo = lerp(FBurnCalcBlendColor(mc.albedo), mc.albedo, bf);
    mc.transparency *= ab0.w;
    return mc;
}

// object 2742
MATERIAL_CONTEXT FSpecularMapAlbedoMap(MATERIAL_CONTEXT mc) : Specular
{
    float4 alphamap = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc));
    mc.specular = (mc.specular * fSpecularColor + FReflect(mc)) * FChannelSpecularMap(tSpecularMap.Sample(SSSpecularMap, FUVSpecularMap(mc))).xyz * mc.occlusion;
    mc.specular = mc.specular * lerp(1, alphamap.w, fBSpecularBlendRate);
    mc.fresnel = FFresnel(mc);
    return mc;
}

// object 2743
MATERIAL_CONTEXT FSpecularMapAlphaMap(MATERIAL_CONTEXT mc) : Specular
{
    float4 alphamap = tAlbedoBlendMap.Sample(SSAlbedoMap, FUVAlbedoBlendMap(mc));
    mc.specular = (mc.specular * fSpecularColor + FReflect(mc)) * FChannelSpecularMap(tSpecularMap.Sample(SSSpecularMap, FUVSpecularMap(mc))).xyz * mc.occlusion;
    mc.specular = mc.specular * lerp(1, alphamap.w, fBSpecularBlendRate);
    mc.fresnel = FFresnel(mc);
    return mc;
}

// object 2744
MATERIAL_CONTEXT FSpecularMapBurnMap(MATERIAL_CONTEXT mc) : Specular
{
    float4 alphamap = tAlbedoBurnMap.Sample(SSAlbedoMap, FUVAlbedoBurnMap(mc));
    mc.specular = (mc.specular * fSpecularColor + FReflect(mc)) * FChannelSpecularMap(tSpecularMap.Sample(SSSpecularMap, FUVSpecularMap(mc))).xyz * mc.occlusion;
    mc.specular = mc.specular * lerp(1, alphamap.w, fBSpecularBlendRate);
    mc.fresnel = FFresnel(mc);
    return mc;
}

// object 2745
float3 FBurnEmission(MATERIAL_CONTEXT mc) : Emission
{
    float4 ab2 = tAlbedoBurnMap.Sample(SSAlbedoMap, FUVAlbedoBurnMap(mc));
    float rate = FEmissionBlendRate(ab2.w, fBAlphaClipThreshold, fBEmissionAlphaBand);
    rate *= fBEmissionFactor;
    float3 color = fEmissionColor;
    color += FChannelEmissionMap(tBurnEmissionMap.Sample(SSEmissionMap, FUVEmissionMap(mc))).xyz * fBurnEmissionColor * rate;
    return color;
}

// object 2746
float3 FBurnEmissionMap(MATERIAL_CONTEXT mc) : Emission
{
    float4 ab2 = tAlbedoBurnMap.Sample(SSAlbedoMap, FUVAlbedoBurnMap(mc));
    float rate = FEmissionBlendRate(ab2.w, fBAlphaClipThreshold, fBEmissionAlphaBand);
    rate *= fBEmissionFactor;
    float3 color = FChannelEmissionMap(tEmissionMap.Sample(SSEmissionMap, FUVEmissionMap(mc))).xyz * fEmissionColor;
    color += FChannelEmissionMap(tBurnEmissionMap.Sample(SSEmissionMap, FUVEmissionMap(mc))).xyz * fBurnEmissionColor * rate;
    return color;
}

// object 2747
float3 FBurnEmissionBlend(MATERIAL_CONTEXT mc) : Emission
{
    float4 ab2 = tAlbedoBurnMap.Sample(SSAlbedoMap, FUVAlbedoBurnMap(mc));
    float rate = FEmissionBlendRate(ab2.w, fBBlendAlphaThreshold, fBEmissionAlphaBand);
    rate *= fBEmissionFactor;
    float3 color = fEmissionColor;
    color += FChannelEmissionMap(tBurnEmissionMap.Sample(SSEmissionMap, FUVEmissionMap(mc))).xyz * fBurnEmissionColor * rate;
    return color;
}

// object 2748
float3 FBurnEmissionMapBlend(MATERIAL_CONTEXT mc) : Emission
{
    float4 ab2 = tAlbedoBurnMap.Sample(SSAlbedoMap, FUVAlbedoBurnMap(mc));
    float rate = FEmissionBlendRate(ab2.w, fBBlendAlphaThreshold, fBEmissionAlphaBand);
    rate *= fBEmissionFactor;
    float3 color = FChannelEmissionMap(tEmissionMap.Sample(SSEmissionMap, FUVEmissionMap(mc))).xyz * fEmissionColor;
    color += FChannelEmissionMap(tBurnEmissionMap.Sample(SSEmissionMap, FUVEmissionMap(mc))).xyz * fBurnEmissionColor * rate;
    return color;
}

// object 2749
MATERIAL_CONTEXT FEditSimpleAlbedoMapAlphaMap(MATERIAL_CONTEXT mc) : Albedo
{
    float4 ab0 = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc));
    float4 ab1 = tAlbedoBlendMap.Sample(SSAlbedoMap, FUVAlbedoBlendMap(mc));
    mc.albedo = FBurnCalcEditBaseColor(ab0.xyz, ab0.w) * lerp(1, FBurnCalcEditBlendColor(ab1.xyz), fAlbedoBlendColor.w * ab1.w);
    mc.transparency *= ab0.w;
    return mc;
}

// object 2750
MATERIAL_CONTEXT FAppClip(MATERIAL_CONTEXT mc, float3 lposition) : AppClip
{
    float3 vec = fPlanePoint * fAppClipMask[0] + mc.wposition * fAppClipMask[1] + lposition * fAppClipMask[2] - fPlanePoint;
    clip(dot(vec, fPlaneNormal));
    return mc;
}

// object 2751
MATERIAL_CONTEXT FAppClipPlane(MATERIAL_CONTEXT mc, float3 lposition) : AppClip
{
    float3 vec = mc.wposition - fPlanePoint;
    if (dot(vec, fPlaneNormal) < 0.0)
    {
        discard;
    }
    return mc;
}

// object 2752
MATERIAL_CONTEXT FAppClipLocalPlane(MATERIAL_CONTEXT mc, float3 lposition) : AppClip
{
    float3 vec = lposition - fPlanePoint;
    if (dot(vec, fPlaneNormal) < 0.0)
    {
        discard;
    }
    return mc;
}

// object 2753
MATERIAL_CONTEXT FAlbedoMapModulateVertexColor(MATERIAL_CONTEXT mc) : Albedo
{
    float4 a0 = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc));
    a0.xyz *= mc.vertex_color;
    mc.vertex_color.xyz = 0;
    mc.albedo = a0.xyz;
    mc.transparency *= a0.w;
    return mc;
}

// object 2754
MATERIAL_CONTEXT FAlbedoMapBlendMaxAlpha(MATERIAL_CONTEXT mc) : Albedo
{
    float4 a0 = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc));
    float4 a1 = tAlbedoBlendMap.Sample(SSAlbedoMap, FUVAlbedoBlendMap(mc));
    a0.xyz *= fAlbedoColor;
    a1.xyz *= fAlbedoBlendColor.xyz;
    float4 b = lerp(a0, a1, a1.w * fAlbedoBlendColor.w);
    mc.albedo = b.xyz;
    mc.transparency *= max(a0.w, a1.w);
    return mc;
}

// object 2755
float2 FUVShininessBlendMap(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_secondary;
}

// object 2756
float FShininessMapBlend(MATERIAL_CONTEXT mc) : Shininess
{
    float a0 = FChannelShininessMap(tShininessMap.Sample(SSShininessMap, FUVShininessMap(mc))).x * fShininess;
    float a1 = FChannelShininessMap(tShininessBlendMap.Sample(SSShininessMap, FUVShininessBlendMap(mc))).x * fShininessBlend;
    float b = lerp(a0, a1, fShininessBlendRate);
    return b;
}

// object 2757
float FShininessMapModulate(MATERIAL_CONTEXT mc) : Shininess
{
    float a0 = FChannelShininessMap(tShininessMap.Sample(SSShininessMap, FUVShininessMap(mc))).x * fShininess;
    float a1 = FChannelShininessMap(tShininessBlendMap.Sample(SSShininessMap, FUVShininessBlendMap(mc))).x * fShininessBlend;
    float b = a0 * lerp(1, a1, fShininessBlendRate * a1);
    return b;
}

// object 2758
float FShininessMapAdd(MATERIAL_CONTEXT mc) : Shininess
{
    float a0 = FChannelShininessMap(tShininessMap.Sample(SSShininessMap, FUVShininessMap(mc))).x * fShininess;
    float a1 = FChannelShininessMap(tShininessBlendMap.Sample(SSShininessMap, FUVShininessBlendMap(mc))).x * fShininessBlend;
    float b = a0 + a1 * fShininessBlendRate * a1;
    return b;
}

// object 2759
MATERIAL_CONTEXT FSpecularMapBlend(MATERIAL_CONTEXT mc) : Specular
{
    float3 a0 = (mc.specular * fSpecularColor + FReflect(mc)) * FChannelSpecularMap(tSpecularMap.Sample(SSSpecularMap, FUVSpecularMap(mc))).xyz * mc.occlusion;
    float3 a1 = (mc.specular * fSpecularBlendColor.xyz + FReflect(mc)) * FChannelSpecularMap(tSpecularBlendMap.Sample(SSSpecularMap, FUVSpecularBlendMap(mc))).xyz * mc.occlusion;
    mc.specular = lerp(a0, a1, fSpecularBlendColor.w);
    mc.fresnel = FFresnel(mc);
    return mc;
}

// object 2760
MATERIAL_CONTEXT FSpecularMapBlendAlpha(MATERIAL_CONTEXT mc) : Specular
{
    float3 a0 = (mc.specular * fSpecularColor + FReflect(mc)) * FChannelSpecularMap(tSpecularMap.Sample(SSSpecularMap, FUVSpecularMap(mc))).xyz * mc.occlusion;
    float4 b0 = FChannelSpecularMap(tSpecularBlendMap.Sample(SSSpecularMap, FUVSpecularBlendMap(mc)));
    float3 b1 = (mc.specular * fSpecularBlendColor.xyz + FReflect(mc)) * b0.xyz * mc.occlusion;
    mc.specular = lerp(a0, b1, b0.w * fSpecularBlendColor.w);
    mc.fresnel = FFresnel(mc);
    return mc;
}

// object 2761
MATERIAL_CONTEXT FSpecularMapModulate(MATERIAL_CONTEXT mc) : Specular
{
    float3 a0 = (mc.specular * fSpecularColor + FReflect(mc)) * FChannelSpecularMap(tSpecularMap.Sample(SSSpecularMap, FUVSpecularMap(mc))).xyz * mc.occlusion;
    float4 b0 = FChannelSpecularMap(tSpecularBlendMap.Sample(SSSpecularMap, FUVSpecularBlendMap(mc)));
    float3 b1 = (mc.specular * fSpecularBlendColor.xyz + FReflect(mc)) * b0.xyz * mc.occlusion;
    mc.specular = a0 * lerp(1, b1, b0.w * fSpecularBlendColor.w);
    mc.fresnel = FFresnel(mc);
    return mc;
}

// object 2762
MATERIAL_CONTEXT FSpecularMapAdd(MATERIAL_CONTEXT mc) : Specular
{
    float3 a0 = (mc.specular * fSpecularColor + FReflect(mc)) * FChannelSpecularMap(tSpecularMap.Sample(SSSpecularMap, FUVSpecularMap(mc))).xyz * mc.occlusion;
    float4 b0 = FChannelSpecularMap(tSpecularBlendMap.Sample(SSSpecularMap, FUVSpecularBlendMap(mc)));
    float3 b1 = (mc.specular * fSpecularBlendColor.xyz + FReflect(mc)) * b0.xyz * mc.occlusion;
    mc.specular = a0 + b1 * fSpecularBlendColor.w * b0.w;
    mc.fresnel = FFresnel(mc);
    return mc;
}

// object 2763
float3 FReflectCubeMapShadowLight(MATERIAL_CONTEXT mc) : Reflect
{
    float occlusion = 1 - max(mc.light_mask.x, mc.light_mask.y);
    float3 h = normalize(fAppReflectShadowDir - mc.eye_dir);
    float3 color = float3(7, 7, 7) * pow(max(dot(mc.normal, h), 1e-5), mc.shininess) * fAppShadowLightScale;
    return tEnvMap.Sample(SSEnvMap, mc.reflect_dir).xyz * fReflectiveColor * (lerp(1, occlusion, fEnvMapMask) + color);
}

// object 2764
float3 FReflectWaterMap(MATERIAL_CONTEXT mc) : Reflect
{
    float2 uv_min = float2(0, 0);
    float2 uv_max = float2(1, 1);
    float ref_scale = fAppWaterReflectScale;
    float occlusion = 1 - max(mc.light_mask.x, mc.light_mask.y);
    float2 ref_uv = float2(mc.uv_screen.x, 1 - mc.uv_screen.y);
    ref_uv += (normalize(mul(float4(mc.reflect_dir, 0), fView).xyz).xy * 0.5 + 0.5) * ref_scale;
    clamp(ref_uv, uv_min, uv_max);
    return tReflectWaterMap.Sample(SSLinear, ref_uv).xyz * fReflectiveColor * lerp(1, occlusion, fEnvMapMask);
}

// object 2765
float2 FUVIntegratedOutlineInnerMap(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_secondary;
}

// object 2766
float2 FUVIntegratedOutlineOuterMap(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_secondary;
}

// object 2767
float FIntegratedOutlineFactor(MATERIAL_CONTEXT mc)
{
    return saturate(pow(max(0.0001, 1 - dot(mc.normal, -mc.eye_dir)), fOutlineBalance.z) * fOutlineBalance.y - fOutlineBalance.x);
}

// object 2768
float4 FIntegratedOutlineColor(MATERIAL_CONTEXT mc) : IntegratedOutline
{
    float factor = FIntegratedOutlineFactor(mc);
    float4 icolor = fOutlineInnerColor;
    float4 ocolor = fOutlineOuterColor;
    float4 tmp = lerp(icolor, ocolor, factor);
    return float4(tmp.xyz * tmp.w, tmp.w);
}

// object 2769
float4 FIntegratedOutlineOneColor(MATERIAL_CONTEXT mc) : IntegratedOutline
{
    float factor = FIntegratedOutlineFactor(mc);
    float4 ocolor = fOutlineOuterColor;
    float4 tmp = ocolor * factor;
    return float4(tmp.xyz * tmp.w, tmp.w);
}

// object 2770
float4 FIntegratedOutlineTwoColor(MATERIAL_CONTEXT mc) : IntegratedOutline
{
    float factor = FIntegratedOutlineFactor(mc);
    float4 icolor = fOutlineInnerColor;
    float4 ocolor = fOutlineOuterColor;
    float4 tmp = lerp(icolor, ocolor, factor);
    return float4(tmp.xyz * tmp.w, tmp.w);
}

// object 2771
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

// object 2772
MATERIAL_CONTEXT FAppOutlineBlend(MATERIAL_CONTEXT mc) : AppOutline
{
    float4 color = FIntegratedOutlineColor(mc);
    float coef = color.w;
    float rev_coef = 1 - coef;
    mc.diffuse = (mc.diffuse * mc.albedo + mc.specular * mc.fresnel) * rev_coef + color;
    mc.albedo = 1;
    mc.specular = 0;
    mc.fresnel = 0;
    return mc;
}

// object 2773
MATERIAL_CONTEXT FAppOutlineAdd(MATERIAL_CONTEXT mc) : AppOutline
{
    float4 color = FIntegratedOutlineColor(mc);
    float coef = color.w;
    float rev_coef = 1 - coef;
    mc.diffuse = mc.diffuse * mc.albedo + mc.specular * mc.fresnel;
    mc.albedo = 1;
    mc.specular = color.xyz;
    mc.fresnel = 1;
    return mc;
}

// object 2774
MATERIAL_CONTEXT FAppOutlineMul(MATERIAL_CONTEXT mc) : AppOutline
{
    float4 color = FIntegratedOutlineColor(mc);
    float coef = color.w;
    float rev_coef = 1 - coef;
    mc.diffuse = mc.diffuse * mc.albedo + mc.specular * mc.fresnel;
    mc.albedo = color.xyz + rev_coef;
    mc.specular = 0;
    mc.fresnel = 0;
    return mc;
}

// object 2775
float2 FCalcUVTransformRotation(float2 uv, float angle, float2 center)
{
    float2 sin_cos;
    sincos(radians(angle), sin_cos.x, sin_cos.y);
    uv -= center;
    uv = float2(dot(float2(sin_cos.y, -sin_cos.x), uv), dot(sin_cos.xy, uv));
    uv += center;
    return uv;
}

// object 2776
float2 FUVTransformRotation(float2 uv) : UVTransform
{
    uv = FCalcUVTransformRotation(uv, fUVTransformRotationAngle, fUVTransformRotationCenter);
    float2 duv;
    duv.x = dot(float4(uv, 0, 1), fUVTransform[0]);
    duv.y = dot(float4(uv, 0, 1), fUVTransform[1]);
    return duv;
}

// object 2777
float2 FUVTransformRotation2(float2 uv) : UVTransform
{
    uv = FCalcUVTransformRotation(uv, fUVTransformRotationAngle, fUVTransformRotationCenter);
    float2 duv;
    duv.x = dot(float4(uv, 0, 1), fUVTransform2[0]);
    duv.y = dot(float4(uv, 0, 1), fUVTransform2[1]);
    return duv;
}

// object 2778
float2 FUVTransformRotation3(float2 uv) : UVTransform
{
    uv = FCalcUVTransformRotation(uv, fUVTransformRotationAngle, fUVTransformRotationCenter);
    float2 duv;
    duv.x = dot(float4(uv, 0, 1), fUVTransform3[0]);
    duv.y = dot(float4(uv, 0, 1), fUVTransform3[1]);
    return duv;
}

// object 2779
float2 FCalcUVRotation(float2 uv, float angle, float2 center)
{
    float2 sin_cos;
    sincos(radians(angle), sin_cos.x, sin_cos.y);
    uv -= center;
    uv = float2(dot(float2(sin_cos.y, -sin_cos.x), uv), dot(sin_cos.xy, uv));
    uv += center;
    return uv * fUVRotationScale + fUVRotationOffset;
}

// object 2780
float2 FUVPrimaryRotation(MATERIAL_CONTEXT mc) : UVSelector
{
    return FCalcUVRotation(mc.uv_primary, fUVRotationAngle, fUVRotationCenter);
}

// object 2781
float2 FUVSecondaryRotation(MATERIAL_CONTEXT mc) : UVSelector
{
    return FCalcUVRotation(mc.uv_secondary, fUVRotationAngle, fUVRotationCenter);
}

// object 2782
float2 FUVUniqueRotation(MATERIAL_CONTEXT mc) : UVSelector
{
    return FCalcUVRotation(mc.uv_unique, fUVRotationAngle, fUVRotationCenter);
}

// object 2783
float2 FUVExtendRotation(MATERIAL_CONTEXT mc) : UVSelector
{
    return FCalcUVRotation(mc.uv_extend, fUVRotationAngle, fUVRotationCenter);
}

// object 2784
float4 PS_AppCubicBlend(CUBEMAP_FILTER_OUTPUT I) : SV_Target
{
    float4 col0 = tCubeMap.SampleLevel(SSPoint, I.view, fCubeMapMipLevel);
    float4 col1 = tCubeBlendMap.SampleLevel(SSPoint, I.view, fCubeMapMipLevel);
    float4 color = lerp(col0, col1, fCubeMapBlendFactor);
    color.xyz = color.xyz * fAppCubeMapBaseColor;
    color.xyz = color.xyz * lerp(1, fAppCubeMapColor.xyz, fAppCubeMapColor.w);
    return color;
}

// object 2785
MATERIAL_CONTEXT FAlbedoMapBlendVertexAlpha(MATERIAL_CONTEXT mc) : DDScrAlbedo
{
    float4 a0 = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc));
    float4 a1 = tAlbedoBlendMap.Sample(SSAlbedoMap, FUVAlbedoBlendMap(mc));
    a0.xyz *= fAlbedoColor.xyz;
    a1.xyz *= fAlbedoBlendColor.xyz;
    float4 b = lerp(a0, a1, mc.transparency);
    mc.albedo = b.xyz;
    mc.transparency *= b.w;
    return mc;
}

// object 2786
MATERIAL_CONTEXT FBumpNormalMapBlendVertexAlpha(MATERIAL_CONTEXT mc) : DDScrBump
{
    float3 tv1 = tNormalMap.Sample(SSNormalMap, FUVNormalMap(mc)).xyz;
    float3 tv2 = tNormalBlendMap.Sample(SSNormalMap, FUVNormalBlendMap(mc)).xyz;
    float3 tN = normalize(lerp(tv1, tv2, mc.transparency));
    mc.normal = normalize(mc.tangent * tN.x + mc.binormal * tN.y + mc.normal * tN.z);
    mc.reflect_dir = reflect(mc.eye_dir, mc.normal);
    return mc;
}

// object 2787
MATERIAL_CONTEXT FSpecularMapBlendVertexAlpha(MATERIAL_CONTEXT mc) : DDScrSpecular
{
    float4 m0 = tSpecularMap.Sample(SSSpecularMap, FUVSpecularMap(mc));
    float4 m1 = tSpecularBlendMap.Sample(SSSpecularMap, FUVSpecularBlendMap(mc));
    float4 m = lerp(m0, m1, mc.transparency);
    mc.specular = (mc.specular * fSpecularColor + FReflect(mc)) * FChannelSpecularMap(m) * mc.occlusion;
    mc.fresnel = FFresnel(mc);
    return mc;
}

// object 2788
float2 FUVColorMaskMap(MATERIAL_CONTEXT mc) : UVSelector
{
    return mc.uv_unique;
}

// object 2789
MATERIAL_CONTEXT FAlbedoMapAddColorMask(MATERIAL_CONTEXT mc) : Albedo
{
    float4 a0 = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc));
    float4 a1 = tAlbedoBlendMap.Sample(SSAlbedoMap, FUVAlbedoBlendMap(mc));
    a0.xyz *= fAlbedoColor;
    a1.xyz *= fAlbedoBlendColor.xyz;
    mc.albedo = a0.xyz + a1.xyz * fAlbedoBlendColor.w * a1.w;
    mc.transparency *= a0.w;
    float4 a2 = tColorMaskMap.Sample(SSAlbedoMap, FUVColorMaskMap(mc));
    a2 = 1.0 - a2;
    float3 maskcol = a2.xyz * fColorMaskRate;
    float fs = step(maskcol.x, fColorMaskThreshold.x);
    float ft = step(maskcol.x, fColorMaskThreshold.y);
    float st = step(maskcol.y, fColorMaskThreshold.z);
    mc.albedo = mc.albedo * lerp(1, fColorMaskColor1, maskcol.x);
    mc.albedo = mc.albedo * lerp(1, fColorMaskColor2, maskcol.y * fs);
    mc.albedo = mc.albedo * lerp(1, fColorMaskColor3, maskcol.z * ft * st);
    return mc;
}

// object 2790
float4 FMaterialStdCldFinalCombiner(MATERIAL_CONTEXT mc)
{
    FAlphaTest(mc.transparency);
    float4 color = float4(mc.albedo * mc.diffuse + mc.specular * mc.fresnel, mc.transparency * fGlobalTransparency * mc.global_transparency);
    FOG_OUT fog = FFog(mc.wposition, mc.svposition);
    fog.addfactor = fog.addfactor * fCldFogAddRate;
    fog.mulfactor = lerp(1.0, fog.mulfactor, fCldFogMulRate);
    color = FBlendFog(color, fog);
    FDissolve(color.w, mc);
    return color;
}

// object 2791
MATERIAL_OUTPUT VS_MaterialStdCld(MATERIAL_INPUT I, SWING_INPUT SWI, MORPH_INPUT MI, SOFTBODY_INPUT SI, LATTICE_DEFORM_INPUT LDI, INSTANCING_INPUT ISI, PROJECTION_INPUT VPI, int instance_id : SV_InstanceID = 0)
{
    MATERIAL_OUTPUT O = (MATERIAL_OUTPUT)0;
    float3 wpos = {0, 0, 0};
    float3 wn = {0, 0, 0};
    float3 wt = {0, 0, 0};
    float3 wb = {0, 0, 0};
    WORLD_COORDINATE_INPUT W = (WORLD_COORDINATE_INPUT)0;
    W.position = I.position;
    W.normal = I.normal;
    W.tangent = I.tangent;
    W.weights = I.weights;
    W.joints = I.joints;
    W.SWI = SWI;
    W.MI = MI;
    W.SI = SI;
    W.LDI = LDI;
    W.ISI = ISI;
    W.VPI = VPI;
    W.instance_id = instance_id;
    FWorldCoordinate(wpos, wn, wt, wb, W);
    float3 color = I.vcolor * fCldColor;
    O.position = FViewProj(wpos, I.uv_unique);
    O.wnormal = wn;
    O.wtangent = wt;
    O.wbinormal = wb;
    O.wposition = wpos;
    O.uv_primary = FUVTransformPrimary(I.uv_primary);
    O.uv_secondary = FUVTransformSecondary(I.uv_secondary);
    O.uv_unique = FUVTransformUnique(I.uv_unique);
    O.uv_extend = FUVTransformExtend(I.uv_extend);
    O.vcolor = float4(FLinearColor(color), I.valpha);
    O.occlusion = I.occlusion;
    O.attributes = FShaderAttributes(W);
    return O;
}

// object 2792
MATERIAL_CONTEXT FDDScrBump(MATERIAL_CONTEXT mc) : DDScrBump
{
    return FBump(mc);
}

// object 2793
MATERIAL_CONTEXT FDDScrAlbedo(MATERIAL_CONTEXT mc) : DDScrAlbedo
{
    return FAlbedo(mc);
}

// object 2794
MATERIAL_CONTEXT FDDScrSpecular(MATERIAL_CONTEXT mc) : DDScrSpecular
{
    return FSpecular(mc);
}

// object 2795
float4 PS_DDMaterialStdEstScr(MATERIAL_OUTPUT_EX I, bool isfrontface : SV_IsFrontFace = true) : SV_TARGET
{
    MATERIAL_CONTEXT mc = createMaterialContextExEst(I, isfrontface);
    mc = FLightMask(mc);
    mc = FAmbientMask(mc);
    mc = FOcclusion(mc);
    mc = FBump(mc);
    mc = FAlbedo(mc);
    mc.transparency = FTransparency(mc);
    mc.shininess = FShininess(mc);
    mc = FLighting(mc);
    mc = FDiffuse(mc);
    mc = FSpecular(mc);
    mc.diffuse += FEmission(mc);
    mc = FDistortion(mc);
    return FFinalCombiner(mc);
}

// object 2796
float4 PS_DDDeferredLighting_GBufferPassScr(MATERIAL_OUTPUT_EX I, bool isfrontface : SV_IsFrontFace = true) : SV_TARGET
{
    MATERIAL_CONTEXT mc = createMaterialContextExEst(I, isfrontface);
    mc = FBump(mc);
    mc = FAlbedo(mc);
    mc.transparency = FTransparency(mc);
    mc.shininess = FShininess(mc);
    float4 o = FFinalCombinerNoFog(mc);
    return FDeferredLightingEncodeParameter(mc, o);
}

// object 2797
DIFERRED_LIGHTING_MRT PS_DDDeferredLighting_GBufferPassMRTScr(MATERIAL_OUTPUT_EX I, bool isfrontface : SV_IsFrontFace = true)
{
    MATERIAL_CONTEXT mc = createMaterialContextExEst(I, isfrontface);
    mc = FBump(mc);
    mc = FAlbedo(mc);
    mc.transparency = FTransparency(mc);
    mc.shininess = FShininess(mc);
    float4 o = FFinalCombinerNoFog(mc);
    return FDeferredLightingEncodeParameterMRT(mc, o);
}

// object 2798
RSM_OUTPUT PS_DDReflectiveShadowMapScr(MATERIAL_OUTPUT_EX I, bool isfrontface : SV_IsFrontFace = true)
{
    MATERIAL_CONTEXT mc = createMaterialContextExEst(I, isfrontface);
    mc = FBump(mc);
    mc = FAlbedo(mc);
    mc.transparency = FTransparency(mc);
    float4 o = FFinalCombinerNoFog(mc);
    return FEncodeRSMParameter(mc, o);
}

// object 2799
float4 PS_DDMaterialStdEstScrVtxAlpBld(MATERIAL_OUTPUT I, bool isfrontface : SV_IsFrontFace = true) : SV_TARGET
{
    MATERIAL_CONTEXT mc = createMaterialContext(I, isfrontface);
    float vertexAlphaBlend = mc.transparency;
    mc = FLightMask(mc);
    mc = FAmbientMask(mc);
    mc = FOcclusion(mc);
    mc = FDDScrBump(mc);
    mc = FDDScrAlbedo(mc);
    mc.transparency = FTransparency(mc);
    mc.shininess = FShininess(mc);
    mc = FLighting(mc);
    mc = FDiffuse(mc);
    float tmpAlpha = mc.transparency;
    mc.transparency = vertexAlphaBlend;
    mc = FDDScrSpecular(mc);
    mc.transparency = tmpAlpha;
    mc.diffuse += FEmission(mc);
    mc = FDistortion(mc);
    return FFinalCombiner(mc);
}

// object 2800
float4 PS_DDDeferredLighting_GBufferPassScrVtxAlpBld(MATERIAL_OUTPUT_EX I, bool isfrontface : SV_IsFrontFace = true) : SV_TARGET
{
    MATERIAL_CONTEXT mc = createMaterialContextExEst(I, isfrontface);
    mc = FDDScrBump(mc);
    mc = FDDScrAlbedo(mc);
    mc.transparency = FTransparency(mc);
    mc.shininess = FShininess(mc);
    float4 o = FFinalCombinerNoFog(mc);
    return FDeferredLightingEncodeParameter(mc, o);
}

// object 2801
DIFERRED_LIGHTING_MRT PS_DDDeferredLighting_GBufferPassMRTScrVtxAlpBld(MATERIAL_OUTPUT_EX I, bool isfrontface : SV_IsFrontFace = true)
{
    MATERIAL_CONTEXT mc = createMaterialContextExEst(I, isfrontface);
    mc = FDDScrBump(mc);
    mc = FDDScrAlbedo(mc);
    mc.transparency = FTransparency(mc);
    mc.shininess = FShininess(mc);
    float4 o = FFinalCombinerNoFog(mc);
    return FDeferredLightingEncodeParameterMRT(mc, o);
}

// object 2802
RSM_OUTPUT PS_DDReflectiveShadowMapScrVtxAlpBld(MATERIAL_OUTPUT_EX I, bool isfrontface : SV_IsFrontFace = true)
{
    MATERIAL_CONTEXT mc = createMaterialContextExEst(I, isfrontface);
    mc = FDDScrBump(mc);
    mc = FDDScrAlbedo(mc);
    mc.transparency = FTransparency(mc);
    float4 o = FFinalCombinerNoFog(mc);
    return FEncodeRSMParameter(mc, o);
}

// object 2803
MATERIAL_CONTEXT FAlbedoMapWaterColor(inout MATERIAL_CONTEXT mc) : DDScrAlbedo
{
    float4 b = tAlbedoMap.Sample(SSAlbedoMap, FUVAlbedoMap(mc));
    mc.albedo = b.xyz * fAlbedoColor;
    mc.transparency *= b.w;
    float Z = tDepthMap.Sample(SSPoint, mc.uv_screen);
    float4 surace_wpos = mul(float4(mc.uv_screen * float2(2.0, -2.0) - float2(1.0, -1.0), Z, 1), fViewProjI);
    float land_height = surace_wpos.y / surace_wpos.w;
    float water_height = mc.wposition.y;
    float blend_rate = clamp(abs(water_height - land_height) / fBlendStartDist, 0, 1);
    mc.albedo = lerp(mc.albedo * fWaterColorTop, fWaterColorBottom, blend_rate);
    mc.transparency = lerp(mc.transparency, fWaterAlphaBottom, blend_rate);
    return mc;
}

// object 2804
float4 PS_DDMaterialWaterDepth(MATERIAL_OUTPUT I, bool isfrontface : SV_IsFrontFace = true) : SV_TARGET
{
    return {0, 0, 0, 0};
}

// object 2805
float4 PS_DDMaterialStdEstWater(MATERIAL_OUTPUT I, bool isfrontface : SV_IsFrontFace = true) : SV_TARGET
{
    MATERIAL_CONTEXT mc = createMaterialContext(I, isfrontface);
    mc = FLightMask(mc);
    mc = FAmbientMask(mc);
    mc = FOcclusion(mc);
    mc = FBump(mc);
    mc.transparency = FTransparency(mc);
    mc = FDDScrAlbedo(mc);
    mc.shininess = FShininess(mc);
    mc = FLighting(mc);
    mc = FDiffuse(mc);
    mc = FSpecular(mc);
    mc.diffuse += FEmission(mc);
    mc = FDistortion(mc);
    return FFinalCombiner(mc);
}

// object 2806
float4 PS_DDDeferredLighting_GBufferPassScrWater(MATERIAL_OUTPUT_EX I, bool isfrontface : SV_IsFrontFace = true) : SV_TARGET
{
    MATERIAL_CONTEXT mc = createMaterialContextExEst(I, isfrontface);
    mc = FBump(mc);
    mc.transparency = FTransparency(mc);
    mc = FDDScrAlbedo(mc);
    mc.shininess = FShininess(mc);
    float4 o = FFinalCombinerNoFog(mc);
    return FDeferredLightingEncodeParameter(mc, o);
}

// object 2807
DIFERRED_LIGHTING_MRT PS_DDDeferredLighting_GBufferPassMRTScrWater(MATERIAL_OUTPUT_EX I, bool isfrontface : SV_IsFrontFace = true)
{
    MATERIAL_CONTEXT mc = createMaterialContextExEst(I, isfrontface);
    mc = FBump(mc);
    mc.transparency = FTransparency(mc);
    mc = FDDScrAlbedo(mc);
    mc.shininess = FShininess(mc);
    float4 o = FFinalCombinerNoFog(mc);
    return FDeferredLightingEncodeParameterMRT(mc, o);
}

// object 2808
RSM_OUTPUT PS_DDReflectiveShadowMapScrWater(MATERIAL_OUTPUT_EX I, bool isfrontface : SV_IsFrontFace = true)
{
    MATERIAL_CONTEXT mc = createMaterialContextExEst(I, isfrontface);
    mc = FBump(mc);
    mc.transparency = FTransparency(mc);
    mc = FDDScrAlbedo(mc);
    float4 o = FFinalCombinerNoFog(mc);
    return FEncodeRSMParameter(mc, o);
}

// object 2809
MATERIAL_CONTEXT FDDMaterialAlbedo(MATERIAL_CONTEXT mc, float3 lposition) : DDAlbedo
{
    return FAlbedo(mc);
}

// object 2810
MATERIAL_CONTEXT FDDMaterialAlbedoFreeze(MATERIAL_CONTEXT mc, float3 lposition) : DDAlbedo
{
    mc = FAlbedo(mc);
    float4 frzCol = tDDMaterialAlbedoMapEx.Sample(SSAlbedoMap, FUVAlbedoMap(mc) * fDDMaterialUV.z + fDDMaterialUV.xy);
    mc.albedo = lerp(float4(mc.albedo, 1.0), frzCol, fDDMaterialFactor.x * frzCol.w);
    return mc;
}

// object 2811
MATERIAL_CONTEXT FDDMaterialAlbedoOil(MATERIAL_CONTEXT mc, float3 lposition) : DDAlbedo
{
    mc = FAlbedo(mc);
    float4 oilCol = tDDMaterialAlbedoMapEx.Sample(SSAlbedoMap, FUVAlbedoMap(mc) * fDDMaterialUV.z + fDDMaterialUV.xy);
    mc.albedo = lerp(float4(mc.albedo, 1.0), oilCol, fDDMaterialFactor.x * oilCol.w);
    return mc;
}

// object 2812
MATERIAL_CONTEXT FDDMaterialBump(MATERIAL_CONTEXT mc, float3 lposition) : DDBump
{
    return FBump(mc);
}

// object 2813
MATERIAL_CONTEXT FDDMaterialBumpFreeze(MATERIAL_CONTEXT mc, float3 lposition) : DDBump
{
    mc = FBump(mc);
    if (fDDMaterialFactor.y == 0.0)
    {
        return mc;
    }
    float2 tv_base = tNormalMap.Sample(SSNormalMap, FUVNormalMap(mc)).xy;
    float2 tv_freeze_base = tDDMaterialNormalMapEx.Sample(SSNormalMap, FUVNormalMap(mc) * fDDMaterialUV.z + fDDMaterialUV.xy).xy;
    float2 dm = tDetailNormalMap.Sample(SSDetailNormalMap, FUVDetailNormalMap(mc)).xy;
    float2 tv = tv_base + tv_freeze_base * fDDMaterialFactor.y + dm * fDetailNormalPower;
    float3 tN = float3(tv, sqrt(saturate(1.0 - tv.x * tv.x - tv.y * tv.y)));
    mc.normal = normalize(mc.tangent * tN.x + mc.binormal * tN.y + mc.normal * tN.z);
    mc.reflect_dir = reflect(mc.eye_dir, mc.normal);
    return mc;
}

// object 2814
MATERIAL_CONTEXT FDDMaterialBumpOil(MATERIAL_CONTEXT mc, float3 lposition) : DDBump
{
    float2 tv_base = tNormalMap.Sample(SSNormalMap, FUVNormalMap(mc)).xy;
    float2 tv_oil_base = tDDMaterialNormalMapEx.Sample(SSNormalMap, FUVAlbedoMap(mc) * fDDMaterialUV.z + fDDMaterialUV.xy).xy;
    float2 dm = tDetailNormalMap.Sample(SSDetailNormalMap, FUVDetailNormalMap(mc)).xy;
    float2 tv = tv_base + tv_oil_base * fDDMaterialFactor.y + dm * fDetailNormalPower;
    float3 tN = float3(tv, sqrt(saturate(1.0 - tv.x * tv.x - tv.y * tv.y)));
    mc.normal = normalize(mc.tangent * tN.x + mc.binormal * tN.y + mc.normal * tN.z);
    mc.reflect_dir = reflect(mc.eye_dir, mc.normal);
    return mc;
}

// object 2815
MATERIAL_CONTEXT FDDMaterialSpecular(MATERIAL_CONTEXT mc, float3 lposition) : DDSpecular
{
    return FSpecular(mc);
}

// object 2816
MATERIAL_CONTEXT FDDMaterialSpecularFreeze(MATERIAL_CONTEXT mc, float3 lposition) : DDSpecular
{
    float3 specular = mc.specular;
    mc = FSpecular(mc);
    if (fDDMaterialFactor.z == 0.0)
    {
        return mc;
    }
    float3 base_reflect = FReflect(mc);
    float occlusion = 1 - max(mc.light_mask.x, mc.light_mask.y);
    float3 blend_env_color = tDDMaterialEnvMapEx.Sample(SSEnvMap, mc.reflect_dir).xyz;
    float3 env_color = float3(1, 1, 1) + blend_env_color * fDDMaterialFactor.z;
    float3 h = normalize(float3(0, 1, 0) - mc.eye_dir);
    float3 color = float3(1, 1, 1) * pow(max(dot(mc.normal, h), 1e-5), mc.shininess);
    color += float3(0.5, 0.5, 0.5);
    float3 freeze_reflect = env_color * (lerp(1, occlusion, fEnvMapMask) + color);
    float3 reflect = base_reflect + freeze_reflect * fDDMaterialFactor.z;
    float4 blend_specular_color = tDDMaterialAlbedoMapEx.Sample(SSAlbedoMap, FUVAlbedoMap(mc) * fDDMaterialUV.z + fDDMaterialUV.xy);
    float3 freeze_specular = (specular + reflect) * FChannelSpecularMap(blend_specular_color).xyz * mc.occlusion;
    mc.specular = mc.specular + freeze_specular * fDDMaterialFactor.z;
    float freeze_fresnel_factor = lerp(fFresnelSchlick, 1.0, fDDMaterialFactor.z);
    mc.fresnel = freeze_fresnel_factor + (1 - freeze_fresnel_factor) * pow(1 - dot(mc.normal, -mc.eye_dir), 5);
    return mc;
}

// object 2817
MATERIAL_CONTEXT FDDMaterialSpecularOil(MATERIAL_CONTEXT mc, float3 lposition) : DDSpecular
{
    float3 specular = mc.specular;
    mc = FSpecular(mc);
    float3 base_reflect = FReflect(mc);
    float occlusion = 1 - max(mc.light_mask.x, mc.light_mask.y);
    float3 h = normalize(float3(0, 1, 0) - mc.eye_dir);
    float3 color = float3(13, 13, 13) * pow(max(dot(mc.normal, h), 1e-5), mc.shininess);
    color += float3(2, 2, 2);
    float3 oil_reflect = float3(0.5, 0.5, 0.5) * (lerp(1, occlusion, fEnvMapMask) + color);
    float3 reflect = base_reflect + oil_reflect * fDDMaterialFactor.z;
    float4 blend_specular_color = tDDMaterialSpecularMapEx.Sample(SSSpecularMap, FUVAlbedoMap(mc) * fDDMaterialUV.z + fDDMaterialUV.xy);
    float3 oil_specular = (specular + reflect) * FChannelSpecularMap(blend_specular_color).xyz * mc.occlusion;
    mc.specular = mc.specular + oil_specular * fDDMaterialFactor.z;
    float oil_fresnel_factor = lerp(fFresnelSchlick, 1.0, fDDMaterialFactor.z);
    mc.fresnel = oil_fresnel_factor + (1 - oil_fresnel_factor) * pow(1 - dot(mc.normal, -mc.eye_dir), 5);
    return mc;
}

// object 2818
float4 FDDMaterialFinalCombiner(MATERIAL_CONTEXT mc) : DDFinalCombiner
{
    return FFinalCombiner(mc);
}

// object 2819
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

// object 2820
float4 PS_DDMaterialStdEstObj(DD_MATERIAL_OUTPUT I, bool isfrontface : SV_IsFrontFace = true) : SV_TARGET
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

// object 2821
float4 PS_DDDeferredLighting_GBufferPassObj(DD_MATERIAL_OUTPUT I, bool isfrontface : SV_IsFrontFace = true) : SV_TARGET
{
    MATERIAL_CONTEXT mc = createDDMaterialContext(I, isfrontface);
    mc = FBump(mc);
    mc = FAlbedo(mc);
    mc.transparency = FTransparency(mc);
    mc.shininess = FShininess(mc);
    mc = FAppClip(mc, I.lposition);
    mc.transparency = saturate(mc.transparency - 1.0 / 255.0 / 2.0);
    float4 o = FFinalCombinerNoFog(mc);
    return FDeferredLightingEncodeParameter(mc, o);
}

// object 2822
DIFERRED_LIGHTING_MRT PS_DDDeferredLighting_GBufferPassMRTObj(DD_MATERIAL_OUTPUT I, bool isfrontface : SV_IsFrontFace = true)
{
    MATERIAL_CONTEXT mc = createDDMaterialContext(I, isfrontface);
    mc = FBump(mc);
    mc = FAlbedo(mc);
    mc.transparency = FTransparency(mc);
    mc.shininess = FShininess(mc);
    mc = FAppClip(mc, I.lposition);
    float4 o = FFinalCombinerNoFog(mc);
    return FDeferredLightingEncodeParameterMRT(mc, o);
}

// object 2823
float4 PS_DDMaterialStdEstVfx(MATERIAL_OUTPUT_EX I, bool isfrontface : SV_IsFrontFace = true) : SV_TARGET
{
    MATERIAL_CONTEXT mc = createMaterialContextExEst(I, isfrontface);
    mc = FLightMask(mc);
    mc = FAmbientMask(mc);
    mc = FOcclusion(mc);
    mc = FBump(mc);
    mc = FAlbedo(mc);
    mc.transparency = FTransparency(mc);
    mc.shininess = FShininess(mc);
    mc = FLighting(mc);
    mc = FDiffuse(mc);
    mc = FSpecular(mc);
    mc.diffuse += FEmission(mc);
    mc = FDistortion(mc);
    return FFinalCombiner(mc);
}

// object 2824
float4 PS_DDDeferredLighting_GBufferPassVfx(MATERIAL_OUTPUT_EX I, bool isfrontface : SV_IsFrontFace = true) : SV_TARGET
{
    MATERIAL_CONTEXT mc = createMaterialContextExEst(I, isfrontface);
    mc = FBump(mc);
    mc = FAlbedo(mc);
    mc.transparency = FTransparency(mc);
    mc.shininess = FShininess(mc);
    float4 o = FFinalCombinerNoFog(mc);
    return FDeferredLightingEncodeParameter(mc, o);
}

// object 2825
DIFERRED_LIGHTING_MRT PS_DDDeferredLighting_GBufferPassMRTVfx(MATERIAL_OUTPUT_EX I, bool isfrontface : SV_IsFrontFace = true)
{
    MATERIAL_CONTEXT mc = createMaterialContextExEst(I, isfrontface);
    mc = FBump(mc);
    mc = FAlbedo(mc);
    mc.transparency = FTransparency(mc);
    mc.shininess = FShininess(mc);
    float4 o = FFinalCombinerNoFog(mc);
    return FDeferredLightingEncodeParameterMRT(mc, o);
}

// object 2826
RSM_OUTPUT PS_DDReflectiveShadowMapVfx(MATERIAL_OUTPUT_EX I, bool isfrontface : SV_IsFrontFace = true)
{
    MATERIAL_CONTEXT mc = createMaterialContextExEst(I, isfrontface);
    mc = FBump(mc);
    mc = FAlbedo(mc);
    mc.transparency = FTransparency(mc);
    float4 o = FFinalCombinerNoFog(mc);
    return FEncodeRSMParameter(mc, o);
}

// object 2827
int getDivideIndex(int index)
{
    int div4 = index / 4;
    int no = index - div4 * 4;
    float4 ret = fJointConvertTable[div4] * xyzwSepalate[no];
    return ret.x + ret.y + ret.z + ret.w;
}

// object 2828
void FConvertEnvelopeWorldCoordinate(out float3 wpos, out float3 wn, out float3 wt, out float3 wb, WORLD_COORDINATE_INPUT param)
{
    {
        param.joints[0] = getDivideIndex(param.joints[0]);
        param.joints[1] = getDivideIndex(param.joints[1]);
        param.joints[2] = getDivideIndex(param.joints[2]);
        param.joints[3] = getDivideIndex(param.joints[3]);
        param.joints[4] = getDivideIndex(param.joints[4]);
        param.joints[5] = getDivideIndex(param.joints[5]);
        param.joints[6] = getDivideIndex(param.joints[6]);
        param.joints[7] = getDivideIndex(param.joints[7]);
        float3x4 wmat = FWorldMatrix(param);
        float3 decodeOffset = float3(fDecodeQuant.x, fDecodeQuant.y, fDecodeQuant.z);
        float3 decodeScale = float3(fDecodeQuant.w, fDecodeQuant.w, fDecodeQuant.w);
        float3 encodeOffset = float3(fEncodeQuant.x, fEncodeQuant.y, fEncodeQuant.z);
        float3 encodeScale = float3(fEncodeQuant.w, fEncodeQuant.w, fEncodeQuant.w);
        float3 localPos = param.position;
        localPos = localPos * decodeScale + decodeOffset;
        localPos = (localPos - encodeOffset) * encodeScale;
        wpos = mul(wmat, float4(localPos, 1));
        wn = mul(wmat, float4(param.normal, 0));
        wt = mul(wmat, float4(param.tangent.xyz, 0));
        wb = cross(wt, wn) * param.tangent.w;
    }
}

// object 2829
float2 FBrowserFontCalcUV(float3 uv)
{
    return float2(uv.x, uv.y);
}

// object 2830
float4 FBrowserFontTextureSampling(float4 color, float2 uv, float tex_idx)
{
    float pixel;
    if (tex_idx < 0.5)
    {
        pixel = tBaseMap.Sample(SSLinear, uv).w;
    }
    else
        if (tex_idx < 1.5)
        {
            pixel = tDepthMap.Sample(SSLinear, uv).w;
        }
        else
            if (tex_idx < 2.5)
            {
                pixel = tTestMap.Sample(SSLinear, uv).w;
            }
            else
                if (tex_idx < 3.5)
                {
                    pixel = tBlendMap.Sample(SSLinear, uv).w;
                }
                else
                    if (tex_idx < 4.5)
                    {
                        pixel = tReductionBlendMap.Sample(SSLinear, uv).w;
                    }
                    else
                        if (tex_idx < 5.5)
                        {
                            pixel = tOcclusionDepth.Sample(SSLinear, uv).w;
                        }
                        else
                            if (tex_idx < 6.5)
                            {
                                pixel = tVertexPositionMap.Sample(SSLinear, uv).w;
                            }
                            else
                                if (tex_idx < 7.5)
                                {
                                    pixel = tVertexPositionSubMap.Sample(SSLinear, uv).w;
                                }
    return float4(color.xyz, pixel);
}

// object 2831
BROWSER_FONT_OUTPUT VS_BrowserFont(float3 position : Position, float2 texcoord : TexCoord, float4 color : Color)
{
    BROWSER_FONT_OUTPUT O = (BROWSER_FONT_OUTPUT)0;
    O.position = float4(position.xy, 0.0, 1.0);
    O.texcoord = float3(texcoord, position.z);
    O.color = color;
    return O;
}

// object 2832
float4 PS_BrowserFont(BROWSER_FONT_OUTPUT I) : SV_TARGET
{
    float2 uv = FBrowserFontCalcUV(I.texcoord);
    float4 Color = FBrowserFontTextureSampling(I.color, uv, I.texcoord.z);
    return Color;
}

// object 2833
BROWSER_FONT_OUTPUT VS_BrowserBase(float3 position : Position, float2 texcoord : TexCoord, float4 color : Color)
{
    BROWSER_FONT_OUTPUT O = (BROWSER_FONT_OUTPUT)0;
    O.position = float4(position.xy, 0.0, 1.0);
    O.texcoord = float3(texcoord, position.z);
    O.color = color;
    return O;
}

// object 2834
float4 PS_BrowserBase(BROWSER_FONT_OUTPUT I) : SV_TARGET
{
    float2 uv = FBrowserFontCalcUV(I.texcoord);
    float4 Color = tBaseMap.Sample(SSLinear, uv);
    return Color;
}


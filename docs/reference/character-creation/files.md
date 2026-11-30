# Character creation files

Every loose file of the editor's resource classes in the client's raw tree (`nativePC/rom/`, build 02030004), by path pattern (digits folded to `N`), and the palettes' common head read through its [DWARF](../glossary.md#dwarf) layout ([Character creation](../../explanation/features/character-creation.md)).

Generated from the client's files; do not edit by hand.

## By class and path

<!-- feature:character-creation-files begin -->
| Class | Extension | Loose files | Path pattern | Files |
| --- | --- | --- | --- | --- |
| rCharacterEdit | `.edt` | 610 | `npc/nNNNN/obj/np/npNNNNNN/edit/nNNNN_NN.edt` | 392 |
|  |  |  | `event/stNNNN/stNNNNevNNN/obj/np/npNNNNNN/edit/nNNNN_NN.edt` | 163 |
|  |  |  | `character_edit/obj/pl/plNNNNNN/edit/preset/body/body_NNNN_NN.edt` | 30 |
|  |  |  | `human_enemy_edit_NN/param/hmem/edit/NN/hmem_m_NN.edt` | 18 |
|  |  |  | `human_enemy_edit_NN/param/hmem/edit/NN/hmem_f_NN.edt` | 5 |
|  |  |  | `character_edit_common/obj/pl/plNNNNNN/edit/preset/body/human_f_preset.edt` | 1 |
|  |  |  | `character_edit_common/obj/pl/plNNNNNN/edit/preset/body/human_m_preset.edt` | 1 |
| rCharacterEditCameraParam | `.cecp` | 1 | `character_edit_select/ui/NN_edit/camera_param.cecp` | 1 |
| rCharacterEditColorDef | `.edt_color_def` | 3 | `character_edit_common/obj/pl/plNNNNNN/edit/palette/common/color_hair.edt_color_def` | 1 |
|  |  |  | `character_edit_common/obj/pl/plNNNNNN/edit/palette/common/color_makeup.edt_color_def` | 1 |
|  |  |  | `character_edit_common/obj/pl/plNNNNNN/edit/palette/common/color_skin.edt_color_def` | 1 |
| rCharacterEditModelPalette | `.edt_mod_pal` | 6 | `character_edit_common/obj/pl/plNNNNNN/edit/palette/np/npc_beard.edt_mod_pal` | 1 |
|  |  |  | `character_edit_common/obj/pl/plNNNNNN/edit/palette/np/npc_hair.edt_mod_pal` | 1 |
|  |  |  | `character_edit_common/obj/pl/plNNNNNN/edit/palette/np_one/npc_one_beard.edt_mod_pal` | 1 |
|  |  |  | `character_edit_common/obj/pl/plNNNNNN/edit/palette/np_one/npc_one_hair.edt_mod_pal` | 1 |
|  |  |  | `character_edit_common/obj/pl/plNNNNNN/edit/palette/pl/pl_beard.edt_mod_pal` | 1 |
|  |  |  | `character_edit_common/obj/pl/plNNNNNN/edit/palette/pl/pl_hair.edt_mod_pal` | 1 |
| rCharacterEditMuscle | `.edt_muscle` | 2 | `character_edit_common/obj/pl/plNNNNNN/edit/preset/body/human_f_muscle.edt_muscle` | 1 |
|  |  |  | `character_edit_common/obj/pl/plNNNNNN/edit/preset/body/human_m_muscle.edt_muscle` | 1 |
| rCharacterEditPresetPalette | `.edt_pset_pal` | 3 | `character_edit_common/obj/pl/plNNNNNN/edit/palette/common/preset_eye.edt_pset_pal` | 1 |
|  |  |  | `character_edit_common/obj/pl/plNNNNNN/edit/palette/common/preset_mouth.edt_pset_pal` | 1 |
|  |  |  | `character_edit_common/obj/pl/plNNNNNN/edit/palette/common/preset_nose.edt_pset_pal` | 1 |
| rCharacterEditTexturePalette | `.edt_tex_pal` | 7 | `character_edit_common/obj/pl/plNNNNNN/edit/palette/common/eyebrow.edt_tex_pal` | 1 |
|  |  |  | `character_edit_common/obj/pl/plNNNNNN/edit/palette/np/npc_makeup.edt_tex_pal` | 1 |
|  |  |  | `character_edit_common/obj/pl/plNNNNNN/edit/palette/np/npc_scar.edt_tex_pal` | 1 |
|  |  |  | `character_edit_common/obj/pl/plNNNNNN/edit/palette/np_one/npc_one_makeup.edt_tex_pal` | 1 |
|  |  |  | `character_edit_common/obj/pl/plNNNNNN/edit/palette/np_one/npc_one_scar.edt_tex_pal` | 1 |
|  |  |  | `character_edit_common/obj/pl/plNNNNNN/edit/palette/pl/pl_makeup.edt_tex_pal` | 1 |
|  |  |  | `character_edit_common/obj/pl/plNNNNNN/edit/palette/pl/pl_scar.edt_tex_pal` | 1 |
| rCharacterEditVoicePalette | `.edt_voice_pal` | 4 | `character_edit_common/obj/pl/plNNNNNN/edit/palette/common/hm_f.edt_voice_pal` | 1 |
|  |  |  | `character_edit_common/obj/pl/plNNNNNN/edit/palette/common/hm_m.edt_voice_pal` | 1 |
|  |  |  | `character_edit_common/obj/pl/plNNNNNN/edit/palette/common/pw_f.edt_voice_pal` | 1 |
|  |  |  | `character_edit_common/obj/pl/plNNNNNN/edit/palette/common/pw_m.edt_voice_pal` | 1 |
| rFacialEditJointPreset | `.fedt_jntpreset` | 625 | `event/stNNNN/stNNNNevNNN/obj/pl/plNNNNNN/edit/preset/face/noseN.fedt_jntpreset` | 77 |
|  |  |  | `event/stNNNN/stNNNNevNNN/obj/pl/plNNNNNN/edit/preset/face/eyeN.fedt_jntpreset` | 67 |
|  |  |  | `event/stNNNN/stNNNNevNNN/obj/pl/plNNNNNN/edit/preset/face/mouthN.fedt_jntpreset` | 65 |
|  |  |  | `event/stNNNN/stNNNNevNNN/obj/pl/plNNNNNN/edit/preset/face/eyeNN.fedt_jntpreset` | 60 |
|  |  |  | `event/stNNNN/stNNNNevNNN/obj/pl/plNNNNNN/edit/preset/face/noseNN.fedt_jntpreset` | 52 |
|  |  |  | `event/stNNNN/stNNNNevNNN/obj/pl/plNNNNNN/edit/preset/face/mouthNN.fedt_jntpreset` | 51 |
|  |  |  | `character_edit/obj/pl/plNNNNNN/edit/preset/face/eyeNN.fedt_jntpreset` | 26 |
|  |  |  | `character_edit_facial/obj/pl/plNNNNNN/edit/preset/face/eyeNN.fedt_jntpreset` | 26 |
|  |  |  | `edit/eyeNN_fedt_jntpreset/obj/pl/plNNNNNN/edit/preset/face/eyeNN.fedt_jntpreset` | 26 |
|  |  |  | `character_edit/obj/pl/plNNNNNN/edit/preset/face/mouthNN.fedt_jntpreset` | 14 |
|  |  |  | `character_edit/obj/pl/plNNNNNN/edit/preset/face/noseNN.fedt_jntpreset` | 14 |
|  |  |  | `character_edit_facial/obj/pl/plNNNNNN/edit/preset/face/mouthNN.fedt_jntpreset` | 14 |
|  |  |  | `character_edit_facial/obj/pl/plNNNNNN/edit/preset/face/noseNN.fedt_jntpreset` | 14 |
|  |  |  | `edit/mouthNN_fedt_jntpreset/obj/pl/plNNNNNN/edit/preset/face/mouthNN.fedt_jntpreset` | 14 |
|  |  |  | `edit/noseNN_fedt_jntpreset/obj/pl/plNNNNNN/edit/preset/face/noseNN.fedt_jntpreset` | 14 |
|  |  |  | `character_edit/obj/pl/plNNNNNN/edit/preset/face/eyeN.fedt_jntpreset` | 10 |
|  |  |  | `character_edit/obj/pl/plNNNNNN/edit/preset/face/mouthN.fedt_jntpreset` | 10 |
|  |  |  | `character_edit/obj/pl/plNNNNNN/edit/preset/face/noseN.fedt_jntpreset` | 10 |
|  |  |  | `character_edit_facial/obj/pl/plNNNNNN/edit/preset/face/eyeN.fedt_jntpreset` | 10 |
|  |  |  | `character_edit_facial/obj/pl/plNNNNNN/edit/preset/face/mouthN.fedt_jntpreset` | 10 |
|  |  |  | `character_edit_facial/obj/pl/plNNNNNN/edit/preset/face/noseN.fedt_jntpreset` | 10 |
|  |  |  | `edit/eyeN_fedt_jntpreset/obj/pl/plNNNNNN/edit/preset/face/eyeN.fedt_jntpreset` | 10 |
|  |  |  | `edit/mouthN_fedt_jntpreset/obj/pl/plNNNNNN/edit/preset/face/mouthN.fedt_jntpreset` | 10 |
|  |  |  | `edit/noseN_fedt_jntpreset/obj/pl/plNNNNNN/edit/preset/face/noseN.fedt_jntpreset` | 10 |
|  |  |  | `character_edit_common/obj/pl/plNNNNNN/edit/preset/face/facial_normal_joint.fedt_jntpreset` | 1 |
| rTexDetailEdit | `.tde` | 1 | `base/etc/ddo_texture_detail.tde` | 1 |
| rEditStageParam | `.esp` | 1 | `character_edit_select/scr/ce/edit_stage.esp` | 1 |
<!-- feature:character-creation-files end -->

## The palettes

Each file under `character_edit_common/obj/pl/pl000000/edit/palette/`, version 34: the records, their size on disk, and the common head every record starts with (`cCharacterEditPaletteBase::loadData`: `u32 mIconNo`, `u32 mReleaseVersion`, `u32 mFlag`). Every `mIconNo` is 0.

| File | Records | Bytes each | `mFlag` | `mReleaseVersion` |
| --- | --- | --- | --- | --- |
| `common/color_hair.edt_color_def` | 130 | 45 | 0: 130 | 256: 70, 258: 40, 512: 20 |
| `common/color_makeup.edt_color_def` | 90 | 45 | 0: 90 | 256: 70, 258: 20 |
| `common/color_skin.edt_color_def` | 95 | 45 | 0: 95 | 256: 60, 512: 35 |
| `common/eyebrow.edt_tex_pal` | 28 | 28 | 0: 28 | 256: 15, 257: 13 |
| `common/hm_f.edt_voice_pal`, `hm_m` | 12 each | 22 | 0 | 256: 12 |
| `common/pw_f.edt_voice_pal`, `pw_m` | 9 each | 22 | 0 | 256: 7, 512: 2 |
| `common/preset_eye.edt_pset_pal` | 36 | 24 | 0: 36 | 256: 20, 257: 16 |
| `common/preset_mouth.edt_pset_pal`, `preset_nose` | 24 each | 24 | 0 | 256: 15, 257: 9 |
| `np/npc_beard.edt_mod_pal` | 25 | 28 | 0: 25 | 256: 19, 512: 6 |
| `np/npc_hair.edt_mod_pal` | 25 | 28 | 0: 25 | 256: 13, 512: 12 |
| `np/npc_makeup.edt_tex_pal` | 26 | 28 | 0: 26 | 256: 15, 512: 11 |
| `np/npc_scar.edt_tex_pal` | 28 | 28 | 0: 28 | 256: 15, 512: 13 |
| `np_one/npc_one_beard.edt_mod_pal` | 26 | 28 | 0: 26 | 256: 20, 512: 6 |
| `np_one/npc_one_hair.edt_mod_pal` | 91 | 28 | 0: 91 | 256: 64, 512: 27 |
| `np_one/npc_one_makeup.edt_tex_pal` | 27 | 28 | 0: 27 | 256: 16, 512: 11 |
| `np_one/npc_one_scar.edt_tex_pal` | 28 | 28 | 0: 28 | 256: 15, 512: 13 |
| `pl/pl_beard.edt_mod_pal` | 25 | 28 | 0: 25 | 256: 19, 512: 6 |
| `pl/pl_hair.edt_mod_pal` | 76 | 28 | 0: 72, 16 (`FLAG_IS_AVAILABLE_REWARD`): 4 | 256: 48, 257: 8, 258: 6, 512: 14 |
| `pl/pl_makeup.edt_tex_pal` | 26 | 28 | 0: 26 | 256: 15, 257: 3, 512: 8 |
| `pl/pl_scar.edt_tex_pal` | 23 | 28 | 0: 23 | 256: 15, 512: 8 |

## The edit files

| Measure | Count |
| --- | --- |
| `.edt` files | 610 |
| NPC folders `npc/n<4>/` with an edit file | 392, each with one file, `n<4>_00.edt` named by its folder's NPC |
| Edit files in event archives | 163, for 61 NPCs, all also under `npc/` |

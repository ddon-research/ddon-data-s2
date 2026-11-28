---
icon: lucide/table
---

# Game data tables

The game's parameter tables, most of them `rTbl2` tables of one record type ([rTbl2](../../formats/rtbl2.md)): damage and level adjustments, crafting, character-editor palettes, enemy levels and scales, jobs, items and many more. 112 classes (resource graph, 2026-11-28), the largest category.

| Class | Extension | Status | Purpose |
| --- | --- | --- | --- |
| [rActorLight](rActorLight.md) | `.ali` | reconstructed | Character point lights per stage (an `rTable`) |
| [rAdjLimitParam](rAdjLimitParam.md) | `.alp` | reconstructed | Bounds of the damage formula's adjustments |
| [rAdjustParam](rAdjustParam.md) | `.ajp` | reconstructed | Player adjustment factors, one `f32` per record |
| [rAnimalData](rAnimalData.md) | `.aml` | reconstructed | Animal positions and angles in the player's room |
| [rAttackParam](rAttackParam.md) | `.atk` | reconstructed | Per-attack power, reactions, ailments, guard and effects |
| [rBitTable](rBitTable.md) | `.btb` | reconstructed | Per-enemy bit sets keyed by command type |
| [rBlowSaveEmLvParam](rBlowSaveEmLvParam.md) | `.blow_save` | reconstructed | Blow-damage save rate per enemy level |
| [rCalcDamageAtdmAdj](rCalcDamageAtdmAdj.md) | `.cda` | reconstructed | Damage adjustment curve by rate key |
| [rCalcDamageAtdmAdjRate](rCalcDamageAtdmAdjRate.md) | `.cdarate` | reconstructed | Rate keys scaling the damage adjustment |
| [rCalcDamageLvAdj](rCalcDamageLvAdj.md) | `.cdl` | reconstructed | Damage adjustment by level difference |
| [rCatchInfoParam](rCatchInfoParam.md) | `.cip` | reconstructed | Catch and grab behaviour per model |
| [rCaughtDamageRateRefTbl](rCaughtDamageRateRefTbl.md) | `.cdrr` | reconstructed | Index into the caught-damage rates |
| [rCaughtDamageRateTbl](rCaughtDamageRateTbl.md) | `.cdrt` | reconstructed | Damage rates while caught |
| [rCharacterEditColorDef](rCharacterEditColorDef.md) | `.edt_color_def` | reconstructed | Editor colour palettes (hair, make-up, skin) |
| [rCharacterEditModelPalette](rCharacterEditModelPalette.md) | `.edt_mod_pal` | reconstructed | Editor model choices, each naming an `rModel` |
| [rCharacterEditMuscle](rCharacterEditMuscle.md) | `.edt_muscle` | reconstructed | Editor body-shape vectors per sex |
| [rCharacterEditPresetPalette](rCharacterEditPresetPalette.md) | `.edt_pset_pal` | reconstructed | Editor face-part presets |
| [rCharacterEditTexturePalette](rCharacterEditTexturePalette.md) | `.edt_tex_pal` | reconstructed | Editor texture choices, each naming an `rTexture` |
| [rCharacterEditVoicePalette](rCharacterEditVoicePalette.md) | `.edt_voice_pal` | reconstructed | Editor voice choices |

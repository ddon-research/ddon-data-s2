# Character edit palettes

What the character editor offers and where the choices come from: each list of hair styles, beards, faces, make-up, scars, colours and voices is a small file of its own, and every entry in it points at the model, texture or preset it applies. For readers who know [how a character is made](../features/character-creation.md); this page follows the palette files that page names.

!!! note "Evidence"
    The classes and fields are [DWARF](../../reference/glossary.md#dwarf)'s; the values are the [PC client](../../reference/glossary.md#pc-client) 02030004's files under `character_edit_common/obj/pl/pl000000/edit/`, decoded the way each class's load reads them; item names are `itemlist.ipa`'s. No game code beyond the loads reads these fields in `recompilation/`, so what an entry's flags do is *[inferred](../../reference/glossary.md#inferred)* from the members' names on the class pages.

## One base, six kinds of entry

Every palette entry derives from [cCharacterEditPaletteBase](../../reference/data-classes/game-data-tables/cCharacterEditPaletteBase.md): an icon, the game version that releases the entry, and flags. That base is what makes a list a palette: the editor can show any of them as a grid of icons and hide what a version has not released yet *(inferred from the names)*. Each kind then adds what it applies:

| Palette | Files | Entries | An entry adds |
| --- | --- | --- | --- |
| [rCharacterEditModelPalette](../../reference/resource-classes/game-data-tables/rCharacterEditModelPalette.md) | `pl_hair`, `pl_beard`, `npc_hair`, `npc_beard`, `npc_one_hair`, `npc_one_beard` | 268 | a model ([rModel](../../reference/resource-classes/model-and-mesh/rModel.md)) and whether the random button may pick it |
| [rCharacterEditTexturePalette](../../reference/resource-classes/game-data-tables/rCharacterEditTexturePalette.md) | `eyebrow`, `pl_makeup`, `pl_scar` and the NPC twins | 186 | a texture ([rTexture](../../reference/resource-classes/texture-and-material/rTexture.md)) and the random flag |
| [rCharacterEditPresetPalette](../../reference/resource-classes/game-data-tables/rCharacterEditPresetPalette.md) | `preset_eye`, `preset_nose`, `preset_mouth` | 84 | a facial joint preset (`rFacialEditJointPreset`) |
| [rCharacterEditColorDef](../../reference/resource-classes/game-data-tables/rCharacterEditColorDef.md) | `color_hair`, `color_makeup`, `color_skin` | 315 | the colour for the model and the colour of its swatch |
| [rCharacterEditVoicePalette](../../reference/resource-classes/game-data-tables/rCharacterEditVoicePalette.md) | `hm_m`, `hm_f`, `pw_m`, `pw_f` | 42 | a voice number, flags and a name |
| [rEquipPresetPalette](../../reference/resource-classes/game-data-tables/rEquipPresetPalette.md) | `pl_`, `pw_`, `salon_equipPresetPalette` | 7 | a preset outfit's tag, option and icon |

The file names carry the audience. `pl_` lists are the player's, `npc_` lists hold what NPCs are built from, and `npc_one_` lists are longer (91 hair models against the player's 76) *(what "one" marks: not established)*; the voice lists split the Arisen (`hm_`) from [pawns](../../reference/glossary.md#pawn) (`pw_`), up to twelve voices a list.

## Shape: sliders, not lists

Not every choice is a palette. [rCharacterEditMuscle](../../reference/resource-classes/game-data-tables/rCharacterEditMuscle.md) holds 22 records for each body, female and male, one per joint *(inferred)*, and in each three scales: where it goes as the fat slider rises, as it falls, and as the muscle slider rises. The editor blends between them by the slider's value *(inferred from the names)*, which is how one skeleton covers every build.

## Preview outfits

The editor dresses the character it shows. [rEquipPreset](../../reference/resource-classes/game-data-tables/rEquipPreset.md) files hold ten item ids each, one per equipment slot, and resolve through the item list: `job01` dresses the Fighter ("Benefit Sword", "Benefit Shield", "Benefit Helm", ...), `coordinate02` a plain outfit ("Tunic", "Emblem Belt"). The 21 files, copies in several archives included, cover the nine jobs `job01` to `job09` and four "coordinate" looks; the preset palettes then list which outfits the player, pawn and salon screens offer.

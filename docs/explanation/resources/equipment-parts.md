# Equipment parts

How an item becomes something a character wears: the catalogue record, the archive of its model, the montage that assembles the piece and says what it covers, the part numbers that switch the body's own meshes off beneath it, and the material controller that colours the result. For readers who know the [resource lifecycle](lifecycle.md); what the game does with items around this (bags, storages, crafting) is on [Items, equipment and crafting](../features/items.md).

!!! note "Evidence"
    The classes and members are [DWARF](../../reference/glossary.md#dwarf)'s; the reads are the export's bodies (`rItemList`'s accessors, `rPlPartsInfo::load`) and, where those are [stubs](../../reference/glossary.md#stub) (bodies not recovered), the game's code read directly (`rPlPartsInfo::setParts`, `rEquipPartsInfo::setEquipPartsDispFlag`, `rDDOModelMontage::getHideInfo`). The counts are the files of the [PC client](../../reference/glossary.md#pc-client), build 02030004. Each class page marks what rests on a name alone as *[inferred](../../reference/glossary.md#inferred)*.

## From an item to a model

Every piece of equipment is a record of [rItemList](../../reference/resource-classes/game-data-other/rItemList.md), and the record says what the piece is, not what it looks like. What ties it to a look is one number: the weapon's or armour's `mModelTagId`, with the colour (`mColorNo`) and the part variant (`mModelParts`) beside it. The game finds an item by that tag (`rItemList::getItemListByArcTagNo`), and the tag names the archive that holds the model. The first Bronze Sword, item 62, has tag 125; the weapon resource table maps 125 to the archive `wp300000`, one of the sword archives (the [items page](../features/items.md) follows that sword file by file).

An armour archive shows what such an archive holds. `armor/aa200002_00.arc` packs one piece whole:

| Entry | Class | What it is |
| --- | --- | --- |
| `aa200002_00` | [rModel](../../reference/resource-classes/model-and-mesh/rModel.md) | the mesh, in parts, with its skeleton |
| `aa200002_00` | [rMaterial](../../reference/resource-classes/texture-and-material/rMaterial.md) | the materials the mesh names |
| `aa200002_NM_HQ`, `_NUKI`, `_CMM`, `_MM` and a shared `obj_b_BM` | [rTexture](../../reference/resource-classes/texture-and-material/rTexture.md) | the textures the materials sample |
| `aa200002_00` | [rDDOModelMontage](../../reference/resource-classes/model-and-mesh/rDDOModelMontage.md) | how the parts are put together and what they cover |

Loading the archive creates all of these at once ([Archives](archives.md)); the model then finds its materials by name ([Models, materials and textures](models-and-materials.md)).

## What a piece covers

A helm hides the hair, a pair of gloves the bare hands. The montage carries that knowledge, one hide word per montage: twenty one-bit fields, from the moustache (bit 0) through the hair, face, neck, body, arms, hands and shoulders to the waist, legs and feet (bit 19). When `uArmor::createArmorModel` builds an armour model it asks `getHideInfo` for the word, and `getHideInfo` masks it by the file's `modelType`, so a piece can only hide what its kind of piece may cover: a leg piece (type 2) the waist to the feet, an arm piece (type 3) the arms and hands. The same file says whether the body keeps its bust physics and its facial expressions under the piece.

What the hide bits act on is the character's own body, which is a model like any other, cut into parts. A primitive of [rModel](../../reference/resource-classes/model-and-mesh/rModel.md) belongs to one part (`parts_no`), and the model unit draws a part only while its bit in `uModel::mPartsDisp` is set: 512 bits, one per part number *(inferred: the member's name and the bit writes of `setParts`)*.

## The part lists

Two small files translate between the body's regions and those part numbers. [rPlPartsInfo](../../reference/resource-classes/game-data-other/rPlPartsInfo.md) (`pl_parts.psi`) lists, for each of 21 body parts, the model part numbers it is made of; part 0's list is 65 to 69. [rEquipPartsInfo](../../reference/resource-classes/game-data-other/rEquipPartsInfo.md) (`equip_parts.epi`) does the same for 7 equipment slots. Both store the lists the same way: a table of starts, then runs of `s16` part numbers each ended by -1.

The equipment component, [cpEquip](../../reference/data-classes/game-data-other/cpEquip.md), sits between them. When a slot's equipment changes, `rEquipPartsInfo::setEquipPartsDispFlag(slot, flag, equip)` sets or clears that slot's part bits in `cpEquip::mEquipPartsDisp`; when the body is shown, `rPlPartsInfo::setParts(model, part, flag, equip)` writes a body part's bits into the model's `mPartsDisp`, taking each bit from the component's word when equipment decides it. So the body's meshes under a piece go dark, and the piece's own model, drawn on top, takes their place.

## The component and what it holds

`cpEquip` is the hub the two files serve, and the reason their data model reaches 65 types. It holds 4 weapon and 7 armour slots and seven more for hair, make-up, beard, underwear, the lantern and an NPC's item, each a [cEquipInfo](../../reference/data-classes/game-data-other/cpEquip.cEquipInfo.md) with the slot's model, its montage, its part and colour pattern, how it is baked into the body and its material controller; the 15 archive requests that load the pieces ([stRequestArc](../../reference/data-classes/game-data-other/cpEquip.stRequestArc.md)); and the catalogue, the weapon resource table, the equipment presets and the two part lists.

The material controller, [cDDMaterialCtrl](../../reference/data-classes/game-data-other/cDDMaterialCtrl.md), is what changes a piece's look at run time without another file: it keeps one object per mode and switches between them. The status modes draw burning, freezing, petrification, gold and corruption; the material modes draw a weapon's fire, ice, lightning, holy or dark enchantment (crafted or cast), an enemy's element, a dead body or a return to the default colours; the outline and emission modes draw outlines and glowing eyes. Each mode is a small class of its own with the colours and timings it blends (`cShaderDataMaterialEnchant`, `cShaderDataStatusAilments` and the others on the [game data (other) class pages](../../reference/data-classes/game-data-other/cDDMaterialCtrl.md)).

## Where this connects

- [rItemList](../../reference/resource-classes/game-data-other/rItemList.md): the records and the model tag.
- [rPlPartsInfo](../../reference/resource-classes/game-data-other/rPlPartsInfo.md) and [rEquipPartsInfo](../../reference/resource-classes/game-data-other/rEquipPartsInfo.md): the part lists and the component's closure.
- [rDDOModelMontage](../../reference/resource-classes/model-and-mesh/rDDOModelMontage.md): the montages and the hide bits.
- [Models, materials and textures](models-and-materials.md): how the piece's model is drawn.
- [Items, equipment and crafting](../features/items.md): the items around it, from bags to crafting.

# My room data

The player's room is a small [stage](../../reference/glossary.md#stage) of its own, `st0211`, where the player places furniture, changes into loungewear and watches the [pawns](../../reference/glossary.md#pawn) go about their day. Seven tables describe it: what furniture exists and where it can go, what stands in the room, what the pawns do there and what everyone wears. The feature itself is described in [My room](../features/my-room.md); this page explains the data behind it.

!!! note "Evidence"
    The classes and fields are [DWARF](../../reference/glossary.md#dwarf)'s; the item, group and slot names come from the client's item list and GMD text, as [ddon-extractor](../../reference/glossary.md#ddon-extractor) resolves them; the counts are the [PC client](../../reference/glossary.md#pc-client)'s files. What a field is *for* rests mostly on its DWARF name and its values, and the class pages mark each such meaning *[inferred](../../reference/glossary.md#inferred)*.

## Furniture: groups, slots and items

Furniture is organised in three levels, each pointing at the one above it:

| Level | Table | Records | Example |
| --- | --- | --- | --- |
| group | [rFurnitureGroup](../../reference/resource-classes/game-data-tables/rFurnitureGroup.md) | 9 | Study, Kitchen, Bed, Bath, Loungewear |
| slot | [rFurnitureLayout](../../reference/resource-classes/game-data-tables/rFurnitureLayout.md) | 35 | Table Type, Cabinet Type, Carpet Type, Balcony |
| item | [rFurnitureItem](../../reference/resource-classes/game-data-tables/rFurnitureItem.md) | 90 | 11760 Arisen's Desk, 13226 Cabinet, 13227 Crimson Carpet |

A group is what the room menu shows, with the camera that frames it (120 to 128) and its name's index in the GMD text. A slot belongs to a group and says whether its furniture can be taken out (26 of 35 can). An item is an entry of the game's item list that fits one slot, and it names the stage object placed when the player sets it. Choosing "Arisen's Desk" thus means the item 11760, which fits slot 1 (Table Type) of the Study group and places the object 502930 in the room.

What stands in the room right now is [rFurnitureData](../../reference/resource-classes/game-data-tables/rFurnitureData.md): 114 objects of `st0211`, each a position and an angle.

## The pawns at home

[rMyRoomActParam](../../reference/resource-classes/game-data-tables/rMyRoomActParam.md) lists the 20 things a [pawn](../features/pawns.md) can do in the room: walk to a waypoint, play a motion, use one of up to five room objects (every one of them, 502935 to 503102, is an object a furniture item places, so an action waits for the player to have set that piece *(inferred)*), show a message and lead into a linked action. One action needs the griffin; six are for a pawn alone. [rPartnerReactParam](../../reference/resource-classes/game-data-tables/rPartnerReactParam.md) gives the partner pawn's 70 reactions, each a chain of up to four motions.

## What everyone wears

[rRoomWearParam](../../reference/resource-classes/game-data-tables/rRoomWearParam.md) turns a room-wear item into real equipment. Each of its 14 outfits is an item ("Arisen's Loungewear (Type 1)", "Servant's Sleepwear (Type 1)") and a type, the player's room or the pawn's room, bed or bath, and then seven equipment slots for a male and seven for a female body. The slot codes are the item list's equipment categories, which the values confirm one by one: `AB` holds body armour (656, the Huntsman Jacket), `WB` a clothing top (988, the Endowed Vest), `AA` arm armour, `AL` leg armour, `WL` clothing bottoms, and `AH` and `AC`, the helm and the accessory, are empty in every outfit. So loungewear is not a model of its own: it dresses the character in ordinary pieces from the item list.

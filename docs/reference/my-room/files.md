# My Room files

Every loose file of the room's classes in the client's raw tree (`nativePC/rom/`, build 02030004), and the counts over their contents ([My Room](../../explanation/features/my-room.md)).

Generated from the client's files; do not edit by hand. `st0211.fnd` is read through its [DWARF](../glossary.md#dwarf) layout (`u32` version, `u32` count, then per record `u32 mOmId`, `MtVector3 mPos`, `MtVector3 mAngle`, 28 bytes); the other tables through [ddon-extractor](../glossary.md#ddon-extractor)'s JSON.

## By class and path

<!-- feature:my-room-files begin -->
| Class | Extension | Loose files | Path pattern | Files |
| --- | --- | --- | --- | --- |
| rFurnitureData | `.fnd` | 1 | `MyRoom/scr/stNNNN/etc/stNNNN.fnd` | 1 |
| rFurnitureGroup | `.fng` | 1 | `MyRoom/param/furniture_group.fng` | 1 |
| rFurnitureItem | `.fni` | 1 | `MyRoom/param/furniture_item.fni` | 1 |
| rFurnitureLayout | `.fnl` | 1 | `MyRoom/param/furniture_layout.fnl` | 1 |
| rMyRoomActParam | `.mra` | 1 | `MyRoom/etc/npc/myRoomAct.mra` | 1 |
| rNPCEmoMyRoom | `.nem` | 1 | `MyRoom/etc/npc/NPCEmoMyRoom.nem` | 1 |
| rNPCMotMyRoom | `.nmm` | 1 | `MyRoom/etc/npc/NPCMotMyRoom.nmm` | 1 |
| rRoomWearParam | `.rwr` | 1 | `MyRoom/etc/npc/roomwear.rwr` | 1 |
<!-- feature:my-room-files end -->

## The tables

| Measure | Count |
| --- | --- |
| Groups (`furniture_group.fng`) | 9: ids 1 to 4 and 7 to 11, cameras 120 to 128 |
| Layout slots (`furniture_layout.fnl`) | 35; per group 6, 8, 4, 6, 1, 2, 1, 4, 3 (groups 1, 2, 3, 4, 7, 8, 9, 10, 11); 26 removable |
| Items (`furniture_item.fni`) | 90, item ids 11760 to 17105; 79 different objects, one of them 999999 (the 12 wear items) |
| Slots with items | 34 of 35: 16 with 1 item, 2 with 2, 6 with 3, 4 with 4, 4 with 5, 2 with 8 |
| Items whose slot is missing | 0 |
| Items per group | 15, 12, 18, 14, 4, 8, 4, 12, 3 (groups 1, 2, 3, 4, 7, 8, 9, 10, 11) |
| Places (`st0211.fnd`) | version 4, 114 records, 3,200 bytes; objects 502930 to 525120, all different |
| Places that hold an item's object; item objects with a place | 78; 78 of 79 |
| Wear entries (`roomwear.rwr`) | 14: `TYPE_PL_ROOM` 3, `TYPE_PAWN_ROOM` 3, `TYPE_PAWN_BATH` 4, `TYPE_PAWN_SLEEP` 4; 12 name an item |
| Partner actions (`myRoomAct.mra`) | 20; 1 for the griffin (`mIsGriffin`), 8 needing an object (`mNeedOM`) |

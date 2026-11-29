# Job names

!!! note "Where the text comes from"
    *Name (JP)* is the game's own Japanese text, read from the message files of an unpatched client (build 02030010 for the stage, area, spot, land, job and item names, build 01010004, [season](../glossary.md#season) 1, for the enemy, NPC and [quest](../glossary.md#quest) names; a name that a table row points at comes through that build's own copy of the table, so it is the same id's). *Name (EN)* is the text the documented client, build 02030004, carries in the same message file under the same key: a translation patch wrote it there (the community's riftcrystal DDON-Translation data, which has no licence file), so it is that client's text as it stands, not the game's. A name the patch left in Japanese (often with its message index after it, `〈231〉`) has no *Name (EN)*: it is the game's Japanese, so it is *Name (JP)* where neither unpatched build gives the id one. How the names resolve: [Names](index.md).

The vocations of `ui/gui_cmn/ui/00_message/common/job_name.gmd`: job id `n` is message `n`, key `JOB_NAME_<n>`; the archives `job%02d` and the chant tables `job%02d.chant` carry the same number. 11 ids; 11 with a name, 11 with the Japanese.

| Job id | Key | Name (EN) | Name (JP) |
| --- | --- | --- | --- |
| 0 | JOB_NAME_0 | None | 指定なし |
| 1 | JOB_NAME_1 | Fighter | ファイター |
| 2 | JOB_NAME_2 | Seeker | シーカー |
| 3 | JOB_NAME_3 | Hunter | ハンター |
| 4 | JOB_NAME_4 | Priest | プリースト |
| 5 | JOB_NAME_5 | Shield Sage | シールドセージ |
| 6 | JOB_NAME_6 | Sorcerer | ソーサラー |
| 7 | JOB_NAME_7 | Warrior | ウォリアー |
| 8 | JOB_NAME_8 | Element Archer | エレメントアーチャー |
| 9 | JOB_NAME_9 | Alchemist | アルケミスト |
| 10 | JOB_NAME_10 | Spirit Lancer | スピリットランサー |

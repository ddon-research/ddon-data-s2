# Character creation enums

Every enum the editor's headers declare (`aCharacterEdit.h`, `uCharacterEdit.h`, `cpCharacterEdit.h`, `nCharacterEdit.h`, `uGUICharacterEdit.h`, `uGUICharacterEditPopCard.h`, `uGUICharaEditPartsWrap.h`, `cCharacterEditPaletteBase.h`, the palettes', `rTexDetailEdit.h`, `rEditStageParam.h`), with its enumerators and values as [DWARF](../glossary.md#dwarf) gives them, and the code that names each value; the GUI's unnamed enums are left out. An unnamed enum is shown under its class as `(unnamed)` ([Character creation](../../explanation/features/character-creation.md#types-and-categories)).

The column *Rendered bodies naming it* counts the functions of the reconstruction whose [rendered body](../glossary.md#rendered-body) names the enumerator, qualified anywhere or bare in its own class's unit; a [stub](../glossary.md#stub) names nothing, so the count is a floor.

Generated from the export's headers and rendered bodies; do not edit by hand.

<!-- feature:character-creation-enums begin -->
### `aCharacterEditGame::(unnamed)`

Declared in `aCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MOVE_R1_INIT` | 0 | 0 |  |
| `MOVE_R1_CREATE_PAWN_INIT` | 1 | 0 |  |
| `MOVE_R1_BEAUTY_PARLOR_PLAYER_INIT` | 2 | 0 |  |
| `MOVE_R1_BEAUTY_PARLOR_PAWN_INIT` | 3 | 0 |  |
| `MOVE_R1_GET_PAWN_WAIT` | 4 | 0 |  |
| `MOVE_R1_LOAD_INIT` | 5 | 0 |  |
| `MOVE_R1_LOAD_WAIT` | 6 | 0 |  |
| `MOVE_R1_GUI_INIT` | 7 | 0 |  |
| `MOVE_R1_EDIT` | 8 | 0 |  |
| `MOVE_R1_EDIT_INPUT_NAME` | 9 | 0 |  |
| `MOVE_R1_EDIT_END` | 10 | 0 |  |
| `MOVE_R1_TO_CHARA_EDIT` | 11 | 0 |  |
| `MOVE_R1_CHARA_EDIT_INIT` | 12 | 0 |  |
| `MOVE_R1_CHARA_EDIT` | 13 | 0 |  |
| `MOVE_R1_CHARA_EDIT_END` | 14 | 0 |  |
| `MOVE_R1_PERSONALITY_INIT` | 15 | 0 |  |
| `MOVE_R1_PERSONALITY` | 16 | 0 |  |
| `MOVE_R1_PERSONALITY_END` | 17 | 0 |  |
| `MOVE_R1_PAWN_REGISTER` | 18 | 0 |  |
| `MOVE_R1_PAWN_REGISTER_WAIT` | 19 | 0 |  |
| `MOVE_R1_GET_PAWN_DATA_WAIT` | 20 | 0 |  |
| `MOVE_R1_JOIN_PARTY_MY_PAWN` | 21 | 0 |  |
| `MOVE_R1_JOIN_PARTY_MY_PAWN_WAIT` | 22 | 0 |  |
| `MOVE_R1_MOVE` | 23 | 0 |  |
| `MOVE_R1_END` | 24 | 0 |  |
| `MOVE_R1_NUM` | 25 | 0 |  |

### `uCharacterEditBase::MODE`

Declared in `uCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MODE_LOAD_ARC` | 0 | 2 | `uCharacterEditBase::move`, `uCharacterEditBase::uCharacterEditBase` |
| `MODE_LOAD_UNIT` | 1 | 1 | `uCharacterEditBase::move` |
| `MODE_MAIN` | 2 | 2 | `uCharacterEditBase::move`, `uCharacterEditCameraBase::updateCameraParam` |
| `MODE_END` | 3 | 3 | `cDraw::endQuery`, `uCharacterEditBase::move`, `uShlKeepOwnerLog::updateSub` |

### `uCharacterEditBase::EXIT_TYPE`

Declared in `uCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EXIT_TYPE_NONE` | 0 | 3 | `uCharacterEdit::initEditCommon`, `uCharacterEditBase::uCharacterEditBase`, `uEditSaveLoadFlow::processSave` |
| `EXIT_TYPE_SUCCESS` | 1 | 2 | `uCharacterEdit::moveMain`, `uEditSaveLoadFlow::processSave` |
| `EXIT_TYPE_CANCEL` | 2 | 2 | `uCharacterEdit::moveMain`, `uEditSaveLoadFlow::processSave` |

### `uCharacterEditBase::MOT_FACE`

Declared in `uCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MOT_FACE_MABATAKI` | 100 | 2 | `uCharacterEdit::changeFaceAnime`, `uCharacterEdit::managedFaceAnime` |
| `MOT_FACE_YOROKOBI` | 101 | 0 |  |
| `MOT_FACE_IKARI` | 102 | 0 |  |
| `MOT_FACE_ODOROKI` | 103 | 0 |  |
| `MOT_FACE_TALK` | 104 | 0 |  |
| `MOT_FACE_MAX` | 105 | 1 | `uCharacterEdit::changeFaceAnime` |
| `MOT_FACE_START` | 101 | 1 | `uCharacterEdit::changeFaceAnime` |

### `uCharacterEditBase::(unnamed)`

Declared in `uCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `LOAD_ARC_INIT` | 0 | 0 |  |
| `LOAD_ARC_WAIT` | 1 | 0 |  |
| `LOAD_SCR_INIT` | 2 | 0 |  |
| `LOAD_SCR_WAIT` | 3 | 0 |  |
| `LOAD_ARC_END` | 4 | 0 |  |

### `uCharacterEditBase::(unnamed)`

Declared in `uCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ARC_TAG_COMMON_EDIT_COMMON` | 0 | 0 |  |
| `ARC_TAG_COMMON_NUM` | 1 | 0 |  |

### `uCharacterEditBase::(unnamed)`

Declared in `uCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `LOAD_UNIT_INIT` | 0 | 0 |  |
| `LOAD_UNIT_MODEL` | 1 | 0 |  |
| `LOAD_UNIT_END` | 2 | 0 |  |

### `uCharacterEditCameraBase::CAMERA_MOVE`

Declared in `uCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CAMERA_MOVE_NONE` | 0 | 1 | `uCharacterEditCameraBase::uCharacterEditCameraBase` |
| `CAMERA_MOVE_L` | 1 | 0 |  |
| `CAMERA_MOVE_R` | 2 | 1 | `uCharacterEditCameraBase::setResetMode` |

### `uCharacterEditCameraBase::MODE`

Declared in `uCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MODE_DEFAULT` | 0 | 78 | `cDraw::beginCommand`, `cFSMCamEv::move`, `cGUIUtility::reqDialog` |
| `MODE_RESET` | 1 | 1 | `uCharacterEditCameraBase::setResetMode` |

### `uCharacterEdit::EDIT_LOAD_RNO`

Declared in `uCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EDIT_LOAD_ARC_INIT` | 0 | 2 | `uCharacterEdit::moveLoadArc`, `uCharacterEdit::uCharacterEdit` |
| `EDIT_LOAD_ARC_WAIT` | 1 | 1 | `uCharacterEdit::moveLoadArc` |
| `EDIT_LOAD_ARC_END` | 2 | 1 | `uCharacterEdit::moveLoadArc` |

### `uCharacterEdit::CHARA_REGIST_ROUTINE`

Declared in `uCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `REGIST_ROUTINE_SETUP` | 0 | 3 | `uCharacterEdit::charaRegistInGame`, `uCharacterEdit::charaRegistPlayer`, `uCharacterEdit::uCharacterEdit` |
| `REGIST_ROUTINE_REQ_SV` | 1 | 2 | `uCharacterEdit::charaRegistInGame`, `uCharacterEdit::charaRegistPlayer` |
| `REGIST_ROUTINE_WAIT_SV` | 2 | 2 | `uCharacterEdit::charaRegistInGame`, `uCharacterEdit::charaRegistPlayer` |
| `REGIST_ROUTINE_CREATE_WAIT_REQ_SV` | 3 | 1 | `uCharacterEdit::charaRegistPlayer` |
| `REGIST_ROUTINE_CREATE_WAIT_WAIT_SV` | 4 | 1 | `uCharacterEdit::charaRegistPlayer` |
| `REGIST_ROUTINE_END_ANNOUNCE_REQ` | 5 | 1 | `uCharacterEdit::charaRegistPlayer` |
| `REGIST_ROUTINE_END_ANNOUNCE_WAIT` | 6 | 1 | `uCharacterEdit::charaRegistPlayer` |
| `REGIST_ROUTINE_PLAYER_SALON_REQ_SV` | 7 | 1 | `uCharacterEdit::charaRegistInGame` |
| `REGIST_ROUTINE_PLAYER_SALON_WAIT_SV` | 8 | 1 | `uCharacterEdit::charaRegistInGame` |
| `REGIST_ROUTINE_PAWN_SALON_REQ_SV` | 9 | 1 | `uCharacterEdit::charaRegistInGame` |
| `REGIST_ROUTINE_PAWN_SALON_WAIT_SV` | 10 | 1 | `uCharacterEdit::charaRegistInGame` |
| `REGIST_ROUTINE_ERROR_DIALOG` | 11 | 2 | `uCharacterEdit::charaRegistInGame`, `uCharacterEdit::charaRegistPlayer` |
| `REGIST_ROUTINE_END` | 12 | 2 | `uCharacterEdit::charaRegistInGame`, `uCharacterEdit::charaRegistPlayer` |

### `uCharacterEdit::GOLD_STONE_ROUTINE`

Declared in `uCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `GOLD_STONE_ROUTINE_SETUP` | 0 | 2 | `uCharacterEdit::checkGoldStone`, `uCharacterEdit::uCharacterEdit` |
| `GOLD_STONE_ROUTINE_DIALOG_WAIT` | 1 | 1 | `uCharacterEdit::checkGoldStone` |
| `GOLD_STONE_ROUTINE_CHECK` | 2 | 1 | `uCharacterEdit::checkGoldStone` |
| `GOLD_STONE_ROUTINE_SHORTAGE` | 3 | 1 | `uCharacterEdit::checkGoldStone` |
| `GOLD_STONE_ROUTINE_SHORTAGE_WAIT` | 4 | 1 | `uCharacterEdit::checkGoldStone` |
| `GOLD_STONE_ROUTINE_SHOP_INIT` | 5 | 1 | `uCharacterEdit::checkGoldStone` |
| `GOLD_STONE_ROUTINE_SHOP_WAIT` | 6 | 1 | `uCharacterEdit::checkGoldStone` |
| `GOLD_STONE_ROUTINE_EDIT_SAVE_SETUP` | 7 | 1 | `uCharacterEdit::checkGoldStone` |
| `GOLD_STONE_ROUTINE_EDIT_SAVE_MOVE` | 8 | 1 | `uCharacterEdit::checkGoldStone` |
| `GOLD_STONE_ROUTINE_END` | 9 | 1 | `uCharacterEdit::checkGoldStone` |

### `uCharacterEdit::EDIT_SAVE_LOAD_ROUTINE`

Declared in `uCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EDIT_SAVE_LOAD_ROUTINE_INIT` | 0 | 3 | `uCharacterEdit::checkGoldStone`, `uCharacterEdit::checkGoldStoneSaveMove`, `uCharacterEdit::uCharacterEdit` |
| `EDIT_SAVE_LOAD_ROUTINE_WAIT` | 1 | 1 | `uCharacterEdit::checkGoldStoneSaveMove` |
| `EDIT_SAVE_LOAD_ROUTINE_END` | 2 | 1 | `uCharacterEdit::checkGoldStoneSaveMove` |

### `uCharacterEdit::CHARA_REGIST_RESULT`

Declared in `uCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `REGIST_RESULT_NONE` | 0 | 3 | `uCharacterEdit::charaRegistInGame`, `uCharacterEdit::charaRegistPlayer`, `uCharacterEdit::moveMain` |
| `REGIST_RESULT_SUCCESS` | 1 | 3 | `uCharacterEdit::charaRegistInGame`, `uCharacterEdit::charaRegistPlayer`, `uCharacterEdit::moveMain` |
| `REGIST_RESULT_FAILED` | 2 | 3 | `uCharacterEdit::charaRegistInGame`, `uCharacterEdit::charaRegistPlayer`, `uCharacterEdit::moveMain` |
| `REGIST_RESULT_CANCEL` | 3 | 3 | `uCharacterEdit::charaRegistInGame`, `uCharacterEdit::charaRegistPlayer`, `uCharacterEdit::moveMain` |
| `REGIST_RESULT_ERROR` | 4 | 3 | `uCharacterEdit::charaRegistInGame`, `uCharacterEdit::charaRegistPlayer`, `uCharacterEdit::moveMain` |

### `uCharacterEdit::GOLD_STONE_RESULT`

Declared in `uCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `GOLD_STONE_RESULT_NONE` | 0 | 1 | `uCharacterEdit::checkGoldStone` |
| `GOLD_STONE_RESULT_SUCCESS` | 1 | 2 | `uCharacterEdit::checkGoldStone`, `uCharacterEdit::moveMain` |
| `GOLD_STONE_RESULT_FAILED` | 2 | 1 | `uCharacterEdit::moveMain` |
| `GOLD_STONE_RESULT_CANCEL` | 3 | 2 | `uCharacterEdit::checkGoldStone`, `uCharacterEdit::moveMain` |
| `GOLD_STONE_RESULT_ERROR` | 4 | 2 | `uCharacterEdit::checkGoldStone`, `uCharacterEdit::moveMain` |

### `uCharacterEdit::CREATE_GUI`

Declared in `uCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CREATE_GUI_EDIT` | 0 | 0 |  |
| `CREATE_GUI_JOB` | 1 | 1 | `uCharacterEdit::moveMain` |
| `CREATE_GUI_ARISEN_CARD` | 2 | 1 | `uCharacterEdit::moveMain` |

### `uCharacterEdit::(unnamed)`

Declared in `uCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MOVE_R3_MOVE` | 0 | 1 | `uCharacterEdit::changeSCR` |
| `MOVE_R3_WAIT_FADEOUT` | 1 | 1 | `uCharacterEdit::changeSCR` |
| `MOVE_R3_LOAD` | 2 | 1 | `uCharacterEdit::changeSCR` |
| `MOVE_R3_WAIT` | 3 | 1 | `uCharacterEdit::changeSCR` |
| `MOVE_R3_CHANGE` | 4 | 1 | `uCharacterEdit::changeSCR` |
| `MOVE_R3_WORLD_OFFSET` | 5 | 1 | `uCharacterEdit::changeSCR` |
| `MOVE_R3_SCR_END` | 6 | 1 | `uCharacterEdit::changeSCR` |
| `MOVE_R3_TIME` | 7 | 1 | `uCharacterEdit::changeSCR` |
| `MOVE_R3_TIME_END` | 8 | 1 | `uCharacterEdit::changeSCR` |
| `MOVE_R3_END` | 9 | 1 | `uCharacterEdit::changeSCR` |

### `uCharacterEdit::MOVE_MAIN`

Declared in `uCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MOVE_MAIN_INIT` | 0 | 1 | `uCharacterEdit::moveMain` |
| `MOVE_MAIN_CHAGE_INFO_INIT` | 1 | 1 | `uCharacterEdit::moveMain` |
| `MOVE_MAIN_CHAGE_INFO_MOVE` | 2 | 1 | `uCharacterEdit::moveMain` |
| `MOVE_MAIN_CHAGE_INFO_FINAL` | 3 | 1 | `uCharacterEdit::moveMain` |
| `MOVE_MAIN_EDIT_PRICE_REQ` | 4 | 1 | `uCharacterEdit::moveMain` |
| `MOVE_MAIN_EDIT_PRICE_WAIT` | 5 | 1 | `uCharacterEdit::moveMain` |
| `MOVE_MAIN_EDIT_PRICE_ERROR` | 6 | 1 | `uCharacterEdit::moveMain` |
| `MOVE_MAIN_SETUP` | 7 | 1 | `uCharacterEdit::moveMain` |
| `MOVE_MAIN_SET_MODEL` | 8 | 1 | `uCharacterEdit::moveMain` |
| `MOVE_MAIN_WAIT` | 9 | 1 | `uCharacterEdit::moveMain` |
| `MOVE_MAIN_START_EFFECT` | 10 | 2 | `uCharacterEdit::moveMain`, `uCharacterEditCameraBase::updateCameraParam` |
| `MOVE_MAIN_INIT_EDIT_FIRST` | 11 | 1 | `uCharacterEdit::moveMain` |
| `MOVE_MAIN_INIT_EDIT` | 12 | 1 | `uCharacterEdit::moveMain` |
| `MOVE_MAIN_LOOP_EDIT` | 13 | 3 | `uCharacterEdit::callbackSetupVoice`, `uCharacterEdit::moveMain`, `uCharacterEditCameraBase::updateCameraParam` |
| `MOVE_MAIN_CAMERA_MOVE1` | 14 | 2 | `uCharacterEdit::moveMain`, `uCharacterEditCameraBase::updateCameraParam` |
| `MOVE_MAIN_INIT_JOB` | 15 | 2 | `uCharacterEdit::moveMain`, `uCharacterEditCameraBase::updateCameraParam` |
| `MOVE_MAIN_LOOP_JOB` | 16 | 3 | `uCharacterEdit::changeEquip`, `uCharacterEdit::moveMain`, `uCharacterEditCameraBase::updateCameraParam` |
| `MOVE_MAIN_CAMERA_MOVE2` | 17 | 2 | `uCharacterEdit::moveMain`, `uCharacterEditCameraBase::updateCameraParam` |
| `MOVE_MAIN_GOLD_STONE_SETUP` | 18 | 1 | `uCharacterEdit::moveMain` |
| `MOVE_MAIN_GOLD_STONE` | 19 | 1 | `uCharacterEdit::moveMain` |
| `MOVE_MAIN_CHAR_REGIST_SETUP` | 20 | 1 | `uCharacterEdit::moveMain` |
| `MOVE_MAIN_CHAR_REGIST` | 21 | 1 | `uCharacterEdit::moveMain` |
| `MOVE_MAIN_END_SUCCESS_EFFECT_INIT` | 22 | 1 | `uCharacterEdit::moveMain` |
| `MOVE_MAIN_END_SUCCESS_EFFECT` | 23 | 1 | `uCharacterEdit::moveMain` |
| `MOVE_MAIN_ARISEN_CARD` | 24 | 1 | `uCharacterEdit::moveMain` |
| `MOVE_MAIN_END_INIT_FADE` | 25 | 1 | `uCharacterEdit::moveMain` |
| `MOVE_MAIN_END_FADE_LOOP` | 26 | 1 | `uCharacterEdit::moveMain` |
| `MOVE_MAIN_END` | 27 | 1 | `uCharacterEdit::moveMain` |
| `MOVE_MAIN_ERROR` | 28 | 1 | `uCharacterEdit::moveMain` |
| `MOVE_MAIN_CANCEL` | 29 | 1 | `uCharacterEdit::moveMain` |

### `uCharacterEdit::GOLD_DIALOG_POS`

Declared in `uCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `GOLD_DIALOG_DECIDE` | 0 | 0 |  |
| `GOLD_DIALOG_RETRY` | 1 | 0 |  |
| `GOLD_DIALOG_SAVE` | 2 | 0 |  |

### `cpCharacterEdit::(unnamed)`

Declared in `cpCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `COG0` | 0 | 0 |  |
| `UPPER1` | 1 | 0 |  |
| `UPPER2` | 2 | 0 |  |
| `NECK3` | 3 | 0 |  |
| `HEAD4` | 4 | 0 |  |
| `R_SHOULDER5` | 5 | 0 |  |
| `R_SHOULDER54` | 6 | 0 |  |
| `R_ARM6` | 7 | 0 |  |
| `R_ARM7` | 8 | 0 |  |
| `R_ARM8` | 9 | 0 |  |
| `R_ARM56` | 10 | 0 |  |
| `L_SHOULDER9` | 11 | 0 |  |
| `L_SHOULDER55` | 12 | 0 |  |
| `L_ARM10` | 13 | 0 |  |
| `L_ARM11` | 14 | 0 |  |
| `L_ARM12` | 15 | 0 |  |
| `L_ARM57` | 16 | 0 |  |
| `R_TEAT66` | 17 | 0 |  |
| `R_TEAT67` | 18 | 0 |  |
| `L_TEAT68` | 19 | 0 |  |
| `L_TEAT69` | 20 | 0 |  |
| `LOWER13` | 21 | 0 |  |
| `R_LEG14` | 22 | 0 |  |
| `R_LEG15` | 23 | 0 |  |
| `R_LEG16` | 24 | 0 |  |
| `R_LEG70` | 25 | 0 |  |
| `L_LEG18` | 26 | 0 |  |
| `L_LEG19` | 27 | 0 |  |
| `L_LEG20` | 28 | 0 |  |
| `L_LEG71` | 29 | 0 |  |
| `CHIN105` | 30 | 0 |  |
| `CHIN106` | 31 | 0 |  |
| `WP_NULL_R` | 32 | 0 |  |
| `WP_NULL_L` | 33 | 0 |  |
| `WP_NULL_TW` | 34 | 0 |  |
| `WP_NULL_TR` | 35 | 0 |  |
| `WP_NULL_TL` | 36 | 0 |  |
| `EDIT_BODY_JOINT_NUM` | 37 | 0 |  |
| `R_HAND` | 37 | 0 |  |
| `L_HAND` | 53 | 0 |  |
| `FACIAL_TOP` | 69 | 1 | `cpCharacterEdit::calcFacialEdit` |
| `EYEBROW_080` | 69 | 0 |  |
| `EYEBROW_081` | 70 | 0 |  |
| `EYEBROW_082` | 71 | 0 |  |
| `EYEBROW_083` | 72 | 0 |  |
| `EYEBROW_084` | 73 | 0 |  |
| `EYEBROW_085` | 74 | 0 |  |
| `EYEBROW_086` | 75 | 0 |  |
| `EYE_087` | 76 | 0 |  |
| `EYE_088` | 77 | 0 |  |
| `EYE_089` | 78 | 1 | `cpCharacterEdit::calcFacialEdit` |
| `EYE_090` | 79 | 1 | `cpCharacterEdit::calcFacialEdit` |
| `EYE_091` | 80 | 0 |  |
| `EYE_092` | 81 | 1 | `cpCharacterEdit::calcFacialEdit` |
| `EYE_093` | 82 | 1 | `cpCharacterEdit::calcFacialEdit` |
| `EYE_094` | 83 | 0 |  |
| `EYE_095` | 84 | 0 |  |
| `EYE_096` | 85 | 1 | `cpCharacterEdit::calcFacialEdit` |
| `EYE_097` | 86 | 1 | `cpCharacterEdit::calcFacialEdit` |
| `EYE_098` | 87 | 0 |  |
| `EYE_099` | 88 | 1 | `cpCharacterEdit::calcFacialEdit` |
| `EYE_100` | 89 | 1 | `cpCharacterEdit::calcFacialEdit` |
| `NOSE_101` | 90 | 0 |  |
| `NOSE_102` | 91 | 0 |  |
| `CHEEK_103` | 92 | 0 |  |
| `CHEEK_104` | 93 | 0 |  |
| `JAW_105` | 94 | 0 |  |
| `CHIN_106` | 95 | 0 |  |
| `MOUTH_107` | 96 | 0 |  |
| `MOUTH_108` | 97 | 0 |  |
| `MOUTH_109` | 98 | 0 |  |
| `MOUTH_110` | 99 | 0 |  |
| `MOUTH_111` | 100 | 0 |  |
| `MOUTH_112` | 101 | 0 |  |
| `MOUTH_113` | 102 | 0 |  |
| `MOUTH_114` | 103 | 0 |  |
| `MOUTH_115` | 104 | 0 |  |
| `MOUTH_116` | 105 | 0 |  |
| `MOUTH_117` | 106 | 0 |  |
| `MOUTH_118` | 107 | 0 |  |
| `MOUTH_119` | 108 | 0 |  |
| `MOUTH_120` | 109 | 0 |  |
| `HEAD_200` | 110 | 0 |  |
| `FOREHEAD_201` | 111 | 0 |  |
| `EAR_202` | 112 | 0 |  |
| `EAR_203` | 113 | 0 |  |
| `EAR_204` | 114 | 0 |  |
| `EAR_205` | 115 | 0 |  |
| `EYE_206` | 116 | 0 |  |
| `EYE_207` | 117 | 0 |  |
| `EYE_208` | 118 | 0 |  |
| `EYE_209` | 119 | 0 |  |
| `EYEBROW_210` | 120 | 0 |  |
| `NOSE_211` | 121 | 0 |  |
| `NOSE_212` | 122 | 0 |  |
| `NOSE_213` | 123 | 0 |  |
| `NOSE_214` | 124 | 0 |  |
| `NOSE_215` | 125 | 0 |  |
| `CHEEK_216` | 126 | 0 |  |
| `CHEEK_217` | 127 | 0 |  |
| `CHEEK_218` | 128 | 0 |  |
| `CHEEK_219` | 129 | 0 |  |
| `CHEEK_220` | 130 | 0 |  |
| `CHIN_221` | 131 | 0 |  |
| `MOUTH_222` | 132 | 0 |  |
| `MOUTH_223` | 133 | 0 |  |
| `FACIAL_JOINT_BOTTOM` | 133 | 0 |  |
| `FACIAL_JOINT_NUM` | 65 | 1 | `cpCharacterEdit::calcFacialEdit` |
| `EDIT_JOINT_NUM` | 134 | 0 |  |

### `cpCharacterEdit::(unnamed)`

Declared in `cpCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CNS_SCALE_R_ARM1` | 0 | 0 |  |
| `CNS_SCALE_R_ARM2` | 1 | 0 |  |
| `CNS_SCALE_L_ARM1` | 2 | 0 |  |
| `CNS_SCALE_L_ARM2` | 3 | 0 |  |
| `CNS_SCALE_R_LEG1` | 4 | 0 |  |
| `CNS_SCALE_R_LEG2` | 5 | 0 |  |
| `CNS_SCALE_L_LEG1` | 6 | 0 |  |
| `CNS_SCALE_L_LEG2` | 7 | 0 |  |
| `CNS_SCALE_TEAT66` | 8 | 0 |  |
| `CNS_SCALE_TEAT67` | 9 | 0 |  |
| `CNS_SCALE_TEAT68` | 10 | 0 |  |
| `CNS_SCALE_TEAT69` | 11 | 0 |  |
| `CNS_SCALE_FIX_NUM` | 12 | 0 |  |

### `cpCharacterEdit::(unnamed)`

Declared in `cpCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `FACIAL_PARTS_PRESET_TYPE_EYE` | 0 | 1 | `cpCharacterEdit::calcFacialEdit` |
| `FACIAL_PARTS_PRESET_TYPE_NOSE` | 1 | 1 | `cpCharacterEdit::calcFacialEdit` |
| `FACIAL_PARTS_PRESET_TYPE_MOUTH` | 2 | 1 | `cpCharacterEdit::calcFacialEdit` |
| `FACIAL_PARTS_PRESET_TYPE_NUM` | 3 | 1 | `cpCharacterEdit::calcFacialEdit` |

### `cpCharacterEdit::(unnamed)`

Declared in `cpCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `COLOR_DEF_SKIN` | 0 | 0 |  |
| `COLOR_DEF_HAIR` | 1 | 0 |  |
| `COLOR_DEF_MAKEUP` | 2 | 0 |  |
| `COLOR_DEF_NUM` | 3 | 0 |  |

### `cpCharacterEdit::(unnamed)`

Declared in `cpCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `HAIR_ARC` | 0 | 0 |  |
| `BEARD_ARC` | 1 | 0 |  |
| `EYEBROW_ARC` | 2 | 0 |  |
| `MAKEUP_ARC` | 3 | 0 |  |
| `SCAR_ARC` | 4 | 0 |  |
| `EYE_ARC` | 5 | 0 |  |
| `NOSE_ARC` | 6 | 0 |  |
| `MOUTH_ARC` | 7 | 0 |  |
| `VOICE_ARC` | 8 | 0 |  |
| `ARC_NUM` | 9 | 2 | `cpCharacterEdit::cpCharacterEdit`, `cpCharacterEdit::isLoading` |

### `cpCharacterEdit::(unnamed)`

Declared in `cpCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `FLAG_SET_RESOURCE_IGNORE_NULL` | 1 | 0 |  |

### `cpCharacterEdit::(unnamed)`

Declared in `cpCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `R_HAND_JNT_NO_TOP` | 22 | 0 |  |
| `R_HAND_NUM` | 16 | 0 |  |
| `L_HAND_JNT_NO_TOP` | 38 | 0 |  |
| `L_HAND_NUM` | 16 | 0 |  |

### `cpCharacterEdit::(unnamed)`

Declared in `cpCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `J001_F` | 0 | 0 |  |
| `J002_F` | 1 | 0 |  |
| `J003_F` | 2 | 0 |  |
| `J005_F` | 3 | 0 |  |
| `J006_F` | 4 | 0 |  |
| `J007_F` | 5 | 0 |  |
| `J009_F` | 6 | 0 |  |
| `J010_F` | 7 | 0 |  |
| `J011_F` | 8 | 0 |  |
| `J013_F` | 9 | 0 |  |
| `J014_F` | 10 | 0 |  |
| `J015_F` | 11 | 0 |  |
| `J018_F` | 12 | 0 |  |
| `J054_F` | 13 | 0 |  |
| `J055_F` | 14 | 0 |  |
| `J056_F` | 15 | 0 |  |
| `J057_F` | 16 | 0 |  |
| `J066_F` | 17 | 0 |  |
| `J068_F` | 18 | 0 |  |
| `J070_F` | 19 | 0 |  |
| `J071_F` | 20 | 0 |  |
| `J106_F` | 21 | 0 |  |
| `FAT_NUM` | 22 | 0 |  |

### `cpCharacterEdit::(unnamed)`

Declared in `cpCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EYE_PRESET_087` | 0 | 0 |  |
| `EYE_PRESET_088` | 1 | 0 |  |
| `EYE_PRESET_089` | 2 | 0 |  |
| `EYE_PRESET_090` | 3 | 0 |  |
| `EYE_PRESET_091` | 4 | 0 |  |
| `EYE_PRESET_092` | 5 | 0 |  |
| `EYE_PRESET_093` | 6 | 0 |  |
| `EYE_PRESET_094` | 7 | 0 |  |
| `EYE_PRESET_095` | 8 | 0 |  |
| `EYE_PRESET_096` | 9 | 0 |  |
| `EYE_PRESET_097` | 10 | 0 |  |
| `EYE_PRESET_098` | 11 | 0 |  |
| `EYE_PRESET_099` | 12 | 0 |  |
| `EYE_PRESET_100` | 13 | 0 |  |
| `EYE_PRESET_206` | 14 | 0 |  |
| `EYE_PRESET_207` | 15 | 0 |  |
| `EYE_PRESET_208` | 16 | 0 |  |
| `EYE_PRESET_209` | 17 | 0 |  |
| `EYE_PRESET_NUM` | 18 | 1 | `cpCharacterEdit::calcFacialEdit` |

### `cpCharacterEdit::(unnamed)`

Declared in `cpCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `NOSE_PRESET_101` | 0 | 0 |  |
| `NOSE_PRESET_102` | 1 | 0 |  |
| `NOSE_PRESET_211` | 2 | 0 |  |
| `NOSE_PRESET_212` | 3 | 0 |  |
| `NOSE_PRESET_213` | 4 | 0 |  |
| `NOSE_PRESET_214` | 5 | 0 |  |
| `NOSE_PRESET_215` | 6 | 0 |  |
| `NOSE_PRESET_NUM` | 7 | 1 | `cpCharacterEdit::calcFacialEdit` |

### `cpCharacterEdit::(unnamed)`

Declared in `cpCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MOUTH_PRESET_107` | 0 | 0 |  |
| `MOUTH_PRESET_108` | 1 | 0 |  |
| `MOUTH_PRESET_109` | 2 | 0 |  |
| `MOUTH_PRESET_110` | 3 | 0 |  |
| `MOUTH_PRESET_111` | 4 | 0 |  |
| `MOUTH_PRESET_112` | 5 | 0 |  |
| `MOUTH_PRESET_113` | 6 | 0 |  |
| `MOUTH_PRESET_114` | 7 | 0 |  |
| `MOUTH_PRESET_115` | 8 | 0 |  |
| `MOUTH_PRESET_116` | 9 | 0 |  |
| `MOUTH_PRESET_117` | 10 | 0 |  |
| `MOUTH_PRESET_118` | 11 | 0 |  |
| `MOUTH_PRESET_119` | 12 | 0 |  |
| `MOUTH_PRESET_120` | 13 | 0 |  |
| `MOUTH_PRESET_222` | 14 | 0 |  |
| `MOUTH_PRESET_223` | 15 | 0 |  |
| `MOUTH_PRESET_NUM` | 16 | 1 | `cpCharacterEdit::calcFacialEdit` |

### `cpCharacterEdit::(unnamed)`

Declared in `cpCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EYEBROW_ORG_080` | 0 | 0 |  |
| `EYEBROW_ORG_081` | 1 | 0 |  |
| `EYEBROW_ORG_082` | 2 | 0 |  |
| `EYEBROW_ORG_083` | 3 | 0 |  |
| `EYEBROW_ORG_084` | 4 | 0 |  |
| `EYEBROW_ORG_085` | 5 | 0 |  |
| `EYEBROW_ORG_086` | 6 | 0 |  |
| `EYE_ORG_087` | 7 | 0 |  |
| `EYE_ORG_088` | 8 | 0 |  |
| `EYE_ORG_089` | 9 | 1 | `cpCharacterEdit::calcFacialEdit` |
| `EYE_ORG_090` | 10 | 1 | `cpCharacterEdit::calcFacialEdit` |
| `EYE_ORG_091` | 11 | 0 |  |
| `EYE_ORG_092` | 12 | 1 | `cpCharacterEdit::calcFacialEdit` |
| `EYE_ORG_093` | 13 | 1 | `cpCharacterEdit::calcFacialEdit` |
| `EYE_ORG_094` | 14 | 0 |  |
| `EYE_ORG_095` | 15 | 0 |  |
| `EYE_ORG_096` | 16 | 1 | `cpCharacterEdit::calcFacialEdit` |
| `EYE_ORG_097` | 17 | 1 | `cpCharacterEdit::calcFacialEdit` |
| `EYE_ORG_098` | 18 | 0 |  |
| `EYE_ORG_099` | 19 | 1 | `cpCharacterEdit::calcFacialEdit` |
| `EYE_ORG_100` | 20 | 1 | `cpCharacterEdit::calcFacialEdit` |
| `NOSE_ORG_101` | 21 | 0 |  |
| `NOSE_ORG_102` | 22 | 0 |  |
| `CHEEK_ORG_103` | 23 | 0 |  |
| `CHEEK_ORG_104` | 24 | 0 |  |
| `JAW_ORG_105` | 25 | 0 |  |
| `CHIN_ORG_106` | 26 | 0 |  |
| `MOUTH_ORG_107` | 27 | 0 |  |
| `MOUTH_ORG_108` | 28 | 0 |  |
| `MOUTH_ORG_109` | 29 | 0 |  |
| `MOUTH_ORG_110` | 30 | 0 |  |
| `MOUTH_ORG_111` | 31 | 0 |  |
| `MOUTH_ORG_112` | 32 | 0 |  |
| `MOUTH_ORG_113` | 33 | 0 |  |
| `MOUTH_ORG_114` | 34 | 0 |  |
| `MOUTH_ORG_115` | 35 | 0 |  |
| `MOUTH_ORG_116` | 36 | 0 |  |
| `MOUTH_ORG_117` | 37 | 0 |  |
| `MOUTH_ORG_118` | 38 | 0 |  |
| `MOUTH_ORG_119` | 39 | 0 |  |
| `MOUTH_ORG_120` | 40 | 0 |  |
| `HEAD_ORG_200` | 41 | 0 |  |
| `FOREHEAD_ORG_201` | 42 | 0 |  |
| `EAR_ORG_202` | 43 | 0 |  |
| `EAR_ORG_203` | 44 | 0 |  |
| `EAR_ORG_204` | 45 | 0 |  |
| `EAR_ORG_205` | 46 | 0 |  |
| `EYE_ORG_206` | 47 | 0 |  |
| `EYE_ORG_207` | 48 | 0 |  |
| `EYE_ORG_208` | 49 | 0 |  |
| `EYE_ORG_209` | 50 | 0 |  |
| `EYEBROW_ORG_210` | 51 | 0 |  |
| `NOSE_ORG_211` | 52 | 0 |  |
| `NOSE_ORG_212` | 53 | 0 |  |
| `NOSE_ORG_213` | 54 | 0 |  |
| `NOSE_ORG_214` | 55 | 0 |  |
| `NOSE_ORG_215` | 56 | 0 |  |
| `CHEEK_ORG_216` | 57 | 0 |  |
| `CHEEK_ORG_217` | 58 | 0 |  |
| `CHEEK_ORG_218` | 59 | 0 |  |
| `CHEEK_ORG_219` | 60 | 0 |  |
| `CHEEK_ORG_220` | 61 | 0 |  |
| `CHIN_ORG_221` | 62 | 0 |  |
| `MOUTH_ORG_222` | 63 | 0 |  |
| `MOUTH_ORG_223` | 64 | 0 |  |
| `FACE_NUM` | 65 | 0 |  |

### `nCharacterEdit::BODY_TYPE`

Declared in `nCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MALE` | 0 | 3 | `uCharacterEdit::setModel`, `uCharacterEdit::uCharacterEdit`, `uEditSaveLoadFlow::processSave` |
| `FEMALE` | 1 | 3 | `cpCharacterEdit::updateBody`, `uCharacterEdit::setModel`, `uEditSaveLoadFlow::processSave` |

### `nCharacterEdit::CATE`

Declared in `nCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CATE_NAME` | 0 | 4 | `uGUICharacterEdit::getHelpMessage`, `uGUICharacterEdit::getNameFromCategory`, `uGUICharacterEdit::setUnderHelperUI` |
| `CATE_SEX` | 1 | 4 | `uGUICharacterEdit::evCtrlDecideMainCore`, `uGUICharacterEdit::getHelpMessage`, `uGUICharacterEdit::getNameFromCategory` |
| `CATE_PRISET` | 2 | 4 | `uGUICharacterEdit::evCtrlDecideMainCore`, `uGUICharacterEdit::getHelpMessage`, `uGUICharacterEdit::getNameFromCategory` |
| `CATE_FACE` | 3 | 3 | `uGUICharacterEdit::evCtrlDecideMainCore`, `uGUICharacterEdit::getHelpMessage`, `uGUICharacterEdit::getNameFromCategory` |
| `CATE_HAIR` | 4 | 2 | `uGUICharacterEdit::getHelpMessage`, `uGUICharacterEdit::getNameFromCategory` |
| `CATE_FACE_RINKAKU` | 5 | 2 | `uGUICharacterEdit::getHelpMessage`, `uGUICharacterEdit::getNameFromCategory` |
| `CATE_EYE` | 6 | 2 | `uGUICharacterEdit::getHelpMessage`, `uGUICharacterEdit::getNameFromCategory` |
| `CATE_EYEBROW` | 7 | 2 | `uGUICharacterEdit::getHelpMessage`, `uGUICharacterEdit::getNameFromCategory` |
| `CATE_NOSE` | 8 | 2 | `uGUICharacterEdit::getHelpMessage`, `uGUICharacterEdit::getNameFromCategory` |
| `CATE_MOUSE` | 9 | 2 | `uGUICharacterEdit::getHelpMessage`, `uGUICharacterEdit::getNameFromCategory` |
| `CATE_EAR` | 10 | 2 | `uGUICharacterEdit::getHelpMessage`, `uGUICharacterEdit::getNameFromCategory` |
| `CATE_MAKE` | 11 | 2 | `uGUICharacterEdit::getHelpMessage`, `uGUICharacterEdit::getNameFromCategory` |
| `CATE_COLOR` | 12 | 2 | `uGUICharacterEdit::getHelpMessage`, `uGUICharacterEdit::getNameFromCategory` |
| `CATE_BODY` | 13 | 3 | `uGUICharacterEdit::getHelpMessage`, `uGUICharacterEdit::getNameFromCategory`, `uGUICharacterEdit::setUnderHelperUI` |
| `CATE_VOICE` | 14 | 7 | `uCharacterEdit::callbackSetupVoice`, `uGUICharacterEdit::evCtrlCancel`, `uGUICharacterEdit::evInputTopSubChild` |
| `CATE_PERSONAL` | 15 | 7 | `uCharacterEdit::callbackSetupVoice`, `uGUICharacterEdit::evCtrlCancel`, `uGUICharacterEdit::evInputTopSubChild` |
| `CATE_VOICE_FREQUENTLY` | 16 | 3 | `uGUICharacterEdit::getHelpMessage`, `uGUICharacterEdit::getNameFromCategory`, `uGUICharacterEdit::setUnderHelperUI` |
| `CATE_MAX` | 17 | 3 | `uGUICharacterEdit::evCtrlDecideMainCore`, `uGUICharacterEdit::getVPos`, `uGUICharacterEdit::updateMainListFocus` |

### `nCharacterEdit::CHARGE_TYPE`

Declared in `nCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EDIT_CHARGE_NONE` | 0 | 1 | `uGUICharaEditPartsWrap::cPartsRadioSlider::cPartsRadioSlider` |
| `EDIT_CHARGE_YET` | 1 | 1 | `uGUICharaEditPartsWrap::cPartsRadioSlider::evCtrlPartsDecide` |
| `EDIT_CHARGE_BUY` | 2 | 0 |  |

### `nCharacterEdit::DIR`

Declared in `nCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DIR_UP` | 0 | 1 | `uGUICharacterEdit::uGUICharacterEdit` |
| `DIR_DOWN` | 1 | 0 |  |

### `nCharacterEdit::EDIT_HAIR_COLOR_INDEX`

Declared in `nCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `HAIR_COLOR_INDEX_HAIR` | 0 | 0 |  |
| `HAIR_COLOR_INDEX_EYEBLOW` | 1 | 0 |  |
| `HAIR_COLOR_INDEX_BEARD` | 2 | 0 |  |
| `EDIT_HAIR_COLOR_NUM` | 3 | 1 | `uGUICharaEditPartsWrap::cPartsColorHairAll::cPartsColorHairAll` |

### `nCharacterEdit::EDIT_NAME_CHECK`

Declared in `nCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `NAME_CHECK_INIT` | 0 | 0 |  |
| `NAME_CHECK_OK` | 1 | 2 | `sGUIExt::checkEditNameType`, `uGUICharacterEdit::moveDialog` |
| `NAME_CHECK_NONE_BOTH` | 2 | 1 | `sGUIExt::checkEditNameType` |
| `NAME_CHECK_NONE_EACH` | 3 | 1 | `sGUIExt::checkEditNameType` |
| `NAME_CHECK_FORBIT_LENGTH` | 4 | 1 | `sGUIExt::checkEditNameType` |
| `NAME_CHECK_FORBIT_NAME_FORBIT_CHAR` | 5 | 0 |  |
| `NAME_CHECK_OTHER` | 6 | 0 |  |

### `nCharacterEdit::EDIT_NAME_TYPE`

Declared in `nCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EDIT_NAME_FIRST` | 0 | 2 | `sGUIExt::checkEditNameType`, `uGUICharaEditPartsWrap::cPartsMyName::update` |
| `EDIT_NAME_LAST` | 1 | 2 | `sGUIExt::checkEditNameType`, `uGUICharaEditPartsWrap::cPartsMyName::update` |
| `EDIT_NAME_TYPE_NUM` | 2 | 0 |  |

### `nCharacterEdit::EDIT_TYPE`

Declared in `nCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EDIT_TYPE_NONE` | 0 | 1 | `uCharacterEdit::changeShape` |
| `EDIT_TYPE_SEX` | 1 | 2 | `uCharacterEdit::changeShape`, `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_COLOR_SKIN` | 2 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_HAIR` | 3 | 2 | `uCharacterEdit::changeShape`, `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_HAIR_COLOR` | 4 | 4 | `uCharacterEdit::getPropertyEditParameter`, `uGUICharaEditPartsWrap::cPartsColorHairAll::callbackApplyUndoRedo`, `uGUICharaEditPartsWrap::cPartsColorHairAll::callbackEditDefault` |
| `EDIT_TYPE_BEARD` | 5 | 2 | `uCharacterEdit::changeShape`, `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_BEARD_COLOR` | 6 | 4 | `uCharacterEdit::getPropertyEditParameter`, `uGUICharaEditPartsWrap::cPartsColorHairAll::callbackApplyUndoRedo`, `uGUICharaEditPartsWrap::cPartsColorHairAll::callbackEditDefault` |
| `EDIT_TYPE_MAKEUP` | 7 | 2 | `uCharacterEdit::changeShape`, `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_WRINKLE` | 8 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_SCAR` | 9 | 2 | `uCharacterEdit::changeShape`, `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_MAKEUP_COLOR` | 10 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_EYEBLOW_TEX_NO` | 11 | 2 | `uCharacterEdit::changeShape`, `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_EYEBLOW_COLOR` | 12 | 4 | `uCharacterEdit::getPropertyEditParameter`, `uGUICharaEditPartsWrap::cPartsColorHairAll::callbackApplyUndoRedo`, `uGUICharaEditPartsWrap::cPartsColorHairAll::callbackEditDefault` |
| `EDIT_TYPE_EYEBLOW_UV_OFFSET_X` | 13 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_EYEBLOW_UV_OFFSET_Y` | 14 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_EYEBLOW_MAYUKAITEN` | 15 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_EYEBLOW_MIKEN_TAKASA` | 16 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_EYEBLOW_MIKEN_HABA` | 17 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_SOKUTOUBU` | 18 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_HITAI` | 19 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_EYE` | 20 | 3 | `uCharacterEdit::changeShape`, `uCharacterEdit::getPropertyEditParameter`, `uGUICharacterEdit::getEditImageOffset` |
| `EDIT_TYPE_EYE_HITOMI_SIZE` | 21 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_EYE_SIZE` | 22 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_EYE_ANGLE` | 23 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_EYE_INTERVAL` | 24 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_EYE_COLOR_L` | 25 | 2 | `uCharacterEdit::getPropertyEditParameter`, `uGUICharaEditPartsWrap::cPartsColorEye::evInputPartsOpen` |
| `EDIT_TYPE_EYE_COLOR_R` | 26 | 2 | `uCharacterEdit::getPropertyEditParameter`, `uGUICharaEditPartsWrap::cPartsColorEye::evInputPartsOpen` |
| `EDIT_TYPE_EYE_HEIGHT` | 27 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_EYE_MABISASI_UPDOWN` | 28 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_EAR_SIZE` | 29 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_EAR_DIR` | 30 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_EAR_ELF` | 31 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_NOSE` | 32 | 3 | `uCharacterEdit::changeShape`, `uCharacterEdit::getPropertyEditParameter`, `uGUICharacterEdit::getEditImageOffset` |
| `EDIT_TYPE_NOSE_POS_Y` | 33 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_NOSE_SIZE_X` | 34 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_NOSE_HEIGHT` | 35 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_NOSE_DIR` | 36 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_HOBONE_UPDOWN` | 37 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_HOBONE_VALUE` | 38 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_HOHONIKU` | 39 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_ERAHONE_JYOUGE` | 40 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_ERAHONE_HABA` | 41 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_AGOSAKI_JYOUGE` | 42 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_AGOSAKI_HABA` | 43 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_MOTION_FILTER` | 44 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_MOUSE` | 45 | 3 | `uCharacterEdit::changeShape`, `uCharacterEdit::getPropertyEditParameter`, `uGUICharacterEdit::getEditImageOffset` |
| `EDIT_TYPE_HANAKUCHI_UPDOWN` | 46 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_AGO_ZENGO` | 47 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_KUCHI_HABA` | 48 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_KUCHI_ATSUSA` | 49 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_HEIGHT` | 50 | 2 | `uCharacterEdit::getPropertyEditParameter`, `uGUICharaEditPartsWrap::cReferenceUIEditSliderExt::setMsgNumStr` |
| `EDIT_TYPE_HEAD_SIZE` | 51 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_NECK_POS` | 52 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_NECK_SCALE` | 53 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_SHOULDER_SIZE` | 54 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_KUBIRE` | 55 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_CHEST` | 56 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_WRIST_SIZE` | 57 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_WEST_POS` | 58 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_WEST_SIZE` | 59 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_FOOT_SIZE` | 60 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_FAT` | 61 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_MASSLE` | 62 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_VOICE` | 63 | 2 | `uCharacterEdit::getPropertyEditParameter`, `uGUICharaEditPartsWrap::cReferenceUIEditSliderExt::setMsgNumStr` |
| `EDIT_TYPE_VOICE_PITCH` | 64 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_PRISET` | 65 | 3 | `uCharacterEdit::applyRedoUndo`, `uCharacterEdit::changeShape`, `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_PERSONAL` | 66 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_VOICE_FREQUENTLY` | 67 | 1 | `uCharacterEdit::getPropertyEditParameter` |
| `EDIT_TYPE_REDOUNDO_INIT` | 68 | 4 | `uCharacterEdit::applyRedoUndo`, `uCharacterEdit::moveMain`, `uCharacterEdit::registerRedoUndo` |
| `EDIT_TYPE_REDOUNDO_RANDOM` | 69 | 1 | `uCharacterEdit::randamFace` |
| `EDIT_TYPE_LOAD` | 70 | 1 | `uCharacterEdit::loadEditData` |
| `EDIT_TYPE_DEFAULT` | 71 | 1 | `uGUICharacterEdit::evInputEditDefault` |
| `EDIT_TYPE_MAX` | 72 | 2 | `uCharacterEdit::checkDiffEditParam`, `uCharacterEdit::searchDiffEditParam` |

### `nCharacterEdit::EDIT_UPDATE_FLAG`

Declared in `nCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EDIT_UPDATE_FLAG_NONE` | 0 | 2 | `uCharacterEdit::checkDiffEditParam`, `uCharacterEdit::getChageNeed` |
| `EDIT_UPDATE_FLAG_PAY` | 1 | 1 | `uCharacterEdit::getChageNeed` |
| `EDIT_UPDATE_FLAG_FREE` | 2 | 1 | `uCharacterEdit::getChageNeed` |
| `EDIT_UPDATE_FLAG_ERROR` | 1073741824 | 0 |  |

### `nCharacterEdit::EDIT_WARN_TYPE`

Declared in `nCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `INIT_WARN_NONE` | 0 | 1 | `uGUICharacterEdit::uGUICharacterEdit` |
| `INIT_WARN_RANDOM` | 1 | 1 | `uGUICharacterEdit::evCtrlDecideMainCore` |
| `INIT_WARN_SEX` | 2 | 0 |  |
| `INIT_WARN_PRISET` | 3 | 0 |  |
| `INIT_WARN_DEFAULT` | 4 | 1 | `uGUICharacterEdit::evCtrlEditDefault` |
| `CHRGE_VOICE_GP_SHOP` | 5 | 0 |  |
| `INIT_WARN_TYPE_NUM` | 6 | 0 |  |

### `nCharacterEdit::EQUIP_PRESET_OPOTION`

Declared in `nCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PRESET_OPTION_NOHEAD` | 1 | 0 |  |
| `PRESET_OPTION_MINE` | 2 | 0 |  |

### `nCharacterEdit::PALETTE`

Declared in `nCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PALETTE_HAIR` | 0 | 2 | `uCharacterEdit::loadPaletteNum`, `uEditSaveLoadFlow::processLoad` |
| `PALETTE_BEARD` | 1 | 1 | `uCharacterEdit::loadPaletteNum` |
| `PALETTE_EYEBROW` | 2 | 1 | `uCharacterEdit::loadPaletteNum` |
| `PALETTE_MAKE` | 3 | 1 | `uCharacterEdit::loadPaletteNum` |
| `PALETTE_SCAR` | 4 | 1 | `uCharacterEdit::loadPaletteNum` |
| `PALETTE_EYE` | 5 | 1 | `uCharacterEdit::loadPaletteNum` |
| `PALETTE_NOSE` | 6 | 1 | `uCharacterEdit::loadPaletteNum` |
| `PALETTE_MOUSE` | 7 | 1 | `uCharacterEdit::loadPaletteNum` |
| `PALETTE_MAX` | 8 | 0 |  |

### `nCharacterEdit::PARTS_EVENT`

Declared in `nCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PARTS_EVENT_DECIDE` | 0 | 18 | `uCharacterEdit::changeShape`, `uGUICharaEditPartsWrap::cPartsBase::evInputPartsDecide`, `uGUICharaEditPartsWrap::cPartsBase::update` |
| `PARTS_EVENT_CANCEL` | 1 | 10 | `uCharacterEdit::changeShape`, `uGUICharaEditPartsWrap::cPartsColor::evInputPartsClose`, `uGUICharaEditPartsWrap::cPartsColor::getSelectIdx` |
| `PARTS_EVENT_SELECTING` | 2 | 6 | `uGUICharaEditPartsWrap::cPartsBase::update`, `uGUICharaEditPartsWrap::cPartsColor::getSelectIdx`, `uGUICharaEditPartsWrap::cPartsColorEye::getSelectIdx` |
| `PARTS_EVENT_LEAVE` | 3 | 0 |  |
| `PARTS_EVENT_TOP` | 4 | 4 | `uGUICharaEditPartsWrap::cPartsRadioSlider::getSelectIdx`, `uGUICharacterEdit::changePersonal`, `uGUICharacterEdit::evInputTopSubChild` |

### `nCharacterEdit::SAVE_LOAD_MODE`

Declared in `nCharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SAVE_LOAD_MODE_SAVE` | 0 | 0 |  |
| `SAVE_LOAD_MODE_LOAD` | 1 | 0 |  |
| `SAVE_LOAD_MODE_MAX` | 2 | 0 |  |
| `SAVE_LOAD_MODE_NONE` | 3 | 0 |  |

### `uGUICharacterEdit::HELPER_UI_TYPE`

Declared in `uGUICharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `HELPER_TYPE_NONE` | 0 | 0 |  |
| `HELPER_HISTORY_L` | 1 | 1 | `uGUICharacterEdit::setUnderHelperUI` |
| `HELPER_HISTORY_R` | 2 | 1 | `uGUICharacterEdit::setUnderHelperUI` |
| `HELPER_DEFAULT` | 3 | 1 | `uGUICharacterEdit::setUnderHelperUI` |
| `HELPER_MODEL_ROTA` | 4 | 1 | `uGUICharacterEdit::setUnderHelperUI` |
| `HELPER_CAMERA_ROTA` | 5 | 1 | `uGUICharacterEdit::setUnderHelperUI` |
| `HELPER_SAVE_LOAD` | 6 | 1 | `uGUICharacterEdit::setUnderHelperUI` |
| `HELPER_PAUSE` | 7 | 1 | `uGUICharacterEdit::setUnderHelperUI` |
| `HELPER_TRIAL_VOICE` | 8 | 1 | `uGUICharacterEdit::setUnderHelperUI` |
| `HELPER_TRIAL_FACE` | 9 | 1 | `uGUICharacterEdit::setUnderHelperUI` |
| `HELPER_TYPE_NUM` | 10 | 0 |  |

### `uGUICharacterEdit::PR`

Declared in `uGUICharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PR_MAIN` | 0 | 20 | `uCharacterEditCameraBase::updateCameraParam`, `uGUICharacterEdit::evCloseSubChild`, `uGUICharacterEdit::evCtrlCancel` |
| `PR_SUB` | 1 | 20 | `uCharacterEdit::callbackSetupVoice`, `uCharacterEditCameraBase::updateCameraParam`, `uGUICharaEditPartsWrap::cPartsRadioSlider::callbackApplyUndoRedo` |
| `PR_WARNING_DECIDE` | 2 | 2 | `uGUICharacterEdit::setUnderHelperUI`, `uGUICharacterEdit::updateWait` |
| `PR_WARNING_EXIT` | 3 | 2 | `uGUICharacterEdit::setUnderHelperUI`, `uGUICharacterEdit::updateWait` |
| `PR_WARNING_INIT` | 4 | 2 | `uGUICharacterEdit::setUnderHelperUI`, `uGUICharacterEdit::updateWait` |
| `PR_WARNING_CARD` | 5 | 1 | `uGUICharacterEdit::setUnderHelperUI` |
| `PR_SELECT_STAGE` | 6 | 8 | `uGUICharacterEdit::evCtrlDecide`, `uGUICharacterEdit::evCtrlMouseClickStage`, `uGUICharacterEdit::evCtrlMouseOverStage` |
| `PR_SELECT_EQUIP` | 7 | 9 | `uGUICharacterEdit::evCtrlDecide`, `uGUICharacterEdit::evCtrlMouseClickEquip`, `uGUICharacterEdit::evCtrlMouseOverEquip` |
| `PR_SELECT_SAVE_LOAD` | 8 | 2 | `uGUICharacterEdit::setUnderHelperUI`, `uGUICharacterEdit::updateWait` |
| `PR_GP_SHOP` | 9 | 3 | `uGUICharacterEdit::setProc`, `uGUICharacterEdit::setUnderHelperUI`, `uGUICharacterEdit::updateWait` |
| `PR_END` | 10 | 3 | `uGUICharacterEdit::moveDialog`, `uGUICharacterEdit::moveDialogExit`, `uGUICharacterEdit::setProc` |
| `PR_MAX` | 11 | 3 | `uGUICharacterEdit::evCtrlMouseClickMain`, `uGUICharacterEdit::getVPos`, `uGUICharacterEdit::moveInput` |

### `uGUICharacterEdit::BUILD_MODE`

Declared in `uGUICharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `BUILD_MODE_CREATE` | 0 | 1 | `uGUICharacterEdit::uGUICharacterEdit` |
| `BUILD_MODE_REGIST` | 1 | 2 | `uGUICharacterEdit::createPartsPulldown`, `uGUICharacterEdit::createPartsRadioButtonCore` |

### `uGUICharacterEdit::EDIT_SAVE_LOAD_ROUTINE`

Declared in `uGUICharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EDIT_SAVE_LOAD_ROUTINE_INIT` | 0 | 2 | `uGUICharacterEdit::moveSaveLoad`, `uGUICharacterEdit::uGUICharacterEdit` |
| `EDIT_SAVE_LOAD_ROUTINE_WAIT` | 1 | 1 | `uGUICharacterEdit::moveSaveLoad` |
| `EDIT_SAVE_LOAD_ROUTINE_END` | 2 | 1 | `uGUICharacterEdit::moveSaveLoad` |

### `uGUICharacterEdit::EDIT_DIALOG_ROUTINE`

Declared in `uGUICharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EDIT_DIALOG_INIT` | 0 | 3 | `uGUICharacterEdit::moveDialog`, `uGUICharacterEdit::moveDialogExit`, `uGUICharacterEdit::uGUICharacterEdit` |
| `EDIT_DIALOG_WAIT_NAME` | 1 | 1 | `uGUICharacterEdit::moveDialog` |
| `EDIT_DIALOG_WAIT_EDIT` | 2 | 2 | `uGUICharacterEdit::moveDialog`, `uGUICharacterEdit::moveDialogExit` |
| `EDIT_DIALOG_END` | 3 | 2 | `uGUICharacterEdit::moveDialog`, `uGUICharacterEdit::moveDialogExit` |

### `uGUICharacterEdit::GP_SHOP_ROUTINE`

Declared in `uGUICharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `GP_SHOP_ROUTINE_INIT` | 0 | 2 | `uGUICharacterEdit::moveGpShop`, `uGUICharacterEdit::uGUICharacterEdit` |
| `GP_SHOP_ROUTINE_WAIT` | 1 | 1 | `uGUICharacterEdit::moveGpShop` |
| `GP_SHOP_CHAGE_INFO_INIT` | 2 | 1 | `uGUICharacterEdit::moveGpShop` |
| `GP_SHOP_CHAGE_INFO_MOVE` | 3 | 1 | `uGUICharacterEdit::moveGpShop` |
| `GP_SHOP_CHAGE_INFO_FINAL` | 4 | 1 | `uGUICharacterEdit::moveGpShop` |
| `GP_SHOP_ROUTINE_END` | 5 | 1 | `uGUICharacterEdit::moveGpShop` |
| `GP_SHOP_ROUTINE_ERROR` | 6 | 1 | `uGUICharacterEdit::moveGpShop` |

### `uGUICharacterEdit::EDIT_UPDATE_TYPE`

Declared in `uGUICharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EDIT_UPDATE_NONE` | 0 | 1 | `uGUICharacterEdit::updateChargeIcon` |
| `EDIT_UPDATE_FREE` | 1 | 1 | `uGUICharacterEdit::updateChargeIcon` |
| `EDIT_UPDATE_CHARGE` | 2 | 1 | `uGUICharacterEdit::updateChargeIcon` |

### `uGUICharacterEdit::EDIT_GMD_TYPE`

Declared in `uGUICharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `EDIT_GMD_TYPE_EDIT` | 0 | 0 |  |
| `EDIT_GMD_TYPE_HELP` | 1 | 0 |  |
| `EDIT_GMD_TYPE_DIALOG` | 2 | 0 |  |
| `EDIT_GMD_TYPE_CAST_NAME` | 3 | 0 |  |
| `EDIT_GMD_TYPE_NUM` | 4 | 0 |  |

### `uGUICharacterEdit::CAMERA_INPUT_MASK`

Declared in `uGUICharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `CAMERA_INPUT_MASK_MAIN` | 0 | 0 |  |
| `CAMERA_INPUT_MASK_MAIN_A` | 1 | 0 |  |
| `CAMERA_INPUT_MASK_SUB` | 2 | 0 |  |
| `CAMERA_INPUT_MASK_HELPER` | 3 | 0 |  |
| `CAMERA_INPUT_MASK_NUM` | 4 | 0 |  |

### `uGUICharacterEdit::SW`

Declared in `uGUICharacterEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `SW_MAIN` | 0 | 0 |  |
| `SW_SUB` | 1 | 0 |  |
| `SW_END` | 2 | 0 |  |
| `SW_SALON_MAIN` | 3 | 0 |  |
| `SW_SALON_SUB` | 4 | 0 |  |
| `SW_SALON_END` | 5 | 0 |  |

### `uGUICharacterEditPopCard::PR`

Declared in `uGUICharacterEditPopCard.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `PR_DEFAULT` | 0 | 2 | `uGUICharacterEditPopCard::moveInput`, `uGUICharacterEditPopCard::uGUICharacterEditPopCard` |
| `PR_PULLDOWN` | 1 | 1 | `uGUICharacterEditPopCard::moveEvent` |

### `uGUICharacterEditPopCard::UNIT_TYPE`

Declared in `uGUICharacterEditPopCard.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `TYPE_PLAYER` | 0 | 4 | `uGUICharacterEditPopCard::setup`, `uGUICharacterEditPopCard::uGUICharacterEditPopCard`, `uGUIMap::createMarker` |
| `TYPE_PAWN` | 1 | 2 | `cMenuPawnShareRange::initPawnShareRange`, `uGUIGaugeEnemy::SetTargetIcons` |

### `uGUICharacterEditPopCard::GMD_TYPE`

Declared in `uGUICharacterEditPopCard.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `GMD_TYPE_JOB` | 0 | 0 |  |

### `uGUICharacterEditPopCard::BUTTON_ID`

Declared in `uGUICharacterEditPopCard.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `BUTTON_DECIDE` | 0 | 0 |  |
| `BUTTON_CANCEL` | 1 | 0 |  |
| `BUTTON_NUM` | 2 | 0 |  |

### `uGUICharacterEditPopCard::VPOS`

Declared in `uGUICharacterEditPopCard.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `VPOS_PULLDOWN` | 0 | 0 |  |
| `VPOS_BUTTONS` | 1 | 0 |  |
| `VPOS_NUM` | 2 | 0 |  |

### `uGUICharacterEditPopCard::MOUSE_ID`

Declared in `uGUICharacterEditPopCard.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `MOUSE_ID_PULLDOWN` | 0 | 0 |  |
| `MOUSE_ID_DECIDE` | 1 | 0 |  |
| `MOUSE_ID_CANCEL` | 2 | 0 |  |

### `uGUICharaEditPartsWrap::VOICE_PITCH_TYPE`

Declared in `uGUICharaEditPartsWrap.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `VOICE_PITCH_L` | 0 | 0 |  |
| `VOICE_PITCH_M` | 1 | 0 |  |
| `VOICE_PITCH_H` | 2 | 0 |  |
| `VOICE_PITCH_MAX` | 2 | 1 | `uGUICharaEditPartsWrap::cReferenceUIEditSliderExt::setMsgNumStr` |
| `VOICE_PITCH_START` | 94 | 1 | `uGUICharaEditPartsWrap::cReferenceUIEditSliderExt::setMsgNumStr` |

### `uGUICharaEditPartsWrap::cPartsMyName::NAME_INPUT_RNO`

Declared in `uGUICharaEditPartsWrap.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `NAME_INPUT_SELECT` | 0 | 3 | `uGUICharaEditPartsWrap::cPartsMyName::cPartsMyName`, `uGUICharaEditPartsWrap::cPartsMyName::evInputPartsOpen`, `uGUICharaEditPartsWrap::cPartsMyName::update` |
| `NAME_INPUT_NAME` | 1 | 4 | `uGUICharaEditPartsWrap::cPartsMyName::evCtrlPartsMouseClick`, `uGUICharaEditPartsWrap::cPartsMyName::evInputPartsDecide`, `uGUICharaEditPartsWrap::cPartsMyName::moveInputParts` |

### `uGUICharaEditPartsWrap::cPartsMyName::NAME_TYPE`

Declared in `uGUICharaEditPartsWrap.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `NAME_FIRST` | 0 | 0 |  |
| `NAME_LAST` | 1 | 0 |  |
| `NAME_TYPE_NUM` | 2 | 0 |  |

### `uGUICharaEditPartsWrap::cPartsMyName::NAME_CHECK`

Declared in `uGUICharaEditPartsWrap.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `NAME_CHECK_OK` | 0 | 2 | `sGUIExt::checkEditNameType`, `uGUICharacterEdit::moveDialog` |
| `NAME_CHECK_FAIL` | 1 | 0 |  |

### `uGUICharaEditPartsWrap::cPartsImage::cObject::OBJECT_FLAG`

Declared in `uGUICharaEditPartsWrap.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `FLAG_NONE` | 0 | 0 |  |
| `FLAG_REWARD` | 1 | 0 |  |

### `uGUICharaEditPartsWrap::cPartsRadioSlider::UI_TYPE`

Declared in `uGUICharaEditPartsWrap.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `UI_TYPE_BUTTON` | 0 | 0 |  |
| `UI_TYPE_SLIDER` | 1 | 0 |  |

### `uGUICharaEditPartsWrap::cPartsRadioSlider::ICON_KEY`

Declared in `uGUICharaEditPartsWrap.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `ICON_KEY_LOCK` | 0 | 0 |  |
| `ICON_KEY_UNLOCK` | 1 | 0 |  |

### `cCharacterEditPaletteBase::(unnamed)`

Declared in `cCharacterEditPaletteBase.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `FLAG_IS_AVAILABLE_PLAYER_FIRST_EDIT` | 1 | 0 |  |
| `FLAG_IS_AVAILABLE_PLAYER_HAIR_SALOON` | 2 | 0 |  |
| `FLAG_IS_AVAILABLE_PAWN_FIRST_EDIT` | 4 | 0 |  |
| `FLAG_IS_AVAILABLE_PAWN_HAIR_SALOON` | 8 | 0 |  |
| `FLAG_IS_AVAILABLE_REWARD` | 16 | 0 |  |

### `cCharacterEditCameraParam::(unnamed)`

Declared in `rCharacterEditCameraParam.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DATA_VERSION` | 4 | 8 | `rActorLight::loadData`, `rEmEffectTable::loadData`, `rEmMsgTable::loadData` |

### `cCharacterEditColorDef::(unnamed)`

Declared in `rCharacterEditColorDef.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DATA_VERSION` | 34 | 8 | `rActorLight::loadData`, `rEmEffectTable::loadData`, `rEmMsgTable::loadData` |

### `cCharacterEditModelPalette::(unnamed)`

Declared in `rCharacterEditModelPalette.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DATA_VERSION` | 34 | 8 | `rActorLight::loadData`, `rEmEffectTable::loadData`, `rEmMsgTable::loadData` |

### `cCharacterEditPresetPalette::(unnamed)`

Declared in `rCharacterEditPresetPalette.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DATA_VERSION` | 34 | 8 | `rActorLight::loadData`, `rEmEffectTable::loadData`, `rEmMsgTable::loadData` |

### `cCharacterEditTexturePalette::(unnamed)`

Declared in `rCharacterEditTexturePalette.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DATA_VERSION` | 34 | 8 | `rActorLight::loadData`, `rEmEffectTable::loadData`, `rEmMsgTable::loadData` |

### `cCharacterEditVoicePalette::(unnamed)`

Declared in `rCharacterEditVoicePalette.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DATA_VERSION` | 34 | 8 | `rActorLight::loadData`, `rEmEffectTable::loadData`, `rEmMsgTable::loadData` |

### `cCharacterEditVoicePalette::(unnamed)`

Declared in `rCharacterEditVoicePalette.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `VOICE_FLAG_DISABLE_PITCH_CHANGE` | 1 | 0 |  |
| `VOICE_FLAG_CHARGE_VOICE` | 2 | 0 |  |

### `rTexDetailEdit::DETAIL_TYPE`

Declared in `rTexDetailEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `DETAIL_TYPE_HIGHEST` | 0 | 0 |  |
| `DETAIL_TYPE_HIGH` | 1 | 0 |  |
| `DETAIL_TYPE_MEDIUM` | 2 | 0 |  |
| `DETAIL_TYPE_LOW` | 3 | 0 |  |
| `DETAIL_TYPE_LOWEST` | 4 | 0 |  |

### `rTexDetailEdit::TEX_LIMIT`

Declared in `rTexDetailEdit.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `TEX_LIMIT_ON` | 0 | 0 |  |
| `TEX_LIMIT_OFF` | 1 | 0 |  |
| `TEX_LIMIT_NUM` | 2 | 0 |  |

### `rEditStageParam::(unnamed)`

Declared in `rEditStageParam.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `WEATHER_NUM` | 2 | 0 |  |

### `rEditStageParam::(unnamed)`

Declared in `rEditStageParam.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `TYPE_PLAYER_EDIT` | 0 | 0 |  |
| `TYPE_PAWN_EDIT` | 1 | 0 |  |
| `TYPE_BEAUTY_PARLOR` | 2 | 0 |  |

### `rEditStageParam::(unnamed)`

Declared in `rEditStageParam.h`.

| Enumerator | Value | Rendered bodies naming it | For example |
| --- | --- | --- | --- |
| `FLAG_WORLD_OFFSET` | 1 | 0 |  |
<!-- feature:character-creation-enums end -->

# Death, revival and lantern packets

Every [packet](../glossary.md#packet) class of the exported headers (`Protocol/UserSession/S2C.h`, `C2S.h`) in this feature, with its members as [DWARF](../glossary.md#dwarf) names them, in their order. The members' types are in the headers.

| Packet | Members |
| --- | --- |
| `C2S_CHARACTER_DEAD_NOTICE` | `m_usError`, `m_bIsReceived` |
| `C2S_CHARACTER_GOLDEN_REVIVE_REQ` | `m_usError`, `m_unHpMax`, `m_bIsReceived` |
| `C2S_CHARACTER_PENALTY_REVIVE_REQ` | `m_usError`, `m_unHpMax`, `m_bIsReceived` |
| `C2S_CHARACTER_POINT_REVIVE_REQ` | `m_usError`, `m_unHpMax`, `m_bIsReceived` |
| `C2S_CHARGE_REVIVE_POINT_REQ` | `m_usError`, `m_bIsReceived` |
| `C2S_GET_PENALTY_HEAL_STAY_PRICE_REQ` | `m_usError`, `m_bIsReceived` |
| `C2S_GET_REVIVE_CHARGEABLE_TIME_REQ` | `m_usError`, `m_bIsReceived` |
| `C2S_GET_REVIVE_POINT_REQ` | `m_usError`, `m_bIsReceived` |
| `C2S_GET_STAY_PRICE_REQ` | `m_usError`, `m_unInnID`, `m_bIsReceived` |
| `C2S_LOST_PAWN_GOLDEN_REVIVE_REQ` | `m_usError`, `m_unPawnId`, `m_bIsReceived` |
| `C2S_LOST_PAWN_POINT_REVIVE_REQ` | `m_usError`, `m_unPawnId`, `m_bIsReceived` |
| `C2S_LOST_PAWN_REVIVE_REQ` | `m_usError`, `m_unPawnID`, `m_bIsReceived` |
| `C2S_LOST_PAWN_WALLET_REVIVE_REQ` | `m_usError`, `m_unPawnId`, `m_ucType`, `m_unReviveCost`, `m_bIsReceived` |
| `C2S_PAWN_DEAD_NOTICE` | `m_usError`, `m_unPawnId`, `m_bIsReceived` |
| `C2S_PAWN_GOLDEN_REVIVE_REQ` | `m_usError`, `m_unPawnId`, `m_unHpMax`, `m_bIsReceived` |
| `C2S_PAWN_POINT_REVIVE_REQ` | `m_usError`, `m_unPawnId`, `m_unHpMax`, `m_bIsReceived` |
| `C2S_STAY_PENALTY_HEAL_INN_REQ` | `m_usError`, `m_unPrice`, `m_unHpMax`, `m_PawnHpMaxList`, `m_bIsReceived` |
| `C2S_UPDATE_HIDE_PAWN_LANTERN_REQ` | `m_usError`, `m_bHide`, `m_bIsReceived` |
| `S2C_CHARACTER_GOLDEN_REVIVE_RES` | `m_usError`, `m_nResult`, `m_unGP`, `m_bIsReceived` |
| `S2C_CHARACTER_PENALTY_REVIVE_RES` | `m_usError`, `m_nResult`, `m_bIsReceived` |
| `S2C_CHARACTER_POINT_REVIVE_RES` | `m_usError`, `m_nResult`, `m_ucRevivePoint`, `m_bIsReceived` |
| `S2C_CHARACTER_REVIVE_NOTICE` | `m_usError`, `m_unCharacterId`, `m_bIsReceived` |
| `S2C_CHARGE_REVIVE_POINT_RES` | `m_usError`, `m_nResult`, `m_ucRevivePoint`, `m_bIsReceived` |
| `S2C_FINISH_DEATH_PENALTY_NOTICE` | `m_usError`, `m_bIsReceived` |
| `S2C_FINISH_DEATH_PENALTY_OTHER_NOTICE` | `m_usError`, `m_unCharacterID`, `m_bIsReceived` |
| `S2C_FINISH_LANTERN_NOTICE` | `m_usError`, `m_bIsReceived` |
| `S2C_FINISH_LANTERN_OTHER_NOTICE` | `m_usError`, `m_unCharacterID`, `m_bIsReceived` |
| `S2C_GET_PENALTY_HEAL_STAY_PRICE_RES` | `m_usError`, `m_nResult`, `m_ucPointType`, `m_unPoint`, `m_bIsReceived` |
| `S2C_GET_REVIVE_CHARGEABLE_TIME_RES` | `m_usError`, `m_nResult`, `m_unRemainTime`, `m_bIsReceived` |
| `S2C_GET_REVIVE_POINT_RES` | `m_usError`, `m_nResult`, `m_ucRevivePoint`, `m_bIsReceived` |
| `S2C_GET_STAY_PRICE_RES` | `m_usError`, `m_nResult`, `m_ucPointType`, `m_unPoint`, `m_bIsReceived` |
| `S2C_LOST_PAWN_GOLDEN_REVIVE_RES` | `m_usError`, `m_nResult`, `m_unPawnId`, `m_ucGP`, `m_bIsReceived` |
| `S2C_LOST_PAWN_POINT_REVIVE_RES` | `m_usError`, `m_nResult`, `m_unPawnId`, `m_ucRevivePoint`, `m_bIsReceived` |
| `S2C_LOST_PAWN_REVIVE_RES` | `m_usError`, `m_nResult`, `m_unPawnID`, `m_bIsReceived` |
| `S2C_LOST_PAWN_WALLET_REVIVE_RES` | `m_usError`, `m_nResult`, `m_unPawnId`, `m_ucType`, `m_unValue`, `m_bIsReceived` |
| `S2C_PAWN_GOLDEN_REVIVE_RES` | `m_usError`, `m_nResult`, `m_unPawnId`, `m_unGP`, `m_bIsReceived` |
| `S2C_PAWN_POINT_REVIVE_RES` | `m_usError`, `m_nResult`, `m_unPawnId`, `m_ucRevivePoint`, `m_bIsReceived` |
| `S2C_PAWN_REVIVE_NOTICE` | `m_usError`, `m_unPawnId`, `m_bIsReceived` |
| `S2C_START_DEATH_PENALTY_NOTICE` | `m_usError`, `m_unRemainTime`, `m_bIsReceived` |
| `S2C_START_DEATH_PENALTY_OTHER_NOTICE` | `m_usError`, `m_unCharacterID`, `m_bIsReceived` |
| `S2C_START_LANTERN_NOTICE` | `m_usError`, `m_unRemainTime`, `m_bIsReceived` |
| `S2C_START_LANTERN_OTHER_NOTICE` | `m_usError`, `m_unCharacterID`, `m_bIsReceived` |
| `S2C_STAY_PENALTY_HEAL_INN_RES` | `m_usError`, `m_nResult`, `m_ucPointType`, `m_unPoint`, `m_bIsReceived` |
| `S2C_UPDATE_HIDE_PAWN_LANTERN_RES` | `m_usError`, `m_unResult`, `m_bHide`, `m_bIsReceived` |
| `S2C_UPDATE_REVIVE_POINT_NOTICE` | `m_usError`, `m_unCharacterId`, `m_ucRevivePoint`, `m_bIsReceived` |

# Shop packets

The [packets](../glossary.md#packet) of the shops, the bazaar, the gacha and the GP course, as the export's [DWARF](../glossary.md#dwarf) classes give them (`Protocol/UserSession/S2C.h`, `C2S.h`, `Protocol/LoginSession/L2C.h`). A packet is kept when its name matches the feature's strict tokens or its members carry a `CData` of the feature's packet-data headers (`Shop.h`, `Bazaar.h`, `Gacha.h`, `BoxGacha.h`, `GP.h`, `DLCLineup.h`); the candidates the broader name tokens over-matched are listed at the end. `m_usError` and `m_bIsReceived`, on every packet, are left out; a C2S class the export defines has only the members the client keeps. The [shops page](../../explanation/features/shops.md) explains them.

<!-- generated: 56 packets kept (4 C2S, 1 L2C, 51 S2C), 11 candidates dropped -->

| Packet | Members (DWARF) | CData groups |
| --- | --- | --- |
| `C2S_BAZAAR_GET_ITEM_LIST_REQ` | `m_ItemIdList` | Common |
| `C2S_BAZAAR_PROCEEDS_REQ` | `m_ullBazaarId`, `m_unItemId`, `m_usSequence`, `m_ItemStorageIndicateNum` | Character |
| `C2S_BOX_GACHA_BUY_REQ` | `m_unId`, `m_unDrawId`, `m_unSettlementId`, `m_unPrice` |  |
| `C2S_BUY_SHOP_GOODS_REQ` | `m_unGoodsIndex`, `m_unNum`, `m_ucStorageType`, `m_unPrice` |  |
| `L2C_GP_COURSE_GET_INFO_RES` | `m_unResult`, `m_CourseInfo`, `m_Effects`, `m_unVersion` | GP |
| `S2C_BAZAAR_CANCEL_RES` | `m_nResult`, `m_ullBazaarId` |  |
| `S2C_BAZAAR_EXHIBIT_RES` | `m_nResult`, `m_ullBazaarId` |  |
| `S2C_BAZAAR_GET_CHARACTER_LIST_RES` | `m_nResult`, `m_BazaarList` | Bazaar |
| `S2C_BAZAAR_GET_EXHIBIT_POSSIBLE_NUM_RES` | `m_nResult`, `m_unNum`, `m_unAdd` |  |
| `S2C_BAZAAR_GET_ITEM_HISTORY_INFO_RES` | `m_nResult`, `m_unItemId`, `m_BazaarItemHistoryList` | Bazaar |
| `S2C_BAZAAR_GET_ITEM_INFO_RES` | `m_nResult`, `m_unItemId`, `m_BazaarItemList` | Bazaar |
| `S2C_BAZAAR_GET_ITEM_LIST_RES` | `m_nResult`, `m_ItemList` | Bazaar |
| `S2C_BAZAAR_GET_ITEM_PRICE_LIMIT_RES` | `m_nResult`, `m_unItemId`, `m_unLow`, `m_unHigh`, `m_usNum` |  |
| `S2C_BAZAAR_PROCEEDS_NTC` | `m_ullBazaarId`, `m_unItemId`, `m_unProceeds` |  |
| `S2C_BAZAAR_PROCEEDS_RES` | `m_nResult`, `m_ullBazaarId` |  |
| `S2C_BAZAAR_RECEIVE_PROCEEDS_RES` | `m_nResult`, `m_unProceeds` |  |
| `S2C_BAZAAR_RE_EXHIBIT_RES` | `m_nResult`, `m_ullBazaarId` |  |
| `S2C_BOX_GACHA_BUY_RES` | `m_nResult`, `m_unId`, `m_BoxGachaItemList` | BoxGacha |
| `S2C_BOX_GACHA_DRAW_INFO_RES` | `m_nResult`, `m_unId`, `m_BoxGachaItemList` | BoxGacha |
| `S2C_BOX_GACHA_LIST_RES` | `m_nResult`, `m_BoxGachaList` | BoxGacha |
| `S2C_BOX_GACHA_RESET_RES` | `m_nResult`, `m_unId` |  |
| `S2C_BUY_SHOP_GOODS_RES` | `m_nResult`, `m_ucPointType`, `m_unPoint` |  |
| `S2C_CHANGE_CAP_TO_GP_RES` | `m_unResult`, `m_unChangeListID`, `m_unGP`, `m_unCAP` |  |
| `S2C_DLC_GET_BOUGHT_RES` | `m_nResult`, `m_Boughts` | DLCLineup |
| `S2C_DLC_GET_HISTORY_RES` | `m_nResult`, `m_Historys` | DLCLineup |
| `S2C_DLC_USE_RES` | `m_nResult`, `m_Boughts` | DLCLineup |
| `S2C_GACHA_BUY_RES` | `m_nResult`, `m_unId`, `m_GachaItemList` | Gacha |
| `S2C_GACHA_LIST_RES` | `m_nResult`, `m_GachaList` | Gacha |
| `S2C_GET_CAP_TO_GP_CHANGE_LIST_RES` | `m_unResult`, `m_List` | GP |
| `S2C_GET_GP_DETAIL_RES` | `m_unResult`, `m_GPList` | GP |
| `S2C_GET_GP_PERIOD_RES` | `m_unResult`, `m_GPPeriodList` | GP |
| `S2C_GET_GP_RES` | `m_unResult`, `m_unGP`, `m_llUseLimit`, `m_ullRealTime`, `m_usMilliseconds` |  |
| `S2C_GET_SHOP_GOODS_LIST_RES` | `m_nResult`, `m_GoodsParamList` | Shop |
| `S2C_GP_COURSE_END_NTC` | `m_unCourseID`, `m_unannounceType` |  |
| `S2C_GP_COURSE_END_PARTY_NTC` | `m_ucMemberIndex`, `m_unCourseID` |  |
| `S2C_GP_COURSE_EXTEND_NTC` | `m_unCourseID`, `m_ullFinishDateTime` |  |
| `S2C_GP_COURSE_GET_AVAILABLE_LIST_RES` | `m_unResult`, `m_Items` | GP |
| `S2C_GP_COURSE_GET_VALID_LIST_RES` | `m_unResult`, `m_Items` | GP |
| `S2C_GP_COURSE_GET_VERSION_RES` | `m_unResult`, `m_unVersion` |  |
| `S2C_GP_COURSE_START_NTC` | `m_unCourseID`, `m_ullFinishDateTime`, `m_unannounceType` |  |
| `S2C_GP_COURSE_START_PARTY_NTC` | `m_ucMemberIndex`, `m_unCourseID`, `m_unannounceType`, `m_ullFinishDateTime` |  |
| `S2C_GP_COURSE_USE_FROM_AVAILABLE_RES` | `m_unResult`, `m_ullFinishDateTime` |  |
| `S2C_GP_EDIT_GET_GP_PRICE_RES` | `m_unResult`, `m_unPrice` |  |
| `S2C_GP_EDIT_GET_VOICE_LIST_RES` | `m_unResult`, `m_VoiceList` | CharacterEdit |
| `S2C_GP_EDIT_VOICE_GET_BUY_HISTORY_RES` | `m_unResult`, `m_Items` | GP |
| `S2C_GP_SHOP_CAN_BUY_PAWN_RES` | `m_unResult`, `m_bCanBuy`, `m_unLineupId` |  |
| `S2C_GP_SHOP_CAN_BUY_PAWN_VOICE_RES` | `m_unResult`, `m_bCanBuy`, `m_unLineupId` |  |
| `S2C_GP_SHOP_DISPLAY_BUY_RES` | `m_unResult`, `m_unLineupId`, `m_CommonIdList`, `m_unBalance`, `m_wstrLineupName` | Common |
| `S2C_GP_SHOP_DISPLAY_GET_LINEUP_RES` | `m_unResult`, `m_Items` | GP |
| `S2C_GP_SHOP_DISPLAY_GET_TYPE_RES` | `m_unResult`, `m_Items` | GP |
| `S2C_GP_SHOP_GET_BUY_HISTORY_RES` | `m_unResult`, `m_Items` | GP |
| `S2C_GP_SHOP_GET_CAP_CHARGE_URL_RES` | `m_unResult`, `m_wstrUrl` |  |
| `S2C_GP_SHOP_GET_COURSE_LINEUP_RES` | `m_unResult`, `m_Items` | GP |
| `S2C_GP_SHOP_GET_ITEM_LINEUP_RES` | `m_unResult`, `m_Items` | GP |
| `S2C_GP_SHOP_GET_PAWN_LINEUP_RES` | `m_unResult`, `m_Items` | GP |
| `S2C_SELL_ITEM_RES` | `m_nResult`, `m_ucPointType`, `m_unPoint` |  |

Dropped: the name matched one of the broader tokens, but the payload is another feature's or carries no `CData`. A group of *none* means the packet carries no `CData` of a packet-data header; the last column names the page that lists it, or *none*.

| Packet | Payload group | Listed on |
| --- | --- | --- |
| `C2S_JOB_VALUE_SHOP_BUY_ITEM_REQ` | none | none |
| `S2C_BUY_AREA_QUEST_HINT_RES` | none | [other packets](../other-packets.md) |
| `S2C_CLAN_SHOP_BUY_BUFF_ITEM_RES` | Common | [clans](../clans/packets.md) |
| `S2C_CLAN_SHOP_BUY_FUNCTION_ITEM_RES` | Common | [clans](../clans/packets.md) |
| `S2C_CLAN_SHOP_BUY_ITEM_NTC` | Clan | [clans](../clans/packets.md) |
| `S2C_CLAN_SHOP_GET_BUFF_ITEM_LIST_RES` | Clan | [clans](../clans/packets.md) |
| `S2C_CLAN_SHOP_GET_FUNCTION_ITEM_LIST_RES` | Clan | [clans](../clans/packets.md) |
| `S2C_JOB_VALUE_SHOP_BUY_ITEM_RES` | none | [other packets](../other-packets.md) |
| `S2C_JOB_VALUE_SHOP_GET_LINEUP_RES` | CharacterParam | [other packets](../other-packets.md) |
| `S2C_LIGHT_QUEST_GP_COMPLETE_RES` | Quest | [other packets](../other-packets.md) |
| `S2C_NETCAFE_ERROR_NTC` | none | [other packets](../other-packets.md) |

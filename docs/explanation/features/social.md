# Friends, mail, chat and the Caplink

How the client keeps a player's ties to others: the friend and black lists, the two kinds of mail, the chat and its channels, the profiles others see, and the Caplink, a companion service with its own friends, chats and profile. The first four go through the game server and use the [party](parties.md) page's request mechanism (a `cNetGameServer` wrapper, a request slot that tracks the request, a reader, a handler); the Caplink is a web service of its own. For readers who know the [game logic](../architecture/game-logic.md) and the [network layers](../architecture/network/index.md).

!!! warning "Partial"
    The classes, members, enums and parameter names come from the [ELF](../../reference/glossary.md#elf)'s debug information ([DWARF](../../reference/glossary.md#dwarf)), so they are facts. The feature's 52 classes (`sChat`, `sCaplinkManager`, `cCaplinkObject`, the friend, black-list, group-chat, mail and profile menus of `cMenuBase.h`, `uGUIChat`, `uGUICommunityList`, `uGUIMail`, `uGUIMailDetail`, `uGUIFreeGroupChat`, `uGUIPopProfile` and the 15 `uGUICaplink*` screens, [`cTbl2ChatMacro`](../../reference/data-classes/gui-and-text/cTbl2ChatMacro.md)) hold 1,257 methods with code: 731 have a [*rendered*](../../reference/glossary.md#rendered-body) body (code the reconstruction recovered) and 526 are [*stubs*](../../reference/glossary.md#stub) (a body not recovered); `sCaplinkManager` alone holds 208, 122 rendered. Of its 38 requests, 30 have a rendered wrapper; its 49 answers have 4 rendered `ReadPacket` bodies (`S2C_GET_FRIEND_LIST_RES`, `S2C_LOBBY_CHAT_MSG_NOTICE`, `S2C_GET_MY_CHARACTER_PROFILE_RES`, `S2C_SYSTEM_MAIL_GET_ALL_ITEM_RES`) and 3 rendered handlers (the friend list, the mail lists), and all 49 readers are stubs. `sChat::sendMessage` and the chat's senders are stubs, read here in [IDA](../../reference/glossary.md#ida) (corroboration only).

## At a glance

| | Client side | Server side ([packets](../../reference/glossary.md#packet)) |
| --- | --- | --- |
| Friends | `cNetGameServer::mFriendList : FriendInfoVec`, `mApplyingFriendList`, `mApprovingFriendList`, `mFriendUpdate` | `S2C_GET_FRIEND_LIST_RES` (`m_FriendInfoList`: `CDataFriendInfo`, and the two pending lists), `S2C_APPLY_FRIEND_NOTICE`, `S2C_APPROVE_FRIEND_NOTICE`, `S2C_REMOVE_FRIEND_NTC` |
| The black list | | `S2C_GET_BLACK_LIST_RES` (`m_BlackList`: `CDataCommunityCharacterBaseInfo`), `S2C_ADD_BLACK_LIST_RES`, `S2C_REMOVE_BLACK_LIST_RES` |
| Mail | the open mail's text (`mpMailGetTextPacket`, `mpSysMailGetTextPacket`) | the lists in pages (`..._GET_LIST_HEAD_RES`: `m_unNum`; `..._GET_LIST_DATA_RES`: `CDataMailInfo`), the text, the attachments, `S2C_MAIL_SEND_NTC`, `S2C_SYSTEM_MAIL_SEND_NTC` |
| Chat | the log (`sChat::mMsgArray[300]`, 24 filter groups), the text being typed (`mOutputText_utf8[6144]`), the area, the whisper target and its history (`mTellCharacter`, `mTellCharacterPool[8]`), the shout's interval; the macros ([rTbl2ChatMacro](../../reference/resource-classes/gui-and-text/rTbl2ChatMacro.md), empty in the client) | every line: `S2C_LOBBY_CHAT_MSG_NOTICE` (`m_ucType`, `m_unHandleId`, `m_CharacterBaseInfo`, `m_wstrMessage`) |
| Group chats | | `S2C_GROUP_CHAT_GET_MEMBER_LIST_RES`, `..._INVITE_CHARACTER_NTC`, `..._KICK_CHARACTER_NTC`, `..._LEAVE_CHARACTER_NTC`, `..._BREAKUP_GROUP_NTC` (`m_ullGroupID`) |
| Profiles | the screens (`uGUIPopProfile`, `cMenuMatchingProfile`) | `S2C_GET_CHARACTER_PROFILE_RES` (name, job, levels, [clan](../../reference/glossary.md#clan), `m_MatchingProfile`, `m_ArisenProfile`, online id), `S2C_GET_MATCHING_PROFILE_RES`, `S2C_GET_MY_CHARACTER_PROFILE_RES` |
| The Caplink | `sCaplinkManager`'s copies of the service's profile, friends, contents, tags and chats | the Caplink service over HTTP and a websocket, in JSON; not the game server |

So the client holds the screens, the chat log and its filters; the game server holds every list (friends, applications, black list, mail, group chats), delivers every chat line, and keeps each player's profiles; the Caplink service holds its own.

## The construction

The social features share one chat system and the game server's client, and the Caplink stands apart with a manager of its own. The diagram answers which object holds each part of the social features: each box is a class with the members and calls that matter here, a solid arrow passes a message on, labelled with the call or the packet, a line with a diamond holds a list, and a dotted arrow reads a packet or a table.

```mermaid
--8<-- "diagrams/feature-social-classes.mmd"
```

**The chat.** All chat passes through one system, **`sChat : cSystem`** (`sChat.h`). It keeps the last 300 lines in a ring, each a `stMsgQueue` that records who spoke and what: the line's log id, the speaker's character id, first, last and clan names and `onlineID[32]`, the filter group and attributes (`logId`, `characterId`, `filterGroup`, `attr`), the text (`msg[256]`), three analyser texts and numbers, and the time (`mTime`). The lines are linked into 24 filter groups (`mpFilterGroupTop[24]`, `mpFilterGroupBottom[24]`, `mFilterGroupMsgNum[24]`), and the screen shows one group at a time (`mDispFilterGroup`).

Writing a line needs a place to write to. The chat area the player writes in is `mChatArea` (`getChatAreaStr`, `getChatAreaFromFilterGroup`); for a whisper, the target is `mTellCharacter`, with a history of the last eight (`setLastTellCharacterHistory`, `setNextTellCharacterHistory`). Besides what the player types, `sChat` sends the fixed phrases, the [pawns](../../reference/glossary.md#pawn)' lines and the clan notice (`sendFixedMessage(fixedPhrase)`, `sendPawnMessage(pawnIndex, msgNo)`, `sendClanNtcMessage`). A player's saved phrases are message sets (`nCharacterData::stMessageSet`, `putMessageSet`), and the server stores them (`C2S_SET_MESSAGE_SET_REQ(in_MessageSetList)`, `S2C_GET_MESSAGE_SET_RES`: `CDataCharacterMsgSet`).

**The game server's side.** The friends and the chat log arrive from the game server, and so **`cNetGameServer`** keeps them: the friends in three lists, those confirmed, those the player asked and those asking the player (`mFriendList`, `mApplyingFriendList`, `mApprovingFriendList`; the last two *[inferred](../../reference/glossary.md#inferred) from the names*), the player's own online status (`mOnlineStatusID`), the chat log it receives (`mChatLog : MtTypedArray<cChatLog>`, each typed by `cChatLog::mType : nChatMsgType::E_CHAT_MSG_TYPE`) and the whisper target (`mTellChatCharacterId`). It also wraps every request below.

The packets carry 21 `CData` classes in four files (`Protocol/PacketData/Community.h`, `Mail.h`, `Message.h`, `Search.h`). A character as others see it is a `CDataCommunityCharacterBaseInfo` (`m_unCharacterID`, `m_CharacterName`, `m_wstrClanName`), and with its server, online status and jobs added, a `CDataCharacterListElement`. A friend is that and a little more, a `CDataFriendInfo` with `m_ucPendingStatus`, `m_unFriendNo` and `m_bFavorite`. A mail is a `CDataMailInfo` (`m_ullId`, `m_ucState`, `m_ucItemState`, the sender, the text, `m_llSenderDate`), and a system mail's attachments a `CDataMailAttachmentList`: items (`m_unItemId`, `m_usNum`), [GP](../../reference/glossary.md#gp), option courses or legend pawns. `Message.h` holds the server's lists of errors and words: `CDataErrorMessage`, `CDataNGWordInfo` (a banned word, for names or chat) and `CDataSameLetterInfo`. `Search.h` holds the searches' parameters (`CDataCharacterSearchParameter`, `CDataPartySearchParameter`, `CDataPawnSearchParameter`, `CDataQuickMatchSearchParameter`).

The player reaches all this through menus and screens. The friends and community screen is `uGUICommunityList` (109 methods, 77 rendered), with its states (`MODE`, `ROUTINE_NO`) and its tabs' layouts (`DISP_PATTERN`). `cMenuFriendList` lists friends by `LIST_TYPE` (`APPLYING`, `APPROVING`, `FRIEND`), and each of the other community menus makes one request: `cMenuApplyFriend`, `cMenuApproveFriend`, `cMenuCancelFriend`, `cMenuRemoveFriend`, `cMenuFavoriteFriend`, `cMenuBlackList`, `cMenuEditBlackList`, `cMenuGroupChatMemberList`, `cMenuInviteGroupChat`, `cMenuKickGroupChat`, `cMenuLeaveGroupChat`. Mail has screens of its own: `uGUIMail`, with tabs for unread, players' and system mail (`UNREAD`, `USER`, `SYSTEM`), and `uGUIMailDetail`, with the menus `cMenuMail` (`LIST_TYPE`: `USER`, `SYSTEM`), `cMenuMailCreate`, `cMenuMailDelete`, `cMenuMailGetItem` and `cMenuMailGetItemAll`. The chat itself is drawn by `uGUIChat` (114 methods).

**The Caplink.** Capcom's web service stands apart, with a manager of its own, **`sCaplinkManager`** (`sCaplinkManager.h`, 538 declarations). It mirrors a small social network:

- a profile (`cProfile`: `mUniqueId`, `mNickname`, `mIconUrl`, `mComment`, the privacy and notification settings, and `mNotifyMorning` to `mNotifyMidnight`);
- friends and friend requests (`cFriendData`, `cFriendRecvData`);
- contents and tags (`cContentData`, `cTagData`);
- group chats and chat rooms (`cGroupChatData`, `cChatInfo`, `cChatJoin`, `cChatList`);
- icons fetched by URL (`cIconUrl`, `cProfIconLoader`).

It talks to the service over a websocket (`cCaplinkWebsocketListener : nCaplink::WebsocketListener`) and reads chat messages as JSON (`cChatMessageParser : MtJsonReader::Handler`). Its requests fetch or refresh them: `reqMyProf`, `reqFriendListUpdate`, `reqFriendRecvUpdate`, `reqChatListUpdate`, `reqGroupChatListUpdate`, `reqContentListUpdate`, `reqFreeTagListUpdate`, `reqNotifyDetailUpdate`. Each request carries a listener and a callback, with the error dialog to show if it fails (`cCaplinkListenerQueue`: `mpListener`, `mpCallback`, `mErrorDialogHandle`). Fifteen `uGUICaplink*` screens draw it: the top menu, the friend list, chats and talks, the profile and its edit (`FLOW_ID`, 16 steps), tags, the image selection, the mail notice, and three trophy screens.

## How a chat line travels

A chat line goes out as a request like every other social action, but the line itself comes back as a notice to the players of its channel. This section follows a line from the keyboard to the other players' screens.

1. **Typing.** The text goes to `sChat::mOutputText_utf8`. `sChat::sendMessage(message)` (a stub; IDA at 0x747d00) first runs it through the chat macros (`sGUIExt::cChatMacro::exec`), refuses a send less than a second after the last (`mNoSendSecond`), and refuses the same text again within ten seconds, writing a system line instead.
2. **The channel.** By `mChatArea` it calls the session manager: area 0 `sendChatLobby(str, CHAT_MSG_TYPE_SHOUT)`, 2 and 3 `sendChatParty` (only with more than one player in the session; otherwise a system line), 4 `sendChatClan`, 5 `sendChatGroup`, 6 `sendChatTell`, 7 `sendChatEntryBoard`, and any other `sendChatLobby(str, CHAT_MSG_TYPE_SAY)` (IDA).
3. **The packet.** Every one of these reaches the game server: `sendChatLobby` (IDA at 0x391910) passes a type up to `SHOUT` to `cNetGameServer::sendChatMessage(type, str, characterId)`, the others likewise, and the whisper `sendTellChatMessage(str, charInfo)`. `sendChatMessage` (a stub; IDA at 0x3435a0) is a wrapper on request slot 25 (its index in the game server's table of pending requests, [Parties](parties.md) explains it) that writes `C2S_LOBBY_CHAT_MSG_REQ` (`in_Type`, `in_TargetID`, `in_strMessage`). So one request carries every channel, and the type is the channel *(the other senders' types inferred from their names)*.
4. **The answer.** `S2C_LOBBY_CHAT_MSG_RES` (`m_nResult`) confirms; the lines arrive as `S2C_LOBBY_CHAT_MSG_NOTICE`, whose `ReadPacket` is rendered: `m_ucType` (`E_CHAT_MSG_TYPE`), `m_unHandleId`, the speaker (`m_CharacterBaseInfo`) and `m_wstrMessage`, in that order (that the sender's own line comes back this way too is inferred). `sChat::addMessage(msg, filterGroup, name, ...)` puts it in the ring and its filter group.

The server sends lines no player wrote too: `CHAT_MSG_TYPE_SYSTEM`, the management's guides and alerts (`MANAGEMENT_GUIDE_C`, `_N`, `MANAGEMENT_ALERT_C`, `_N`), the clan notice (`CLAN_NOTICE`).

## Friends, the black list and mail

Friends, the black list and mail are lists the server keeps and the client fetches through requests, mail in pages.

- **Friends.** `getFriendList()` (slot 311) brings `S2C_GET_FRIEND_LIST_RES`, whose `ReadPacket` and handler are rendered: the friends, the characters the player has applied to (`m_ApplyingCharacterList`) and those who applied to the player (`m_ApprovingCharacterList`). Applying is `C2S_APPLY_FRIEND_REQ(in_CharacterID)` (slot 312; the other side gets `S2C_APPLY_FRIEND_NOTICE`), answering `C2S_APPROVE_FRIEND_REQ(in_CharacterID, in_IsApproved)` (slot 314; `S2C_APPROVE_FRIEND_NOTICE`: `m_bIsApproved`, `m_FriendInfo`), withdrawing `C2S_CANCEL_FRIEND_APPLICATION_REQ` (slot 313, from `cMenuCancelFriend`), removing `C2S_REMOVE_FRIEND_REQ(in_FriendNo)` (slot 315; a friend is removed by the server's number `m_unFriendNo`, not by character), a favourite `C2S_REGISTER_FAVORITE_FRIEND_REQ(in_FriendNo, in_IsFavorite)` (slot 316).
- **The black list.** `C2S_GET_BLACK_LIST_REQ` (slot 446), `C2S_ADD_BLACK_LIST_REQ(in_CharacterInfo)` (slot 447, the whole `CCommunityCharacterBaseInfo`), `C2S_REMOVE_BLACK_LIST_REQ(in_CharacterId)` (slot 448). Whether a black-listed player's lines are dropped by the server or the client is not read here.
- **Mail.** There are two boxes (`nNetSv::E_MAIL_TYPE`: `MAIL_TYPE_USER` 1, `MAIL_TYPE_OPERATION` 2), and each is read in three steps: a head with the count (`C2S_MAIL_GET_LIST_HEAD_REQ`, slot 413; `C2S_SYSTEM_MAIL_GET_LIST_HEAD_REQ`, slot 419), the data in pages (`..._GET_LIST_DATA_REQ(in_Offset, in_Num)`, slots 414 and 420, whose handlers are rendered) and a foot that ends the list (`..._GET_LIST_FOOT_REQ`, slots 415 and 421). A mail's text is fetched on its own (`..._GET_TEXT_REQ(in_Id)`, slots 416 and 422). A player's mail goes to a list of characters (`C2S_MAIL_SEND_REQ(in_CharacterIdList, in_strMailText)`; the receivers get `S2C_MAIL_SEND_NTC`). A system mail carries attachments: `C2S_SYSTEM_MAIL_GET_ITEM_REQ(in_Id, in_AttachmentIdList)` takes some, `..._GET_ALL_ITEM_REQ(in_Id)` (slot 424) all, and `S2C_SYSTEM_MAIL_GET_ALL_ITEM_RES` (rendered) returns the `CDataMailAttachmentList`: items, GP, option courses and legend pawns.

## Profiles

Three profiles, all stored on the server: the **character profile** others see (`C2S_GET_CHARACTER_PROFILE_REQ(in_CharacterID)`, slot 18: name, job and level, clan and rank, the job levels, and the other two profiles), the **matching profile** for finding a party (`CDataMatchingProfile`: entry and current job and level, two objectives, a play style, a comment, `m_bIsJoinParty`; set with `C2S_SET_MATCHING_PROFILE_REQ`, slot 271), and the **Arisen profile**, the card's look (`CDataArisenProfile`: `m_ucBackgroundID`, `m_Title`, `m_usMotionID`, `m_unMotionFrameNo`; `C2S_SET_ARISEN_PROFILE_REQ`, slot 464). Who may see the player's and the pawn's profiles is `C2S_UPDATE_ARISEN_PROFILE_SHARE_RANGE_REQ(in_CharacterShareRange, in_PawnShareRange)` (slot 467), by `nNet::PAWN_SHARE_RANGE`: `ANYONE`, `FRIEND_ONLY`, `CRAN_ONLY` (DWARF's spelling of clan), `FRIEND_CRAN_ONLY`, `NOBODY`. The player's own profile (`S2C_GET_MY_CHARACTER_PROFILE_RES`, rendered) adds the history, the online id, the ability cost limit, the achievement categories and the dogma orb pages.

## The Caplink

The Caplink is a separate service the client talks to over the web, not through the game server: `sCaplinkManager`'s objects hold URLs (`cIconUrl::mUrl`, `cProfIconLoader::mURL`), a websocket listener receives its pushes, and a JSON reader parses its chat messages. Its profile is its own (a unique id, a nickname, an icon by URL, a comment, privacy and notification settings), its friends and friend requests are its own lists (`cFriendData`, `cFriendRecvData`: unique id, nickname, message, request date, icon), and its chats are group chats and rooms. Its screens' words are in a GUI message table, `RES_ID_CAPLINK_RES_GMD`, and its errors in `RES_ID_CAPLINKERROR_RES_GMD` (the ELF's strings). The game server meets it only for the trophies: `S2C_GET_CAPLINK_ACHIEVE_REWARD_RES` and `S2C_SET_CAPLINK_ACHIEVE_USER_STATE_NTC` (the ELF's strings; the achievements' page). The service's addresses and its API are not read here: the client's requests to it are `sCaplinkManager`'s `req*` functions, and what the service answers is outside the ELF.

## The resources

| Class | Files | Path | Who reads it |
| --- | --- | --- | --- |
| [rTbl2ChatMacro](../../reference/resource-classes/gui-and-text/rTbl2ChatMacro.md) | 1 (no rows) | `ui/gui_cmn/ui/00_param/chat_macro.tcm` | the chat macros (`sGUIExt::cChatMacro`) *(inferred: no DWARF member holds the resource)* |
| the screens | 27 GUI archives named for the feature: `ui/uGUIChat.arc`, `uGUIMail.arc`, `uGUIMailDetail.arc`, `uGUIFreeGroupChat.arc`, `uGUICaplink*.arc` (15), ... | `ui/<class>/...`: [rGUI](../../reference/resource-classes/gui-and-text/rGUI.md) layouts, [rGUIMessage](../../reference/resource-classes/gui-and-text/rGUIMessage.md) tables | the screen classes |
| the emotes | [rEmoteGroup](../../reference/resource-classes/animation-and-motion/rEmoteGroup.md) | | grouped here by name; the emotes are a motion table |

The counts come from the raw client's file names: 133 files whose path names chat, mail, a friend, a party, the entry board or the Caplink.

**Data classes.** The classes these files hold are under [GUI and text](../../reference/data-classes/gui-and-text/index.md) ([`nGUI::OBJECT`](../../reference/data-classes/gui-and-text/nGUI.OBJECT.md), [`nGUI::INSTANCE`](../../reference/data-classes/gui-and-text/nGUI.INSTANCE.md), [`nGUI::VARIABLE`](../../reference/data-classes/gui-and-text/nGUI.VARIABLE.md)).

## Types and categories

The enums are DWARF's ([all of them, with the code that names each](../../reference/social/enums.md)):

- **`nChatMsgType::E_CHAT_MSG_TYPE`** (14): `SAY`, `SHOUT`, `TELL`, `SYSTEM`, `PARTY`, `SHOUT_ALL`, `GROUP`, `CLAN`, `ENTRYBOARD`, `MANAGEMENT_GUIDE_C`, `MANAGEMENT_GUIDE_N`, `MANAGEMENT_ALERT_C`, `MANAGEMENT_ALERT_N`, `CLAN_NOTICE`: the line's channel, `m_ucType` on the wire.
- **`nNetSv::E_MAIL_TYPE`** and the mail screens' `LIST_TYPE` and `MAIL_TAB`; **`cMenuFriendList::LIST_TYPE`**; **`nNet::PAWN_SHARE_RANGE`** (above).
- **The Caplink's screens**: `uGUICaplinkProfileEdit::FLOW_ID` (16), `CPE_ITM_KIND_NUM` (14 kinds of profile item), `uGUICaplinkMailNotice::CAPMN_LIST_NUM` (12).

## Client side and server side

Putting the pieces together, each side decides its own part of a player's ties, as far as the evidence reaches.

- **The client decides** what is typed and in which channel, the macros, the flood limits (a second between lines, no repeat within ten seconds, the shout's interval `mShoutIntervalTime`), which filter groups the chat shows, and which profile items the player edits.
- **The server decides** who receives a line (the channel's members: the party, the clan, the group, the whisper's target, the [lobby](../../reference/glossary.md#lobby)), every list's content and order, whether an application or a mail goes through, a mail's attachments and whether they were taken (`m_bIsReceived`), the banned words (`CDataNGWordInfo`), and who may see a profile. The ELF holds no server code *(inferred from the request and answer members)*.
- **Where the evidence stops:** the readers are stubs; the chat's other senders (`sendChatClan`, `sendChatGroup`, `sendChatEntryBoard`) were not decompiled here; the Caplink service's protocol is outside the ELF.

## Two exchanges, packet by packet

Two exchanges make the rest concrete, each followed packet by packet.

### A whisper

The player picks a character (`sChat::setTellChat(characterId, firstName, lastName, clanName)`), types and sends in area 6: `sendChatTell` calls `cNetGameServer::sendTellChatMessage(str, charInfo)`, which writes `C2S_LOBBY_CHAT_MSG_REQ` with the target's id *(inferred: the request's `in_TargetID`)*. The target, and the sender, get `S2C_LOBBY_CHAT_MSG_NOTICE` with `m_ucType` `CHAT_MSG_TYPE_TELL` 2 and the speaker's names *(inferred: the notice's members)*.

### Reading a system mail with an item

`C2S_SYSTEM_MAIL_GET_LIST_HEAD_REQ` (slot 419) returns the count; `C2S_SYSTEM_MAIL_GET_LIST_DATA_REQ(in_Offset, in_Num)` (slot 420) a page of `CDataMailInfo`; `C2S_SYSTEM_MAIL_GET_TEXT_REQ(in_Id)` (slot 422) the text and the attachments (`S2C_SYSTEM_MAIL_GET_TEXT_RES`: `m_MailTextInfo` with `m_MailAttachmentList`); `C2S_SYSTEM_MAIL_GET_ALL_ITEM_REQ(in_Id)` (slot 424) takes them all, and `S2C_SYSTEM_MAIL_GET_ALL_ITEM_RES` returns the list again with each attachment's `m_bIsReceived`.

## Sources and method

- The classes, members, enums and parameter names: the exported headers under [`recompilation/src/DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) (`sChat.h`, `sCaplinkManager.h`, `cCaplinkObject.h`, `cNetGameServer.h`, `cMenuBase.h`, `uGUIChat.h`, `uGUICommunityList.h`, `uGUIMail*.h`, `uGUICaplink*.h`, `nNet.h`, `rTbl2ChatMacro.h`, `Protocol/PacketData/Community.h`, `Mail.h`, `Message.h`, `Search.h`, `Character.h`, `CharacterCommon.h`, `Protocol/UserSession/S2C.h`) and [`generated/shared/ChatMsgType.h`](/recompilation/src/generated/shared/ChatMsgType.h); [the packets](../../reference/social/packets.md) and [the enums](../../reference/social/enums.md).
- The bodies and their counts: the reconstruction the [Home](../../index.md) page names. IDA 9.5's decompilation of the ELF on a private copy, read-only, for `sChat::sendMessage`, the session manager's chat senders and `cNetGameServer::sendChatMessage` (its calls: `CPacket_C2S_LOBBY_CHAT_MSG_REQ::WritePacket`, `cSeedServerConnection::Send`), and the ELF's strings for the Caplink.
- The files: the raw client's file names.

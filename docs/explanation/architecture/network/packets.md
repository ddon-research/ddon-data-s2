# Packets and requests

How the game's protocol is built from packets: the [packet](../../../reference/glossary.md#packet) classes and how they are named, the numbers that identify them on the wire, how a received packet reaches its handler, how the game sends a request and waits for its answer, and which packets serve which feature. It belongs to the [Network](index.md) section, after [The connection](connection.md), which tells how the bytes travel.

!!! warning "Partial"
    The classes, members, enums and parameter names come from the [ELF](../../../reference/glossary.md#elf)'s debug information ([DWARF](../../../reference/glossary.md#dwarf)), so they are facts. Most functions of this subject have a [rendered body](../../../reference/glossary.md#rendered-body) (code the reconstruction recovered) in [`recompilation/src/`](/recompilation/src/); [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) gives the state of each by its name and address. Where this page cites [IDA](../../../reference/glossary.md#ida)'s decompilation, or marks a statement *[inferred](../../../reference/glossary.md#inferred)*, it has not been compared with that body; where they differ, a body marked `proven` is right. Still [stubs](../../../reference/glossary.md#stub), without a body: 9 of the 802 readers, `cSeedGameSvConnection::OnPacket_<name>` and `cSeedLoginSvConnection::OnPacket_<name>`.

## Packet classes

Every packet is a class in `Protocol/`, named as the list names it: `nUserSession::CPacket_C2S_AREA_WARP_REQ` for `C2S_AREA_WARP_REQ`. The prefix gives the direction and the server ([C2S, S2C, C2L, L2C](../../../reference/glossary.md#packet-direction)): C2L and L2C for the login session (`Protocol/LoginSession/`), C2S and S2C for the user session with the game server (`Protocol/UserSession/`). The suffix gives the kind: `_REQ` a request, `_RES` its response, `_NTC` a notice the server sends unasked.

| Direction | In the PC build's list |
| --- | --- |
| C2L, client to login server | 14 |
| L2C, login server to client | 21 |
| C2S, client to game server | 528 |
| S2C, game server to client | 781 |

A packet class has a constructor, `WritePacket(CPacket*, …)` with one argument per field, `ReadPacket(CPacket*)`, a getter per field, `Error()` and `isReceived()`. Its members are the fields, an error code first (`m_usError`). Shared structures are in `Protocol/PacketData/` (`Character.h`, `Party.h`, `Quest.h`, `Item.h` and 43 more, 47 headers in the reconstruction), as [CData](../../../reference/glossary.md#cdata) classes, such as a party member or a quest's state, which several packets carry. `CPacket : CPacketBase` is the buffer: start, end, reader and writer pointers over an allocated buffer. A field is read and written in declaration order, so the class is the wire format.

## Numbers and handlers

On the wire a packet is identified by its command number, the header's `type` ([Framing](connection.md#framing)). For the packets the client receives, the number is an index in a table of handlers, one table per connection, which `callOnPacketFunc(index, packet)` calls through. The two tables are in the ELF's data (read through IDA): 21 entries for the login server, from `OnPacket_L2C_NONE` (0), `L2C_PING_RES` (1) and `L2C_LOGIN_RES` (2) to `L2C_EJECTION_NTC` (20), and 781 for the game server, from `OnPacket_S2C_NONE` (0), `S2C_PING_RES` (1), `S2C_LOGIN_RES` (2) and `S2C_LOGOUT_RES` (3) to `S2C_JOB_VALUE_SHOP_BUY_ITEM_RES` (780). Their names are exactly the 21 L2C and the 781 S2C names of the PC build's list, none missing and none extra, so this PS4 build receives the same packets as that PC build.

The order of a table is the protocol's order, not the alphabet's: the game server's begins with the session and the lobby, then the party (26 to 59) and the quick party (60 to 68), and goes on through pawns, items, quests and the rest, each feature's packets mostly together. The packets the client sends have numbers of their own, which no table in the ELF names; each `Send_<name>` writes its number.

A received packet is handled in two steps, each a function named for the packet. The connection's reader, `cSeedGameSvConnection::OnPacket_<name>(CPacket*)`, reads the packet's fields (`ReadPacket`, or the same reads inlined), marks the request it answers as done, and calls the game's handler, `cNetGameServer::OnPacket_<name>(packet&)`, which acts on it: it updates the game's state, opens a dialog, or starts the next request.

## Requests and their slots

The game asks the game server through `cNetGameServer`'s wrappers, such as `reqPartyMemberSetValue(index, flag)` (a rendered body). Each kind of request has a [slot](../../../reference/glossary.md#request-slot), one of 563, made of three arrays (`mStatus[563]`, `mErrorCode[563]`, `mComTimer[563]`). The wrapper:

1. sets its slot's status to error, with the error code for a request that could not be sent (`ERROR_CODE_CLIENT_REQ_ERROR`), and reserves the network error dialog for the slot (`sNetworkExt::reserveNetworkErrorDialog`);
2. if the connection is connected and logged in, sends the packet (`mpConnection->Send_C2S_PARTY_MEMBER_SET_VALUE_REQ(…)`);
3. if that succeeded, sets the status to requested (`NET_STAT_REQ`), cancels the reserved dialog, and starts the slot's timer from 0.

So a request that cannot leave shows the error at once, and one that left waits for its answer. A slot's status is one of `sNetworkExt::NET_STAT`: none, requested, success, cancelled, error. The game polls it: a screen that asked for a list waits until its slot says success or error, and the timer lets a request that is never answered time out. Each frame `cNetGameServer::updateComTimer` (IDA, PS4) adds the frame's time to every requested slot's timer: past 2 seconds the screen shows the communication indicator, and past 45 seconds the slot's status turns to error.

Some actions need several requests in order, such as creating a party and then joining it. They are *flows*: `cNetGameServer` runs six (`mFlow[6]`: nothing, final party, create party, join party, quick match, change server) and `cNetLoginServer` two (nothing, connect to a server), each a `cCtrlFlow` with two step counters, a command and an error. `reqCreateParty` (a rendered body) only resets the flow's record; `createPartyFlow` (a rendered body) is the state machine, which sends the next request on each step and moves on when it answers.

## Which packets serve which feature

The packets of a feature are listed, with their fields, readers, handlers and request slots, on the feature's packet page:

| Feature | Packets |
| --- | --- |
| [Login, characters, servers and the lobby](../../features/session.md) | [Session packets](../../../reference/session/packets.md) |
| [Parties](../../features/parties.md) | [Party packets](../../../reference/parties/packets.md) |
| [Entry board, quick party and raids](../../features/entry-board.md) | [Entry board packets](../../../reference/entry-board/packets.md) |
| [Combat: damage, conditions, catches and death](../../features/combat.md) | [Combat packets](../../../reference/combat/packets.md) |
| [Enemies and spawning](../../features/enemies.md) | [Enemy packets](../../../reference/enemies/packets.md) |
| [Clans](../../features/clans.md) | [Clan packets](../../../reference/clans/packets.md) |
| [Shops, the bazaar, the gacha and GP](../../features/shops.md) | [Shop packets](../../../reference/shops/packets.md) |
| [Friends, mail, chat and the Caplink](../../features/social.md) | [Social packets](../../../reference/social/packets.md) |

The other features' packets are named on their feature pages. The split follows the data a packet carries: a packet named for parties that carries a quest's state belongs with the quests.

## Logging in

The login session's packet names give its order. The diagram follows a client from its start to the game server. Each arrow is a packet from the list; the order is *[inferred](../../../reference/glossary.md#inferred)* from the names, since the flows' bodies were not read for this page.

```mermaid
--8<-- "diagrams/architecture-login-sequence.mmd"
```

The list also has `L2C_LOGIN_WAIT_NUM_NTC` (a queue position, by its name) and `L2C_NEXT_CONNECT_SERVER_NTC`, which the server sends unasked. The login server's handler table adds the certificate notice that opens the handshake (`L2C_LOGIN_SERVER_CERT_NOTICE`, 6) and a notice that ejects the client (`L2C_EJECTION_NTC`, 20).

## What is still unknown

- The numbers of the packets the PS4 client sends: each `Send_<name>` writes one, but no table names them. In the [PC client](../../../reference/glossary.md#pc-client) the numbers are known: every sender passes its packet's group, id and sub as constants to one packet writer, which puts them in the header, so its 501 client packets each have their number (sub 1 for a request, 2 for a client's answer, 16 for a notice). The PS4 senders were not read for the same constants.
- What the game does after a request times out beyond marking its slot: the timeout path aborts the session commands and changes the connection's state for one slot, number 3, and reports a client time-out error for the others, which is not followed further here.
- How a reader marks its request as done when one answer serves several requests: not read here.

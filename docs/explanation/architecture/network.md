# About the network

How the client talks to its servers: the two server connections, their [packet](../../reference/glossary.md#packet) framing and encryption, how packets are written, read and dispatched, and the framework's session layer beside them. For readers who know the [context view](index.md#3-context-and-scope). The packet names are in `packets/all_packets_v02030004.txt`.

!!! warning "Partial"
    The connection classes, packet header, packet classes and connection states are [DWARF](../../reference/glossary.md#dwarf) declarations. Of the network code's methods with code, 5,288 of 7,659 have a [rendered body](../../reference/glossary.md#rendered-body), real code in place of an empty one, but the transport's core is not among them: `cSeedServerConnection::connect`, `moveConnecting`, `moveHandShaking`, `moveConnected`, `analyzePacket`, `sendBuffer`, `Send` and `cryptCamellia` are [stubs](../../reference/glossary.md#stub), bodies not recovered, as are 1,086 of `cNetGameServer`'s 2,063. The framing and the handshake below rest on names and structure, not on code.

## Three layers of networking

| Layer | Classes | Role |
| --- | --- | --- |
| [MT](../../reference/glossary.md#mt) | `MtNetCore`, `MtNetSocket`, `MtNetSession`, `MtNetP2p`, `MtNetResolver`, `MtNetPS4PsnContext`, `MtNetPS4PsnSocket` | sockets, name resolution, the platform's network services |
| XFramework | `sNetwork`, the `nNetwork` namespace (`Session`, `Transport`, `Packet`, `Coder`, `RemoteCalls`, `Route`, `Queue`, `Match`, `VoiceChat`, `Ranking`, `Storage`, `SharedMemory2`, `Achievement`), `sRemoteProcedure`; the web clients `cHttpClient`, `cWebsocketClient` and 71 `cCaplink*` requests | sessions between peers, remote calls, platform features, Capcom's web services |
| Game | `sNetworkExt : sNetwork`, `cNetLoginServer`, `cNetGameServer`, `cSeedServerConnection` with `cSeedLoginSvConnection` and `cSeedGameSvConnection`, the packets in `Protocol/` | the game's own protocol with the login and game servers |

`sNetwork` holds the framework layer: an `MtNetCore`, four `nNetwork::Context`s and four `nNetwork::Session`s, ranking, voice chat, shared memory, achievements and storage. `sNetworkExt` adds the game layer: `mpLoginServer` (`cNetLoginServer`), `mpGameServer` (`cNetGameServer`), a session manager and two `cNetStorage`s for world and character information. The frame steps the network first, at `MOVE_PROFILE_010_MOVE_NETWORKS` ([Main loop and threads](main-loop.md#the-order-of-a-frame)).

The picture shows which object holds which, down to the two server connections, and what a packet starts with. A band is a tree; an arrow is a pointer member, named on it; the dashed parts are *[inferred](../../reference/glossary.md#inferred)* from names, since the transport's bodies are stubs ([Framing](#framing)).

![Three bands. Game: sNetworkExt, holding cNetLoginServer by mpLoginServer and cNetGameServer by mpGameServer, each holding its connection by mpConnection, cSeedLoginSvConnection and cSeedGameSvConnection, both cSeedServerConnection, exchanging packets, dashed, with the login server and the game server outside the client. XFramework: sNetwork, the base of sNetworkExt, with four nNetwork contexts and sessions; the nNetwork classes and sRemoteProcedure; cHttpClient, cWebsocketClient and 71 cCaplink requests, exchanging requests, dashed, with Capcom's web services. MT: MtNetCore, which sNetwork holds by mpCore; the sockets, sessions, P2P and resolver; the PS4 PSN context and socket. Below, one packet: stPacketHeader's size, type and error, a u16 each at 0x0, 0x2 and 0x4, then, dashed, the body: one Protocol packet class's fields, Camellia-encrypted unless isNoCipher exempts the command.](../../diagrams/architecture-network-layers.svg)

## The server connections

`cNetLoginServer` and `cNetGameServer` each own one connection (`mpConnection`): a `cSeedLoginSvConnection` or a `cSeedGameSvConnection`, both `cSeedServerConnection : MtObject` (`DD_ONLINE/prog/cSeedServerConnection.h`). A connection is a state machine with one virtual step per state. A connection passes through a fixed set of states, which the diagram shows. An arrow is a transition the state names imply *(inferred: the move functions are stubs)*.

```mermaid
--8<-- "diagrams/architecture-connection-states.mmd"
```

Legend: red, the failure state; the others are the normal path.

`eConnStatus` has the eight values in the diagram, and each has a virtual `move*` function (`moveResolving`, `moveConnecting`, `moveHandShaking`, `moveConnected`, `moveDisconnecting`, `moveDisconnected`, `moveError`, `moveNone`).

### Framing

`cSeedServerConnection::stPacketHeader` is three `u16`: `size`, `type` and `error`, built by `createHeader(inSize, inType, inError)`. Reading goes through `recvBuffer`, `readHeader`, `getPacketSize` and `analyzePacket`; writing through `writePacketSize`, `Send` and `sendBuffer`; the buffers are `cSeedServerStream : MtMemoryStream`. That the header is what goes on the wire ahead of each packet is *inferred* from these names.

### Encryption

A connection carries `cGuardData`: a 49-byte `mCommonKey` and `mIsEnableCipher`. It encrypts and decrypts with Camellia (`cryptCamellia`, `decryptCamellia`, using `capdev200\Middleware\Camellia\cCamellia.cpp`), and `moveConnected_decrypt` decrypts what arrives. Three virtuals let each server's connection choose: `isNoCipher(u16 command)` exempts commands, and `getHandShakeSendCommandNo` and `getHandShakeRecvCommandNo` name the handshake's commands. The common key is set during the handshake (`setCommonKey`, `isHaveCommonKey`) *(inferred: the handshake body is a stub)*.

## Packets

Every packet is a class in `Protocol/`, named as the list names it: `nUserSession::CPacket_C2S_AREA_WARP_REQ` for `C2S_AREA_WARP_REQ`. The prefix gives the direction and the server: C2L and L2C for the login session (`Protocol/LoginSession/`), [C2S](../../reference/glossary.md#packet-direction) and S2C for the user session with the game server (`Protocol/UserSession/`). The suffix gives the kind: `_REQ` a request, `_RES` its response, `_NTC` a notice.

| Direction | In the PC build's list |
| --- | --- |
| C2L, client to login server | 14 |
| L2C, login server to client | 21 |
| C2S, client to game server | 528 |
| S2C, game server to client | 781 |

A packet class has a constructor, `WritePacket(CPacket*, …)` with one argument per field, `ReadPacket(CPacket*)`, a getter per field, `Error()` and `isReceived()`. Its members are the fields, an error code first (`m_usError`). Shared structures are in `Protocol/PacketData/` (`Character.h`, `Party.h`, `Quest.h`, `Item.h` and 43 more, 47 headers in the reconstruction), as `CData*` classes. `CPacket : CPacketBase` is the buffer: start, end, reader and writer pointers over an allocated buffer.

### Dispatch

A connection's received packets go to `callOnPacketFunc(u32 index, CPacket*)`, a virtual with `getOnPacketFuncNum()`: each server's connection has a table of handlers indexed by packet *(inferred from the names)*. The handlers are `cNetGameServer`'s and `cNetLoginServer`'s methods.

## Logging in

The login session's packet names give its order. The diagram follows a client from its start to the game server. Each arrow is a packet from the list; the order is *inferred* from the names, since the flows' bodies are stubs.

```mermaid
--8<-- "diagrams/architecture-login-sequence.mmd"
```

The list also has `L2C_LOGIN_WAIT_NUM_NTC` (a queue position, by its name) and `L2C_NEXT_CONNECT_SERVER_NTC`, which the server sends unasked.

## Web services and patching

Beside the game protocol the client calls Capcom's web services through `sCaplinkManager`: one class per request (`cCaplinkLogin`, `cCaplinkFriendListGet`, `cCaplinkChatSend`, `cCaplinkNotifyAppListGet`), over `cHttpClient` and `cWebsocketClient`. The patcher in `prog\HttpPatchDL\` (`httpPatchManager`, `networkHttpDownloadManager`, `diffPatcher`, its own `sha256` and `hash`) fetches patches over HTTP. The embedded browser (`sBrowser`, `cBrowser*` and the `snj_browser_ps3` SDK) has its own network layer (`netif_impl_lan.c`, `wv_peer_net.c`).

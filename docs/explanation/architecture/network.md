# About the network

How the client talks to its servers: the two server connections, their packet framing and encryption, how packets are written, read and dispatched, and the framework's session layer beside them. For readers who know the [context view](index.md#3-context-and-scope). The packet names are in `packets/all_packets_v02030004.txt`.

!!! warning "Partial"
    The connection classes, packet header, packet classes and connection states are DWARF declarations. Of the network code's methods with code in the reconstruction bundle of 2026-11-28, 5,288 of 7,659 have bodies, but the transport's core is not among them: `cSeedServerConnection::connect`, `moveConnecting`, `moveHandShaking`, `moveConnected`, `analyzePacket`, `sendBuffer`, `Send` and `cryptCamellia` are stubs, as are 1,086 of `cNetGameServer`'s 2,063. The framing and the handshake below rest on names and structure, not on code.

## Three layers of networking

| Layer | Classes | Role |
| --- | --- | --- |
| MT | `MtNetCore`, `MtNetSocket`, `MtNetSession`, `MtNetP2p`, `MtNetResolver`, `MtNetPS4PsnContext`, `MtNetPS4PsnSocket` | sockets, name resolution, the platform's network services |
| XFramework | `sNetwork`, the `nNetwork` namespace (`Session`, `Transport`, `Packet`, `Coder`, `RemoteCalls`, `Route`, `Queue`, `Match`, `VoiceChat`, `Ranking`, `Storage`, `SharedMemory2`, `Achievement`), `sRemoteProcedure`; the web clients `cHttpClient`, `cWebsocketClient` and 71 `cCaplink*` requests | sessions between peers, remote calls, platform features, Capcom's web services |
| Game | `sNetworkExt : sNetwork`, `cNetLoginServer`, `cNetGameServer`, `cSeedServerConnection` with `cSeedLoginSvConnection` and `cSeedGameSvConnection`, the packets in `Protocol/` | the game's own protocol with the login and game servers |

`sNetwork` holds the framework layer: an `MtNetCore`, four `nNetwork::Context`s and four `nNetwork::Session`s, ranking, voice chat, shared memory, achievements and storage. `sNetworkExt` adds the game layer: `mpLoginServer` (`cNetLoginServer`), `mpGameServer` (`cNetGameServer`), a session manager and two `cNetStorage`s for world and character information. The frame steps the network first, at `MOVE_PROFILE_010_MOVE_NETWORKS` ([Main loop and threads](main-loop.md#the-order-of-a-frame)).

## The server connections

`cNetLoginServer` and `cNetGameServer` each own one connection (`mpConnection`): a `cSeedLoginSvConnection` or a `cSeedGameSvConnection`, both `cSeedServerConnection : MtObject` (`DD_ONLINE/prog/cSeedServerConnection.h`). A connection is a state machine with one virtual step per state. The question the diagram answers: which states does a connection pass through? An arrow is a transition the state names imply *(inferred: the move functions are stubs)*.

```mermaid
stateDiagram-v2
    [*] --> CONN_NONE
    CONN_NONE --> CONN_RESOLVING: connect(address, port)
    CONN_RESOLVING --> CONN_CONNECTING: onResolved
    CONN_CONNECTING --> CONN_HANDSHAKING: onConnected
    CONN_HANDSHAKING --> CONN_CONNECTED: onHandshakeDone
    CONN_CONNECTED --> CONN_DISCONNECTING: disconnect
    CONN_DISCONNECTING --> CONN_DISCONNECTED
    CONN_RESOLVING --> CONN_ERROR
    CONN_CONNECTING --> CONN_ERROR
    CONN_HANDSHAKING --> CONN_ERROR
    CONN_CONNECTED --> CONN_ERROR: onSocketError
    CONN_DISCONNECTED --> [*]
    classDef failure fill:#fee2e2,stroke:#b91c1c,color:#450a0a
    class CONN_ERROR failure
```

Legend: red, the failure state; the others are the normal path.

`eConnStatus` has the eight values in the diagram, and each has a virtual `move*` function (`moveResolving`, `moveConnecting`, `moveHandShaking`, `moveConnected`, `moveDisconnecting`, `moveDisconnected`, `moveError`, `moveNone`).

### Framing

`cSeedServerConnection::stPacketHeader` is three `u16`: `size`, `type` and `error`, built by `createHeader(inSize, inType, inError)`. Reading goes through `recvBuffer`, `readHeader`, `getPacketSize` and `analyzePacket`; writing through `writePacketSize`, `Send` and `sendBuffer`; the buffers are `cSeedServerStream : MtMemoryStream`. That the header is what goes on the wire ahead of each packet is *inferred* from these names.

### Encryption

A connection carries `cGuardData`: a 49-byte `mCommonKey` and `mIsEnableCipher`. It encrypts and decrypts with Camellia (`cryptCamellia`, `decryptCamellia`, using `capdev200\Middleware\Camellia\cCamellia.cpp`), and `moveConnected_decrypt` decrypts what arrives. Three virtuals let each server's connection choose: `isNoCipher(u16 command)` exempts commands, and `getHandShakeSendCommandNo` and `getHandShakeRecvCommandNo` name the handshake's commands. The common key is set during the handshake (`setCommonKey`, `isHaveCommonKey`) *(inferred: the handshake body is a stub)*.

## Packets

Every packet is a class in `Protocol/`, named as the list names it: `nUserSession::CPacket_C2S_AREA_WARP_REQ` for `C2S_AREA_WARP_REQ`. The prefix gives the direction and the server: C2L and L2C for the login session (`Protocol/LoginSession/`), C2S and S2C for the user session with the game server (`Protocol/UserSession/`). The suffix gives the kind: `_REQ` a request, `_RES` its response, `_NTC` a notice.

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

The login session's packet names give its order. The question: how does a client get from start to the game server? Each arrow is a packet from the list; the order is *inferred* from the names, since the flows' bodies are stubs.

```mermaid
sequenceDiagram
    box rgba(37, 99, 235, 0.14) The client
        participant C as Client
    end
    box rgba(100, 116, 139, 0.16) Servers, outside the client
        participant L as Login server
        participant G as Game server
    end
    C->>L: C2L_CLIENT_CHALLENGE_REQ
    L-->>C: L2C_CLIENT_CHALLENGE_RES
    C->>L: C2L_LOGIN_REQ
    L-->>C: L2C_LOGIN_RES
    C->>L: C2L_GET_CHARACTER_LIST_REQ
    L-->>C: L2C_GET_CHARACTER_LIST_RES
    C->>L: C2L_DECIDE_CHARACTER_ID_REQ
    L-->>C: L2C_DECIDE_CHARACTER_ID_RES
    C->>L: C2L_GET_GAME_SESSION_KEY_REQ
    L-->>C: L2C_GET_GAME_SESSION_KEY_RES
    C->>G: C2S_LOGIN_REQ
    G-->>C: S2C_LOGIN_RES
```

The list also has `L2C_LOGIN_WAIT_NUM_NTC` (a queue position, by its name) and `L2C_NEXT_CONNECT_SERVER_NTC`, which the server sends unasked.

## Web services and patching

Beside the game protocol the client calls Capcom's web services through `sCaplinkManager`: one class per request (`cCaplinkLogin`, `cCaplinkFriendListGet`, `cCaplinkChatSend`, `cCaplinkNotifyAppListGet`), over `cHttpClient` and `cWebsocketClient`. The patcher in `prog\HttpPatchDL\` (`httpPatchManager`, `networkHttpDownloadManager`, `diffPatcher`, its own `sha256` and `hash`) fetches patches over HTTP. The embedded browser (`sBrowser`, `cBrowser*` and the `snj_browser_ps3` SDK) has its own network layer (`netif_impl_lan.c`, `wv_peer_net.c`).

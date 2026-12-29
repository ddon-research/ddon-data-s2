# About the network

How the client talks to its servers, as a whole: three layers of networking, two server connections that carry the game's own protocol, the packets that protocol is made of, and the web services and the patcher beside it. This page is the overview of the Network section; its child pages follow a packet from the socket to the game. For readers who know the [context view](../index.md#3-context-and-scope). The packet names are in [`packets/all_packets_v02030004.txt`](/packets/all_packets_v02030004.txt).

!!! warning "Partial"
    Most functions of this part of the client have a [rendered body](../../../reference/glossary.md#rendered-body), C++ that the reconstruction recovered, in [`recompilation/src/`](/recompilation/src/). [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) gives the state of each by its name and address. Without a body ([stubs](../../../reference/glossary.md#stub)): `cSeedServerConnection::analyzePacket`, `moveConnected`, `Send` and `cryptCamellia`, and `nNetwork::Connect::move`.

    The names of classes, members, enums and parameters are facts: they come from the [ELF](../../../reference/glossary.md#elf)'s debug information ([DWARF](../../../reference/glossary.md#dwarf)). A statement that cites [IDA](../../../reference/glossary.md#ida)'s decompilation or is marked *[inferred](../../../reference/glossary.md#inferred)* was not compared with the bodies; where the two differ, a body whose state is `proven` is right.

## The section

- [Starting the game](start.md): the command line, the download check of the client's version at Game Start, the error codes a start shows, and the login connection's challenge.
- [The connection](connection.md): a connection's states, the framing of what goes over the socket, the Camellia encryption and its keys, the handshake, and the receive and send loops.
- [Packets and requests](packets.md): the packet classes and their numbers, how a received packet reaches its handler, how the game sends a request and waits for its answer, and which packets serve which feature.
- [Packet flows](flows.md): the client's connections and what each carries, a session from the title to the world and back, the move between game servers, and the end of a session.
- [When a request fails](errors.md): an answer with an error and the dialog's text, a request with no answer, a refused packet and a closed connection.

## Three layers of networking

| Layer | Classes | Role |
| --- | --- | --- |
| MT | `MtNetCore`, `MtNetSocket`, `MtNetSession`, `MtNetP2p`, `MtNetResolver`, `MtNetPS4PsnContext`, `MtNetPS4PsnSocket` | sockets, name resolution, the platform's network services |
| XFramework | `sNetwork`, the `nNetwork` namespace (`Session`, `Transport`, `Packet`, `Coder`, `RemoteCalls`, `Route`, `Queue`, `Match`, `VoiceChat`, `Ranking`, `Storage`, `SharedMemory2`, `Achievement`), `sRemoteProcedure`; the web clients `cHttpClient`, `cWebsocketClient` and the Caplink requests, 70 `cCaplink*` units with their base `cCaplink` | sessions between peers, remote calls, platform features, Capcom's web services |
| Game | `sNetworkExt : sNetwork`, `cNetLoginServer`, `cNetGameServer`, `cSeedServerConnection` with `cSeedLoginSvConnection` and `cSeedGameSvConnection`, the packets in `Protocol/` | the game's own protocol with the login and game servers |

`sNetwork` holds the framework layer: an `MtNetCore`, four `nNetwork::Context`s and four `nNetwork::Session`s, ranking, voice chat, shared memory, achievements and storage. `sNetworkExt` adds the game layer: `mpLoginServer` (`cNetLoginServer`), `mpGameServer` (`cNetGameServer`), a session manager and two `cNetStorage`s for world and character information. The frame steps the network late, after the units, the camera and the physics have moved, so the packets it handles change what the units do in the next frame ([The order of a frame](../main-loop/frame.md#the-steps)); the profiling phase's number, `010_MOVE_NETWORKS`, is not its place.

The picture shows which object holds which, down to the two server connections, and what a packet starts with. A band is a tree; an arrow is a pointer member, named on it; the dashed parts are *[inferred](../../../reference/glossary.md#inferred)* from names ([The connection](connection.md) gives what IDA's decompilation adds).

![Three bands. Game: sNetworkExt, holding cNetLoginServer by mpLoginServer and cNetGameServer by mpGameServer, each holding its connection by mpConnection, cSeedLoginSvConnection and cSeedGameSvConnection, both cSeedServerConnection, exchanging packets, dashed, with the login server and the game server outside the client. XFramework: sNetwork, the base of sNetworkExt, with four nNetwork contexts and sessions; the nNetwork classes and sRemoteProcedure; cHttpClient, cWebsocketClient and 70 cCaplink units, exchanging requests, dashed, with Capcom's web services. MT: MtNetCore, which sNetwork holds by mpCore; the sockets, sessions, P2P and resolver; the PS4 PSN context and socket. Below, one packet: stPacketHeader's size, type and error, a u16 each at 0x0, 0x2 and 0x4, then, dashed, the body: one Protocol packet class's fields, Camellia-encrypted unless isNoCipher exempts the command.](../../../diagrams/architecture-network-layers.svg)

## Two servers, one protocol

The client talks to two servers in turn. The login server checks the account, lists the characters and the game servers, and hands out a session key; the game server then carries everything the game does online, from moving between stages to parties, quests, items and chat ([Logging in](packets.md#logging-in)). Each server has its game object (`cNetLoginServer`, `cNetGameServer`), which the game calls, and its connection (`cSeedLoginSvConnection`, `cSeedGameSvConnection`), which owns the socket. The two connections share one class, `cSeedServerConnection : MtObject` ([`DD_ONLINE/prog/cSeedServerConnection.h`](/recompilation/src/DD_ONLINE/prog/cSeedServerConnection.h)), and differ only in a handful of virtual functions: which commands begin the handshake, which are exempt from the cipher, and the table of handlers for the server's packets ([The connection](connection.md#what-each-server-changes)).

The protocol is the game's own. A message is a [packet](../../../reference/glossary.md#packet): a header of size, command and error, and the fields of one packet class. The client sends requests (`_REQ`) and the server answers each (`_RES`), and the server also sends notices unasked (`_NTC`). In the PC build's list there are 14 login requests and 21 login answers and notices, and 528 game requests and 781 game answers and notices ([Packets and requests](packets.md)).

## Web services and patching

Beside the game protocol the client calls Capcom's web services through `sCaplinkManager`: one class per request (`cCaplinkLogin`, `cCaplinkFriendListGet`, `cCaplinkChatSend`, `cCaplinkNotifyAppListGet`), over `cHttpClient` and `cWebsocketClient` ([The Caplink](../../features/social.md#the-caplink)). The patcher in [`DD_ONLINE/prog/HttpPatchDL/`](/recompilation/src/DD_ONLINE/prog/HttpPatchDL/) (`httpPatchManager`, `networkHttpDownloadManager`, `diffPatcher`, its own `sha256` and `hash`) fetches patches over HTTP. The embedded browser (`sBrowser`, `cBrowser*` and the `snj_browser_ps3` SDK) has its own network layer (`netif_impl_lan.c`, `wv_peer_net.c`).

## What is still unknown

- How the game server's address reaches the game server's connection at the first login. The session key's way is known: the reader of `L2C_GET_GAME_SESSION_KEY_RES` copies it into the game server's login data (`cNetGameServer::mLoginData`), which also holds the address and the port (`mGameSvAddr`, `mGameSvPort`). But the reader of `L2C_NEXT_CONNECT_SERVER_NTC` only keeps the packet, and `aMenu::moveDecideGameServer`, which may read it, is a stub. The packets of the hand-off are known from a real 2.3 client run against a server: the login server names the next server in `L2C_NEXT_CONNECT_SERVER_NTC`, the client asks for a game session key (`C2L_GET_GAME_SESSION_KEY_REQ`, answered by `L2C_GET_GAME_SESSION_KEY_RES`), logs out of the login server and sends that key in its login request to the next server.
- What the framework's peer sessions (`nNetwork::Session`, `MtNetP2p`) carry in this game, if anything: voice chat is a likely use *(inferred from `nNetwork::VoiceChat`)*. In IDA (PS4), the game's network system starts only its four contexts by a direct call (`sNetworkExt`, `sNetwork::bootupContext`); the session and the voice chat start (`bootupSession`, `bootupVoiceChat`) are reached only through the network system's virtual functions, and no direct caller of either was found, so whether they run is still open. `MtNetP2p::reqPeerConnect` is called only from the framework's own connect step (`nNetwork::Connect::move`).

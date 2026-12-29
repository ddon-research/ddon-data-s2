# The connection

How one server connection works: the states it passes through, how a [packet](../../../reference/glossary.md#packet) is framed on the socket, how it is encrypted and with which keys, how the handshake brings the session key, and how the receive and send loops read and write packets. It belongs to the [Network](index.md) section.

!!! warning "Partial"
    Most functions of this part of the client have a [rendered body](../../../reference/glossary.md#rendered-body), C++ that the reconstruction recovered, in [`recompilation/src/`](/recompilation/src/). [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) gives the state of each by its name and address. Without a body ([stubs](../../../reference/glossary.md#stub)): `cSeedServerConnection::analyzePacket`, `moveConnected`, `Send` and `cryptCamellia`.

    The names of classes, members, enums and parameters are facts: they come from the [ELF](../../../reference/glossary.md#elf)'s debug information ([DWARF](../../../reference/glossary.md#dwarf)). A statement that cites [IDA](../../../reference/glossary.md#ida)'s decompilation or is marked *[inferred](../../../reference/glossary.md#inferred)* was not compared with the bodies; where the two differ, a body whose state is `proven` is right.

## States

A connection is a state machine with one virtual step per state, `cSeedServerConnection::move` calling the step of the current `eConnStatus`. The diagram shows the states a connection passes through. The arrows are transitions the functions make. `disconnect` closes the socket and sets the state that its caller names: `CONN_DISCONNECTED` when `cNetLoginServer::disconnect` or `cNetGameServer::disconnect` ends the connection (as an abort, also before it is connected), and `CONN_ERROR` when resolving, connecting or sending fails. What else ends a connected state is open, since `moveConnected` is a stub.

```mermaid
--8<-- "diagrams/architecture-connection-states.mmd"
```

Legend: red, the failure state; the others are the normal path.

`eConnStatus` has eight values, the seven in the diagram and `CONN_DISCONNECTING`, which no function read here sets. Each has its virtual step (`moveResolving`, `moveConnecting`, `moveHandShaking`, `moveConnected`, `moveDisconnecting`, `moveDisconnected`, `moveError`, `moveNone`). `connect(address, port)` starts a thread that resolves the address, and `onResolved` starts the connection. `moveConnecting` asks the socket until it has connected or failed; `moveHandShaking` calls the handshake's completion and sets the state to connected. `moveResolving`, `moveDisconnecting` and `moveNone` do nothing. A connection also measures its throughput (`cCalcBps`, rendered bodies that sum the bytes over a second).

## Framing

What goes over the socket is a stream of records, each a 2-byte length followed by that many bytes (IDA's decompilation of `analyzePacket` and `Send`). The length and the packet's header fields are big-endian, the network byte order: the code reads them with byte-swapping loads. Inside a record, once decrypted, is the packet: its header (`cSeedServerConnection::stPacketHeader`: `size`, `type` and `error`, a `u16` each, built by `createHeader(inSize, inType, inError)`) and its fields. The header's `type` is the packet's command number ([Packets and requests](packets.md#numbers-and-handlers)).

## Encryption

A connection carries a guard (`cGuardData`): a switch for the cipher (`mIsEnableCipher`) and a 49-byte common key (`mCommonKey`). The cipher is Camellia, the 128-bit block cipher standardized by ISO/IEC 18033-3 and RFC 3713 ([`Middleware/Camellia/cCamellia.cpp`](/recompilation/src/Middleware/Camellia/cCamellia.cpp), reconstructed but for the key schedule and the encryption and decryption of a block, which are stubs), in CBC mode (cipher block chaining: each block is mixed with the one before) through MT's template `MtCipher::CBC<cCamellia, …, 16, 32>`. In IDA's decompilation both directions build it the same way: a 256-bit key (`cCamellia::setKeyBytes(key, 256)`) and a fixed 16-byte initialization vector, a string in the ELF. The key is one of two:

- **before the session key exists**, a fixed key, also a string in the ELF, used only for the handshake's packets;
- **after it**, the first 32 bytes of the common key that the handshake set (`setCommonKey`, `isHaveCommonKey`).

Because each record is encrypted from the same initialization vector, the same packet sent twice gives the same bytes *(a consequence of the decompiled code, not a statement in it)*.

## The handshake

Each server's connection names its handshake commands (rendered bodies):

| Connection | The command the client sends (`getHandShakeSendCommandNo`) | The command it waits for (`getHandShakeRecvCommandNo`) |
| --- | --- | --- |
| login server | 6 | 6, `L2C_LOGIN_SERVER_CERT_NOTICE` |
| game server | 485 | 688, `S2C_GAME_SERVER_CERT_NOTICE` |

The received numbers are indices in each connection's handler table, which names them ([Packets and requests](packets.md#numbers-and-handlers)); the sent numbers count the client's own packets, which no table in the ELF names. So the server opens with a certificate notice, and the client answers; on the login server the answer is the challenge request, whose check the response must pass ([Starting the game](start.md#the-login-connection-up-to-the-challenge)). In IDA's decompilation, a handshake packet is encrypted with the fixed key and travels without its packet header: on receipt the connection decrypts it and rebuilds the header with the handshake's command and no error; on sending it drops the 6-byte header and encrypts the rest. What is known of the exchange that agrees on the common key stands [below](#what-is-still-unknown) *(here the role of the certificate is inferred from its name, not checked against the handlers' bodies)*.

## Receiving

Each frame the connected state reads what the socket has and hands it to `analyzePacket` (IDA). While at least 8 bytes are buffered and a whole record is there, it:

1. reads the record's length and decrypts the record, with the common key, or with the fixed key while there is none (the handshake);
2. reads the packet's size and command from the decrypted header;
3. while the game is exiting, skips every packet but the logout answer (`getLogoutRecvCommandNo`: 3, `S2C_LOGOUT_RES`, on the game server);
4. refuses a command past the end of the handler table (`getOnPacketFuncNum`) with the error 3001, and otherwise calls the handler (`callOnPacketFunc(command, packet)`); a handler that fails also gives 3001;
5. moves the rest of the buffer to its start, and stops for this frame after a command that asks for it (`isCarryOver`: on the game server the command 68, `S2C_QUICK_PARTY_UNREADY_NTC`), leaving the rest for the next frame.

A connection that has been disconnected by a handler stops at once. The handlers run on the game's thread, in the network phase of the frame, so a packet's effect is seen by everything that moves later in the same frame.

## Sending

The game does not write to the socket: a request's `Send_<packet>` builds the packet and calls `Send(buffer, size)`, which appends a record to a pending stream (`mPendingStream`) under the connection's lock; `sendBuffer` writes the stream out, and is also called first when the stream would overflow (IDA). With the cipher on, a packet is sent:

- encrypted with the fixed key and without its header, if it is the handshake command;
- in the clear, if the connection exempts its command (`isNoCipher(command)`; neither connection overrides it, and the base exempts none, so in this build every packet is encrypted);
- otherwise encrypted with the common key, header and all; and **not at all** while there is no common key yet, so nothing but the handshake can leave before the session is keyed.

A record longer than 65,535 bytes cannot be framed: the connection reports the error 3000 and disconnects.

## What each server changes

The two connections differ only in their virtual functions (rendered bodies, except the handler call):

| Function | Login server | Game server |
| --- | --- | --- |
| `getOnPacketFuncNum`, the handlers | 21 | 781 |
| handshake, sent and awaited | 6 and 6 | 485 and 688 |
| `getLogoutRecvCommandNo` | the base's, 0 | 3 |
| `isCarryOver` | the base's (none) | command 68 |
| `isNoCipher` | the base's: no command exempt | the base's: no command exempt |

## What is still unknown

- How the common key is derived, in part. A real 2.3 client logged in against the season 2 server, which shows what the first two packets carry: the server's certificate is a 2,048-bit RSA public key and a 20-byte digest of it, sent under a fixed key with no packet header; the client checks the digest, draws a 48-character key of its own ([The challenge request](start.md#the-challenge-request)), wraps it with the RSA key and sends it back the same way, and from the server's answer on both sides encrypt with that key. Still open, because it runs in protected code: which 32 of the 48 characters key the cipher, and how the blocks and the RSA wrap are padded.
- Why the cipher has an exemption that no connection uses: an earlier protocol or a debugging aid is likely *(inferred)*. In IDA's decompilation of the PS4 client, `cSeedServerConnection::isNoCipher` returns false for every command, and neither the login nor the game connection overrides it.
- How long the resolving, connecting and handshaking states may wait. `moveConnecting` waits for the socket's own result and `moveHandShaking` counts no time (IDA, PS4), so any limit there is the socket's. Once connected, the one timer of the connection is the read buffer's: when more than 256 KiB (0x3FFFF bytes) wait unread for 60 seconds, the connection discards them (`moveConnected`, `garbageReadStream`). A request's own wait is 45 seconds ([Packets](packets.md#requests-and-their-slots)).

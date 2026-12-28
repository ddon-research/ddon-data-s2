# Packet flows

The other pages of this section follow one packet through one connection. This page steps back to the whole session: which connections the client opens, in which order, what each one carries, and how the client moves from one game server to another. It is the map a reader needs before reading the packets of one feature. It belongs to the [Network](index.md) section.

!!! warning "Partial"
    The scenes, flows and packet classes are [DWARF](../../../reference/glossary.md#dwarf)'s. The order of the packets comes from runs of the real 2.3 client against a server and from season 3 captures; the server move is *[inferred](../../../reference/glossary.md#inferred)* from its packets' members, since the function that drives it, `cNetGameServer::changeServerFlow`, is a [stub](../../../reference/glossary.md#stub).

## The client's connections

The client talks to four kinds of peer. The picture shows them: the client's parts on the left, the servers on the right, and on each arrow how they talk. A solid arrow is a connection every session opens; a dashed one is opened only by some screens, or carries something through the client rather than directly.

![Left, the 2.3 client: the launcher's command line; the download check over HTTP; cNetLoginServer with its connection; cNetGameServer with its connection; sBrowser, the NetFront browser for the manual and shop pages; sCaplinkManager for Capcom's web services. Right, outside the client: a web server for the download check and the browser's pages; the login server, for the account, characters, settings and session key; a game server, first the one that takes the character, then a channel, a move repeating the hand-over; the Caplink services. The download check and the browser go over HTTP, the browser with TLS 1.0 at most; the login and game connections over TCP with Camellia; the Caplink over HTTP and websocket; the session key passes from the login server to the game server through the client.](../../../diagrams/architecture-network-topology.svg)

The **download check** fetches two small files over HTTP before anything else ([The download check](start.md#the-download-check)). The **login connection** carries the account, the character list and the settings, then hands the client over with a session key. The **game connection** carries everything the game does online. Only one game connection is open at a time; a move to another game server closes it and opens the next. The **browser** and the **Caplink** open their own HTTP requests when a screen needs them ([The in-game browser](../../features/in-game-browser.md), [The Caplink](../../features/social.md#the-caplink)).

## A session from start to end

The diagram shows the session as the client lives it, from the title to the world and back. A box is a stage of the session; an arrow names the packets or checks that move it on; red is the error state, from which the client returns to the title.

```mermaid
--8<-- "diagrams/architecture-session-lifecycle.mmd"
```

**On the login connection** the client proves itself and chooses a character: the challenge and its answer, the login with the launcher's token, the error message list, the login settings and the GP course table, the character list, the choice, the queue, and the session key ([Login, characters, servers and the lobby](../../features/session.md#from-the-title-to-a-stage) lists every packet). It then logs out of the login server.

**On the first game connection** the client logs in with the session key, asks for the game settings ([Game settings](../../features/game-settings.md)), the character's state and the stage list, and joins the lobby. A new character's prologue plays here: in recordings of the real 2.3 client, its events, enemy kills, enemy group entries and quest progress all came over this first connection, not over a channel's. The client does not care which kind of game server answers: from its login on, it treats any game connection the same.

**In the world** the game connection carries each feature's requests and the server's notices. The client keeps it alive with a ping, `PING_REQ` and its answer, and each request waits in its slot for up to 45 seconds ([Requests and their slots](packets.md#requests-and-their-slots)). Inside the world the client's states change with the packets: the stage, the party, the quests, the events ([Game states and flags](../../features/game-states.md)).

## Moving between game servers

A move to another channel runs the hand-over again from the game server. The diagram shows the exchange: the client reserves a place on the next server, takes a new session key as it moves out, and presents that key as it moves in. Arrows are packets in time order.

```mermaid
--8<-- "diagrams/architecture-server-move.mmd"
```

The flow is one of the six `cNetGameServer` runs (`mFlow`, "change server"), and its packets carry what the diagram names: the reservation the server's unique id and the rotation id, the move out a new `m_wstrSessionKey`. After the move the client joins the lobby or changes area on the new server as after a login. World Select from the game menu leaves the world and enters the server list instead ([The game menu and its systems](../../features/main-menu.md)).

## The end of a session

A session ends in one of three ways. **The player leaves**: Exit to Title saves the character's binary data and shortcuts, leaves the party and the lobby, and logs out, in that order ([Leaving the world](../../features/main-menu.md#leaving-the-world)). **The player stands idle**: past the idle timeout the login settings set, the client itself saves and logs out, after setting the away status at 600 seconds and warning in the chat 300 seconds before the end. **The server ends it**: an ejection notice (`L2C_EJECTION_NTC`, `S2C_EJECTION_NTC`) carries a message and puts the client out, and a closed socket puts the connection into its error state ([When a request fails](errors.md)). No packet in either list reconnects a game connection on its own; how the client behaves after a dropped connection, beyond its return to the title, is open.

## What is still open

- The function that drives the server move, `cNetGameServer::changeServerFlow`, is a stub, so the order above rests on its packets' members. `reqChangeServer` only stores the next server's address and port and starts that flow, and `moveInServer` sends the session key.
- Whether the client retries a dropped connection before giving up.
- What the client does with the ping's answer beyond keeping the connection alive.

## Sources and method

The scenes (`aTitle`, `aMenu`, `aLobby`, `aStage`), the flows and the packet members are DWARF's. The order of the login and of the prologue comes from recordings of the real 2.3 client against a server; the idle timeout's handling from IDA's decompilation of `sGUIExt::moveOnlineStatusAFK` in the PS4 build. The server move rests on the packets' members and the flow's name.

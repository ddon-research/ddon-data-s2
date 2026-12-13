# When a request fails

Every request the client sends can fail in three ways: the server answers with an error, the server never answers, or the connection itself goes. This page says what the client does in each case, what the player sees, and which of the client's own states a failure leaves behind. It completes [Requests and their slots](packets.md#requests-and-their-slots), which explains how a request waits, and [Error codes](start.md#error-codes), which explains the codes a start shows. It belongs to the [Network](index.md) section.

!!! warning "Partial"
    The request slots, their statuses and the error dialog's formatter are [DWARF](../../../reference/glossary.md#dwarf)'s names with [IDA](../../../reference/glossary.md#ida)'s decompilation of their bodies, which corroborates. What the player sees in each case was seen in runs of the real 2.3 client against a server that refused some requests on purpose.

## The paths of an answer

The picture follows one request to its possible ends. A box is what the client does; an arrow is the case that leads there. Green is the normal path, amber an error the client explains, red a path that stalls or ends the session, and grey the codes of the start, which take the same dialog before the game protocol exists.

![A request waits in its request slot. An answer with error 0 lets the screen go on. An answer with an error code goes to the screen's own handling and, with a text known for the code, to a dialog that shows the login server's text and then the code, such as S-2001; with no text known, to a dialog that says "A communication error has occurred." with the code. No answer leaves the screen waiting; when the server closes the socket, or sends an ejection notice, the connection goes to its error state and the client returns to the title. The start's own H and M codes, from the download check and the connection, reach the same dialog.](../../../diagrams/architecture-network-errors.svg)

## An answer with an error

Every answer carries an error code in its header (`stPacketHeader::error`) and, for most answers, a result and an error in its body. An answer with a code other than 0 turns the request's slot to error, and the screen that waits on the slot decides what follows. The common case is the network error dialog that the request reserved when it was sent ([Requests and their slots](packets.md#requests-and-their-slots)): a dialog that shows a text and the code, written `S-` and the number for a code of the game's protocol.

**The text comes from the login server.** At login the client asks for the error message list (`C2L_GET_ERROR_MESSAGE_LIST_REQ`) and keeps the answer, a code and a text for each error, for the whole session. When a request fails, the dialog shows the text kept for its code, followed by the code: a server can thus explain its own refusals, as in "Not served by this server yet. (S-2001)". A code with no text in the list shows the client's own generic text, "A communication error has occurred.", with the code. The diagram shows the exchange as a real 2.3 client went through it. Arrows are packets and the player's actions in time order.

```mermaid
--8<-- "diagrams/architecture-error-dialog.mmd"
```

**What stays behind** depends on the screen, not on the code. In the real 2.3 client:

- a request answered with an error over an event, such as a party member's value during a quest's event, showed its dialog over the event, and the event and the quest went on afterwards;
- a screen whose first request failed, such as the Craft Room's two lists at the room's arrival, showed the dialog each time the room was entered and stayed usable for walking;
- a quest step that led to a screen whose first request failed, the pawn creation's voice list, closed with the dialog and returned the player to the stage: the screen never opened and nothing after it was sent;
- a refused order of a quest left the quest listed and not ordered, and the client said so in its own words, such as "can no longer progress", rather than with a dialog.

The error codes have names in the client (`ERROR_CODE_*`, for example `ERROR_CODE_CONTENTS_RELEASE_NOT_*` from 42000 for a content not yet released), but the dialog shows only the number.

## No answer

A request that is never answered keeps its slot requested. After 2 seconds the screen shows the communication indicator; after 45 seconds the slot turns to error and the screen handles it as an error answer ([Requests and their slots](packets.md#requests-and-their-slots)). Until then the screen waits: a screen that asked for its list shows nothing. In the real 2.3 client, the photo albums' category request left unanswered kept the albums empty. A notice the client does not expect is different: the client handles any notice it has a handler for, whether or not it asked, and a notice about a quest it does not know is dropped without a word.

## A refused packet and a closed connection

Two failures end the connection rather than one request. When a handler refuses a packet, or a packet's command lies past the handler table, the receive loop reports the error 3001 ([Receiving](connection.md#receiving)); a record too long to frame gives 3000. When the server closes the socket, or sends an ejection notice with its message (`S2C_EJECTION_NTC`, `L2C_EJECTION_NTC`), the connection goes to its error state ([States](connection.md#states)) and the client returns to the title. The idle timeout ends a session the same way, but by the client's own choice ([The end of a session](flows.md#the-end-of-a-session)).

## What is still open

- Which screens handle an error code themselves, without the reserved dialog, and what each does: only the cases above were seen.
- Whether the client retries a request or a connection on its own.
- The text and handling of the `A` and `N` codes the dialog's formatter knows.

## Sources and method

The request slots, the timers and the receive loop are IDA's decompilation of the PS4 build (`cNetGameServer::updateComTimer`, `sNetworkExt::reserveNetworkErrorDialog`, `analyzePacket`), with DWARF's names. The error message list and its use were seen in runs of the real 2.3 client against a server that sends its own texts; the cases of what stays behind come from the same runs, each named by the screen it happened in.

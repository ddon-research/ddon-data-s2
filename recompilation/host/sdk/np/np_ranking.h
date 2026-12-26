// The host stand-in for the PS4 SDK's `<np/np_ranking.h>`: the calls that the
// reconstruction's texts spell (MtNetRanking), as SDK 2.500's header has them (C
// linkage), with SceNpScoreBoardId and SceNpScoreRankNumber written out as the
// `uint32_t` they name. A unit declares them itself, from their ELF symbols,
// with the types from DWARF. They have no definition, so a program's link traps
// each by name.
#pragma once

#include <cstddef>
#include <cstdint>

struct SceNpId;
struct SceNpScoreComment;
struct SceNpScoreGameInfo;
struct SceNpScorePlayerRankData;
struct SceNpScoreRankData;
struct SceRtcTick;

extern "C" {
int sceNpScoreCreateRequest(int32_t titleCtxId);
int sceNpScoreDeleteRequest(int32_t reqId);
int sceNpScoreAbortRequest(int32_t reqId);
int sceNpScorePollAsync(int32_t reqId, int32_t* result);
int sceNpScoreGetGameDataAsync(int32_t reqId, uint32_t boardId, const SceNpId* npId,
                               size_t* totalSize, size_t recvSize, void* data, void* option);
int sceNpScoreGetRankingByNpIdAsync(int32_t reqId, uint32_t boardId, const SceNpId* npIdArray,
                                    size_t npIdArraySize, SceNpScorePlayerRankData* rankArray,
                                    size_t rankArraySize, SceNpScoreComment* commentArray,
                                    size_t commentArraySize, SceNpScoreGameInfo* infoArray,
                                    size_t infoArraySize, size_t arrayNum, SceRtcTick* lastSortDate,
                                    uint32_t* totalRecord, void* option);
int sceNpScoreGetRankingByRangeAsync(int32_t reqId, uint32_t boardId, uint32_t startSerialRank,
                                     SceNpScoreRankData* rankArray, size_t rankArraySize,
                                     SceNpScoreComment* commentArray, size_t commentArraySize,
                                     SceNpScoreGameInfo* infoArray, size_t infoArraySize,
                                     size_t arrayNum, SceRtcTick* lastSortDate,
                                     uint32_t* totalRecord, void* option);
}

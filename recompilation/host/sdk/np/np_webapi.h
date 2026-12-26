// The host stand-in for the PS4 SDK's `<np/np_webapi.h>`: only the calls that
// the reconstruction's texts spell (MtNet::Utility::PS4::WebApi), as SDK 2.500's header
// has them (C linkage), with `SceNpServiceLabel` written out as the `uint32_t`
// it names. A unit declares them itself, since the SDK's header gives types
// that the reconstruction takes from DWARF. They have no definition, so a program's
// link traps each by name.
#pragma once

#include <cstddef>
#include <cstdint>

struct SceNpWebApiPushEventDataType;

extern "C" {
int32_t sceNpWebApiCreateHandle(int32_t libCtxId);
int32_t sceNpWebApiDeleteHandle(int32_t libCtxId, int32_t handleId);
int32_t sceNpWebApiCreatePushEventFilter(int32_t libCtxId,
                                         const SceNpWebApiPushEventDataType* pDataType,
                                         size_t dataTypeNum);
int32_t sceNpWebApiDeletePushEventFilter(int32_t libCtxId, int32_t filterId);
int32_t sceNpWebApiCreateServicePushEventFilter(int32_t libCtxId, int32_t handleId,
                                                const char* pNpServiceName, uint32_t npServiceLabel,
                                                const SceNpWebApiPushEventDataType* pDataType,
                                                size_t dataTypeNum);
}

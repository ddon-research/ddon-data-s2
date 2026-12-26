#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "base.h"
#include "coll_s.h"

// Forward declarations
struct TIOBuffer_;
struct TTree_;
struct slim_opaque_;
struct slim_pix_;
struct slim_split_ss_;

// Declarations
struct TParallelTokenizerClass_;
struct TParallelTokenizer_;
struct TReaderInput_;
struct TReader_;
struct TTokenHandlerClass_;
struct TTokenHandler_;
struct TTokenizerClass_;
struct TTokenizer_;
struct TxxToken_;

// Type aliases from DWARF
using TIOBuffer = TIOBuffer_;
using TReaderInput = TReaderInput_;
using TTokenHandler = TTokenHandler_;
using TTokenHandlerClass = TTokenHandlerClass_;
using TTokenizer = TTokenizer_;
using TTokenizerClass = TTokenizerClass_;
using TTree = TTree_;
using slim_int = int;
using TxxToken = TxxToken_;
using slim_opaque = slim_opaque_*;
using TokenHandler_HandleTokenProc = slim_int(*)(TTokenHandler*, TxxToken*, slim_opaque);
using Tokenizer_CurrentTokenProc = TxxToken* (*)(TTokenizer*);
using slim_bool = unsigned int;
using Tokenizer_InitProc = slim_bool(*)(TTokenizer*, TTokenizerClass*);
using Tokenizer_ReadProc = slim_int(*)(TTokenizer*, TReaderInput*);
using Tokenizer_ResetTokenProc = void(*)(TTokenizer*, slim_int);
using Tokenizer_TidyProc = void(*)(TTokenizer*);
using slim_pix = slim_pix_*;
using slim_split_ss = slim_split_ss_;

struct TReaderInput_
{
public:
    TIOBuffer* fBuffer;  // offset: 0x0
    TIOBuffer fDefaultBuf;  // offset: 0x8
    slim_int fPrecedingLength;  // offset: 0x20
    slim_bool fHasEOF;  // offset: 0x24
    slim_int fEncoding;  // offset: 0x28
};

struct TReader_
{
public:
    TTokenHandler* fHandler;  // offset: 0x0
    TTokenizer* fTokenizer;  // offset: 0x8
    slim_opaque fUserData;  // offset: 0x10
};

struct TTokenHandlerClass_
{
public:
    TokenHandler_HandleTokenProc fHandleToken;  // offset: 0x0
};

struct TTokenHandler_
{
public:
    TTokenHandlerClass* fClass;  // offset: 0x0
};

struct TTokenizerClass_
{
public:
    slim_int fObjectSize;  // offset: 0x0
    Tokenizer_CurrentTokenProc fCurrentToken;  // offset: 0x8
    Tokenizer_ReadProc fRead;  // offset: 0x10
    Tokenizer_ResetTokenProc fResetToken;  // offset: 0x18
    Tokenizer_InitProc fInit;  // offset: 0x20
    Tokenizer_TidyProc fTidy;  // offset: 0x28
};

struct TTokenizer_
{
public:
    TTokenizerClass* fClass;  // offset: 0x0
};

struct TxxToken_
{
public:
    slim_int fType;  // offset: 0x0
    slim_int fCharSet;  // offset: 0x4
    slim_split_ss fWhole;  // offset: 0x8
};

struct TParallelTokenizerClass_
{
public:
    TTokenizerClass fBase;  // offset: 0x0
    slim_int fDefaultTokenID;  // offset: 0x30
    slim_int fMaxDeterminedTokens;  // offset: 0x34
    slim_int fLimitLenIncrement;  // offset: 0x38
};

struct TParallelTokenizer_
{
public:
    TTokenizer fBase;  // offset: 0x0
    TTree fTree;  // offset: 0x8
    slim_pix fTokenizerListRoot;  // offset: 0x30
    slim_pix fPendingTokenListRoot;  // offset: 0x38
    slim_pix fDeterminedTokenListRoot;  // offset: 0x40
    slim_int fMaxStayEach;  // offset: 0x48
    slim_int fMaxStayWhole;  // offset: 0x4c
    slim_int fState;  // offset: 0x50
    slim_pix fNextPix;  // offset: 0x58
    slim_int fNumOfTooShort;  // offset: 0x60
    slim_int fMinOffset;  // offset: 0x64
    slim_int fLimitLen;  // offset: 0x68
};

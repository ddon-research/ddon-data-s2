#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "base.h"
#include "reader.h"

// Forward declarations
struct TTokenizerClass_;
struct TTokenizer_;
struct TxxToken_;
struct slim_split_ss_;

// Declarations
struct THTMLTokenizerClass_;
struct THTMLTokenizer_;
struct TXMLTokenizerClass_;
struct TXMLTokenizer_;
struct TxxMLToken_;
struct TxxMLTokenizerClass_;
struct TxxMLTokenizer_;

// Type aliases from DWARF
using TTokenizer = TTokenizer_;
using TTokenizerClass = TTokenizerClass_;
using TxxMLToken = TxxMLToken_;
using TxxMLTokenizer = TxxMLTokenizer_;
using TxxMLTokenizerClass = TxxMLTokenizerClass_;
using TxxToken = TxxToken_;
using slim_bool = unsigned int;
using slim_byte = unsigned char;
using slim_char = slim_byte;
using slim_int = int;
using slim_split_ss = slim_split_ss_;

struct TxxMLToken_
{
public:
    TxxToken fBase;  // offset: 0x0
    union
    {
    public:
        struct
        {
        public:
            slim_split_ss fName;  // offset: 0x0
            slim_split_ss fAttrs;  // offset: 0x10
        } Tag;  // offset: 0x0
        struct
        {
        public:
            slim_split_ss fTarget;  // offset: 0x0
            slim_split_ss fData;  // offset: 0x10
        } PI;  // offset: 0x0
        struct
        {
        public:
            slim_split_ss fName;  // offset: 0x0
            slim_split_ss fPublic;  // offset: 0x10
            slim_split_ss fSystem;  // offset: 0x20
            slim_split_ss fMarkupDecl;  // offset: 0x30
        } DTD;  // offset: 0x0
        slim_split_ss Comment;  // offset: 0x0
        slim_split_ss CDSect;  // offset: 0x0
        slim_split_ss Ref;  // offset: 0x0
        slim_split_ss Text;  // offset: 0x0
    } u;  // offset: 0x18
};

struct TxxMLTokenizerClass_
{
public:
    TTokenizerClass fBase;  // offset: 0x0
    slim_int fDefaultFlag;  // offset: 0x30
};

struct TxxMLTokenizer_
{
public:
    TTokenizer fBase;  // offset: 0x0
    slim_int fFlag;  // offset: 0x8
    slim_int fErrorCode;  // offset: 0xc
    TxxMLToken fCurrentToken;  // offset: 0x10
};

struct THTMLTokenizerClass_
{
public:
    TxxMLTokenizerClass fBase;  // offset: 0x0
};

struct THTMLTokenizer_
{
public:
    TxxMLTokenizer fBase;  // offset: 0x0
    slim_char* fModeTerminator;  // offset: 0x68
    slim_bool fModeControl;  // offset: 0x70
};

struct TXMLTokenizerClass_
{
public:
    TxxMLTokenizerClass fBase;  // offset: 0x0
};

struct TXMLTokenizer_
{
public:
    TxxMLTokenizer fBase;  // offset: 0x0
};

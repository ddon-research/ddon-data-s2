#pragma once

#include <cstdint>
#include <cstddef>

// Dependencies
#include "MtMath.h"

// Forward declarations
struct MtFloat2;
struct MtFloat4;
class MtVector2;
class MtVector4;

// Declarations
class MtPoint;
class MtPointF;
class MtRange;
class MtRangeF;
class MtRangeU16;
class MtRect;
class MtRectF;
class MtSize;
class MtSizeF;
class MtTriangle2D;

// Type aliases from DWARF
using __uint64_t = long unsigned int;
using f32 = float;
using s32 = int;
using u32 = unsigned int;
using u64 = __uint64_t;

class MtPoint
{
public:
    MtPoint();
    MtPoint(s32 sx, s32 sy);
    MtPoint(const MtPoint& p);
    MtPoint(const MtPointF& p);
    const MtPoint& operator=(const MtPoint& p);
    const MtPoint& operator=(const MtPointF&);
    bool operator==(const MtPoint& p) const;
    bool operator!=(const MtPoint&) const;
    void operator+=(const MtPoint&);
    void operator-=(const MtPoint& p);
    void operator*=(const f32);
    const MtPoint operator+(const MtPoint&) const;
    const MtPoint operator-(const MtPoint&) const;
    const MtPoint operator*(const f32) const;
    const MtPoint operator-() const;
public:
    union
    {
    public:
        struct
        {
        public:
            s32 x;  // offset: 0x0
            s32 y;  // offset: 0x4
        };  // offset: 0x0
        u64 xy;  // offset: 0x0
    };  // offset: 0x0
    static const MtPoint Zero;
};

class MtPointF
{
public:
    MtPointF();
    MtPointF(f32 sx, f32 sy);
    MtPointF(const MtPointF& p);
    MtPointF(const MtFloat2& v);
    MtPointF(const MtVector2& v);
    MtPointF(const MtPoint& p);
    const MtPointF& operator=(const MtPointF& p);
    const MtPointF& operator=(const MtVector2&);
    const MtPointF& operator=(const MtPoint&);
    operator float *();
    operator const float *() const;
    operator MtVector2() const;
    bool operator==(const MtPointF&) const;
    bool operator!=(const MtPointF&) const;
    void operator+=(const MtPointF&);
    void operator-=(const MtPointF& p);
    void operator*=(const f32);
    const MtPointF operator+(const MtPointF&) const;
    const MtPointF operator-(const MtPointF&) const;
    const MtPointF operator*(const f32) const;
    const MtPointF operator-() const;
public:
    f32 x;  // offset: 0x0
    f32 y;  // offset: 0x4
    static const MtPointF Zero;
};

class MtRange
{
public:
    MtRange();
    MtRange(s32 value);
    MtRange(s32 value0, s32 value1);
    MtRange(const MtRange& range);
    MtRange(const MtRangeF&);
    MtRange(const MtRangeU16&);
    bool operator==(const MtRange&) const;
    bool operator!=(const MtRange&) const;
    MtRange operator+(s32) const;
    MtRange operator-(s32) const;
    MtRange operator*(s32) const;
    void setMinMax(s32 value0, s32 value1);
    void setBaseAmp(s32, s32);
    s32 getMin() const;
    s32 getMax() const;
    s32 getBase() const;
    s32 getAmp() const;
    s32 calcRange(u32 random) const;
    s32 calcRange(f32) const;
    bool isInside(s32) const;
public:
    s32 s;  // offset: 0x0
    u32 r;  // offset: 0x4
    static const MtRange Zero;
};

class MtRangeF
{
public:
    MtRangeF();
    MtRangeF(f32 value);
    MtRangeF(f32 value0, f32 value1);
    MtRangeF(const MtRange&);
    MtRangeF(const MtRangeF& range);
    MtRangeF(const MtRangeU16&);
    bool operator==(const MtRangeF&) const;
    bool operator!=(const MtRangeF&) const;
    MtRangeF operator+(f32) const;
    MtRangeF operator-(f32) const;
    MtRangeF operator*(f32 value) const;
    void setMinMax(f32 value0, f32 value1);
    void setBaseAmp(f32 base, f32 amp);
    f32 getMin() const;
    f32 getMax() const;
    f32 getBase() const;
    f32 getAmp() const;
    f32 calcRange(f32 rate) const;
    bool isInside(f32) const;
public:
    f32 s;  // offset: 0x0
    f32 r;  // offset: 0x4
    static const MtRangeF Zero;
};

class MtRangeU16
{
public:
    MtRangeU16();
    MtRangeU16(u32 value);
    MtRangeU16(u32 value0, u32 value1);
    MtRangeU16(const MtRange&);
    MtRangeU16(const MtRangeF&);
    MtRangeU16(const MtRangeU16& range);
    bool operator==(const MtRangeU16&) const;
    bool operator!=(const MtRangeU16&) const;
    MtRangeU16 operator+(u32) const;
    MtRangeU16 operator*(u32) const;
    void setMinMax(u32 value0, u32 value1);
    void setBaseAmp(u32, u32);
    u32 getMin() const;
    u32 getMax() const;
    u32 getBase() const;
    u32 getAmp() const;
    u32 calcRange(u32 random) const;
    u32 calcRange(f32 rate) const;
    bool isInside(u32) const;
public:
    u32 s : 16;  // offset: 0x0
    u32 r : 16;  // offset: 0x0
    static const MtRangeU16 Zero;
};

class MtRect
{
public:
    MtRect();
    MtRect(s32 w, s32 h);
    MtRect(s32 sl, s32 st, s32 sr, s32 sb);
    MtRect(const MtRect& rt);
    MtRect(const MtSize& sz);
    MtRect(const MtPoint& pt, const MtSize& sz);
    MtRect(const MtRectF&);
    MtRect(const MtSizeF&);
    MtRect(const MtPointF&, const MtSizeF&);
    const MtRect& operator=(const MtRect& p);
    const MtRect& operator=(const MtSize& p);
    const MtRect& operator=(const MtRectF&);
    const MtRect& operator=(const MtSizeF&);
    bool operator==(const MtRect& s) const;
    bool operator!=(const MtRect& s) const;
    void operator+=(const MtPoint& s);
    void operator-=(const MtPoint&);
    void operator*=(const f32);
    MtRect operator+(const MtPoint& s) const;
    MtRect operator-(const MtPoint&) const;
    MtRect operator*(const f32 scale) const;
    void operator&=(const MtRect& s);
    MtRect operator&(const MtRect&) const;
    void operator|=(const MtRect&);
    MtRect operator|(const MtRect&) const;
    s32 w() const;
    s32 h() const;
    MtPoint lt() const;
    MtPoint rb() const;
    MtPoint rt() const;
    MtPoint lb() const;
    MtPoint center() const;
    MtSize size() const;
    bool isEmpty() const;
    bool isNull() const;
    void setEmpty();
    void resize(s32, s32);
    void resize(const MtPoint&);
    void resize(const MtSize&);
    void move(s32, s32);
    void move(const MtPoint& p);
    void offset(s32, s32);
    void offset(const MtPoint& p);
    bool intersect(const MtRect& rt) const;
    bool intersect(const MtPoint& p) const;
    void normalize();
    void align(u32);
    void inflate(s32 x, s32 y);
    void deflate(s32, s32);
    u32 tessellate(const MtRect& src, MtRect* dest_rects);
private:
    s32 getMin(s32 a, s32 b) const;
    s32 getMax(s32 a, s32 b) const;
    void swap(s32&, s32&);
public:
    s32 l;  // offset: 0x0
    s32 t;  // offset: 0x4
    s32 r;  // offset: 0x8
    s32 b;  // offset: 0xc
    static const MtRect Zero;
};

class MtRectF
{
public:
    MtRectF();
    MtRectF(f32 w, f32 h);
    MtRectF(f32 sl, f32 st, f32 sr, f32 sb);
    MtRectF(const MtRectF& rt);
    MtRectF(const MtSizeF& sz);
    MtRectF(const MtPointF& pt, const MtSizeF& sz);
    MtRectF(const MtFloat4& v);
    MtRectF(const MtVector4&);
    MtRectF(const MtRect& rt);
    MtRectF(const MtSize&);
    MtRectF(const MtPoint&, const MtSize&);
    const MtRectF& operator=(const MtRectF& p);
    const MtRectF& operator=(const MtSizeF&);
    const MtRectF& operator=(const MtFloat4& v);
    const MtRectF& operator=(const MtVector4&);
    const MtRectF& operator=(const MtRect& p);
    const MtRectF& operator=(const MtSize&);
    operator float *();
    operator const float *() const;
    operator MtVector4() const;
    bool operator==(const MtRectF&) const;
    bool operator!=(const MtRectF&) const;
    void operator+=(const MtPointF& s);
    void operator-=(const MtPointF&);
    void operator*=(const f32 scale);
    MtRectF operator+(const MtPointF&) const;
    MtRectF operator-(const MtPointF&) const;
    MtRectF operator*(const f32) const;
    void operator&=(const MtRectF&);
    void operator|=(const MtRectF&);
    MtRectF operator&(const MtRectF&) const;
    MtRectF operator|(const MtRectF&) const;
    f32 w() const;
    f32 h() const;
    MtPointF lt() const;
    MtPointF rb() const;
    MtPointF rt() const;
    MtPointF lb() const;
    MtPointF center() const;
    MtSizeF size() const;
    bool isEmpty() const;
    bool isNull() const;
    void setEmpty();
    void resize(f32, f32);
    void resize(const MtPointF&);
    void resize(const MtSizeF&);
    void move(f32 x, f32 y);
    void move(const MtPointF& p);
    void offset(f32, f32);
    void offset(const MtPointF& p);
    bool intersect(const MtRectF& rt) const;
    bool intersect(const MtPointF& p) const;
    void normalize();
    void align(u32);
    void inflate(f32 x, f32 y);
    void deflate(f32 x, f32 y);
    u32 tessellate(const MtRectF& src, MtRectF* dest_rects);
private:
    f32 getMin(f32, f32) const;
    f32 getMax(f32, f32) const;
    void swap(f32& a, f32& b);
public:
    f32 l;  // offset: 0x0
    f32 t;  // offset: 0x4
    f32 r;  // offset: 0x8
    f32 b;  // offset: 0xc
    static const MtRectF Zero;
};

class MtSize
{
public:
    MtSize();
    MtSize(s32 sw, s32 sh);
    MtSize(const MtSize& p);
    MtSize(const MtSizeF& p);
    const MtSize& operator=(const MtSize& p);
    const MtSize& operator=(const MtSizeF& p);
    bool operator==(const MtSize&) const;
    bool operator!=(const MtSize& p) const;
    void operator+=(const MtSize&);
    void operator-=(const MtSize&);
    void operator*=(const f32 scale);
    const MtSize operator+(const MtSize& p) const;
    const MtSize operator-(const MtSize& p) const;
    const MtSize operator*(const f32 scale) const;
    const MtSize operator-() const;
    static u32 pack(u32, u32);
    static u32 pack(MtSize);
    static MtSize unpack(u32);
public:
    union
    {
    public:
        struct
        {
        public:
            s32 w;  // offset: 0x0
            s32 h;  // offset: 0x4
        };  // offset: 0x0
        u64 wh;  // offset: 0x0
    };  // offset: 0x0
    static const MtSize Zero;
};

class MtSizeF
{
public:
    MtSizeF();
    MtSizeF(f32 sw, f32 sh);
    MtSizeF(const MtSizeF& p);
    MtSizeF(const MtFloat2& v);
    MtSizeF(const MtVector2&);
    MtSizeF(const MtSize& p);
    const MtSizeF& operator=(const MtSizeF& p);
    const MtSizeF& operator=(const MtVector2&);
    const MtSizeF& operator=(const MtSize& p);
    operator float *();
    operator const float *() const;
    operator MtVector2() const;
    bool operator==(const MtSizeF&) const;
    bool operator!=(const MtSizeF&) const;
    void operator+=(const MtSizeF&);
    void operator-=(const MtSizeF& p);
    void operator*=(const f32 scale);
    const MtSizeF operator+(const MtSizeF&) const;
    const MtSizeF operator-(const MtSizeF&) const;
    const MtSizeF operator*(const f32 scale) const;
    const MtSizeF operator-() const;
public:
    f32 w;  // offset: 0x0
    f32 h;  // offset: 0x4
    static const MtSizeF Zero;
};

inline const MtPoint& MtPoint::operator=(const MtPoint& p) {
    this->x = p.x;
    this->y = p.y;
    return *this;
}

inline const MtSize& MtSize::operator=(const MtSize& p) {
    this->w = p.w;
    this->h = p.h;
    return *this;
}

inline MtPointF::MtPointF(const MtPointF& p) {
    this->x = p.x;
    this->y = p.y;
}

inline const MtPointF& MtPointF::operator=(const MtPointF& p) {
    this->x = p.x;
    this->y = p.y;
    return *this;
}

inline const MtSizeF& MtSizeF::operator=(const MtSizeF& p) {
    this->w = p.w;
    this->h = p.h;
    return *this;
}

inline MtRect::MtRect(const MtRect& rt) {
    this->l = rt.l;
    this->t = rt.t;
    this->r = rt.r;
    this->b = rt.b;
}

inline const MtRect& MtRect::operator=(const MtRect& p) {
    this->l = p.l;
    this->t = p.t;
    this->r = p.r;
    this->b = p.b;
    return *this;
}

inline MtRectF::MtRectF(const MtRectF& rt) {
    this->l = rt.l;
    this->t = rt.t;
    this->r = rt.r;
    this->b = rt.b;
}

inline const MtRectF& MtRectF::operator=(const MtRectF& p) {
    this->l = p.l;
    this->t = p.t;
    this->r = p.r;
    this->b = p.b;
    return *this;
}

inline MtRange::MtRange(const MtRange& range) {
    this->s = range.s;
    this->r = range.r;
}

inline MtRangeF::MtRangeF(const MtRangeF& range) {
    this->s = range.s;
    this->r = range.r;
}

inline MtRangeU16::MtRangeU16(const MtRangeU16& range) {
    this->s = range.s;
    this->r = range.r;
}

class MtTriangle2D
{
public:
    MtTriangle2D();
    MtTriangle2D(const MtVector2&, const MtVector2&, const MtVector2&);
    MtTriangle2D(f32 p0X, f32 p0Y, f32 p1X, f32 p1Y, f32 p2X, f32 p2Y);
    void initialize(const MtVector2&, const MtVector2&, const MtVector2&);
    void initialize(f32 p0_X, f32 p0_Y, f32 p1_X, f32 p1_Y, f32 p2_X, f32 p2_Y);
public:
    MtVector2 p0;  // offset: 0x0
    MtVector2 p1;  // offset: 0x8
    MtVector2 p2;  // offset: 0x10
};

inline MtPoint::MtPoint() {
}

inline MtPoint::MtPoint(s32 sx, s32 sy) {
    this->x = sx;
    this->y = sy;
}

inline MtPointF::MtPointF() {
}

inline MtRange::MtRange() {
}

inline MtRangeF::MtRangeF() {
}

inline MtRangeU16::MtRangeU16() {
}

inline MtSize::MtSize() {
}

inline MtSize::MtSize(s32 sw, s32 sh) {
    this->w = sw;
    this->h = sh;
}

inline MtSize::MtSize(const MtSize& p) {
    this->wh = p.wh;
}

inline MtSizeF::MtSizeF() {
}

inline MtSizeF::MtSizeF(f32 sw, f32 sh) {
    this->w = sw;
    this->h = sh;
}

inline MtRect::MtRect(s32 sl, s32 st, s32 sr, s32 sb) {
    this->l = sl;
    this->t = st;
    this->r = sr;
    this->b = sb;
}

inline MtTriangle2D::MtTriangle2D() {
}

inline MtPoint::MtPoint(const MtPoint& p) {
    this->xy = p.xy;
}

inline void MtPoint::operator-=(const MtPoint& p) {
    x -= p.x;
    y -= p.y;
}

inline bool MtPoint::operator==(const MtPoint& p) const {
    // unproven
    return xy == p.xy;
}

inline MtPointF::MtPointF(f32 sx, f32 sy) {
    // unproven
    x = sx;
    y = sy;
}

inline MtPointF::MtPointF(const MtFloat2& v) {
    x = v.x;
    y = v.y;
}

inline s32 MtRange::calcRange(u32 random) const {
    // unproven
    return r != 0 ? s + random % (r + 1) : s;
}

inline MtRangeF::MtRangeF(f32 value0, f32 value1) {
    s = value0;
    r = value1;
}

inline f32 MtRangeF::calcRange(f32 rate) const {
    return s + r * rate;
}

inline f32 MtRangeF::getAmp() const {
    // unproven
    return r * 0.5f;
}

inline f32 MtRangeF::getBase() const {
    return s + r * 0.5f;
}

inline MtRangeU16::MtRangeU16(u32 value0, u32 value1) {
    setMinMax(value0, value1);
}

inline u32 MtRangeU16::calcRange(u32 random) const {
    return r != 0 ? s + random % (r + 1) : s;
}

inline void MtRangeU16::setMinMax(u32 value0, u32 value1) {
    // unproven
    if (value0 < value1) {
        s = value0;
        r = value1 - value0;
    } else {
        s = value1;
        r = value0 - value1;
    }
}

inline MtRect::MtRect() {
    this->l = 0;
    this->t = 0;
    this->r = 0;
    this->b = 0;
}

inline MtRect::MtRect(s32 w, s32 h) {
    // unproven
    this->l = 0;
    this->t = 0;
    this->r = w;
    this->b = h;
}

inline MtRect::MtRect(const MtSize& sz) {
    l = 0;
    t = 0;
    r = sz.w;
    b = sz.h;
}

inline MtRect::MtRect(const MtPoint& pt, const MtSize& sz) {
    l = pt.x;
    t = pt.y;
    r = pt.x + sz.w;
    b = pt.y + sz.h;
}

inline s32 MtRect::getMax(s32 a, s32 b) const {
    // unproven
    return a >= b ? a : b;
}

inline s32 MtRect::getMin(s32 a, s32 b) const {
    // unproven
    return a <= b ? a : b;
}

inline s32 MtRect::h() const {
    // unproven
    return b - t;
}

inline void MtRect::inflate(s32 x, s32 y) {
    l -= x;
    r += x;
    t -= y;
    b += y;
}

inline bool MtRect::intersect(const MtRect& rt) const {
    if (rt.l > r || l > rt.r || rt.t > b || t > rt.b) {
        return false;
    }
    return true;
}

inline bool MtRect::intersect(const MtPoint& p) const {
    return p.x >= l && p.x <= r && p.y >= t && p.y <= b;
}

inline bool MtRect::isEmpty() const {
    // unproven
    return w() == 0 || h() == 0;
}

inline MtPoint MtRect::lt() const {
    // unproven
    return MtPoint(l, t);
}

inline bool MtRect::operator!=(const MtRect& s) const {
    // unproven
    return r != s.r || t != s.t || l != s.l || b != s.b;
}

inline void MtRect::operator&=(const MtRect& s) {
    // unproven
    l = getMax(l, s.l);
    t = getMax(t, s.t);
    r = getMin(r, s.r);
    b = getMin(b, s.b);
    if (l > r) {
        l = r = 0;
    }
    if (t > b) {
        t = b = 0;
    }
}

inline MtRect MtRect::operator*(const f32 scale) const {
    return MtRect(static_cast<s32>(l * scale), static_cast<s32>(t * scale), static_cast<s32>(r * scale), static_cast<s32>(b * scale));
}

inline MtRect MtRect::operator+(const MtPoint& s) const {
    // unproven
    return MtRect(l + s.x, t + s.y, r + s.x, b + s.y);
}

inline void MtRect::operator+=(const MtPoint& s) {
    // unproven
    l += s.x;
    t += s.y;
    r += s.x;
    b += s.y;
}

inline bool MtRect::operator==(const MtRect& s) const {
    // unproven
    return r == s.r && t == s.t && l == s.l && b == s.b;
}

inline MtSize MtRect::size() const {
    // unproven
    return MtSize(w(), h());
}

inline s32 MtRect::w() const {
    // unproven
    return r - l;
}

inline MtRectF::MtRectF() {
    this->l = 0.0f;
    this->t = 0.0f;
    this->r = 0.0f;
    this->b = 0.0f;
}

inline MtRectF::MtRectF(f32 sl, f32 st, f32 sr, f32 sb) {
    l = sl;
    t = st;
    r = sr;
    b = sb;
}

inline MtRectF::MtRectF(const MtSizeF& sz) {
    l = 0.0f;
    t = 0.0f;
    r = sz.w;
    b = sz.h;
}

inline MtRectF::MtRectF(const MtPointF& pt, const MtSizeF& sz) {
    l = pt.x;
    t = pt.y;
    r = pt.x + sz.w;
    b = pt.y + sz.h;
}

inline MtRectF::MtRectF(const MtRect& rt) {
    this->l = rt.l;
    this->t = rt.t;
    this->r = rt.r;
    this->b = rt.b;
}

inline f32 MtRectF::h() const {
    // unproven
    return b - t;
}

inline void MtRectF::inflate(f32 x, f32 y) {
    l -= x;
    r += x;
    t -= y;
    b += y;
}

inline bool MtRectF::intersect(const MtRectF& rt) const {
    if (rt.l > r) {
        return false;
    }
    return !(l > rt.r) & !(rt.t > b) & !(t > rt.b);
}

inline bool MtRectF::intersect(const MtPointF& p) const {
    if (p.x < l || p.x > r || p.y < t || p.y > b) {
        return false;
    }
    return true;
}

inline void MtRectF::move(f32 x, f32 y) {
    f32 width = r - l;
    f32 height = b - t;
    l = x;
    t = y;
    r = x + width;
    b = y + height;
}

inline void MtRectF::move(const MtPointF& p) {
    move(p.x, p.y);
}

inline void MtRectF::normalize() {
    if (l > r) {
        swap(l, r);
    }
    if (t > b) {
        swap(t, b);
    }
}

inline void MtRectF::offset(const MtPointF& p) {
    this->l += p.x;
    this->t += p.y;
    this->r += p.x;
    this->b += p.y;
}

inline void MtRectF::operator*=(const f32 scale) {
    l *= scale;
    t *= scale;
    r *= scale;
    b *= scale;
}

inline void MtRectF::operator+=(const MtPointF& s) {
    offset(s);
}

inline const MtRectF& MtRectF::operator=(const MtRect& p) {
    this->l = p.l;
    this->t = p.t;
    this->r = p.r;
    this->b = p.b;
    return *this;
}

inline void MtRectF::swap(f32& a, f32& b) {
    // unproven
    const f32 tmp = a;
    a = b;
    b = tmp;
}

inline f32 MtRectF::w() const {
    // unproven
    return r - l;
}

inline MtSize::MtSize(const MtSizeF& p) {
    w = static_cast<s32>(p.w);
    h = static_cast<s32>(p.h);
}

inline const MtSize MtSize::operator*(const f32 scale) const {
    // unproven
    MtSize result;
    result.w = static_cast<s32>(w * scale);
    result.h = static_cast<s32>(h * scale);
    return result;
}

inline const MtSize MtSize::operator+(const MtSize& p) const {
    return MtSize(w + p.w, h + p.h);
}

inline const MtSize MtSize::operator-(const MtSize& p) const {
    return MtSize(w - p.w, h - p.h);
}

inline const MtSize& MtSize::operator=(const MtSizeF& p) {
    w = p.w;
    h = p.h;
    return *this;
}

inline MtSizeF::MtSizeF(const MtSizeF& p) {
    w = p.w;
    h = p.h;
}

inline MtSizeF::MtSizeF(const MtFloat2& v) {
    w = v.x;
    h = v.y;
}

inline MtSizeF::MtSizeF(const MtSize& p) {
    w = static_cast<f32>(p.w);
    h = static_cast<f32>(p.h);
}

inline void MtSizeF::operator*=(const f32 scale) {
    w *= scale;
    h *= scale;
}

inline const MtSizeF& MtSizeF::operator=(const MtSize& p) {
    w = static_cast<f32>(p.w);
    h = static_cast<f32>(p.h);
    return *this;
}

#pragma once

#include <cstdint>
#include <cstddef>

typedef enum
{
    SCE_PAD_DEVICE_CLASS_INVALID = -1,
    SCE_PAD_DEVICE_CLASS_STANDARD = 0,
    SCE_PAD_DEVICE_CLASS_GUITAR = 1,
    SCE_PAD_DEVICE_CLASS_DRUM = 2,
    SCE_PAD_DEVICE_CLASS_DJ_TURNTABLE = 3,
    SCE_PAD_DEVICE_CLASS_DANCEMAT = 4,
    SCE_PAD_DEVICE_CLASS_NAVIGATION = 5,
    SCE_PAD_DEVICE_CLASS_STEERING_WHEEL = 6,
    SCE_PAD_DEVICE_CLASS_STICK = 7,
} ScePadDeviceClass;

// Declarations
struct ScePadAnalogButtons;
struct ScePadAnalogStick;
struct ScePadColor;
struct ScePadControllerInformation;
struct ScePadExtensionUnitData;
struct ScePadStickInformation;
struct ScePadTouch;
struct ScePadTouchData;
struct ScePadTouchPadInformation;
struct ScePadVibrationParam;

// Type aliases from DWARF
using __uint16_t = unsigned short;
using __uint32_t = unsigned int;
using __uint8_t = unsigned char;
using uint16_t = __uint16_t;
using uint32_t = __uint32_t;
using uint8_t = __uint8_t;

struct ScePadAnalogButtons
{
public:
    uint8_t l2;  // offset: 0x0
    uint8_t r2;  // offset: 0x1
    uint8_t padding[2];  // offset: 0x2
};

struct ScePadAnalogStick
{
public:
    uint8_t x;  // offset: 0x0
    uint8_t y;  // offset: 0x1
};

struct ScePadColor
{
public:
    uint8_t r;  // offset: 0x0
    uint8_t g;  // offset: 0x1
    uint8_t b;  // offset: 0x2
    uint8_t reserve[1];  // offset: 0x3
};

struct ScePadExtensionUnitData
{
public:
    uint32_t extensionUnitId;  // offset: 0x0
    uint8_t reserve[1];  // offset: 0x4
    uint8_t dataLength;  // offset: 0x5
    uint8_t data[10];  // offset: 0x6
};

struct ScePadStickInformation
{
public:
    uint8_t deadZoneLeft;  // offset: 0x0
    uint8_t deadZoneRight;  // offset: 0x1
};

struct ScePadTouch
{
public:
    uint16_t x;  // offset: 0x0
    uint16_t y;  // offset: 0x2
    uint8_t id;  // offset: 0x4
    uint8_t reserve[3];  // offset: 0x5
};

struct ScePadTouchData
{
public:
    uint8_t touchNum;  // offset: 0x0
    uint8_t reserve[7];  // offset: 0x1
    ScePadTouch touch[2];  // offset: 0x8
};

struct ScePadTouchPadInformation
{
public:
    float pixelDensity;  // offset: 0x0
    struct
    {
    public:
        uint16_t x;  // offset: 0x0
        uint16_t y;  // offset: 0x2
    } resolution;  // offset: 0x4
};

struct ScePadVibrationParam
{
public:
    uint8_t largeMotor;  // offset: 0x0
    uint8_t smallMotor;  // offset: 0x1
};

struct ScePadControllerInformation
{
public:
    ScePadTouchPadInformation touchPadInfo;  // offset: 0x0
    ScePadStickInformation stickInfo;  // offset: 0x8
    uint8_t connectionType;  // offset: 0xa
    uint8_t connectedCount;  // offset: 0xb
    bool connected;  // offset: 0xc
    ScePadDeviceClass deviceClass;  // offset: 0x10
    uint8_t reserve[8];  // offset: 0x14
};

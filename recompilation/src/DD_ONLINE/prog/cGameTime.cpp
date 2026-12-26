// Reconstructed from the game's DWARF debug information.
#include <new>
#include "cGameTime.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

cGameMoonAge::cGameMoonAge() {
    mGameMoonAge = 1;
    mReqMoonAge = 0;
    mReqOn = false;
}

void cGameMoonAge::updateGameMoonAge() {
    if (mReqOn) {
        mGameMoonAge = mReqMoonAge;
        mReqOn = false;
    }
    mGameMoonAge = mGameMoonAge % 30;
}

void cGameMoonAge::reqMoonAge(s32 age) {
    mReqMoonAge = age;
    mReqOn = true;
}

s32 cGameMoonAge::getMoonAge() const {
    return mGameMoonAge;
}

cGameTime::cGameTime() {
    mMSec = 0x112A880;
    mReqMSec = 0;
    mReqOn = false;
    mPause = false;
}

void cGameTime::updateGameTime() {
    if (!mReqOn) {
        return;
    }
    mMSec = mReqMSec;
    mReqOn = false;
}

void cGameTime::reqGameTime(u32 msec) {
    mReqMSec = msec;
    mReqOn = true;
}

void cGameTime::setGameTimePause(bool b) {
    mPause = b;
}

u32 cGameTime::getGameTimeMSec() const {
    return mMSec;
}

cGameWeather::cGameWeather() {
    mWeatherID = 1;
    mReqWeatherID = 0;
    mReqOn = false;
}

void cGameWeather::updateGameWeather() {
    if (!mReqOn) {
        return;
    }
    mWeatherID = mReqWeatherID;
    mReqOn = false;
}

void cGameWeather::reqWeatherID(u32 id) {
    mReqWeatherID = id;
    mReqOn = true;
}

u32 cGameWeather::getWeatherID() const {
    return mWeatherID;
}


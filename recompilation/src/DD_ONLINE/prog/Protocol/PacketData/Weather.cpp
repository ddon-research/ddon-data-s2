// Reconstructed from the game's DWARF debug information.
#include <new>
#include "Weather.h"
#include "../../../../MT/MtAllocator.h"
#include "../../../../MT/MtDTI.h"
#include "../../../../MT/MtObject.h"
#include "../../cPacket.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

MtObject* CDataGameTimeBaseInfo::MyDTI::newInstance() const {
    return new (16u) CDataGameTimeBaseInfo;
}

void CDataGameTimeBaseInfo::operator delete(void* p_addr) {
    CDataGameTimeBaseInfo::getAllocator()->memFree(p_addr);
}

MtObject* CDataWeatherLoop::MyDTI::newInstance() const {
    return new (16u) CDataWeatherLoop;
}

void* CDataWeatherLoop::operator new(size_t sz, u32 align) {
    return CDataWeatherLoop::getAllocator()->memAlloc(sz, align, CDataWeatherLoop::DTI.getID());
}

void CDataWeatherLoop::operator delete(void* p_addr) {
    CDataWeatherLoop::getAllocator()->memFree(p_addr);
}

MtObject* CDataWeatherSchedule::MyDTI::newInstance() const {
    return new (16u) CDataWeatherSchedule;
}

void* CDataWeatherSchedule::operator new(size_t sz, u32 align) {
    return CDataWeatherSchedule::getAllocator()->memAlloc(sz, align, CDataWeatherSchedule::DTI.getID());
}

void CDataWeatherSchedule::operator delete(void* p_addr) {
    CDataWeatherSchedule::getAllocator()->memFree(p_addr);
}

MtObject* CDataMoonSchedule::MyDTI::newInstance() const {
    return new (16u) CDataMoonSchedule;
}

void* CDataMoonSchedule::operator new(size_t sz, u32 align) {
    return CDataMoonSchedule::getAllocator()->memAlloc(sz, align, CDataMoonSchedule::DTI.getID());
}

void CDataMoonSchedule::operator delete(void* p_addr) {
    CDataMoonSchedule::getAllocator()->memFree(p_addr);
}

MtObject* CDataSetConditionTime::MyDTI::newInstance() const {
    return new (16u) CDataSetConditionTime;
}

MtObject* CDataSetConditionWeather::MyDTI::newInstance() const {
    return new (16u) CDataSetConditionWeather;
}

MtObject* CDataSetConditionMoon::MyDTI::newInstance() const {
    return new (16u) CDataSetConditionMoon;
}

const MtDTI& CDataSetConditionMoon::getDTI() const {
    return CDataSetConditionMoon::DTI;
}

const MtDTI& CDataSetConditionWeather::getDTI() const {
    return CDataSetConditionWeather::DTI;
}

const MtDTI& CDataSetConditionTime::getDTI() const {
    return CDataSetConditionTime::DTI;
}

const MtDTI& CDataMoonSchedule::getDTI() const {
    return CDataMoonSchedule::DTI;
}

const MtDTI& CDataWeatherSchedule::getDTI() const {
    return CDataWeatherSchedule::DTI;
}

const MtDTI& CDataWeatherLoop::getDTI() const {
    return CDataWeatherLoop::DTI;
}

const MtDTI& CDataGameTimeBaseInfo::getDTI() const {
    return CDataGameTimeBaseInfo::DTI;
}

inline CDataGameTimeBaseInfo::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataGameTimeBaseInfo::MyDTI CDataGameTimeBaseInfo::DTI("CDataGameTimeBaseInfo", &::CPacketDataBase::DTI, 56ul, 0u, 0u);

inline CDataWeatherLoop::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataWeatherLoop::MyDTI CDataWeatherLoop::DTI("CDataWeatherLoop", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataWeatherSchedule::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataWeatherSchedule::MyDTI CDataWeatherSchedule::DTI("CDataWeatherSchedule", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataMoonSchedule::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataMoonSchedule::MyDTI CDataMoonSchedule::DTI("CDataMoonSchedule", &::CPacketDataBase::DTI, 32ul, 0u, 0u);

inline CDataSetConditionTime::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataSetConditionTime::MyDTI CDataSetConditionTime::DTI("CDataSetConditionTime", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataSetConditionWeather::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataSetConditionWeather::MyDTI CDataSetConditionWeather::DTI("CDataSetConditionWeather", &::CPacketDataBase::DTI, 16ul, 0u, 0u);

inline CDataSetConditionMoon::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

CDataSetConditionMoon::MyDTI CDataSetConditionMoon::DTI("CDataSetConditionMoon", &::CPacketDataBase::DTI, 16ul, 0u, 0u);


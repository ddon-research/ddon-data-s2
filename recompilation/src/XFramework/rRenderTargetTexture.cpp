// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "rRenderTargetTexture.h"
#include "../MT/MtDTI.h"
#include "../MT/MtFilePath.h"
#include "../MT/MtFunctionReplacement.h"
#include "../MT/MtObject.h"
#include "../MT/MtPrimitive2D.h"
#include "../MT/MtStream.h"
#include "nDrawTexture.h"
#include "rTexture.h"
#include "sRender.h"
#include "../MT/MtStream.h"
#include <cstring>

#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline rRenderTargetTexture::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rRenderTargetTexture::MyDTI rRenderTargetTexture::DTI("rRenderTargetTexture", &::rTexture::DTI, 264ul, 0u, 0u);

MtObject* rRenderTargetTexture::MyDTI::newInstance() const {
    return new (16u) rRenderTargetTexture;
}

rRenderTargetTexture::~rRenderTargetTexture() {
    this->rTexture::clear();
}

void rRenderTargetTexture::createProperty(MtPropertyList& s) {
    this->rTexture::createProperty(s);
}

void rRenderTargetTexture::clear() {
    this->rTexture::clear();
}

bool rRenderTargetTexture::createRenderTarget(u32 type, u32 width, u32 height, u32 level_count, nDraw::FORMAT_TYPE format, bool auto_resize) {
    nDraw::Texture* ptex = nullptr;
    if (type == 1) {
        ptex = new (16u) nDraw::Texture(width, height, level_count, 1u, format, nDraw::USAGE_RENDERTARGET, static_cast<u32>(auto_resize) * 2u, nullptr, 0u, nullptr, nDraw::TEXMEMORY_VRAM);
    } else if (type == 2) {
        u32 misc = static_cast<u32>(auto_resize) * 2u;
        MT_CHAR cmd[1024];
        MtFilePath path(mPath);
        strcpy(cmd, path.getFileTitle());
        MtReplaceFunc::detail::_strupr(cmd);
        MT_STR token = strtok(cmd, "_-0123456789");
        while (token != nullptr) {
            if (strcmp(token, "NM") == 0 || strcmp(token, "PM") == 0 || strcmp(token, "DM") == 0) {
                misc |= 0xb0f000u;
                format = nDraw::FORMAT_B8G8R8A8_UNORM;
                break;
            }
            token = strtok(nullptr, "_-0123456789");
        }
        ptex = new (16u) nDraw::Texture(width, height, level_count, 1u, format, nDraw::USAGE_RENDERTARGET, misc, nullptr, 0u, nullptr, nDraw::TEXMEMORY_VRAM);
    } else if (type == 6) {
        ptex = new (16u) nDraw::Texture(width, width, level_count, 6u, format, nDraw::USAGE_RENDERTARGET, 0x408008u, nullptr, 0u, nullptr, nDraw::TEXMEMORY_VRAM);
    }
    setHandle(ptex);
    return ptex != nullptr;
}

bool rRenderTargetTexture::load(MtStream& in) {
    rTexture::HEADER hdr;
    in.read(&hdr, 16);
    if (hdr.magic != 0x585452u) {
        return false;
    }
    if (hdr.version != 0x9eu || !hdr.render_target) {
        return false;
    }
    if (hdr.auto_resize) {
        f32 wratio = (f32)(s32)hdr.width * 0.000244140625f;
        f32 hratio = (f32)(s32)hdr.height * 0.000244140625f;
        hdr.width = (u32)(s32)(wratio * (f32)sRender::getInstance()->mScreenSize.w);
        hdr.height = (u32)(s32)(hratio * (f32)sRender::getInstance()->mScreenSize.h);
        mOrgInvWidth = 1.0f / (f32)(s32)hdr.width;
        mOrgInvHeight = 1.0f / (f32)(s32)hdr.height;
        mOrgWidth = hdr.width;
        mOrgHeight = hdr.height;
        mOrgDepth = 0;
    } else {
        mOrgInvWidth = 1.0f / (f32)(s32)hdr.width;
        mOrgInvHeight = 1.0f / (f32)(s32)hdr.height;
        mOrgWidth = hdr.width;
        mOrgHeight = hdr.height;
        mOrgDepth = 0;
        u32 level_count = nDraw::Texture::calcMipLevelCount(mOrgWidth < hdr.height ? hdr.height : mOrgWidth);
        s32 bias = 0;
        s32 lv = 0;
        u32 dbias = 0;
        MtSize sz = sRender::getInstance()->mScreenSize;
        while (hdr.width > (u32)sz.w || hdr.height > (u32)sz.h) {
            hdr.width = hdr.width >> 1;
            hdr.height = hdr.height >> 1;
            hdr.level_count = hdr.level_count - 1;
        }
    }
    return createRenderTarget(hdr.type, hdr.width, hdr.height, hdr.level_count, (nDraw::FORMAT_TYPE)hdr.format, hdr.auto_resize);
}

bool rRenderTargetTexture::save(MtStream& out) {
    nDraw::Texture* phandle = mpTexture;
    if (phandle == nullptr) {
        return false;
    }
    rTexture::HEADER hdr = {};
    hdr.magic = 0x585452u;
    hdr.version = 0x9eu;
    hdr.type = phandle->getType();
    hdr.auto_resize = (phandle->getMiscFlags() >> 1) & 1u;
    hdr.render_target = phandle->getUsageType() == nDraw::USAGE_RENDERTARGET;
    if (hdr.auto_resize) {
        hdr.width = static_cast<s32>(static_cast<f32>(mOrgWidth) / static_cast<f32>(sRender::getInstance()->getScreenSize().w) * 4096.0f);
        hdr.height = static_cast<s32>(static_cast<f32>(mOrgHeight) / static_cast<f32>(sRender::getInstance()->getScreenSize().h) * 4096.0f);
    } else {
        hdr.width = mOrgWidth;
        hdr.height = mOrgHeight;
    }
    hdr.depth = mOrgDepth;
    hdr.level_count = phandle->getLevelCount();
    hdr.array_count = phandle->getArrayCount();
    hdr.format = phandle->getFormat();
    out.write(&hdr, sizeof(hdr));
    return true;
}

const MtDTI& rRenderTargetTexture::getDTI() const {
    return rRenderTargetTexture::DTI;
}

MT_CTSTR rRenderTargetTexture::getExt() const {
    return "rtex";
}


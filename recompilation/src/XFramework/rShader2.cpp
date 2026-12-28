// Reconstructed from the game's DWARF debug information.
#include <new>
#include "rShader2.h"
#include "../MT/MtAllocator.h"
#include "../MT/MtDTI.h"
#include "../MT/MtMemoryAllocator.h"
#include "../MT/MtObject.h"
#include "../MT/MtStream.h"
#include "cResource.h"
#include "nDrawShader.h"
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

inline rShader2::MyDTI::MyDTI(MT_CTSTR class_name, MtDTI* ps, size_t size, u32 id, u32 attr) : MtDTI(class_name, ps, size, id, attr, 0u) {}

rShader2::MyDTI rShader2::DTI("rShader2", &::cResource::DTI, 136ul, 0u, 0u);

MtObject* rShader2::MyDTI::newInstance() const {
    return new (16u) rShader2;
}

void rShader2::usage() {
}

rShader2::~rShader2() {
    mpObjects = nullptr;
    this->rShader2::clear();
}

MtUI* rShader2::createUI(MtProperty& prop) {
    return this->cResource::createUI(prop);
}

void rShader2::clear() {
    if (mpHeader == nullptr) {
        for (u32 i = 0; i < mObjectNum; i++) {
            nDraw::OBJECT* pobj = mpObjects[i];
            if (pobj == nullptr) {
                continue;
            }
            switch (pobj->type) {
            case nDraw::OT_CBUFFER: {
                nDraw::CBUFFER* pcbuf = static_cast<nDraw::CBUFFER*>(pobj);
                for (u32 j = 0; j < pcbuf->variable_num; j++) {
                    freeVariable(&pcbuf->variables[j]);
                }
                memFree(pcbuf->variables);
                memFree(pcbuf->pinitvalues);
                break;
            }
            case nDraw::OT_STRUCT: {
                nDraw::STRUCT* psbuf = static_cast<nDraw::STRUCT*>(pobj);
                for (u32 j = 0; j < psbuf->member_num; j++) {
                    freeVariable(&psbuf->members[j]);
                }
                memFree(psbuf->members);
                break;
            }
            case nDraw::OT_FUNCTION: {
                nDraw::FUNCTION* pfunc = static_cast<nDraw::FUNCTION*>(pobj);
                for (u32 j = 0; j < pfunc->local_num; j++) {
                    freeVariable(&pfunc->locals[j]);
                }
                freeStatement(pfunc->pstatement);
                freeVariable(&pfunc->ret);
                memFree(pfunc->locals);
                memFree(pfunc->immediates);
                memFree(pfunc->objects);
                memFree(pfunc->depends);
                break;
            }
            case nDraw::OT_TECHNIQUE: {
                nDraw::TECHNIQUE* ptech = static_cast<nDraw::TECHNIQUE*>(pobj);
                for (u32 j = 0; j < ptech->pass_num; j++) {
                    nDraw::PASS* ppass = &ptech->passes[j];
                    for (u32 i = 0; i < ppass->annotation_num; i++) {
                        freeVariable(&ppass->annotations[i]);
                    }
                    memFree(ppass->annotations);
                }
                break;
            }
            }
            for (u32 j = 0; j < pobj->annotation_num; j++) {
                freeVariable(&pobj->annotations[j]);
            }
            memFree(pobj->annotations);
            memFree(pobj);
        }
        memFree(mpObjects);
    } else {
        memFree(mpHeader);
    }
    mpHeader = nullptr;
    mpObjects = nullptr;
    mObjectNum = 0;
}

void rShader2::freeVariable(nDraw::VARIABLE* pval) {
    if (pval->annotation_num > 0u) {
        for (unsigned int i0_3 = 0;;) {
            freeVariable(&pval->annotations[i0_3]);
            if ((i0_3 + 1u) < pval->annotation_num) {
                i0_3 += 1u;
            } else {
                break;
            }
        }
    }
    nDraw::VARIABLE* t0 = pval->annotations;
    MtMemoryAllocator::getAllocator(rShader2::DTI)->memFree(static_cast<void*>(t0));
    void* t1 = pval->pinitvalues;
    MtMemoryAllocator::getAllocator(rShader2::DTI)->memFree(t1);
}

void rShader2::freeStatement(void* pstt) {
    if (pstt == nullptr) {
        return;
    }
    switch (static_cast<nDraw::ST_BASE*>(pstt)->type) {
    case 1: {
        nDraw::ST_BLOCK* pb = static_cast<nDraw::ST_BLOCK*>(pstt);
        for (u32 i = 0; i < pb->statement_num; i++) {
            freeStatement(pb->statements[i]);
        }
        break;
    }
    case 5:
    case 7: {
        nDraw::ST_WHILE* ps = static_cast<nDraw::ST_WHILE*>(pstt);
        freeStatement(ps->pstatement);
        freeStatement(ps->pcondition);
        break;
    }
    case 6: {
        nDraw::ST_FOR* ps = static_cast<nDraw::ST_FOR*>(pstt);
        freeStatement(ps->pcondition);
        freeStatement(ps->pstatement);
        for (u32 i = 0; i < ps->initializer_num + ps->iterator_num; i++) {
            freeStatement(ps->psubstatement[i]);
        }
        break;
    }
    case 8: {
        nDraw::ST_SWITCH* ps = static_cast<nDraw::ST_SWITCH*>(pstt);
        freeStatement(ps->pselector);
        freeStatement(ps->pstatement);
        break;
    }
    case 4: {
        nDraw::ST_IF* ps = static_cast<nDraw::ST_IF*>(pstt);
        freeStatement(ps->pcondition);
        freeStatement(ps->pthen);
        freeStatement(ps->pelse);
        break;
    }
    case 2:
    case 11: {
        nDraw::ST_DECLARATION* ps = static_cast<nDraw::ST_DECLARATION*>(pstt);
        freeStatement(ps->pinitializer);
        break;
    }
    }
    MtMemoryAllocator::getAllocator(DTI)->memFree(pstt);
}

void rShader2::mapInitValues(u32* pinitvalues, nDraw::VARIABLE* pval) {
    nDraw::OBJECT** pobjects = mpObjects;
    u32 vsize = pval->size / pval->element_num;
    for (u32 i = 0; i < pval->element_num; i++) {
        u32* psrc = pinitvalues + pval->offset + i * vsize;
        switch (pval->ctype) {
        case nDraw::CT_STRUCT: {
            nDraw::STRUCT* ps = static_cast<nDraw::STRUCT*>(pobjects[pval->hstruct]);
            for (u32 j = 0; j < ps->member_num; j++) {
                mapInitValues(pinitvalues + pval->offset + i * vsize, &ps->members[j]);
            }
            break;
        }
        case nDraw::CT_SCALAR:
        case nDraw::CT_VECTOR:
        case nDraw::CT_MATRIX:
            if (pval->dtype == nDraw::DT_STRING) {
                for (u32 j = 0; j < vsize / 2; j++) {
                    reinterpret_cast<MT_CTSTR*>(psrc)[j] = reinterpret_cast<MT_CTSTR*>(psrc)[j] ? reinterpret_cast<MT_CTSTR>(reinterpret_cast<size_t>(mpHeader->string_pool) + reinterpret_cast<size_t>(reinterpret_cast<MT_CTSTR*>(psrc)[j])) : nullptr;
                }
            }
            break;
        }
    }
}

void rShader2::mapStatement(void* pstt) {
    if (pstt == nullptr) {
        return;
    }
    switch (static_cast<nDraw::ST_BASE*>(pstt)->type) {
    case 1: {
        nDraw::ST_BLOCK* pb = static_cast<nDraw::ST_BLOCK*>(pstt);
        for (u32 i = 0; i < pb->statement_num; i++) {
            pb->statements[i] = pb->statements[i] != nullptr ? reinterpret_cast<nDraw::ST_BASE*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(pb->statements[i])) : nullptr;
            mapStatement(pb->statements[i]);
        }
        break;
    }
    case 5:
    case 7:
    case 8: {
        nDraw::ST_DO* ps = static_cast<nDraw::ST_DO*>(pstt);
        ps->pstatement = ps->pstatement != nullptr ? reinterpret_cast<nDraw::ST_BASE*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(ps->pstatement)) : nullptr;
        ps->pcondition = ps->pcondition != nullptr ? reinterpret_cast<nDraw::ST_EXPRESSION*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(ps->pcondition)) : nullptr;
        mapStatement(ps->pstatement);
        mapStatement(ps->pcondition);
        break;
    }
    case 6: {
        nDraw::ST_FOR* ps = static_cast<nDraw::ST_FOR*>(pstt);
        ps->pstatement = ps->pstatement != nullptr ? reinterpret_cast<nDraw::ST_BASE*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(ps->pstatement)) : nullptr;
        ps->pcondition = ps->pcondition != nullptr ? reinterpret_cast<nDraw::ST_EXPRESSION*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(ps->pcondition)) : nullptr;
        mapStatement(ps->pstatement);
        mapStatement(ps->pcondition);
        for (u32 i = 0; i < ps->initializer_num + ps->iterator_num; i++) {
            ps->psubstatement[i] = ps->psubstatement[i] != nullptr ? reinterpret_cast<nDraw::ST_BASE*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(ps->psubstatement[i])) : nullptr;
            mapStatement(ps->psubstatement[i]);
        }
        break;
    }
    case 4: {
        nDraw::ST_IF* ps = static_cast<nDraw::ST_IF*>(pstt);
        ps->pthen = ps->pthen != nullptr ? reinterpret_cast<nDraw::ST_BASE*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(ps->pthen)) : nullptr;
        ps->pelse = ps->pelse != nullptr ? reinterpret_cast<nDraw::ST_BASE*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(ps->pelse)) : nullptr;
        ps->pcondition = ps->pcondition != nullptr ? reinterpret_cast<nDraw::ST_EXPRESSION*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(ps->pcondition)) : nullptr;
        mapStatement(ps->pthen);
        mapStatement(ps->pelse);
        mapStatement(ps->pcondition);
        break;
    }
    case 2:
    case 11: {
        nDraw::ST_RETURN* ps = static_cast<nDraw::ST_RETURN*>(pstt);
        ps->pstatement = ps->pstatement != nullptr ? reinterpret_cast<nDraw::ST_EXPRESSION*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(ps->pstatement)) : nullptr;
        mapStatement(ps->pstatement);
        break;
    }
    }
}

void rShader2::mapVariables(nDraw::VARIABLE* vals, u32 num) {
    if (vals == nullptr) {
        return;
    }
    
    nDraw::VARIABLE* pval = vals;
    for (u32 i = 0; i < num; ++i, ++pval) {
        pval->annotations = pval->annotations
            ? reinterpret_cast<nDraw::VARIABLE*>(reinterpret_cast<size_t>(mpHeader) + reinterpret_cast<size_t>(pval->annotations))
            : nullptr;
        pval->name = pval->name
            ? reinterpret_cast<MT_CTSTR>(reinterpret_cast<size_t>(mpHeader->string_pool) + reinterpret_cast<size_t>(pval->name))
            : nullptr;
        pval->sname = pval->sname
            ? reinterpret_cast<MT_CTSTR>(reinterpret_cast<size_t>(mpHeader->string_pool) + reinterpret_cast<size_t>(pval->sname))
            : nullptr;
    
        pval->pinitvalues = pval->pinitvalues
            ? reinterpret_cast<void*>(reinterpret_cast<size_t>(mpHeader) + reinterpret_cast<size_t>(pval->pinitvalues))
            : nullptr;
        if (pval->pinitvalues) {
            mapInitValues(static_cast<u32*>(pval->pinitvalues), pval);
        }
        mapVariables(pval->annotations, pval->annotation_num);
    }
}

bool rShader2::load(MtStream& in) {
    const u32 size = in.getLength();
    mpHeader = static_cast<HEADER*>(memAlloc(size));
    if (in.read(mpHeader, size) != size) {
        return false;
    }
    if (mpHeader->magic != 0x58464D) {
        return false;
    }
    if (mpHeader->major_version != getMajorVersion()) {
        return false;
    }
    if (mpHeader->minor_version != MINOR_VERSION) {
        return false;
    }
    mObjectNum = mpHeader->object_num;
    mpObjects = mpHeader->pobjects;
    mpHeader->string_pool = mpHeader->string_pool != nullptr ? reinterpret_cast<MT_CHAR*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(mpHeader->string_pool)) : nullptr;
    for (u32 i = 1; i < mpHeader->object_num; i++) {
        mpHeader->pobjects[i] = mpHeader->pobjects[i] != nullptr ? reinterpret_cast<nDraw::OBJECT*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(mpHeader->pobjects[i])) : nullptr;
        nDraw::OBJECT* pobj = mpHeader->pobjects[i];
        pobj->name = pobj->name != nullptr ? mpHeader->string_pool + reinterpret_cast<uintptr>(pobj->name) : nullptr;
        pobj->sname = pobj->sname != nullptr ? mpHeader->string_pool + reinterpret_cast<uintptr>(pobj->sname) : nullptr;
        pobj->annotations = pobj->annotations != nullptr ? reinterpret_cast<nDraw::VARIABLE*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(pobj->annotations)) : nullptr;
        mapVariables(pobj->annotations, pobj->annotation_num);
        switch (pobj->type) {
        case nDraw::OT_STRUCT: {
            nDraw::STRUCT* psbuf = static_cast<nDraw::STRUCT*>(pobj);
            psbuf->members = psbuf->members != nullptr ? reinterpret_cast<nDraw::VARIABLE*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(psbuf->members)) : nullptr;
            mapVariables(psbuf->members, psbuf->member_num);
            break;
        }
        case nDraw::OT_INPUTLAYOUT: {
            nDraw::INPUTLAYOUT* playout = static_cast<nDraw::INPUTLAYOUT*>(pobj);
            for (u32 j = 0; j < playout->element_num; j++) {
                playout->elements[j].sname = playout->elements[j].sname != nullptr ? mpHeader->string_pool + reinterpret_cast<uintptr>(playout->elements[j].sname) : nullptr;
            }
            break;
        }
        case nDraw::OT_CBUFFER: {
            nDraw::CBUFFER* pcbuf = static_cast<nDraw::CBUFFER*>(pobj);
            pcbuf->variables = pcbuf->variables != nullptr ? reinterpret_cast<nDraw::VARIABLE*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(pcbuf->variables)) : nullptr;
            pcbuf->pinitvalues = pcbuf->pinitvalues != nullptr ? reinterpret_cast<void*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(pcbuf->pinitvalues)) : nullptr;
            mapVariables(pcbuf->variables, pcbuf->variable_num);
            break;
        }
        case nDraw::OT_FUNCTION: {
            nDraw::FUNCTION* pfunc = static_cast<nDraw::FUNCTION*>(pobj);
            pfunc->locals = pfunc->locals != nullptr ? reinterpret_cast<nDraw::VARIABLE*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(pfunc->locals)) : nullptr;
            mapVariables(pfunc->locals, pfunc->local_num);
            pfunc->immediates = pfunc->immediates != nullptr ? reinterpret_cast<u32*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(pfunc->immediates)) : nullptr;
            pfunc->objects = pfunc->objects != nullptr ? reinterpret_cast<u16*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(pfunc->objects)) : nullptr;
            pfunc->depends = pfunc->depends != nullptr ? reinterpret_cast<u16*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(pfunc->depends)) : nullptr;
            pfunc->pstatement = pfunc->pstatement != nullptr ? reinterpret_cast<nDraw::ST_BASE*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(pfunc->pstatement)) : nullptr;
            mapStatement(pfunc->pstatement);
            mapVariables(&pfunc->ret, 1);
            break;
        }
        case nDraw::OT_TECHNIQUE: {
            nDraw::TECHNIQUE* ptech = static_cast<nDraw::TECHNIQUE*>(pobj);
            for (u32 j = 0; j < ptech->pass_num; j++) {
                nDraw::PASS* ppass = &ptech->passes[j];
                ppass->name = ppass->name != nullptr ? mpHeader->string_pool + reinterpret_cast<uintptr>(ppass->name) : nullptr;
                ppass->annotations = ppass->annotations != nullptr ? reinterpret_cast<nDraw::VARIABLE*>(reinterpret_cast<uintptr>(mpHeader) + reinterpret_cast<uintptr>(ppass->annotations)) : nullptr;
                mapVariables(ppass->annotations, ppass->annotation_num);
            }
            break;
        }
        }
    }
    return true;
}

const MtDTI& rShader2::getDTI() const {
    return rShader2::DTI;
}

MT_CTSTR rShader2::getExt() const {
    return "mfx";
}


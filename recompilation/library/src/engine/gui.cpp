#include "engine.h"

// `sGUI::mpInstance`: the GUI manager, an engine singleton the game builds at
// start-up (`sGUI::sGUI` 0x1241c00, which sets the pointer at 0x1241d25,
// before it builds the class tables: a class's destructor may call the manager,
// as cGUIInstMessage's 0x10755c0 does). The host's
// instance is a zeroed block of `sizeof(sGUI)` bytes whose vptr is a table of
// traps: rGUI::setData calls four members of it, none virtual, each the
// reconstruction's own body. Three members hold a value:
// - `mLanguageId` (+0x24), three zeros (LANGUAGE_JAPANESE), as the constructor
//   stores;
// - `mpObjectClassInfo` (+0xc8) and `mpInstanceClassInfo` (+0xd0), the tables
//   the constructor builds (0x1241feb, 0x1242048) with `buildClassInfo`
//   (0x12446a0): one entry per class under cGUIObject and cGUIInstance whose
//   descriptor is not abstract (its attribute's bit 0), depth first, then an
//   entry of id 0. The host walks the registry the same way. Each instance
//   class's entry is then filled by the reconstruction's own `createClassInfo`
//   (0x1244710, recorded): its id, and the setters of a new object's property
//   list, through the class's `newInstance`, `createProperty` and deleting
//   destructor, and `memAlloc` (vtable slot 19, the reconstruction's 0x1ac49c0) for
//   the setters' block. A stub it reaches is a stand-in's stub, reported, never a
//   file's: a `newInstance` stub answers null and leaves the entry without
//   setters, as the ELF does for an allocation that failed. The object
//   classes' entries hold no setter yet, so `getPropSetter` answers null for
//   them. Exit: their bodies in the reconstruction, then the ELF's `createClassInfo`
//   for every entry; until then catalogued.
#if __has_include("sGUI.h") && __has_include("cGUIObject.h") && __has_include("cGUIInstance.h")
#include "cGUIInstance.h"
#include "cGUIObject.h"
#include "sGUI.h"

namespace {

DDON_GRANT(GuiObjectInfoOf, &sGUI::mpObjectClassInfo);
DDON_GRANT(GuiInstanceInfoOf, &sGUI::mpInstanceClassInfo);
DDON_GRANT(DtiChildOf, &MtDTI::mpChild);
DDON_GRANT(DtiNextOf, &MtDTI::mpNext);
DDON_GRANT(GuiCreateClassInfoOf, &sGUI::createClassInfo);

[[noreturn]] void host_gui_other(sGUI*) {
    ddon_trap("sGUI (host): a virtual of the GUI manager, which the host does not answer");
}

// The classes of the ELF's registry that the files name and the reconstruction's
// closure lacks, as the registry's entries alone, each with the name, parent,
// size and attribute of the ELF's initializer. Exit: the classes in the
// closure, whose own descriptors are then already there.
// - cGUIObjFreePolygonDDO (0xd9e50), one object's class: nothing in a load
//   builds it.
// - The font filters (0x1335690): `newInstance` answers null, as it does in
//   the ELF for an allocation that failed, and rGUI::createFontFilter then
//   returns. Without the entry `MtDTI::from` answers null instead, and the
//   loop reads the filter's parameters as class ids (the id of rTexture among
//   them in 9 files). The host therefore builds no filter. Exit: their
//   constructors and `createParamProperty` bodies in the reconstruction.
class HostGuiDti final : public MtDTI {
public:
    enum Builds { kNever, kNull };
    HostGuiDti(MT_CTSTR name, MtDTI* parent, size_t size, Builds builds)
        : MtDTI(name, parent, size, 0u, 0u, 0u), mBuilds(builds) {}
    MtObject* newInstance() const override {
        if (mBuilds == kNever) {
            ddon_trap("a GUI object's class (host): not in the reconstruction");
        }
        return nullptr;
    }

private:
    Builds mBuilds;
};
constexpr unsigned long kGuiHostClasses = 4;
alignas(HostGuiDti) unsigned char host_gui_dti[kGuiHostClasses][sizeof(HostGuiDti)];

// The parent by its id, as the registry holds it: a reconstruction without it gets no entry.
void host_gui_class(unsigned long slot, u32 id, MT_CTSTR name, u32 parent, size_t size,
                    HostGuiDti::Builds builds) {
    MtDTI* base = const_cast<MtDTI*>(MtDTI::from(parent));
    if (base != nullptr && MtDTI::from(id) == nullptr) {
        ::new (static_cast<void*>(host_gui_dti[slot])) HostGuiDti(name, base, size, builds);
    }
}

void* host_gui_vtable[2 + kHostSlots];
alignas(16) unsigned char host_gui[sizeof(sGUI)];

constexpr unsigned long kGuiClasses = 256;
nGUI::CLASS_INFO host_gui_objects[kGuiClasses];
nGUI::CLASS_INFO host_gui_instances[kGuiClasses];

// 0x12446a0: `MtDTI::mAttr` is DWARF's bit field at +0x30, its three high
// bits, which no pointer to member names; bit 0 of it is the ELF's test
// (byte 0x33, 0x20).
void host_gui_classes(const MtDTI& parent, nGUI::CLASS_INFO (&table)[kGuiClasses], u32& count) {
    for (const MtDTI* dti = parent.*member(DtiChildOf{}); dti != nullptr;
         dti = dti->*member(DtiNextOf{})) {
        u32 bits = 0;
        __builtin_memcpy(&bits, reinterpret_cast<const unsigned char*>(dti) + 0x30, sizeof bits);
        if ((bits >> 29 & 1u) == 0) {
            if (count + 1 == kGuiClasses) {
                ddon_trap("sGUI (host): more GUI classes than the host's table holds");
            }
            table[count].dtiId = dti->getID();
            ++count;
        }
        host_gui_classes(*dti, table, count);
    }
}

}  // namespace

extern sGUI* ddon_gui_instance __asm__("_ZN4sGUI10mpInstanceE");
// The reconstruction's `sGUI::memAlloc` (0x1ac49c0, protected and virtual): the host
// table's slot 19 is the function itself, called as the vtable calls it.
extern void* ddon_gui_mem_alloc(sGUI*, u32) __asm__("_ZN4sGUI8memAllocEj");

namespace {

void host_gui_init() {
    for (unsigned long i = 0; i < kHostSlots; ++i) {
        host_gui_vtable[2 + i] = reinterpret_cast<void*>(&host_gui_other);
    }
    constexpr unsigned long mem_alloc_slot = 19;
    host_gui_vtable[2 + mem_alloc_slot] = reinterpret_cast<void*>(&ddon_gui_mem_alloc);
    void* vptr = static_cast<void*>(&host_gui_vtable[2]);
    __builtin_memcpy(host_gui, static_cast<const void*>(&vptr), sizeof vptr);
    constexpr u32 font_filter = 0x134935e4u;  // cGUIFontFilter
    host_gui_class(0, 0x367e3297u, "cGUIObjFreePolygonDDO", cGUIObj2D::DTI.getID(), 0x100u,
                   HostGuiDti::kNever);
    host_gui_class(1, 0x5f704244u, "cGUIFontFilterShadow", font_filter, 0x20u, HostGuiDti::kNull);
    host_gui_class(2, 0x6df3ab1eu, "cGUIFontFilterBorder", font_filter, 0x18u, HostGuiDti::kNull);
    host_gui_class(3, 0x77214222u, "cGUIFontFilterGradationOverlay", font_filter, 0x18u,
                   HostGuiDti::kNull);
    u32 objects = 0;
    host_gui_classes(cGUIObject::DTI, host_gui_objects, objects);
    u32 instances = 0;
    host_gui_classes(cGUIInstance::DTI, host_gui_instances, instances);
    sGUI* gui = reinterpret_cast<sGUI*>(host_gui);
    // Before the classes' entries, in the constructor's order.
    ddon_gui_instance = gui;
    for (u32 i = 0; i < instances; ++i) {
        (gui->*member(GuiCreateClassInfoOf{}))(MtDTI::from(host_gui_instances[i].dtiId),
                                               host_gui_instances[i]);
    }
    gui->*member(GuiObjectInfoOf{}) = host_gui_objects;
    gui->*member(GuiInstanceInfoOf{}) = host_gui_instances;
}

}  // namespace

#define DDON_HOST_GUI 1
#endif

void ddon_engine::start_gui() {
#ifdef DDON_HOST_GUI
    host_gui_init();
#endif
}

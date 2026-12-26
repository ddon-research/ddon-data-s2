// One root's hooks, for a program that runs one root and the load/save
// library's root table alike: how the root is created, loaded, saved and destroyed,
// and how its file's game path is stored. A unit includes it after `<new>`,
// `host.h` and the root's own header: the hooks name the engine's
// `MtObject` and `cResource`, and no system header may follow the
// reconstruction's declarations.
#pragma once

// How a root is created and destroyed.
enum class DdonConstruct {
    // As the engine creates a resource: through its class's DTI, called
    // non-virtually (the DTI is zeroed storage), with the class's own
    // `operator new`; destroyed through the virtual (deleting) destructor, so
    // the class's own `operator delete` frees it.
    new_instance,
    // `newInstance` is a stub in the reconstruction: host storage instead,
    // default-initialized as the game's `new` is (`Root()` would zero-fill a
    // class without a user-provided constructor), and a direct destructor
    // call.
    placement,
};

// Whether the root's own `save` runs.
enum class DdonSave {
    // Through `cResource`'s virtual slot, as `cResource::saveAs` calls it, so
    // the final overrider runs whatever the root declares beside it.
    own,
    // Its `save` is `cResource::save`: none is run.
    none,
};

// `create` and `destroy`. `no_instance` is the trap's text when
// `newInstance` returns null.
template <class Root, DdonConstruct how, const char* no_instance>
struct DdonLifetime;

template <class Root, const char* no_instance>
struct DdonLifetime<Root, DdonConstruct::new_instance, no_instance> {
    static void* create() {
        ::MtObject* object = Root::DTI.Root::MyDTI::newInstance();
        if (!object) {
            ddon_trap(no_instance);
        }
        return static_cast<Root*>(object);
    }
    static void destroy(void* root) {
        ::MtObject* object = static_cast<Root*>(root);
        delete object;
    }
};

template <class Root, const char* no_instance>
struct DdonLifetime<Root, DdonConstruct::placement, no_instance> {
    static void* create() {
        void* memory = ddon_host_alloc(sizeof(Root), alignof(Root));
        return ::new (memory) Root;
    }
    static void destroy(void* root) { static_cast<Root*>(root)->~Root(); }
};

template <class Root>
bool ddon_root_load(void* root, MtStream& in) {
    return static_cast<Root*>(root)->load(in);
}

template <class Root>
bool ddon_root_save(void* root, MtStream& out) {
    return static_cast<::cResource*>(static_cast<Root*>(root))->save(out);
}

// The file's game path, as the engine's resource manager stores it by
// `strncpy` over the whole array, with no terminator of its own (the ELF at
// 0x126d628).
template <class Root>
void ddon_place_path(void* root, const char* path) {
    ::cResource* resource = static_cast<Root*>(root);
    __builtin_strncpy(resource->mPath, path, sizeof resource->mPath);
}

// The root's hooks under `name`, with its field dump and its derived save
// when it has them.
template <class Root, DdonConstruct how, DdonSave save, const char* no_instance = nullptr>
constexpr DdonRoot ddon_root(const char* name, void (*dump)(void*) = nullptr,
                             bool (*derived_save)(void*, MtStream&) = nullptr) {
    using Lifetime = DdonLifetime<Root, how, no_instance>;
    bool (*own_save)(void*, MtStream&) = nullptr;
    if constexpr (save == DdonSave::own) {
        own_save = ddon_root_save<Root>;
    }
    return DdonRoot{name, Lifetime::create, ddon_root_load<Root>, own_save, Lifetime::destroy,
                    dump, derived_save};
}

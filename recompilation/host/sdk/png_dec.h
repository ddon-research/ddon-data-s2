// The host stand-in for a PS4 SDK header that a unit includes and calls
// nothing from: a stub's unit includes the SDK headers of the imports its
// code calls, so a writer can call them, while the unit's own bodies call
// none (each import a body calls is declared from its ELF symbol). The PS4
// compile reads the SDK's own; the host needs only that the include
// resolves. A unit that comes to call one of these imports fails to compile
// on the host, and the header then gets a stand-in of its own that declares
// it, as `<net.h>` does.
#pragma once

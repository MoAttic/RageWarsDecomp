#ifndef COMMON_SHARED_VOIDCALLBACK_H
#define COMMON_SHARED_VOIDCALLBACK_H
#include "types.h"
struct Shared_CallbackHook;
typedef void (*Shared_VoidCallback)(void);
typedef struct Shared_CallbackHook Shared_CallbackHook;
/**
 * @behavior Hook record that stores a void callback invoked by the owner that references it.
 */
struct Shared_CallbackHook {
    u32 unknown00[2];
    Shared_VoidCallback callback;
};
typedef struct Shared_CallbackOwner Shared_CallbackOwner;
/**
 * @behavior Owner record that points at the callback hook it triggers.
 */
struct Shared_CallbackOwner {
    u32 unknown00[12];
    struct Shared_CallbackHook *hook;
};
#endif

#pragma once

/**
 * Optional VMProtect protection helpers for consumer projects linking LoveAuth.lib.
 *
 * Two supported workflows:
 *   1. Define LOVE_USE_VMP_SDK and include VMProtectSDK.h next to your project to use
 *      inline VMProtectBeginUltra / VMProtectBeginVirtualization / VMProtectBeginMutation.
 *   2. Default (Zero dependency): Compile with /MAP and run client_sdk/tools/gen_vmp.py
 *      to apply ULTRA / VIRT / MUTATE automatically to LoveAuth internals + any functions
 *      annotated with LOVE_PROTECTED_FN (or matching your --extra-ultra / --extra-virt regex).
 */

#if defined(_MSC_VER)
#define LOVE_PROTECTED_FN __declspec(noinline)
#else
#define LOVE_PROTECTED_FN __attribute__((noinline))
#endif

#if defined(LOVE_USE_VMP_SDK)
#include "VMProtectSDK.h"
#define LOVE_VMP_ULTRA_BEGIN(name) VMProtectBeginUltra(name)
#define LOVE_VMP_VIRT_BEGIN(name)  VMProtectBeginVirtualization(name)
#define LOVE_VMP_MUT_BEGIN(name)   VMProtectBeginMutation(name)
#define LOVE_VMP_END()             VMProtectEnd()
#else
#define LOVE_VMP_ULTRA_BEGIN(name) ((void)0)
#define LOVE_VMP_VIRT_BEGIN(name)  ((void)0)
#define LOVE_VMP_MUT_BEGIN(name)   ((void)0)
#define LOVE_VMP_END()             ((void)0)
#endif

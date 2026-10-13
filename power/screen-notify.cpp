/*
 * SPDX-FileCopyrightText: 2026 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 *
 * Screen state hooks for vendor HALs that only have NDK backends,
 * called from the Rust power extension.
 */

#include <aidl/vendor/oplus/hardware/charger/ICharger.h>

#include <android/binder_manager.h>

#include <memory>
#include <string>

using aidl::vendor::oplus::hardware::charger::ICharger;

extern "C" void power_ext_notify_screen(bool interactive) {
    const std::string instance = std::string() + ICharger::descriptor + "/default";
    std::shared_ptr<ICharger> charger = ICharger::fromBinder(
            ndk::SpAIBinder(AServiceManager_checkService(instance.c_str())));
    if (charger) {
        int aidl_return = 0;
        charger->notifyScreenStatus(interactive, &aidl_return);
    }
}

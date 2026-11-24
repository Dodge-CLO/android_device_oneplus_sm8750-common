/*
 * SPDX-FileCopyrightText: 2026 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 *
 * Screen state hooks for vendor HALs that only have NDK backends,
 * called from the Rust power extension.
 */

#include <aidl/vendor/oplus/hardware/charger/ICharger.h>
#include <aidl/vendor/oplus/hardware/subsys_interface/subsys_radio/ISubsysRadio.h>

#include <android-base/logging.h>
#include <android/binder_manager.h>

#include <atomic>

#include <memory>
#include <string>

using aidl::vendor::oplus::hardware::charger::ICharger;
using aidl::vendor::oplus::hardware::subsys_interface::subsys_radio::ISubsysRadio;

namespace {

/*
 * subsys_daemon keeps its QMI OTT link-latency, DSD and NAS indications
 * enabled until it is told the screen is off. On stock the OPlus telephony
 * framework does that; without it the modem reports link latency at ~1 Hz
 * forever and keeps waking the AP. sendScreenState is oneway, so this never
 * blocks the power HAL.
 */
void notifySubsysScreenState(bool interactive) {
    static std::atomic<int32_t> serial{0};

    for (const char* slot : {"slot1", "slot2"}) {
        const std::string instance = std::string() + ISubsysRadio::descriptor + "/" + slot;
        std::shared_ptr<ISubsysRadio> radio = ISubsysRadio::fromBinder(
                ndk::SpAIBinder(AServiceManager_checkService(instance.c_str())));
        if (!radio) {
            continue;
        }

        auto status = radio->sendScreenState(++serial, interactive ? 1 : 0);
        if (!status.isOk()) {
            LOG(WARNING) << "ISubsysRadio/" << slot
                         << " sendScreenState failed: " << status.getDescription();
        }
    }
}

}  // namespace

extern "C" void power_ext_notify_screen(bool interactive) {
    const std::string instance = std::string() + ICharger::descriptor + "/default";
    std::shared_ptr<ICharger> charger = ICharger::fromBinder(
            ndk::SpAIBinder(AServiceManager_checkService(instance.c_str())));
    if (charger) {
        int aidl_return = 0;
        charger->notifyScreenStatus(interactive, &aidl_return);
    }
    notifySubsysScreenState(interactive);
}

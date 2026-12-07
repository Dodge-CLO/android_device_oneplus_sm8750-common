/*
 * SPDX-FileCopyrightText: 2026 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 *
 * Screen state hooks for vendor HALs that only have NDK backends,
 * called from the Rust power extension.
 */

extern "C" void power_ext_notify_screen(bool /* interactive */) {}

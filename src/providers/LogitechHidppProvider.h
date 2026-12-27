#pragma once

#include <chrono>
#include <cstdint>
#include <functional>
#include <optional>

#include "battery/IBatteryProvider.h"
#include "hidpp/LinkRegistry.h"
#include "hidpp/LogitechScanner.h"

// Battery level of a Logitech HID++ device (receiver or wired), selected by the device name read
// via HID++ – not by VID/PID (Plan §17). Empty name part = first device with a battery
// that fits the role (mouse or keyboard, as the device itself reports it).
// Refresh() blocks and may only be called from the BatteryManager's worker thread.
//
// With LinkRegistry: if the receiver reports the last found device as disconnected (notification
// 0x41), "does not respond" counts as confirmed disconnected instead of as a dropout; in addition,
// the battery feature index is registered so that the HidppListener recognizes battery events.
class LogitechHidppProvider : public IBatteryProvider
{
public:
    // What an empty name part may pick. Mouse: anything but a keyboard, so that devices reporting an
    // unusual type keep working there. With a name part, the name alone decides.
    enum class Role { Any, Mouse, Keyboard };

    // Supplies the scan of the current cycle; mouse and keyboard share one, so that every device is only
    // queried once per cycle.
    using ScanSource = std::function<const LogitechScanResult&()>;

    LogitechHidppProvider(std::wstring nameContains, Role role, ScanSource scan, hidpp::LinkRegistry* registry = nullptr);

    bool Initialize() override;
    BatteryStatus GetStatus() override;
    void Refresh() override;
    std::wstring GetProviderName() const override;

private:
    const LogitechDeviceReport* FindByRole(const LogitechScanResult& scan) const;

    std::wstring nameContains_;
    Role role_;
    ScanSource scan_;
    hidpp::LinkRegistry* registry_;
    BatteryStatus status_;
    std::wstring lastReceiver_;     // Where the device was last found
    uint16_t lastProductId_ = 0;
    uint8_t lastSlot_ = 0;
    std::wstring lastName_;         // HID++ name of the last found device, to follow it between cable and receiver

    // Charging estimate (voltage gives no real level near full): while a charging session runs, the
    // shown value creeps from the voltage estimate at its start up towards full over an estimated
    // charge time. Reset whenever a non-charging reading arrives.
    std::optional<std::chrono::steady_clock::time_point> chargeStart_;
    int chargeStartPercent_ = 0;
};

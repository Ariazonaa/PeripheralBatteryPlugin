#pragma once

#include <cstdint>
#include <map>
#include <mutex>
#include <optional>
#include <string>
#include <utility>

// Shared state between HidppListener (events) and LogitechHidppProvider (query):
// - connection state per receiver slot from the receiver's HID++ 1.0 notification 0x41
// - feature index of the battery feature per slot, so that the listener recognizes battery events
// Key: receiver instance (HidDeviceInfo::receiver) and device index - not the USB PID, which two receivers
// can share (mouse and keyboard, each with its own LIGHTSPEED receiver C547, both in slot 1). Thread-safe.
namespace hidpp
{
    class LinkRegistry
    {
    public:
        void SetLink(const std::wstring& receiver, uint8_t slot, bool connected)
        {
            std::lock_guard lock(mutex_);
            links_[{ receiver, slot }] = connected;
        }

        // nullopt: no notification from the receiver for this slot since startup.
        std::optional<bool> GetLink(const std::wstring& receiver, uint8_t slot) const
        {
            std::lock_guard lock(mutex_);
            auto it = links_.find({ receiver, slot });
            return it == links_.end() ? std::nullopt : std::optional<bool>(it->second);
        }

        void SetBatteryIndex(const std::wstring& receiver, uint8_t slot, uint8_t featureIndex)
        {
            std::lock_guard lock(mutex_);
            batteryIndex_[{ receiver, slot }] = featureIndex;
        }

        std::optional<uint8_t> GetBatteryIndex(const std::wstring& receiver, uint8_t slot) const
        {
            std::lock_guard lock(mutex_);
            auto it = batteryIndex_.find({ receiver, slot });
            return it == batteryIndex_.end() ? std::nullopt : std::optional<uint8_t>(it->second);
        }

    private:
        using Key = std::pair<std::wstring, uint8_t>;
        mutable std::mutex mutex_;
        std::map<Key, bool> links_;
        std::map<Key, uint8_t> batteryIndex_;
    };
}

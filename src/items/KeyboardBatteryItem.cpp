#include "items/KeyboardBatteryItem.h"

#include "battery/BatteryManager.h"
#include "utils/Lang.h"

const wchar_t* KeyboardBatteryItem::GetItemName() const
{
    return lang::Tr(lang::Text::KeyboardItem);
}

const wchar_t* KeyboardBatteryItem::GetItemId() const
{
    return L"PeripheralBatteryKeyboard";
}

const wchar_t* KeyboardBatteryItem::GetItemLableText() const
{
    // Default label when TrafficMonitor draws (Colors=0); it stores changes itself.
    return lang::Tr(lang::Text::KeyboardLabel);
}

BatteryStatus KeyboardBatteryItem::ReadStatus() const
{
    return manager_.GetKeyboardStatus();
}

std::wstring KeyboardBatteryItem::ReadLabel(const DisplayOptions& options) const
{
    return options.keyboardLabel;
}

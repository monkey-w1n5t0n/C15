#pragma once

#include "nltools/enums/EnumTools.h"
#include <cstdint>
#include <vector>

namespace nltools
{
  namespace msg
  {
    ENUM(EndPoint, uint16_t, None, Playcontroller, Oled, PanelLed, RibbonLed, AudioEngine, Playground, BeagleBone,
         ExternalMidiOverIPBridge, ExternalMidiOverIPClient, TestEndPoint);

    ENUM(MessageType, uint16_t, Preset, Morph_A, Morph_B, Parameter, EditControl, MorphPosition, Setting, Notification,
         Assertion, Request,

         SetRibbonLED, SetPanelLED, SetOLED, OLEDState, SetOLEDTimestamped, RotaryChanged, TimestampedRotaryChanged,
         ButtonChanged, Playcontroller, Ping,

         SinglePreset, LayerPreset, SplitPreset, UnmodulateableParameter, ModulateableParameter, MacroControlParameter,
         HWAmountParameter, HWSourceParameter,

         NoteShiftSetting, PresetGlitchSetting, TransitionTimeSetting, EditSmoothingTimeSetting, TuneReference,

         NoteDown, NoteUp, NoteAction,

         USBStatusMessage,

         WiFiPasswordChanged, WiFiSSIDChanged, WiFiSetSSID, WiFiSetPassword, WiFiEnable,

         NotifyHardwareSourceChanged,

         MidiSimpleMessage, MidiAck, MidiProgramChange, MidiBridgeSettings, MidiSettings, MidiHardwareChange,

         SyncFS, UpdateUploaded, AutoStartRecorderMessage, AEPanic, GlobalLocalSetting, WifiDevBBBEnable,
         BufferUnderrunsChanged);
  }
}

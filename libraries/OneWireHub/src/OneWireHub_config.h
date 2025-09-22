#ifndef ONEWIREHUB_CONFIG_H_H
#define ONEWIREHUB_CONFIG_H_H

#include "platform.h"
/////////////////////////////////////////////////////
// CONFIG ///////////////////////////////////////////
/////////////////////////////////////////////////////

#define HUB_SLAVE_LIMIT     8 
#define OVERDRIVE_ENABLE    0

constexpr bool     USE_SERIAL_DEBUG { false };
constexpr bool     USE_GPIO_DEBUG   { false };
constexpr uint8_t  GPIO_DEBUG_PIN   { 7 }; 
constexpr uint32_t REPETITIONS      { 5000 };

static_assert(!(USE_SERIAL_DEBUG && (microsecondsToClockCycles(1) < 20)), "Serial debug is enabled in OW-Config. SHOULD NOT be enabled with < 20 MHz uC");
static_assert(!(USE_GPIO_DEBUG && (microsecondsToClockCycles(1) < 20) && (OVERDRIVE_ENABLE != 0)), "Gpio debug is enabled in OW-Config. SHOULD NOT be enabled with < 20 MHz uC and Overdrive enabled");

// Reset:
constexpr timeOW_t ONEWIRE_TIME_RESET_TIMEOUT        = 5000;
constexpr timeOW_t ONEWIRE_TIME_RESET_MIN[2]         = { 430, 48 };
constexpr timeOW_t ONEWIRE_TIME_RESET_MAX[2]         = { 960, 80 };

// Presence:
constexpr timeOW_t ONEWIRE_TIME_PRESENCE_TIMEOUT     = 20;
constexpr timeOW_t ONEWIRE_TIME_PRESENCE_MIN[2]      = { 160, 8 };
constexpr timeOW_t ONEWIRE_TIME_PRESENCE_MAX[2]      = { 480, 32 };

constexpr timeOW_t ONEWIRE_TIME_MSG_HIGH_TIMEOUT     = 15000;
constexpr timeOW_t ONEWIRE_TIME_SLOT_MAX[2]          = { 135, 30 };

// read and write from the viewpoint of the slave!!!!
constexpr timeOW_t ONEWIRE_TIME_READ_MIN[2]          = { 20, 4 };
constexpr timeOW_t ONEWIRE_TIME_READ_MAX[2]          = { 60, 10 };
constexpr timeOW_t ONEWIRE_TIME_WRITE_ZERO[2]        = { 30, 8 };

// VALUES FOR STATIC ASSERTS
constexpr timeOW_t ONEWIRE_TIME_VALUE_MAX            = ONEWIRE_TIME_MSG_HIGH_TIMEOUT;
constexpr timeOW_t ONEWIRE_TIME_VALUE_MIN            = ONEWIRE_TIME_READ_MIN[OVERDRIVE_ENABLE];

/////////////////////////////////////////////////////
// END OF CONFIG ////////////////////////////////////
/////////////////////////////////////////////////////

#endif //ONEWIREHUB_CONFIG_H_H

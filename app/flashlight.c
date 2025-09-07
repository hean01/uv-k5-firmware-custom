#ifdef ENABLE_FLASHLIGHT

#include "driver/gpio.h"
#include "bsp/dp32g030/gpio.h"

#include "flashlight.h"
uint32_t _patterns[] = {
    0, // Off
    0b10011000000000000000000000000000, // Decoy
    0b11111111111111111111111111111111, // Constant
    0b10101001110011100111001010100000, // SOS
};

uint8_t _sliceCounter = 0;
uint8_t _currentStep = 1;
uint8_t _currentPattern = 0;

// Called with a ~10ms intevall in the app main loop
// let scale up with x10 to ~100ms per frame
void FlashlightTimeSlice() {
    if (_currentPattern == 0)
        return;

    _sliceCounter = (_sliceCounter + 1) % 10;
    if (_sliceCounter != 0)
        return;

    if (((_patterns[_currentPattern] >> (31 - _currentStep)) & 1) == 1)
		GPIO_SetBit(&GPIOC->DATA, GPIOC_PIN_FLASHLIGHT);
    else
		GPIO_ClearBit(&GPIOC->DATA, GPIOC_PIN_FLASHLIGHT);

    _currentStep = (_currentStep + 1) % 32;
}

void ACTION_FlashLight(void)
{
    _currentStep = 0;
    _currentPattern = (_currentPattern + 1) % (sizeof(_patterns) / sizeof(uint32_t));
    if (_currentPattern == 0)
		GPIO_ClearBit(&GPIOC->DATA, GPIOC_PIN_FLASHLIGHT);
}

#endif

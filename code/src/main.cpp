#include <Arduino.h>
#include "MemoryController.h"
#include "RadioController.h"
#include "ESPnowController.h"
#include "ButtonsController.h"
#include "Knobs.h"
#include "JoysticksController.h"
#include "ToggleSwitchesController.h"
#include "ScreenController.h"
#include "SystemController.h"
#include "ExpanderController.h"


SystemController systemController;
MemoryController memoryController;
ExpanderController expanderController;
JoystickController joystickController;
ButtonController buttonsController;
ToggleSwitchController switchesController;
PotentiometerController potentiometerController;
EncoderController encoderController;
OutputController outputController;
ESPnowController espNowController;
RadioController radioController;
ScreenController screenController;
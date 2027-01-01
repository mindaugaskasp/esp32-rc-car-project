#pragma once

#include "drivers/storage/ChipSpaceLogic.h"

// How much room is left on this chip. Transmitter-only.
ChipSpace readChipSpace();

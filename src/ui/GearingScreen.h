#pragma once

// Gearing setting screen: the pinion being chosen, whether it is the saved one, and
// what it does to the slowest drive mode's cap. Redrawn by GearingSelector whenever
// the choice changes, so it is passed the state rather than reading it itself.
class GearingScreen {
public:
    void show(int chosenPinionTeeth, int savedPinionTeeth);
};

extern GearingScreen gearingScreen;

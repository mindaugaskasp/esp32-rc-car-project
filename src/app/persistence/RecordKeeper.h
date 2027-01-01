#pragma once

// Keeps everything the remote remembers, its settings, its usage and its faults, and
// writes it to flash. A write can hold up the loop for some tens of milliseconds while a
// page is erased, so it waits until neither stick is steering or driving the car.
// Loads the settings first: the other records are written by them.
void initRecords();
void updateRecords(bool isCarDriven); // once per loop tick
// Writes what has changed at once. For right before a restart or a sleep.
void saveRecords();

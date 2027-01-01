#pragma once

#include "app/persistence/UsageLogic.h"

// Keeps the remote's Usage across power cycles. Time asleep does not count, and neither
// sleep nor a restart ends the running session: only the switch does.
//
// The switch cuts the power without warning, so the record is due to be saved every
// minute. app/persistence/RecordKeeper.h picks the moment.
// True when a new session has begun: the switch was turned on after one that is kept.
bool initUsageLog();
void updateUsageLog(bool isCarDriven); // once per loop tick
bool isUsageSaveDue();
void saveUsage();
Usage buildCurrentUsage();

// The screen cleans itself once per session, which a restart does not end.
bool isScreenCleanedThisSession();
void setScreenCleaned();

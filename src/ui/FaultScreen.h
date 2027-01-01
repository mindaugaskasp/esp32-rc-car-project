#pragma once

#include "drivers/debug/FaultLogLogic.h"

const char* getFaultLabel(Fault fault);

class FaultScreen {
public:
    void showEmpty();
    void showDetail(const FaultRecord& record, int sessionsAgo);
};

extern FaultScreen faultScreen;

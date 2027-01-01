#pragma once

class ScreenCleanScreen {
public:
    void showNotice(int minutes);
    void setInverted(bool isInverted); // the picture that is shown, and those after it
};

extern ScreenCleanScreen screenCleanScreen;

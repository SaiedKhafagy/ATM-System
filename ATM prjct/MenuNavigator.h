#pragma once
#include <stack>


enum ScreenState {
    SCREEN_MAIN_MENU,
    SCREEN_CHECK_BALANCE,
    SCREEN_DEPOSIT,
    SCREEN_WITHDRAW,
    SCREEN_TRANSFER_AMOUNT,
    SCREEN_TRANSFER_SELECT_TYPE,
    SCREEN_TRANSFER_MY_ACCOUNTS,
    SCREEN_TRANSFER_EXTERNAL,
    SCREEN_CHANGE_PIN,
    SCREEN_HISTORY,
    SCREEN_REPORT_ISSUE,
    SCREEN_ADMIN_MENU,
    SCREEN_ADMIN_PROCESS_NEXT,
    SCREEN_ADMIN_VIEW_RESOLVED,
    SCREEN_EXIT
};

class MenuNavigator {
private:
    std::stack<ScreenState> undoStack; // History of open screens (top is the current screen)
    std::stack<ScreenState> redoStack; // History of screens navigated back from

public:
    MenuNavigator(ScreenState initialScreen = SCREEN_MAIN_MENU);

    // NOTE: The top of the Undo stack indicates the current active screen

    void navigateTo(ScreenState screen); // Navigate to a new screen
    bool undo();                         // Undo to the previous screen
    bool redo();                         // Redo to the previously undone screen
    void resetToMain();                  // Return to the main menu after a successful operation

    bool canRedo() const;
    ScreenState getCurrentScreen() const;
};

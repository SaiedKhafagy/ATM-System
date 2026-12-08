#include "MenuNavigator.h"


MenuNavigator::MenuNavigator(ScreenState initialScreen) {
    undoStack.push(initialScreen);
}

void MenuNavigator::navigateTo(ScreenState screen) {
    undoStack.push(screen);
    // Clear the old redo history when navigating to a new path
    while (!redoStack.empty()) {
        redoStack.pop();
    }
}

bool MenuNavigator::undo() {
    // Cannot undo if only the main screen remains in the stack
    if (undoStack.size() <= 1) {
        return false;
    }
    redoStack.push(undoStack.top());
    undoStack.pop();
    return true;
}

bool MenuNavigator::redo() {
    if (redoStack.empty()) {
        return false;
    }
    undoStack.push(redoStack.top());
    redoStack.pop();
    return true;
}

void MenuNavigator::resetToMain() {
    // Clear the stack completely and reset to the 
    // initial state after a successful operation
    while (!undoStack.empty()) undoStack.pop();
    while (!redoStack.empty()) redoStack.pop();
    undoStack.push(SCREEN_MAIN_MENU);
}

bool MenuNavigator::canRedo() const {
    return !redoStack.empty();
}

ScreenState MenuNavigator::getCurrentScreen() const {
    return undoStack.top();
}
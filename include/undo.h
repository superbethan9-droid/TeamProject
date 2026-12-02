#ifndef UNDO_H
#define UNDO_H

#include <string>

enum class ActionType {
    MOVE,
    TAKE,
    DROP
};

struct ActionRecord {
    ActionType type;
    std::string itemName;
    std::string itemDesc;
    int quantity;
    int value;
    int previousRoomId; // Used to reverse MOVE actions
};

struct StackNode {
    ActionRecord data;
    StackNode* next;
};

class UndoStack {
private:
    StackNode* topNode;

public:
    UndoStack();
    ~UndoStack();

    void push(const ActionRecord& action);
    bool pop(ActionRecord& outAction);
    bool isEmpty() const;
    void clear();
};

#endif

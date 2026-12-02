#include "undo.h"

UndoStack::UndoStack() : topNode(nullptr) {}

UndoStack::~UndoStack() {
    clear();
}

void UndoStack::push(const ActionRecord& action) {
    StackNode* newNode = new StackNode{action, topNode};
    topNode = newNode;
}

bool UndoStack::pop(ActionRecord& outAction) {
    if (isEmpty()) {
        return false;
    }
    StackNode* temp = topNode;
    outAction = temp->data;
    topNode = topNode->next;
    delete temp;
    return true;
}

bool UndoStack::isEmpty() const {
    return topNode == nullptr;
}

void UndoStack::clear() {
    while (!isEmpty()) {
        StackNode* temp = topNode;
        topNode = topNode->next;
        delete temp;
    }
}

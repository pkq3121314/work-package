// 单链表头指针
Package* head = nullptr;

// 使用尾插法将新包裹节点加入单链表末尾
void insertPackageTail(Package* newNode) {
    newNode->next = nullptr;
    if (head == nullptr) {
        head = newNode;
        return;
    }

    Package* temp = head;
    while (temp->next != nullptr) {
        temp = temp->next;
    }
    temp->next = newNode;
}

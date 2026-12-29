// 依赖仓库 package/putin.cpp 中已定义的 struct Package（规避重复定义）
// 全局单链表头指针（供 addPackage、searchPackage 等模块共享）
Package* head = nullptr;

// 单链表尾插法：将新包裹节点插入单链表末尾，保持入库先后顺序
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

// 检查单链表中是否已存在相同运单号
bool isNumberExists(const string& number) {
    Package* current = head;
    while (current != nullptr) {
        if (current->number == number) {
            return true;
        }
        current = current->next;
    }
    return false;
}

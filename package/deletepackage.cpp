//删除包裹 
void deletePackage() {
    if (head == nullptr) {
        cout << "\n系统暂无数据，无法删除！" << endl;
        return;
    }
    string number;
    cout << "\n请输入要删除的运单号: "; cin >> number;

    Package* current = head;
    Package* prev = nullptr;

    while (current != nullptr && current->number != number) {
        prev = current;
        current = current->next;
    }

    if (current == nullptr) {
        cout << "\n删除失败：未找到运单号为 " << number << " 的包裹。" << endl;
        return;
    }

    if (prev == nullptr) { // 删除头节点
        head = current->next;
    } else {
        prev->next = current->next;
    }
    delete current;
    cout << "\n运单号 " << number << " 的包裹已成功删除！" << endl;
}

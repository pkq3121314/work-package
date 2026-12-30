//排序功能 (按入库时间降序)
void sortPackages() {
    if (head == nullptr || head->next == nullptr) {
        cout << "\n?? 数据不足，无需排序。" << endl;
        return;
    }

    // 使用冒泡排序对单链表进行排序 (交换数据域)
    bool swapped;
    Node* ptr1;
    Node* lptr = nullptr;

    do {
        swapped = false;
        ptr1 = head;
        while (ptr1->next != lptr) {
            if (ptr1->data.arriveTime < ptr1->next->data.arriveTime) { // 降序
                swap(ptr1->data, ptr1->next->data);
                swapped = true;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);

    cout << "\n? 排序完成！(按入库时间从新到旧)" << endl;
    displayAll();
}

// 5. 显示所有包裹功能模块（遍历单链表并表格化打印）
void displayAll() {
    if (head == nullptr) {
        cout << "\n【提示】快递驿站当前为空，暂无包裹信息。" << endl;
        return;
    }

    cout << "\n--- 所有包裹信息 ---" << endl;
    cout << string(100, '-') << endl;
    cout << left << setw(15) << "运单号" << setw(10) << "姓名" << setw(15) << "电话"
         << setw(10) << "公司" << setw(10) << "取件码" << setw(10) << "货架"
         << setw(10) << "状态" << "入库时间" << endl;
    cout << string(100, '-') << endl;

    int count = 0;
    Package* current = head;
    while (current != nullptr) {
        cout << left << setw(15) << current->number
             << setw(10) << current->name
             << setw(15) << current->phone
             << setw(10) << current->company
             << setw(10) << current->code
             << setw(10) << current->place
             << setw(10) << (current->status == 0 ? "待取件" : "已取件")
             << current->time << endl;
        count++;
        current = current->next;
    }

    cout << string(100, '-') << endl;
    cout << "【提示】共显示 " << count << " 条包裹记录。" << endl;
}

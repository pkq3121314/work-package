// 4. 查询包裹功能模块  (可以使用运单号/姓名/电话查询)
void searchPackage() {
    if (head == nullptr) {
        cout << "\n【提示】未找到任何包裹信息。" << endl;
        return;
    }
    int choice;
    cout << "\n--- 查询包裹 ---" << endl;
    cout << "1. 按运单号查询\n2. 按收件人姓名查询\n3. 按手机号查询\n请选择: ";
    cin >> choice;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(1024, '\n');
        cout << "【失败】输入无效，请输入数字！" << endl;
        return;
    }

    if (choice < 1 || choice > 3) {
        cout << "【失败】无效的查询方式！" << endl;
        return;
    }

    string keyword;
    cout << "请输入查询关键词: "; cin >> keyword;

    bool found = false;
    Package* current = head;
    
    cout << "\n" << string(100, '-') << endl;
    cout << left << setw(15) << "运单号" << setw(10) << "姓名" << setw(15) << "电话" 
         << setw(10) << "公司" << setw(10) << "取件码" << setw(10) << "货架" 
         << setw(10) << "状态" << "入库时间" << endl;
    cout << string(100, '-') << endl;

    while (current != nullptr) {
        bool match = false;
        if (choice == 1 && current->number == keyword) match = true;
        if (choice == 2 && current->name == keyword) match = true;
        if (choice == 3 && current->phone == keyword) match = true;

        if (match) {
            found = true;
            cout << left << setw(15) << current->number 
                 << setw(10) << current->name 
                 << setw(15) << current->phone 
                 << setw(10) << current->company 
                 << setw(10) << current->code 
                 << setw(10) << current->place 
                 << setw(10) << (current->status == 0 ? "待取件" : "已取件") 
                 << current->time << endl;
        }
        current = current->next;
    }
    
    if (!found) {
        cout << "【失败】未找到满足条件的包裹信息！" << endl;
    }
    cout << string(100, '-') << endl;
}

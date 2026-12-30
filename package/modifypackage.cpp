//修改包裹 
void modifyPackage() {
    if (head == nullptr) {
        cout << "\n系统暂无数据！" << endl;
        return;
    }
    string number;
    cout << "\n请输入要修改的运单号: "; cin >> number;

    Package* current = head;
    while (current != nullptr && current->number != number) {
        current = current->next;
    }

    if (current == nullptr) {
        cout << "\n修改失败：未找到该包裹。" << endl;
        return;
    }

    cout << "找到包裹，请重新输入信息(原收件人: " << current->name << ")" << endl;
    cout << "请输入新收件人姓名: "; cin >> current->name;
    cout << "请输入新手机号: "; cin >> current->phone;
    cout << "请输入新快递公司: "; cin >> current->company;

    cout << "\n修改成功！" << endl;
}

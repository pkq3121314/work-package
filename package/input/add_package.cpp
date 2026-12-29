// 录入新包裹信息并加入单链表（支持连续录入）
void addPackage() {
    while (true) {
        Package* newNode = new Package;

        cout << "\n--- 录入新包裹（输入 0 取消） ---" << endl;

        // 录入运单号并查重
        while (true) {
            cout << "请输入运单号 (输入 0 取消): ";
            cin >> newNode->number;
            if (newNode->number == "0") {
                delete newNode; // 取消录入时释放节点，防止内存泄漏
                cout << "【提示】已取消录入。" << endl;
                return;
            }
            if (isNumberExists(newNode->number)) {
                cout << "【失败】该运单号已存在，请重新输入！" << endl;
            } else {
                break;
            }
        }

        cout << "请输入收件人姓名: ";
        cin >> newNode->name;

        // 录入手机号并校验格式
        while (true) {
            cout << "请输入手机号 (输入 0 取消): ";
            cin >> newNode->phone;
            if (newNode->phone == "0") {
                delete newNode; // 取消录入时释放节点，防止内存泄漏
                cout << "【提示】已取消录入。" << endl;
                return;
            }
            if (!isValidPhone(newNode->phone)) {
                cout << "【失败】手机号必须为 1 开头的 11 位有效数字（13x-19x），请重新输入！" << endl;
            } else {
                break;
            }
        }

        newNode->company = selectCompany(); // 选择快递公司

        // 分配唯一取件码和空闲货架位置，满库时拒绝入库
        if (!assignUniqueCodeAndPlace(newNode->code, newNode->place)) {
            delete newNode; // 满库中止时释放节点，防止内存泄漏
            cout << "【失败】驿站货架已满（520/520），无法继续入库！" << endl;
            return;
        }

        newNode->status = 0;              // 待取件
        newNode->time = getCurrentTime(); // 记录入库时间
        newNode->next = nullptr;

        insertPackageTail(newNode);

        cout << "\n【成功】录入完成！" << endl;
        cout << "取件码: " << newNode->code
             << " | 货架位: " << newNode->place << endl;

        // 询问是否继续录入下一件包裹
        int nextChoice;
        while (true) {
            cout << "\n是否继续录入下一件包裹？(1-继续, 0-返回): ";
            cin >> nextChoice;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(1024, '\n');
                cout << "【失败】输入无效，请输入 1 或 0！" << endl;
                continue;
            }
            if (nextChoice == 1 || nextChoice == 0) {
                break;
            }
            cout << "【失败】请输入 1 或 0！" << endl;
        }

        if (nextChoice == 0) {
            break;
        }
    }
}

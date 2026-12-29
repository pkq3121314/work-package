// 录入新包裹信息并加入单链表
void addPackage() {
    Package* newNode = new Package;

    cout << "\n--- 录入新包裹 ---" << endl;

    // 录入运单号并查重
    while (true) {
        cout << "请输入运单号: ";
        cin >> newNode->number;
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
        cout << "请输入手机号: ";
        cin >> newNode->phone;
        if (!isValidPhone(newNode->phone)) {
            cout << "【失败】手机号必须为 11 位纯数字，请重新输入！" << endl;
        } else {
            break;
        }
    }

    cout << "请输入快递公司: ";
    cin >> newNode->company;

    newNode->code = generatePickupCode();     // 生成取件码
    newNode->place = generateShelfLocation(); // 分配货架位置
    newNode->status = 0;                      // 待取件
    newNode->time = getCurrentTime();         // 记录入库时间
    newNode->next = nullptr;

    insertPackageTail(newNode);

    cout << "\n【成功】录入完成！" << endl;
    cout << "取件码: " << newNode->code
         << " | 货架位: " << newNode->place << endl;
}

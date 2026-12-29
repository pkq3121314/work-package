// 依赖仓库已有内容（已规避，不重复编写）：
// - struct Package：来自 package/putin.cpp
// - generatePickupCode() / generateShelfLocation()：来自 package/pickup code and shelf code.cpp
// - getCurrentTime()：来自 package/timeset
// - insertPackageTail()：来自 input/insert_tail.cpp

// 1. 录入新包裹（基础版 v1.0）
void addPackage() {
    Package* newNode = new Package;

    cout << "\n--- 录入新包裹 ---" << endl;
    cout << "请输入运单号: ";
    cin >> newNode->number;
    cout << "请输入收件人姓名: ";
    cin >> newNode->name;
    cout << "请输入手机号: ";
    cin >> newNode->phone;
    cout << "请输入快递公司: ";
    cin >> newNode->company;

    // 复用仓库已有工具函数生成系统字段
    newNode->code = generatePickupCode();
    newNode->place = generateShelfLocation();
    newNode->status = 0; // 默认状态：0-待取
    newNode->time = getCurrentTime();
    newNode->next = nullptr;

    // 单链表尾插法入库
    insertPackageTail(newNode);

    cout << "\n【成功】录入完成！" << endl;
    cout << "取件码: " << newNode->code
         << " | 货架位: " << newNode->place << endl;
}

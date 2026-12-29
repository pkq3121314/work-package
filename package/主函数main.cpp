// ==================== 主函数 ====================

int main() {
    srand((unsigned)time(0)); // 初始化随机数种子
    int choice;

    cout << "欢迎使用快递驿站系统！" << endl;
    cout << "是否在启动时从文件加载初始数据？(1-是, 0-否): ";
    int loadChoice;
    cin >> loadChoice;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(1024, '\n');
        cout << "【提示】输入无效，跳过初始加载，直接进入系统。" << endl;
    } else if (loadChoice == 1) {
        loadFromFile();
    }

    while (true) {
        showMenu();
        cin >> choice;

        // 输入校验，防止输字母死循环
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1024, '\n');
            cout << "【失败】输入无效，请输入数字！" << endl;
            continue;
        }

        switch (choice) {
            case 1: addPackage(); break;
            case 2: searchPackage(); break;
            case 3: modifyPackage(); break;
            case 4: deletePackage(); break;
            case 5: displayAll(); break;
            case 6: sortPackages(); break;
            case 7: statistics(); break;
            case 8: quickPickup(); break;
            case 9: checkOverdue(); break;
            case 10: saveToFile(); break;
            case 11: loadFromFile(); break;
            case 0: 
                cout << "\n感谢使用，再见！祝您生活愉快！" << endl;
                // 退出前清理内存
                while (head != nullptr) {
                    Package* temp = head;
                    head = head->next;
                    delete temp;
                }
                return 0;
            default: 
                cout << "【失败】无效的选择，请重新输入！" << endl;
        }
    }
    return 0;
}

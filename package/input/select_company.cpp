// 通过编号快捷选择常用快递公司，减少手动输入错误
string selectCompany() {
    int choice;
    while (true) {
        cout << "请选择快递公司:" << endl;
        cout << "1.顺丰  2.圆通  3.中通  4.京东" << endl;
        cout << "5.申通  6.韵达  7.EMS   8.其他(手动输入)" << endl;
        cout << "请输入编号 (1-8): ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1024, '\n');
            cout << "【失败】输入无效，请输入 1-8 的数字！" << endl;
            continue;
        }

        switch (choice) {
            case 1: return "顺丰";
            case 2: return "圆通";
            case 3: return "中通";
            case 4: return "京东";
            case 5: return "申通";
            case 6: return "韵达";
            case 7: return "EMS";
            case 8: {
                string custom;
                while (true) {
                    cout << "请输入快递公司名称: ";
                    cin >> custom;

                    // 手动输入后进行二次确认，避免输错字
                    int confirm;
                    while (true) {
                        cout << "您输入的快递公司为【" << custom << "】，确认使用吗？(1-确认, 0-重新输入): ";
                        cin >> confirm;
                        if (cin.fail()) {
                            cin.clear();
                            cin.ignore(1024, '\n');
                            cout << "【失败】输入无效，请输入 1 或 0！" << endl;
                            continue;
                        }
                        if (confirm == 1 || confirm == 0) {
                            break;
                        }
                        cout << "【失败】请输入 1 或 0！" << endl;
                    }

                    if (confirm == 1) {
                        return custom;
                    }
                }
            }
            default:
                cout << "【失败】编号超出范围，请重新选择！" << endl;
        }
    }
}

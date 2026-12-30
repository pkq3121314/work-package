// 5. 显示所有包裹功能模块（支持筛选显示、分页浏览、序号编号与汇总统计）

// 判断包裹是否符合当前筛选条件
bool matchesDisplayFilter(const Package* pkg, int filterChoice, const string& targetCompany) {
    if (filterChoice == 1) {
        return true; // 全部包裹
    }
    if (filterChoice == 2) {
        return pkg->status == 0; // 仅待取件
    }
    if (filterChoice == 3) {
        return pkg->status == 1; // 仅已取件
    }
    if (filterChoice == 4) {
        return pkg->company == targetCompany; // 按快递公司筛选
    }
    return false;
}

// 打印包裹列表表头
void printDisplayTableHeader() {
    cout << "\n" << string(108, '-') << endl;
    cout << left << setw(8) << "序号" << setw(15) << "运单号" << setw(10) << "姓名"
         << setw(15) << "电话" << setw(10) << "公司" << setw(10) << "取件码"
         << setw(10) << "货架" << setw(10) << "状态" << "入库时间" << endl;
    cout << string(108, '-') << endl;
}

// 打印单条包裹记录（带序号）
void printDisplayRow(int index, const Package* pkg) {
    cout << left << setw(8) << index
         << setw(15) << pkg->number
         << setw(10) << pkg->name
         << setw(15) << pkg->phone
         << setw(10) << pkg->company
         << setw(10) << pkg->code
         << setw(10) << pkg->place
         << setw(10) << (pkg->status == 0 ? "待取件" : "已取件")
         << pkg->time << endl;
}

// 打印列表末尾汇总信息（页码、当前筛选统计、全站货架占用率）
void printDisplaySummary(int currentPage, int totalPages,
                         int matchCount, int matchPending, int matchPicked,
                         int totalAll, int totalPending, int totalPicked) {
    const int MAX_SHELVES = 520; // A-Z 共 26 架，每架 20 位，总容量 520
    double occupancyRate = (totalPending * 100.0) / MAX_SHELVES;

    ios::fmtflags oldFlags = cout.flags();
    streamsize oldPrec = cout.precision();

    cout << string(108, '-') << endl;
    cout << "【分页】第 " << currentPage << " / " << totalPages << " 页"
         << " | 当前筛选结果：共 " << matchCount << " 件"
         << "（待取 " << matchPending << " 件，已取 " << matchPicked << " 件）" << endl;
    cout << "【汇总】驿站总计：" << totalAll << " 件"
         << " | 待取：" << totalPending << " 件"
         << " | 已取：" << totalPicked << " 件"
         << " | 货架占用：" << totalPending << "/" << MAX_SHELVES
         << " (" << fixed << setprecision(1) << occupancyRate << "%)" << endl;

    cout.flags(oldFlags);
    cout.precision(oldPrec);
}

// 遍历并打印包裹（支持筛选 + 分页 + 汇总）
void displayAll() {
    if (head == nullptr) {
        cout << "\n【提示】快递驿站当前为空，暂无包裹信息。" << endl;
        return;
    }

    // 1. 选择筛选方式
    int filterChoice = 0;
    while (true) {
        cout << "\n--- 显示包裹列表（输入 0 返回） ---" << endl;
        cout << "1. 显示全部包裹" << endl;
        cout << "2. 仅显示待取件" << endl;
        cout << "3. 仅显示已取件" << endl;
        cout << "4. 按快递公司筛选" << endl;
        cout << "请选择显示方式 (0-4): ";
        cin >> filterChoice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1024, '\n');
            cout << "【失败】输入无效，请输入 0-4 的数字！" << endl;
            continue;
        }
        if (filterChoice == 0) {
            cout << "【提示】已返回主菜单。" << endl;
            return;
        }
        if (filterChoice >= 1 && filterChoice <= 4) {
            break;
        }
        cout << "【失败】无效的选择，请重新输入！" << endl;
    }

    string targetCompany;
    if (filterChoice == 4) {
        cout << "请输入要筛选的快递公司名称 (例如 顺丰/圆通/中通，输入 0 取消): ";
        cin >> targetCompany;
        if (targetCompany == "0") {
            cout << "【提示】已取消筛选，返回主菜单。" << endl;
            return;
        }
    }

    // 2. 统计全站数据与当前筛选命中数量
    int totalAll = 0, totalPending = 0, totalPicked = 0;
    int matchCount = 0, matchPending = 0, matchPicked = 0;

    Package* current = head;
    while (current != nullptr) {
        totalAll++;
        if (current->status == 0) {
            totalPending++;
        } else {
            totalPicked++;
        }

        if (matchesDisplayFilter(current, filterChoice, targetCompany)) {
            matchCount++;
            if (current->status == 0) {
                matchPending++;
            } else {
                matchPicked++;
            }
        }
        current = current->next;
    }

    if (matchCount == 0) {
        cout << "\n【提示】没有符合筛选条件的包裹记录。" << endl;
        return;
    }

    // 3. 分页浏览（每页显示 5 条，方便查看与演示翻页）
    const int PAGE_SIZE = 5;
    int totalPages = (matchCount + PAGE_SIZE - 1) / PAGE_SIZE;
    int currentPage = 1;

    while (true) {
        int startIndex = (currentPage - 1) * PAGE_SIZE + 1;
        int endIndex = currentPage * PAGE_SIZE;

        printDisplayTableHeader();

        int matchedIndex = 0;
        current = head;
        while (current != nullptr) {
            if (matchesDisplayFilter(current, filterChoice, targetCompany)) {
                matchedIndex++;
                if (matchedIndex >= startIndex && matchedIndex <= endIndex) {
                    printDisplayRow(matchedIndex, current);
                }
                if (matchedIndex >= endIndex) {
                    break;
                }
            }
            current = current->next;
        }

        printDisplaySummary(currentPage, totalPages,
                            matchCount, matchPending, matchPicked,
                            totalAll, totalPending, totalPicked);

        // 仅 1 页时直接结束浏览
        if (totalPages == 1) {
            break;
        }

        // 多页时提供翻页交互
        bool shouldExit = false;
        while (true) {
            int navChoice = 0;
            cout << "\n翻页操作：1-上一页  2-下一页  3-跳转页码  0-返回主菜单" << endl;
            cout << "请选择: ";
            cin >> navChoice;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(1024, '\n');
                cout << "【失败】输入无效，请输入数字！" << endl;
                continue;
            }

            if (navChoice == 0) {
                shouldExit = true;
                break;
            } else if (navChoice == 1) {
                if (currentPage <= 1) {
                    cout << "【提示】当前已是第一页！" << endl;
                } else {
                    currentPage--;
                    break;
                }
            } else if (navChoice == 2) {
                if (currentPage >= totalPages) {
                    cout << "【提示】当前已是最后一页！" << endl;
                } else {
                    currentPage++;
                    break;
                }
            } else if (navChoice == 3) {
                int targetPage = 0;
                cout << "请输入目标页码 (1-" << totalPages << "): ";
                cin >> targetPage;
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(1024, '\n');
                    cout << "【失败】输入无效，请输入数字！" << endl;
                } else if (targetPage < 1 || targetPage > totalPages) {
                    cout << "【失败】页码超出范围，请输入 1-" << totalPages << "！" << endl;
                } else {
                    currentPage = targetPage;
                    break;
                }
            } else {
                cout << "【失败】无效的操作，请重新选择！" << endl;
            }
        }

        if (shouldExit) {
            break;
        }
    }
}

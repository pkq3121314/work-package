// 为新包裹分配不与当前待取包裹冲突的取件码和空闲货架位置；货架全满时返回 false
bool assignUniqueCodeAndPlace(string& code, string& place) {
    // 分配唯一取件码
    bool codeFound = false;
    for (int i = 0; i < 1000; i++) {
        code = generatePickupCode();
        bool conflict = false;
        Package* current = head;
        while (current != nullptr) {
            if (current->status == 0 && current->code == code) {
                conflict = true;
                break;
            }
            current = current->next;
        }
        if (!conflict) {
            codeFound = true;
            break;
        }
    }
    if (!codeFound) {
        return false;
    }

    // 先随机分配空闲货架位置
    bool placeFound = false;
    for (int i = 0; i < 100; i++) {
        place = generateShelfLocation();
        bool conflict = false;
        Package* current = head;
        while (current != nullptr) {
            if (current->status == 0 && current->place == place) {
                conflict = true;
                break;
            }
            current = current->next;
        }
        if (!conflict) {
            placeFound = true;
            break;
        }
    }

    // 随机多次冲突时，顺序扫描 A-01 至 Z-20 兜底查找空货架
    if (!placeFound) {
        for (char letter = 'A'; letter <= 'Z' && !placeFound; letter++) {
            for (int num = 1; num <= 20; num++) {
                string numStr = (num < 10) ? "0" + to_string(num) : to_string(num);
                string candidate = string(1, letter) + "-" + numStr;

                bool conflict = false;
                Package* current = head;
                while (current != nullptr) {
                    if (current->status == 0 && current->place == candidate) {
                        conflict = true;
                        break;
                    }
                    current = current->next;
                }
                if (!conflict) {
                    place = candidate;
                    placeFound = true;
                    break;
                }
            }
        }
    }

    return placeFound;
}

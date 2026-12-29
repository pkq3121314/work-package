// 为新包裹分配不与当前待取包裹冲突的取件码和货架位置
void assignUniqueCodeAndPlace(string& code, string& place) {
    // 分配唯一取件码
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
            break;
        }
    }

    // 分配空闲货架位置
    for (int i = 0; i < 1000; i++) {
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
            break;
        }
    }
}

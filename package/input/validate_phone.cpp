// 校验手机号是否为 11 位纯数字
bool isValidPhone(const string& phone) {
    if (phone.length() != 11) {
        return false;
    }
    for (int i = 0; i < 11; i++) {
        if (phone[i] < '0' || phone[i] > '9') {
            return false;
        }
    }
    return true;
}

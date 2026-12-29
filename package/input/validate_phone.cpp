// 校验手机号是否为 11 位纯数字且符合常见号段（13x-19x）
bool isValidPhone(const string& phone) {
    if (phone.length() != 11) {
        return false;
    }
    if (phone[0] != '1' || phone[1] < '3' || phone[1] > '9') {
        return false;
    }
    for (int i = 0; i < 11; i++) {
        if (phone[i] < '0' || phone[i] > '9') {
            return false;
        }
    }
    return true;
}

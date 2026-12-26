// 生成6位随机取件码
string generatePickupCode() {
    return to_string(rand() % 900000 + 100000);
    
// 随机分配货架号 (A-Z, 01-20)
string generateShelfLocation() {
    char letter = 'A' + rand() % 26;
    int num = rand() % 20 + 1;
    string numStr = (num < 10) ? "0" + to_string(num) : to_string(num);
    return string(1, letter) + "-" + numStr;

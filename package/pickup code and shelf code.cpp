// 生成6位随机取件码可以分配给各个包裹，用于查询和区分包裹
string generatePickupCode()
{
    return to_string(rand() % 900000 + 100000);
}
// 随机分配货架号 (从A到Z架, 序号从01从20号)
string generateShelfLocation()
    {
    char letter = 'A' + rand() % 26;
    int num = rand() % 20 + 1;
    string numStr = (num < 10) ? "0" + to_string(num) : to_string(num);
    return string(1, letter) + "-" + numStr;
    }

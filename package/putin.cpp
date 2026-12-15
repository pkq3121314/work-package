struct Package {
    string number;      // 运单号
    string name;        // 收件人姓名
    string phone;       // 手机号
    string company;     // 快递公司
    string code;        // 取件码 
    string place;       // 位置 
    int status;         // 状态：0-待取，1-已取
    string time;        // 入库时间
    Package* next;
};

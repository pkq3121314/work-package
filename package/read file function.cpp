// 文件读取
void loadFromFile() {
    string filename;
    cout << "请输入要加载的数据文件名 (例如: data.txt): ";
    cin >> filename;

    ifstream inFile(filename);
    if (!inFile) {
        cout << "【提示】文件不存在或无法打开，将使用当前系统。" << endl;
        return;
    }
  
    while (head != nullptr) {
        Package* temp = head;
        head = head->next;
        delete temp;
    }

    string line;
    int count = 0;
    while (getline(inFile, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        Package pkg;            // 格式：运单号 姓名 电话 公司 取件码 位置 状态 时间

        if (ss >> pkg.number >> pkg.name >> pkg.phone
               >> pkg.company >> pkg.code >> pkg.place
               >> pkg.status >> pkg.time) {
            Package* newNode = new Package;
            newNode->number = pkg.number;
            newNode->name = pkg.name;
            newNode->phone = pkg.phone;
            newNode->company = pkg.company;
            newNode->code = pkg.code;
            newNode->place = pkg.place;
            newNode->status = pkg.status;
            newNode->time = pkg.time;
            newNode->next = nullptr;
            
            if (head == nullptr) {
                head = newNode;
            } else {
                Package* temp = head;
                while (temp->next != nullptr) temp = temp->next;
                temp->next = newNode;
            }

            count++;
        }
    }
    inFile.close();
    cout << "【成功】成功从 " << filename << " 加载了 " << count << " 条数据！" << endl;
}

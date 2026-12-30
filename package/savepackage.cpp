// 文件保存
void saveToFile() {
    if (head == nullptr) {
        cout << "\n没有数据可保存。" << endl;
        return;
    }
    string filename;
    cout << "请输入要保存的文件名 (例如: data.txt): ";
    cin >> filename;

    ofstream outFile(filename);
    if (!outFile) {
        cout << "文件创建失败！" << endl;
        return;
    }

    Package* current = head;
    while (current != nullptr) {
        outFile << current->number << " "
                << current->name << " "
                << current->phone << " "
                << current->company << " "
                << current->code << " "
                << current->place << " "
                << current->status << " "
                << current->time << endl;
        current = current->next;
    }
    outFile.close();
    cout << "\n数据已成功保存至 " << filename << "！" << endl;
}

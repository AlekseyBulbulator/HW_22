#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <filesystem>

using namespace std;
using namespace filesystem;

class FileManager {
private:
    string basePath;

    path fullPath(const path& relativePath) const {
        return basePath / relativePath;
    }

public:
    FileManager(const string& base) : basePath(base) {
        if (!exists(basePath)) {
            create_directories(basePath);
        }
    }

    bool createFile(const string& relativePath) {
        auto filePath = fullPath(relativePath);
        ofstream ofs(filePath);
        return ofs.is_open();
    }

    bool createDirectory(const string& relativePath) {
        auto dirPath = fullPath(relativePath);
        return !exists(dirPath) ? create_directories(dirPath) : false;
    }

    bool fileExists(const string& relativePath) {
        auto filePath = fullPath(relativePath);
        return exists(filePath) && is_regular_file(filePath);
    }

    bool directoryExists(const string& relativePath) {
        auto dirPath = fullPath(relativePath);
        return exists(dirPath) && is_directory(dirPath);
    }

    vector<string> listFiles(const string& relativePath) {
        vector<string> files;
        auto dirPath = fullPath(relativePath);

        if (directoryExists(relativePath)) {
            for (const auto& entry : directory_iterator(dirPath)) {
                files.push_back(entry.path().filename().string());
            }
        }
        return files;
    }

    bool removeFile(const string& relativePath) {
        auto filePath = fullPath(relativePath);
        return fileExists(relativePath) ? remove(filePath) : false;
    }

    bool removeDirectory(const string& relativePath) {
        auto dirPath = fullPath(relativePath);
        return directoryExists(relativePath) ? remove(dirPath) : false;
    }
};

int main() {
    FileManager fm("test_base");

    cout << "Создадим папку 'test_dir': " << fm.createDirectory("test_dir1") << endl;
    cout << "Создадим папку 'test_dir': " << fm.createDirectory("test_dir2") << endl;

    cout << "Создадим файл 'test_dir/file1.txt': " << fm.createFile("test_dir/file1.txt") << endl;
    cout << "Создадим файл 'test_dir/file2.txt': " << fm.createFile("test_dir/file2.txt") << endl;
    cout << "Создадим файл 'test_dir/file3.txt': " << fm.createFile("test_dir/file3.txt") << endl;

    {
        cout << "Файлы в 'test_dir':" << endl;
        for (const auto& f : fm.listFiles("test_dir")) {
            cout << "  " << f << endl;
        }
    }
    cout << "Удалим файл" << fm.removeFile("test_dir / file1.txt");
}
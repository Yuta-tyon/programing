#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <fstream>
#include <algorithm>
#include <stdexcept>
#include <cassert>

class Task {
private:
    int num;
    std::string title;
    std::string kigen;
    int yuusen;

public:
    Task(int num, const std::string& title, const std::string& kigen, int yuusen)
        : num(num), title(title), kigen(kigen), yuusen(yuusen) {
        assert(yuusen > 0 && "優先順位は0より大きい整数を入力");
    }

    int getnum() const { return num; }
    std::string getTitle() const { return title; }
    std::string getkigen() const { return kigen; }
    int getyuusen() const { return yuusen; }
};

void menu() {
    std::cout << "\n=== メニュー ===\n";
    std::cout << "1. タスク追加\n";
    std::cout << "2. タスク一覧\n";
    std::cout << "3. タスク削除\n";
    std::cout << "4. 期限順\n";
    std::cout << "5. タイトル順\n";
    std::cout << "6. 優先順位順\n";
    std::cout << "7. 終了\n";
    std::cout << "選択 > ";
}

bool load(std::vector<Task>& tasks, int& nextnum, const std::string& filename) {
    std::ifstream infile(filename);
    if (!infile) return false;

    std::string title, kigen;
    int yuusen;
    while (infile >> title >> kigen >> yuusen) {
        if (yuusen <= 0) throw std::runtime_error("優先順位が0以下です");
        tasks.emplace_back(nextnum++, title, kigen, yuusen);
    }
    return true;
}

bool save(const std::vector<Task>& tasks, const std::string& filename) {
    std::ofstream outfile(filename);
    if (!outfile) return false;
    for (const auto& t : tasks) {
        outfile << t.getTitle() << " " << t.getkigen() << " " << t.getyuusen() << "\n";
    }
    return true;
}

void showTasks(const std::vector<Task>& tasks) {
    std::cout << "登録タスク数: " << tasks.size() << "\n";
    for (const auto& t : tasks) {
        std::cout << "[" << t.getnum() << "] "
                  << t.getTitle() << " - 期限: " << t.getkigen()
                  << " - 優先順位: " << t.getyuusen() << "\n";
    }
}

int main() {
    std::vector<Task> tasks;
    int nextnum = 1;

    try {
        if (!load(tasks, nextnum, "task.txt")) {
            std::cout << "task.txt が見つかりません。新規作成します。\n";
        } else {
            std::cout << "task.txt を読み込みました。\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "読み込みエラー: " << e.what() << "\n";
    }

    int choice;
    do {
        menu();
        std::cin >> choice;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "数値を入力してください。\n";
            continue;
        }
        std::cin.ignore();

        if (choice == 1) {
            std::string title, kigen;
            int yuusen;
            std::cout << "タスク名: "; std::getline(std::cin, title);
            std::cout << "期限 (XXXX-YY-ZZ): "; std::getline(std::cin, kigen);
            std::cout << "優先順位: "; std::cin >> yuusen;
            if (std::cin.fail() || yuusen < 0) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "優先順位は0以上の整数を入力\n";
                continue;
            }
            std::cin.ignore();
            tasks.emplace_back(nextnum++, title, kigen, yuusen);
            std::cout << "追加完了\n";

        } else if (choice == 2) {
            showTasks(tasks);

        } else if (choice == 3) {
            int num;
            std::cout << "削除する番号: "; std::cin >> num;
            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "数値を入力してください。\n";
                continue;
            }
            auto it = std::remove_if(tasks.begin(), tasks.end(), [num](const Task& t) {
                return t.getnum() == num;
            });
            if (it != tasks.end()) {
                tasks.erase(it, tasks.end());
                std::cout << "削除完了\n";
            } else {
                std::cout << "見つかりませんでした。\n";
            }

        } else if (choice == 4) {
            std::sort(tasks.begin(), tasks.end(), [](const Task& a, const Task& b) {
                return a.getkigen() < b.getkigen();
            });
            std::cout << "期限順\n";
            showTasks(tasks);

        } else if (choice == 5) {
            std::sort(tasks.begin(), tasks.end(), [](const Task& a, const Task& b) {
                return a.getTitle() < b.getTitle();
            });
            std::cout << "タイトル順\n";
            showTasks(tasks);

        } else if (choice == 6) {
            std::sort(tasks.begin(), tasks.end(), [](const Task& a, const Task& b) {
                return a.getyuusen() < b.getyuusen();
            });
            std::cout << "優先順位順\n";
            showTasks(tasks);

        } else if (choice == 7) {
            if (!save(tasks, "task.txt")) {
                std::cerr << "保存失敗\n";
            } else {
                std::cout << "保存完了\n";
            }
            break;

        } else {
            std::cout << "1～7の整数を入力\n";
        }

    } while (true);

    std::cout << "終了\n";
    return 0;
}
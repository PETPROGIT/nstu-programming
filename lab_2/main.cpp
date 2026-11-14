#include "Command.h"
#include "Executor.h"
#include "Storage.h"
#include "StorageFile.h"
#include "Task1.h"
#include "Task4.h"
#include "Task5.h"

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main(int argc, char** argv) {
    std::string file, query;
    std::string taskStr;

    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        if (a == "--file" && i + 1 < argc) file = argv[++i];
        else if (a == "--query" && i + 1 < argc) query = argv[++i];
        else if (a == "--task" && i + 1 < argc) taskStr = argv[++i];
    }

    if (!taskStr.empty()) {
        int taskNum = std::stoi(taskStr);
        if (taskNum == 1) Algorithms::runTask1();
        else if (taskNum == 4) Algorithms::runTask4();
        else if (taskNum == 5) Algorithms::runTask5();
        else std::cout << "Unknown task\n";
        return 0;
    }

    std::istringstream qs(query);
    std::string cmd_s, name;
    qs >> cmd_s >> name;

    std::vector<std::string> args;
    std::string t;
    while (qs >> t) args.push_back(t);

    Db::Command cmd = Db::ParseCommand(cmd_s);
    Db::Storage st;
    Db::LoadFromFile(file, st);
    Db::Execute(st, cmd, name, args);
    Db::SaveToFile(file, st);
    Db::ClearStorage(st);

    return 0;
}
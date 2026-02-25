#include <QtWidgets/QApplication>
#include "LibraryManagementSystem.h"
#include "repository/CSVRepository.h"
#include "repository/JSONRepository.h"
#include "controller/LibraryController.h"

using namespace std;

int main(int argc, char* argv[])
{
    
    try {
        QApplication app(argc, argv);

        //auto repo = make_shared<CSVRepository>("books.csv");
        auto repo = make_shared<JSONRepository>("books.json");

        auto controller = make_shared<LibraryController>(repo);

        LibraryManagementSystem window(controller);
        window.show();

        return app.exec();
    }
    catch (const std::exception& e) {
        return -1;
    }
}

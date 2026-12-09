#include "controller/Controller.h"
#include "model/MainModel.h"
#include "view/MainView.h"
#include <cstdlib>
#include <ctime>

int main()
{
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    MainModel model;
    MainView view;
    Controller controller(model, view);

    controller.run();
    return 0;
}

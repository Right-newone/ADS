export module menu;
import std;
import functions;

export int menu_f()
{
    while (true)
    {
        std::cout << "\n[1] Insertion sort demonstration" << std::endl;
        std::cout << "[2] Shaker sort demonstration" << std::endl;
        std::cout << "[3] Heap sort demonstration" << std::endl;
        std::cout << "[4] End session" << std::endl;

        int choice = 0;
        std::cout << "\nEnter your choice: ";
        std::cin >> choice;

        switch (choice)
        {
        case 4:
            std::cout << "End of the session";
            return 0;
        default:
            std::cout << "Wrong choice, try again from [1-2]" << std::endl;
            break;
        }
    }
}
export module menu;
import std;
import functions;
import classes;

export int menu_f()
{
    while (true)
    {
        std::cout << "\n[1] Insertion sort demonstration" << std::endl;
        std::cout << "[2] Insertion sort in sorted array demonstration" << std::endl;
        std::cout << "[3] Insertion sort in reversed sorted array demonstration" << std::endl;
        std::cout << "[4] Shaker sort demonstration" << std::endl;
        std::cout << "[5] Shaker sort in sorted array demonstration" << std::endl;
        std::cout << "[6] Shaker sort in reversed sorted array demonstration" << std::endl;
        std::cout << "[7] Heap sort demonstration" << std::endl;
        std::cout << "[8] Heap sort in sorted array demonstration" << std::endl;
        std::cout << "[9] Heap sort in reversed sorted array demonstration" << std::endl;
        std::cout << "[10] Saving all the results into a file" << std::endl;
        std::cout << "[11] End session" << std::endl;

        int choice = 0;
        std::cout << "\nEnter your choice: ";
        std::cin >> choice;

        switch (choice)
        {
        case 1:
            insertion_sort_by_list();
            break;
        case 2:
            insertion_sort_by_good_list();
            break;
        case 3:
            insertion_sort_reversed_list();
            break;
        case 4:
            shaker_sort_demo();
            break;
        case 5:
            shaker_sort_sorted_array();
            break;
        case 6:
            shaker_sort_reversed_array();
            break;
        case 7:
            heap_sort_demo();
            break;
        case 8:
            heap_sort_sorted_array();
            break;
        case 9:
            heap_sort_reversed_array();
            break;
        case 10:
            save_all_results_to_csv();
            break;
        case 11:
            std::cout << "End of the session";
            return 0;
        default:
            std::cout << "Wrong choice, try again from [1-11]" << std::endl;
            break;
        }
    }
}